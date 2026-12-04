// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_netplay.cpp

    ShmupX Engine: dupla online com rollback e o SyncTest.

    Quadro f, na fronteira (logo depois do VBLANK do quadro f-1, com todas
    as CPUs no mesmo instante):

      1. guarda o estado da máquina no anel (estado no começo de f);
      2. trava nas portas as entradas de f dos dois jogadores (as do
         parceiro que ainda não chegaram são previstas: a última que chegou);
      3. emula até o VBLANK de f (o jogo lê as portas durante f).

    Quando a entrada real do parceiro chega e difere da prevista no quadro
    m, a máquina volta ao estado de m e refaz m..f-1 sem desenhar, sem som e
    sem esperar. A entrada local é lida no mesmo ponto em que o motor offline
    a lê (osd input_update no fim do quadro anterior): o controle local tem o
    atraso do jogo offline, mais o atraso de rede escolhido (0 em conexões
    boas).

    A cada 30 quadros confirmados os dois comparam o CRC do estado. Se
    divergir (desync), o anfitrião manda o estado dele e o convidado o
    carrega e refaz os quadros até o presente. O começo da partida usa o
    mesmo envio: o convidado começa do estado do anfitrião (NVRAM, relógio,
    tudo igual).

    SyncTest (-shmupx_synctest N): sem rede, a cada quadro volta de 1 a N
    quadros e refaz com as mesmas entradas, comparando o CRC de cada estado
    refeito com o original. Um jogo só entra no treino em dupla depois de
    passar nele.

***************************************************************************/

#include "emu.h"
#include "shmupx_netplay.h"
#include "shmupx_netplay_net.h"

#include "dirtc.h"
#include "emuopts.h"
#include "input.h"
#include "screen.h"

#include "osdepend.h"

#include <zlib.h>

#include <algorithm>
#include <cstdarg>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace shmupx_netplay {

namespace {

//**************************************************************************
//  CONSTANTES
//**************************************************************************

constexpr uint32_t MAGIC = 0x53584e31;          // "SXN1"
constexpr uint32_t PROTOCOL = 1;
constexpr int MAX_PREDICTION = 8;               // quadros que dá para prever sem a entrada do parceiro
constexpr int RING = 16;                        // estados guardados (> MAX_PREDICTION + folga)
constexpr int HISTORY = 1 << 14;                // entradas guardadas (~4,5 min)
int CHECKSUM_INTERVAL = 30;        // 1 no diagnóstico (-shmupx_netplay_dump)
constexpr int CHUNK_BYTES = 1000;
constexpr int MAX_INPUTS_PER_PACKET = 64;
constexpr uint32_t HELLO_INTERVAL_MS = 100;
constexpr uint32_t RUNNING_HELLO_MS = 1000;
constexpr uint32_t CONNECT_TIMEOUT_MS = 45000;
constexpr uint32_t UNSTABLE_MS = 2500;
constexpr uint32_t DISCONNECT_MS = 15000;
constexpr uint32_t STATS_INTERVAL_MS = 5000;

// bits da entrada de um jogador
enum : uint16_t
{
	BIT_UP = 1 << 0, BIT_DOWN = 1 << 1, BIT_LEFT = 1 << 2, BIT_RIGHT = 1 << 3,
	BIT_BUTTON1 = 1 << 4,   // ... BUTTON8 = 1 << 11
	BIT_START = 1 << 12,
	BIT_COIN = 1 << 13
};

enum packet_type : uint8_t
{
	PKT_HELLO = 1,
	PKT_INPUT = 2,
	PKT_STATE_CHUNK = 3,
	PKT_STATE_ACK = 4,
	PKT_STATE_DONE = 5,
	PKT_BYE = 6
};

enum class run_mode { NONE, SYNCTEST, NET };
enum class phase_t { CONNECTING, SYNC_SEND, SYNC_RECV, RUNNING, SOLO, ENDED };   // SOLO: the partner left, the match goes on here
enum xfer_purpose : uint8_t { XFER_INITIAL = 1, XFER_RESYNC = 2 };


//**************************************************************************
//  ESCALONADOR NUMA FRONTEIRA DE QUADRO NEUTRA
//**************************************************************************

// Carregar um estado descarta os timers temporários (sincronia entre CPUs) e mantém os reforços de
// intercalação (perfect_quantum/boost_interleave), que não entram no save state. Uma máquina que fez
// rollback e outra que não fez intercalariam as CPUs de jeitos diferentes. Por isso, em toda
// fronteira de quadro a dupla esvazia os dois antes de guardar o estado, e todo carregamento apaga os
// reforços que vieram da linha do tempo descartada. A leitura desses membros privados usa a
// instanciação explícita de template, que dispensa o controle de acesso (sem mudar os cabeçalhos do
// MAME, o que recompilaria o motor inteiro).
template <typename Tag, auto Member> struct private_member { friend constexpr auto member_of(Tag) { return Member; } };
struct sched_timers_tag { friend constexpr auto member_of(sched_timers_tag); };
struct sched_quanta_tag { friend constexpr auto member_of(sched_quanta_tag); };
struct sched_quanta_alloc_tag { friend constexpr auto member_of(sched_quanta_alloc_tag); };
struct sched_suspend_pending_tag { friend constexpr auto member_of(sched_suspend_pending_tag); };
struct timer_next_tag { friend constexpr auto member_of(timer_next_tag); };
struct timer_temporary_tag { friend constexpr auto member_of(timer_temporary_tag); };
template struct private_member<sched_timers_tag, &device_scheduler::m_timer_list>;
template struct private_member<sched_quanta_tag, &device_scheduler::m_quantum_list>;
template struct private_member<sched_quanta_alloc_tag, &device_scheduler::m_quantum_allocator>;
template struct private_member<sched_suspend_pending_tag, &device_scheduler::m_suspend_changes_pending>;

// Depois de carregar um estado o escalonador sempre reaplica as mudanças de suspensão das CPUs no
// próximo timeslice; numa máquina que não carregou isso pode ficar para depois (a CPU de som do
// Batsugun saía de espera em outro momento). Em toda fronteira de quadro as duas ficam iguais.
void mark_suspend_changes(running_machine &machine)
{
	machine.scheduler().*member_of(sched_suspend_pending_tag{}) = true;
}
template struct private_member<timer_next_tag, &emu_timer::m_next>;
template struct private_member<timer_temporary_tag, &emu_timer::m_temporary>;

struct exec_inputs_tag { friend constexpr auto member_of(exec_inputs_tag); };
template struct private_member<exec_inputs_tag, &device_execute_interface::m_input>;

std::vector<device_execute_interface *> g_execs;

void clear_input_queues()
{
	for (device_execute_interface *exec : g_execs)
		for (auto &input : exec->*member_of(exec_inputs_tag{}))
			input.m_qindex = 0;
}

bool temporaries_pending(running_machine &machine)
{
	device_scheduler &scheduler = machine.scheduler();
	for (emu_timer *timer = scheduler.*member_of(sched_timers_tag{}); timer; timer = timer->*member_of(timer_next_tag{}))
		if (timer->*member_of(timer_temporary_tag{}) && !timer->expire().is_never())
			return true;
	return false;
}

// Lista de quanta (o básico e os reforços de intercalação) guardada junto do estado: até 8 itens.
constexpr int MAX_QUANTA = 8;
constexpr size_t QUANTA_BYTES = 4 + MAX_QUANTA * (8 + 8 + 4 + 8);

void put_bytes(uint8_t *&p, const void *v, size_t n) { std::memcpy(p, v, n); p += n; }
void get_bytes(const uint8_t *&p, void *v, size_t n) { std::memcpy(v, p, n); p += n; }

void save_quanta(running_machine &machine, uint8_t *p)
{
	std::memset(p, 0, QUANTA_BYTES);
	auto &quanta = machine.scheduler().*member_of(sched_quanta_tag{});
	uint32_t count = 0;
	uint8_t *q = p + 4;
	for (auto *quant = quanta.first(); quant && count < MAX_QUANTA; quant = quant->next(), count++)
	{
		int64_t const requested = quant->m_requested;
		int64_t const actual = quant->m_actual;
		int32_t const seconds = quant->m_expire.seconds();
		int64_t const attos = quant->m_expire.attoseconds();
		put_bytes(q, &requested, 8);
		put_bytes(q, &actual, 8);
		put_bytes(q, &seconds, 4);
		put_bytes(q, &attos, 8);
	}
	std::memcpy(p, &count, 4);
}

void load_quanta(running_machine &machine, const uint8_t *p)
{
	uint32_t count;
	std::memcpy(&count, p, 4);
	// estado da máquina recém-ligada (lista vazia): fica a que o carregamento montou
	if (count == 0 || count > MAX_QUANTA)
		return;
	auto &quanta = machine.scheduler().*member_of(sched_quanta_tag{});
	auto &allocator = machine.scheduler().*member_of(sched_quanta_alloc_tag{});
	while (quanta.first())
		allocator.reclaim(quanta.detach_head());
	const uint8_t *q = p + 4;
	for (uint32_t i = 0; i < count; i++)
	{
		int64_t requested, actual, attos;
		int32_t seconds;
		get_bytes(q, &requested, 8);
		get_bytes(q, &actual, 8);
		get_bytes(q, &seconds, 4);
		get_bytes(q, &attos, 8);
		auto &quant = *allocator.alloc();
		quant.m_requested = requested;
		quant.m_actual = actual;
		quant.m_expire = attotime(seconds, attos);
		quanta.append(quant);
	}
}

int g_unsettled = 0;

// emula um pouco além do VBLANK (no máximo 1/8 de quadro) até não haver timer temporário; se ainda
// sobrar, a máquina recarrega o próprio estado (que os descarta), como faria depois de um rollback
bool settle(running_machine &machine, attoseconds_t frame_attos)
{
	attotime const limit = machine.time() + attotime(0, frame_attos / 8);
	while (temporaries_pending(machine) && machine.time() < limit && !machine.exit_pending())
		machine.scheduler().timeslice();
	if (!temporaries_pending(machine))
		return true;
	g_unsettled++;
	return false;
}


//**************************************************************************
//  PACOTES (little-endian)
//**************************************************************************

class writer
{
public:
	writer(uint8_t type, uint32_t tag) { put32(MAGIC); put32(tag); put8(type); }
	void put8(uint8_t v) { m_data.push_back(v); }
	void put16(uint16_t v) { put8(v & 0xff); put8(v >> 8); }
	void put32(uint32_t v) { put16(v & 0xffff); put16(v >> 16); }
	void puti32(int32_t v) { put32(uint32_t(v)); }
	void puti16(int16_t v) { put16(uint16_t(v)); }
	void put(const void *p, size_t n) { m_data.insert(m_data.end(), (const uint8_t *)p, (const uint8_t *)p + n); }
	const uint8_t *data() const { return m_data.data(); }
	size_t size() const { return m_data.size(); }
private:
	std::vector<uint8_t> m_data;
};

class reader
{
public:
	reader(const uint8_t *p, size_t n) : m_p(p), m_end(p + n) { }
	bool ok() const { return m_ok; }
	uint8_t get8() { if (m_p >= m_end) { m_ok = false; return 0; } return *m_p++; }
	uint16_t get16() { uint16_t lo = get8(); return lo | (uint16_t(get8()) << 8); }
	uint32_t get32() { uint32_t lo = get16(); return lo | (uint32_t(get16()) << 16); }
	int32_t geti32() { return int32_t(get32()); }
	int16_t geti16() { return int16_t(get16()); }
	const uint8_t *take(size_t n) { if (size_t(m_end - m_p) < n) { m_ok = false; return nullptr; } const uint8_t *r = m_p; m_p += n; return r; }
private:
	const uint8_t *m_p;
	const uint8_t *m_end;
	bool m_ok = true;
};


//**************************************************************************
//  ESTADO DA SESSÃO
//**************************************************************************

// O calendário dos relógios da placa (device_rtc_interface::m_register) não entra no save state do
// MAME: voltando no tempo, o relógio "pularia" para o futuro, e cada PC começaria com a sua hora. A
// dupla guarda esses registros junto com o estado (acesso ao membro protegido pela classe derivada).
struct rtc_access : device_rtc_interface
{
	using registers_t = int (device_rtc_interface::*)[7];
	static registers_t registers() { return &rtc_access::m_register; }
};

struct state_slot
{
	int frame = -1;
	std::vector<uint8_t> data;
};

struct transfer_out
{
	bool active = false;
	uint16_t id = 0;
	uint8_t purpose = 0;
	int frame = 0;
	uint32_t raw_size = 0;
	uint32_t raw_crc = 0;
	std::vector<uint8_t> packed;
	int count = 0;
	int next = 0;                   // primeira passada
	std::vector<uint16_t> resend;   // pedidos pelo convidado
	uint32_t last_send_ms = 0;
	uint32_t started_ms = 0;
	uint32_t last_heard_ms = 0;
};

struct transfer_in
{
	bool active = false;
	bool complete = false;
	uint16_t id = 0;
	uint8_t purpose = 0;
	int frame = 0;
	int delay = 0;
	uint32_t raw_size = 0;
	uint32_t raw_crc = 0;
	uint32_t packed_size = 0;
	int count = 0;
	int received = 0;
	std::vector<uint8_t> packed;
	std::vector<bool> have;
	uint32_t last_ack_ms = 0;
	uint16_t done_id = 0xffff;      // última transferência já aplicada (para repetir o DONE)
};

struct session
{
	running_machine *machine = nullptr;
	run_mode mode = run_mode::NONE;
	phase_t phase = phase_t::CONNECTING;
	int slot = 0;                   // 0 = anfitrião (jogador 1), 1 = convidado (jogador 2)
	bool autoinput = false;

	// campos de controle
	std::unordered_map<const ioport_field *, uint16_t> fieldmap;   // (slot << 8) | bit; 0xffff = neutro
	std::vector<std::pair<const ioport_field *, uint16_t>> local_fields;  // campos do jogador 1 local -> bit
	std::vector<const ioport_field *> all_fields;
	std::vector<digital_joystick *> joysticks;
	uint16_t current[2] = { 0, 0 };

	// quadros e entradas
	int frame = 0;
	int delay = 0;
	std::vector<uint16_t> local, remote, used_remote;
	int local_last = -1;            // última entrada local gerada
	int remote_last = -1;           // última entrada do parceiro recebida (contígua)
	int peer_ack = -1;              // última entrada local que o parceiro confirmou
	int first_mispredicted = -1;
	int rollback_floor = 0;

	// estados
	size_t state_size = 0;          // save state do MAME
	size_t blob_size = 0;           // + calendário dos relógios + estado vivo dos controles
	std::vector<device_rtc_interface *> rtcs;
	std::string dump_dir;
	state_slot ring[RING];
	std::vector<uint8_t> scratch;

	// rede
	std::vector<net::endpoint> candidates;
	net::endpoint peer;
	bool peer_locked = false;
	bool heard_peer = false;
	bool peer_heard_us = false;
	uint32_t tag = 0;
	uint32_t version = 0;
	uint32_t romhash = 0;
	uint32_t started_ms = 0;
	uint32_t last_recv_ms = 0;
	uint32_t last_hello_ms = 0;
	uint32_t last_input_send_ms = 0;
	uint32_t last_pump_ms = 0;
	bool unstable_reported = false;
	float rtt = 0.0f;               // ms, suavizado
	bool rtt_known = false;
	uint32_t echo_ts = 0;           // último ts do parceiro
	uint32_t echo_recv_ms = 0;

	// sincronia de tempo
	double frame_ms = 1000.0 / 60.0;
	attoseconds_t frame_attos = ATTOSECONDS_PER_SECOND / 60;
	int remote_frame = -1;
	uint32_t remote_frame_ms = 0;
	float local_adv = 0.0f;
	float remote_adv = 0.0f;

	// checagem de estado
	std::map<int, uint32_t> local_crc;
	std::map<int, uint32_t> remote_crc;
	int next_checksum = CHECKSUM_INTERVAL;
	int crc_floor = 0;              // CRCs de quadros antes disto são ignorados (depois de uma ressincronia)
	int last_checked_crc = -1;      // cada quadro de CRC é comparado uma vez só
	int resync_wanted = -1;
	uint32_t last_resync_ms = 0;

	transfer_out xout;
	transfer_in xin;
	uint16_t next_xfer_id = 1;

	// estatística
	int rollbacks = 0;
	int resimulated = 0;
	int max_rollback = 0;
	int stalls = 0;
	int desyncs = 0;
	double worst_rollback_ms = 0.0;     // pior tempo refazendo quadros no intervalo (o resto do quadro é do jogo)
	double worst_rollback_total = 0.0;
	// onde vai o tempo (médias da partida): guardar o estado, emular um quadro refeito, e
	// a distribuição dos rollbacks em ms (o pior sozinho mistura engasgo do sistema com custo real)
	double save_ms_sum = 0.0;
	int save_n = 0;
	double resim_ms_sum = 0.0;
	int resim_n = 0;
	double load_ms_sum = 0.0;
	int load_n = 0;
	int depth_hist[MAX_PREDICTION] = {};
	int slow_rollbacks = 0;            // mais longos que um quadro
	int rollback_hist[101] = {};        // 1 ms por faixa; a última junta 100 ms ou mais
	uint32_t last_stats_ms = 0;

	// SyncTest
	int synctest_depth = 0;
	std::vector<uint32_t> synctest_crc;
	std::vector<uint16_t> synctest_inputs[2];
	uint32_t synctest_rng = 0x2545f491;
	bool synctest_failed = false;
	int synctest_checked = 0;
};

session g;
bool g_resimulating = false;

// tempo dos DSPs de som (ESP da Taito F3), em ticks do OSD: diagnóstico do custo de cada quadro
int64_t g_dsp_ticks = 0;

// SHMUPX_PROFILE: tempo de cada CPU emulada (o resto é vídeo, som e o laço), para achar o que pesa
bool const g_profiling = std::getenv("SHMUPX_PROFILE") != nullptr;
std::unordered_map<const void *, int64_t> g_profile;
osd_ticks_t g_profile_start = 0;
bool g_frame_done = false;
int64_t g_forgiven_ticks = 0;


//**************************************************************************
//  SAÍDA PARA O CLIENT
//**************************************************************************

void emit(const char *format, ...)
{
	char body[4096];
	va_list args;
	va_start(args, format);
	std::vsnprintf(body, sizeof(body), format, args);
	va_end(args);
	std::fprintf(stdout, "SHMUPX_NETPLAY {%s}\n", body);
	std::fflush(stdout);
}


//**************************************************************************
//  UTILITÁRIOS
//**************************************************************************

uint32_t crc_of(const void *data, size_t size)
{
	uLong crc = crc32(0L, Z_NULL, 0);
	const uint8_t *p = reinterpret_cast<const uint8_t *>(data);
	while (size > 0)
	{
		uInt const n = uInt(std::min<size_t>(size, 1u << 30));
		crc = crc32(crc, p, n);
		p += n;
		size -= n;
	}
	return uint32_t(crc);
}

// itens do save state que não mudam o jogo e diferem quando o quadro é refeito sem desenhar: a
// posição do último desenho parcial da tela e os timers do Lua (plugins); ficam fora do CRC
const char *const s_ignored_items[] = { "m_last_partial_scan", "lua_engine::" };
std::vector<std::pair<size_t, size_t>> g_ignored_ranges;

bool skipped_by_direct_copy(const char *name);

bool ignored_item(const char *name)
{
	// a cópia direta pula os buffers de som (fora da janela usada)
	if (skipped_by_direct_copy(name))
		return true;
	for (const char *ignored : s_ignored_items)
		if (std::strstr(name, ignored))
			return true;
	return false;
}

void find_ignored_ranges(running_machine &machine)
{
	g_ignored_ranges.clear();
	size_t pos = 32;
	for (int i = 0; i < machine.save().registration_count(); i++)
	{
		void *base;
		u32 valsize, valcount, blockcount, stride;
		const char *name = machine.save().indexed_item(i, base, valsize, valcount, blockcount, stride);
		if (!name)
			continue;
		size_t const size = size_t(valsize) * valcount * blockcount;
		if (ignored_item(name))
			g_ignored_ranges.emplace_back(pos, size);
		pos += size;
	}
}

// CRC do estado da máquina para comparar entre os dois motores (sem os itens ignorados)
uint32_t state_crc(const std::vector<uint8_t> &state)
{
	uLong crc = crc32(0L, Z_NULL, 0);
	size_t pos = 0;
	for (auto const &[start, size] : g_ignored_ranges)
	{
		if (start > pos && start <= state.size())
			crc = crc32(crc, state.data() + pos, uInt(start - pos));
		pos = std::max(pos, start + size);
	}
	if (pos < state.size())
		crc = crc32(crc, state.data() + pos, uInt(state.size() - pos));
	return uint32_t(crc);
}

uint32_t crc_of_string(const std::string &text)
{
	return crc_of(text.data(), text.size());
}

int idx(int frame) { return frame & (HISTORY - 1); }

void forgive_wait(int64_t us, bool until_packet = false)
{
	if (us <= 0)
		return;
	osd_ticks_t const before = osd_ticks();
	if (until_packet)
		net::wait_packet(us);
	else
		net::sleep_us(us);
	g_forgiven_ticks += int64_t(osd_ticks() - before);
}

// espera sem precisão (conexão, transferência): dorme de verdade, sem ocupar a CPU
void idle_wait()
{
	osd_ticks_t const before = osd_ticks();
	net::idle_ms(2);
	g_forgiven_ticks += int64_t(osd_ticks() - before);
}

// mantém a janela do jogo respondendo enquanto o laço espera (conexão, transferência, parceiro)
void pump_window(bool force = false)
{
	uint32_t const now = net::now_ms();
	if (force || now - g.last_pump_ms >= 16)
	{
		g.last_pump_ms = now;
		g.machine->osd().update(true);
	}
}

void end_session(const char *reason)
{
	if (g.mode != run_mode::NET || g.phase == phase_t::ENDED)
		return;
	emit("\"event\":\"ended\",\"reason\":\"%s\",\"frame\":%d", reason, g.frame);
	g.phase = phase_t::ENDED;
	g.machine->schedule_exit();
}

// The partner closed the game or stopped answering. A match already being played is not over: it goes
// on in this PC alone, and the window only closes when this player closes it. Before the first frame
// there is no match to keep, so the session ends.
void partner_gone(const char *reason)
{
	if (g.mode != run_mode::NET || g.phase == phase_t::SOLO || g.phase == phase_t::ENDED)
		return;
	if (g.phase != phase_t::RUNNING)
	{
		end_session(reason);
		return;
	}
	emit("\"event\":\"partner_gone\",\"reason\":\"%s\",\"frame\":%d", reason, g.frame);
	g.phase = phase_t::SOLO;
	// nothing left to keep in step with: the frames already shown stand, without a last rollback
	g.first_mispredicted = -1;
	g.resync_wanted = -1;
	g.xout = transfer_out();
	g.xin = transfer_in();
	net::close();
}


//**************************************************************************
//  CAMPOS DE CONTROLE
//**************************************************************************

void build_fieldmap(running_machine &machine)
{
	g.fieldmap.clear();
	g.local_fields.clear();
	g.all_fields.clear();
	g.joysticks.clear();

	for (auto &port : machine.ioport().ports())
		for (const ioport_field &field : port.second->fields())
		{
			g.all_fields.push_back(&field);
			int slot = -1;
			int bit = -1;
			ioport_type const type = field.type();
			if (type >= IPT_JOYSTICK_UP && type <= IPT_JOYSTICK_RIGHT && field.player() < 2)
			{
				slot = field.player();
				bit = int(type - IPT_JOYSTICK_UP);
			}
			else if (type >= IPT_BUTTON1 && type <= IPT_BUTTON8 && field.player() < 2)
			{
				slot = field.player();
				bit = 4 + int(type - IPT_BUTTON1);
			}
			else if (type == IPT_START1 || type == IPT_START2)
			{
				slot = (type == IPT_START1) ? 0 : 1;
				bit = 12;
			}
			else if (type == IPT_COIN1 || type == IPT_COIN2)
			{
				slot = (type == IPT_COIN1) ? 0 : 1;
				bit = 13;
			}

			if (slot >= 0)
			{
				g.fieldmap[&field] = uint16_t((slot << 8) | bit);
				if (slot == 0)
					g.local_fields.emplace_back(&field, uint16_t(1 << bit));
			}
			else
			{
				g.fieldmap[&field] = 0xffff;
			}

			if (field.live().joystick && std::find(g.joysticks.begin(), g.joysticks.end(), field.live().joystick) == g.joysticks.end())
				g.joysticks.push_back(field.live().joystick);
		}
}

uint16_t clean_socd(uint16_t in)
{
	if ((in & (BIT_UP | BIT_DOWN)) == (BIT_UP | BIT_DOWN))
		in &= ~(BIT_UP | BIT_DOWN);
	if ((in & (BIT_LEFT | BIT_RIGHT)) == (BIT_LEFT | BIT_RIGHT))
		in &= ~(BIT_LEFT | BIT_RIGHT);
	return in;
}

// controle do jogador local (os campos do jogador 1 dele), lido no fim do quadro anterior
uint16_t sample_local(running_machine &machine)
{
	uint16_t in = 0;
	for (auto const &[field, bit] : g.local_fields)
		if (machine.input().seq_pressed(field->seq(SEQ_TYPE_STANDARD)))
			in |= bit;
	return clean_socd(in);
}

// entradas automáticas dos testes: ficha, start e depois movimento e tiro pseudoaleatórios
uint16_t auto_input(int frame, int slot)
{
	int const f = frame % 3600;
	int const coin_at = slot ? 80 : 60;
	int const start_at = slot ? 170 : 150;
	if (f >= coin_at && f < coin_at + 4)
		return BIT_COIN;
	if (f >= start_at && f < start_at + 4)
		return BIT_START;
	if (frame < 200)
		return 0;
	uint32_t h = uint32_t(frame / 7) * 2654435761u ^ uint32_t(slot + 1) * 40503u;
	h ^= h >> 15; h *= 2246822519u; h ^= h >> 13; h *= 3266489917u; h ^= h >> 16;
	uint16_t in = 0;
	switch (h % 3) { case 1: in |= BIT_UP; break; case 2: in |= BIT_DOWN; break; }
	switch ((h >> 4) % 3) { case 1: in |= BIT_LEFT; break; case 2: in |= BIT_RIGHT; break; }
	if ((h >> 8) % 10 < 8) in |= BIT_BUTTON1;
	if ((h >> 12) % 10 < 2) in |= BIT_BUTTON1 << 1;
	if ((h >> 16) % 20 < 1) in |= BIT_BUTTON1 << 2;
	return in;
}

// trava as entradas nas portas, como o ioport_manager::frame_update do VBLANK
void latch(running_machine &machine, uint16_t p1, uint16_t p2)
{
	g.current[0] = p1;
	g.current[1] = p2;

	for (digital_joystick *joystick : g.joysticks)
		joystick->frame_update();

	for (auto &port : machine.ioport().ports())
		port.second->update_defvalue(true);
	for (auto &port : machine.ioport().ports())
		port.second->update_defvalue(false);

	for (auto &port : machine.ioport().ports())
	{
		port.second->frame_update();
		ioport_value const newvalue = port.second->read();
		for (dynamic_field &dynfield : port.second->live().writelist)
			if (dynfield.field().type() != IPT_OUTPUT)
				dynfield.write(newvalue);
	}
}


//**************************************************************************
//  ESTADOS DA MÁQUINA
//**************************************************************************

size_t compute_state_size(running_machine &machine)
{
	size_t total = 32;   // cabeçalho do save_manager
	for (int i = 0; i < machine.save().registration_count(); i++)
	{
		void *base;
		u32 valsize, valcount, blockcount, stride;
		if (machine.save().indexed_item(i, base, valsize, valcount, blockcount, stride))
			total += size_t(valsize) * valcount * blockcount;
	}
	return total;
}

struct item_region
{
	uint8_t *data;
	size_t size;
	size_t offset;      // posição no estado (o cabeçalho conta)
};
std::vector<item_region> g_regions;
uint8_t g_state_header[32];
bool g_direct_copy = false;

// Buffers de saída dos streams de som (output_buffer_flat::m_buffer): a emulação só lê a janela
// [m_sync_position - m_history, m_write_position); o resto é sobra que o stream limpa antes de
// escrever. O ICS2115 da PGM chega a ~1 MHz e o buffer guarda ~1 s: 8 MB por quadro copiados à toa.
// Guardar e carregar só a janela deixa a emulação igual; o CRC ignora o buffer inteiro.
struct sound_window
{
	uint8_t *data;
	size_t size;        // bytes do item
	size_t offset;      // posição no estado
	u32 valsize;
	const u32 *write = nullptr;
	const u32 *sync = nullptr;
	const u32 *history = nullptr;
};
std::vector<sound_window> g_sound_windows;

bool sound_buffer_item(const char *name)
{
	const char *const last = std::strrchr(name, '/');
	return std::strstr(name, ".output_buffer/") && last && !std::strncmp(last + 1, "m_buffer[", 9);
}

// grupo do item (módulo/tag) e o nome dele, sem o índice
std::pair<std::string, std::string> split_item(const char *name)
{
	std::string const full(name);
	size_t const last = full.rfind('/');
	size_t const index = (last == std::string::npos || last == 0) ? std::string::npos : full.rfind('/', last - 1);
	if (index == std::string::npos)
		return { full, std::string() };
	return { full.substr(0, index), full.substr(last + 1) };
}

void copy_window(const sound_window &w, uint8_t *to, const uint8_t *from)
{
	size_t const samples = w.size / w.valsize;
	size_t const sync = *w.sync, history = *w.history, write = *w.write;
	size_t const start = sync >= history ? sync - history : 0;
	size_t const end = std::min(write, samples);
	if (start < end)
		std::memcpy(to + start * w.valsize, from + start * w.valsize, (end - start) * w.valsize);
}

void copy_out(uint8_t *p)
{
	std::memcpy(p, g_state_header, sizeof(g_state_header));
	for (item_region const &region : g_regions)
		std::memcpy(p + region.offset, region.data, region.size);
	for (sound_window const &w : g_sound_windows)
		copy_window(w, p + w.offset, w.data);
}

void copy_in(const uint8_t *p)
{
	// primeiro os itens (entre eles as posições dos buffers de som), depois a janela de cada buffer
	for (item_region const &region : g_regions)
		std::memcpy(region.data, p + region.offset, region.size);
	for (sound_window const &w : g_sound_windows)
		copy_window(w, w.data, p + w.offset);
}

void add_region(uint8_t *data, size_t size, size_t offset)
{
	if (!g_regions.empty() && g_regions.back().data + g_regions.back().size == data
			&& g_regions.back().offset + g_regions.back().size == offset)
		g_regions.back().size += size;
	else
		g_regions.push_back({ data, size, offset });
}

// itens que mais pesam no estado (diagnóstico: o que custa guardar e carregar)
void emit_heaviest_items(running_machine &machine, size_t windowed)
{
	std::vector<std::pair<size_t, std::string>> items;
	for (int i = 0; i < machine.save().registration_count(); i++)
	{
		void *base;
		u32 valsize, valcount, blockcount, stride;
		const char *name = machine.save().indexed_item(i, base, valsize, valcount, blockcount, stride);
		if (name)
			items.emplace_back(size_t(valsize) * valcount * blockcount, name);
	}
	std::sort(items.begin(), items.end(), [] (auto const &a, auto const &b) { return a.first > b.first; });
	std::string list;
	for (size_t i = 0; i < items.size() && i < 8; i++)
	{
		std::string name = items[i].second;
		std::replace(name.begin(), name.end(), '"', '\'');
		std::replace(name.begin(), name.end(), '\\', '/');
		list += string_format("%s{\"item\":\"%s\",\"bytes\":%u}", list.empty() ? "" : ",", name, unsigned(items[i].first));
	}
	emit("\"event\":\"state_items\",\"direct_copy\":%s,\"sound_buffers\":%u,\"sound_buffer_bytes\":%u,\"heaviest\":[%s]",
			g_direct_copy ? "true" : "false", unsigned(g_sound_windows.size()), unsigned(windowed), list.c_str());
}

void build_regions(running_machine &machine)
{
	g_regions.clear();
	g_sound_windows.clear();
	g_direct_copy = false;
	std::map<std::string, std::vector<size_t>> buffers_of;      // grupo -> buffers de som dele
	std::map<std::string, std::map<std::string, const u32 *>> positions_of;
	std::vector<sound_window> windows;
	size_t offset = 32;
	size_t windowed = 0;
	for (int i = 0; i < machine.save().registration_count(); i++)
	{
		void *base;
		u32 valsize, valcount, blockcount, stride;
		const char *name = machine.save().indexed_item(i, base, valsize, valcount, blockcount, stride);
		if (!name)
			continue;
		size_t const size = size_t(valsize) * valcount;
		size_t const total = size * blockcount;
		uint8_t *data = reinterpret_cast<uint8_t *>(base);
		auto const [group, item] = split_item(name);
		if (sound_buffer_item(name) && blockcount == 1)
		{
			buffers_of[group].push_back(windows.size());
			windows.push_back({ data, size, offset, valsize });
			windowed += total;
		}
		else
		{
			if (std::strstr(name, ".output_buffer/") && valsize == 4 && valcount == 1
					&& (item == "m_write_position" || item == "m_sync_position" || item == "m_history"))
				positions_of[group][item] = reinterpret_cast<const u32 *>(base);
			for (u32 b = 0; b < blockcount; b++, data += stride)
				add_region(data, size, offset + b * size);
		}
		offset += total;
	}
	// buffer sem as três posições conhecidas: vai inteiro
	for (auto const &[group, indexes] : buffers_of)
	{
		auto const found = positions_of.find(group);
		bool const ok = found != positions_of.end() && found->second.size() == 3;
		for (size_t index : indexes)
		{
			sound_window w = windows[index];
			if (ok)
			{
				w.write = found->second.at("m_write_position");
				w.sync = found->second.at("m_sync_position");
				w.history = found->second.at("m_history");
				g_sound_windows.push_back(w);
			}
			else
			{
				add_region(w.data, w.size, w.offset);
				windowed -= w.size;
			}
		}
	}
	std::sort(g_regions.begin(), g_regions.end(), [] (auto const &a, auto const &b) { return a.offset < b.offset; });

	// a cópia direta tem que dar o mesmo que o save state do MAME no que ela copia inteiro
	std::vector<uint8_t> reference(g.state_size);
	if (machine.save().write_buffer(reference.data(), g.state_size) == STATERR_NONE)
	{
		std::memcpy(g_state_header, reference.data(), sizeof(g_state_header));
		std::vector<uint8_t> direct(g.state_size, uint8_t(0xa5));
		copy_out(direct.data());
		g_direct_copy = true;
		for (item_region const &region : g_regions)
			if (std::memcmp(direct.data() + region.offset, reference.data() + region.offset, region.size))
				g_direct_copy = false;
	}
	emit_heaviest_items(machine, windowed);
}

// itens que a cópia direta pula: os buffers de som (fora do CRC)
bool skipped_by_direct_copy(const char *name)
{
	return sound_buffer_item(name);
}

size_t extra_size()
{
	return QUANTA_BYTES + g.rtcs.size() * 7 * sizeof(int) + g.all_fields.size() * 2;
}

// estado da máquina + o que o save state do MAME não guarda e muda o jogo
bool save_into(running_machine &machine, std::vector<uint8_t> &buffer)
{
	buffer.resize(g.blob_size);
	if (g_direct_copy)
	{
		machine.save().dispatch_presave();
		copy_out(buffer.data());
	}
	else if (machine.save().write_buffer(buffer.data(), g.state_size) != STATERR_NONE)
		return false;
	uint8_t *p = buffer.data() + g.state_size;
	save_quanta(machine, p);
	p += QUANTA_BYTES;
	for (device_rtc_interface *rtc : g.rtcs)
	{
		std::memcpy(p, rtc->*rtc_access::registers(), 7 * sizeof(int));
		p += 7 * sizeof(int);
	}
	for (const ioport_field *field : g.all_fields)
	{
		*p++ = field->live().impulse;
		*p++ = field->live().last ? 1 : 0;
	}
	return true;
}

bool load_from(running_machine &machine, const std::vector<uint8_t> &buffer, bool from_network = false)
{
	if (buffer.size() != g.blob_size)
		return false;
	clear_input_queues();
	if (!from_network && g_direct_copy)
	{
		copy_in(buffer.data());
		machine.save().dispatch_postload();
	}
	else if (machine.save().read_buffer(buffer.data(), g.state_size) != STATERR_NONE)
		return false;
	const uint8_t *p = buffer.data() + g.state_size;
	load_quanta(machine, p);
	p += QUANTA_BYTES;
	for (device_rtc_interface *rtc : g.rtcs)
	{
		std::memcpy(rtc->*rtc_access::registers(), p, 7 * sizeof(int));
		p += 7 * sizeof(int);
	}
	for (const ioport_field *field : g.all_fields)
	{
		field->live().impulse = *p++;
		field->live().last = *p++ != 0;
	}
	return true;
}

double elapsed_ms(osd_ticks_t since)
{
	return double(osd_ticks() - since) * 1000.0 / double(osd_ticks_per_second());
}

// percentil (0-100) dos rollbacks, em ms (limite superior da faixa)
int rollback_percentile(int pct)
{
	int total = 0;
	for (int n : g.rollback_hist)
		total += n;
	if (total == 0)
		return 0;
	int const target = (total * pct + 99) / 100;
	int seen = 0;
	for (int i = 0; i <= 100; i++)
	{
		seen += g.rollback_hist[i];
		if (seen >= target)
			return i + 1;
	}
	return 101;
}

void save_slot(running_machine &machine, int frame)
{
	osd_ticks_t const started = osd_ticks();
	bool const settled = settle(machine, g.frame_attos);
	state_slot &slot = g.ring[frame % RING];
	if (!save_into(machine, slot.data))
	{
		emit("\"event\":\"error\",\"reason\":\"save_failed\",\"frame\":%d", frame);
		slot.frame = -1;
		return;
	}
	slot.frame = frame;
	if (!settled && !load_from(machine, slot.data))
	{
		emit("\"event\":\"error\",\"reason\":\"settle_load_failed\",\"frame\":%d", frame);
		slot.frame = -1;
	}
	mark_suspend_changes(machine);
	g.save_ms_sum += elapsed_ms(started);
	g.save_n++;
}

bool load_slot(running_machine &machine, int frame)
{
	state_slot &slot = g.ring[frame % RING];
	return slot.frame == frame && load_from(machine, slot.data);
}

// itens do save state que diferem entre dois estados (diagnóstico do SyncTest)
std::string describe_difference(running_machine &machine, const std::vector<uint8_t> &a, const std::vector<uint8_t> &b)
{
	std::string result;
	int found = 0;
	size_t const n = std::min(a.size(), b.size());
	if (n >= 32 && std::memcmp(a.data(), b.data(), 32) != 0)
	{
		result = "header";
		found++;
	}
	size_t pos = 32;
	for (int i = 0; i < machine.save().registration_count() && found < 8; i++)
	{
		void *base;
		u32 valsize, valcount, blockcount, stride;
		const char *name = machine.save().indexed_item(i, base, valsize, valcount, blockcount, stride);
		if (!name)
			continue;
		size_t const size = size_t(valsize) * valcount * blockcount;
		if (!ignored_item(name) && pos + size <= n && std::memcmp(a.data() + pos, b.data() + pos, size) != 0)
		{
			if (!result.empty())
				result += ", ";
			result += name;
			found++;
		}
		pos += size;
	}
	if (n > g.state_size && std::memcmp(a.data() + g.state_size, b.data() + g.state_size, n - g.state_size) != 0)
		result += result.empty() ? "rtc/ioport live" : ", rtc/ioport live";
	// aspas e barras não podem ir para o JSON
	std::replace(result.begin(), result.end(), '"', '\'');
	std::replace(result.begin(), result.end(), '\\', '/');
	return result;
}


//**************************************************************************
//  EMULAÇÃO DE UM QUADRO
//**************************************************************************

void emulate_frame(running_machine &machine, bool resim)
{
	g_resimulating = resim;
	g_frame_done = false;
	while (!g_frame_done && !machine.exit_pending() && !machine.hard_reset_pending())
		machine.scheduler().timeslice();
	g_resimulating = false;
}

uint16_t remote_for(int frame)
{
	if (frame <= g.remote_last)
		return g.remote[idx(frame)];
	return g.remote_last >= 0 ? g.remote[idx(g.remote_last)] : 0;   // previsão: repete a última
}

uint16_t local_for(int frame)
{
	return frame <= g.local_last ? g.local[idx(frame)] : 0;
}

// quadro da dupla: guarda o estado, trava as entradas e emula. O primeiro quadro refeito de um rollback
// não guarda: o estado acabou de ser carregado desse mesmo slot (o SyncTest também refaz sem guardar)
void run_net_frame(running_machine &machine, int frame, bool resim, bool save = true)
{
	if (save)
		save_slot(machine, frame);
	// diagnóstico: CRC dos primeiros quadros, para achar o primeiro que diverge entre os dois
	if (!resim && !g.dump_dir.empty() && frame < 240 && g.ring[frame % RING].frame == frame)
		emit("\"event\":\"crc\",\"frame\":%d,\"crc\":%u", frame, state_crc(g.ring[frame % RING].data));
	uint16_t const mine = local_for(frame);
	uint16_t const theirs = remote_for(frame);
	g.used_remote[idx(frame)] = theirs;
	if (g.slot == 0)
		latch(machine, mine, theirs);
	else
		latch(machine, theirs, mine);
	osd_ticks_t const started = osd_ticks();
	emulate_frame(machine, resim);
	double const ms = elapsed_ms(started);
	// só os refeitos: o quadro normal inclui a espera do limitador de velocidade
	if (resim)
	{
		g.resim_ms_sum += ms;
		g.resim_n++;
	}
}

void rollback(running_machine &machine, int from)
{
	if (from >= g.frame)
		return;
	osd_ticks_t const started = osd_ticks();
	if (!load_slot(machine, from))
	{
		emit("\"event\":\"error\",\"reason\":\"rollback_failed\",\"frame\":%d", from);
		if (g.slot == 0)
			g.resync_wanted = from;
		return;
	}
	g.load_ms_sum += elapsed_ms(started);
	g.load_n++;
	int const depth = g.frame - from;
	g.depth_hist[std::min(depth, MAX_PREDICTION) - 1]++;
	if (!g.dump_dir.empty())
		emit("\"event\":\"rollback\",\"from\":%d,\"to\":%d", from, g.frame);
	g.rollbacks++;
	g.resimulated += depth;
	g.max_rollback = std::max(g.max_rollback, depth);
	for (int f = from; f < g.frame; f++)
		run_net_frame(machine, f, true, f != from);
	double const ms = elapsed_ms(started);
	g.worst_rollback_ms = std::max(g.worst_rollback_ms, ms);
	g.worst_rollback_total = std::max(g.worst_rollback_total, ms);
	g.rollback_hist[std::min(int(ms), 100)]++;
	if (ms > g.frame_ms)
		g.slow_rollbacks++;
}


//**************************************************************************
//  REDE
//**************************************************************************

void send_packet(const writer &w)
{
	if (g.peer_locked)
		net::send(g.peer, w.data(), w.size());
	else
		for (const net::endpoint &ep : g.candidates)
			net::send(ep, w.data(), w.size());
}

void send_hello()
{
	writer w(PKT_HELLO, g.tag);
	w.put8(uint8_t(g.slot));
	w.put8(g.heard_peer ? 1 : 0);
	w.put32(g.version);
	w.put32(g.romhash);
	char game[16] = { 0 };
	const char *const system_name = g.machine->system().name;
	std::memcpy(game, system_name, std::min(std::strlen(system_name), sizeof(game)));
	w.put(game, sizeof(game));
	w.put32(net::now_ms());
	w.put32(g.echo_ts);
	w.put16(uint16_t(std::min<uint32_t>(net::now_ms() - g.echo_recv_ms, 65535)));
	send_packet(w);
	g.last_hello_ms = net::now_ms();
}

void send_input()
{
	writer w(PKT_INPUT, g.tag);
	int first = g.peer_ack + 1;
	int count = std::clamp(g.local_last - first + 1, 0, MAX_INPUTS_PER_PACKET);
	w.puti32(first);
	w.put8(uint8_t(count));
	for (int i = 0; i < count; i++)
		w.put16(g.local[idx(first + i)]);
	w.puti32(g.remote_last);
	w.puti32(g.frame);
	w.puti16(int16_t(std::clamp(g.local_adv * 100.0f, -30000.0f, 30000.0f)));
	w.put32(net::now_ms());
	w.put32(g.echo_ts);
	w.put16(uint16_t(std::min<uint32_t>(net::now_ms() - g.echo_recv_ms, 65535)));

	// o CRC confirmado mais recente
	int crc_frame = -1;
	uint32_t crc = 0;
	if (!g.local_crc.empty())
	{
		auto last = g.local_crc.rbegin();
		crc_frame = last->first;
		crc = last->second;
	}
	w.puti32(crc_frame);
	w.put32(crc);
	send_packet(w);
	g.last_input_send_ms = net::now_ms();
}

void update_rtt(uint32_t echo, uint16_t hold)
{
	if (echo == 0)
		return;
	int32_t const sample = int32_t(net::now_ms() - echo) - int32_t(hold);
	if (sample < 0 || sample > 5000)
		return;
	if (!g.rtt_known)
	{
		g.rtt = float(sample);
		g.rtt_known = true;
	}
	else
	{
		g.rtt = g.rtt * 0.9f + float(sample) * 0.1f;
	}
}

void note_received(uint32_t ts)
{
	g.last_recv_ms = net::now_ms();
	g.echo_ts = ts;
	g.echo_recv_ms = g.last_recv_ms;
	if (g.unstable_reported)
	{
		g.unstable_reported = false;
		emit("\"event\":\"stable\"");
	}
}

void handle_hello(reader &r, const net::endpoint &from)
{
	int const slot = r.get8();
	bool const heard = r.get8() != 0;
	uint32_t const version = r.get32();
	uint32_t const romhash = r.get32();
	const uint8_t *game = r.take(16);
	uint32_t const ts = r.get32();
	uint32_t const echo = r.get32();
	uint16_t const hold = r.get16();
	if (!r.ok())
		return;

	char name[17] = { 0 };
	std::memcpy(name, game, 16);
	const char *problem = nullptr;
	if (version != g.version)
		problem = "version_mismatch";
	else if (romhash != g.romhash || std::strncmp(name, g.machine->system().name, 16) != 0)
		problem = "rom_mismatch";
	else if (slot == g.slot)
		problem = "same_slot";
	if (problem)
	{
		if (!g.peer_locked || from == g.peer)
			end_session(problem);
		return;
	}

	if (!g.peer_locked)
	{
		// o primeiro endereço que responde vale (LAN, IP público ou o que o NAT abriu)
		g.peer = from;
		g.peer_locked = true;
	}
	else if (from != g.peer)
	{
		// o NAT trocou a porta: segue o novo endereço (a chave da sessão já conferiu)
		g.peer = from;
	}

	note_received(ts);
	update_rtt(echo, hold);
	bool const first = !g.heard_peer;
	g.heard_peer = true;
	g.peer_heard_us = g.peer_heard_us || heard;
	// responde na hora: o parceiro mede o ping e sabe que foi ouvido
	if (first || g.phase == phase_t::CONNECTING)
		send_hello();
}

void check_misprediction(int frame)
{
	if (frame >= g.rollback_floor && frame < g.frame && g.used_remote[idx(frame)] != g.remote[idx(frame)])
		if (g.first_mispredicted < 0 || frame < g.first_mispredicted)
			g.first_mispredicted = frame;
}

void start_resync(int reason_frame);

// diagnóstico (-shmupx_netplay_dump <pasta>): grava o estado do quadro divergente e o mapa dos itens
void dump_state(int frame)
{
	if (g.dump_dir.empty())
		return;
	state_slot const &slot = g.ring[frame % RING];
	if (slot.frame != frame)
		return;
	std::string const base = g.dump_dir + "/desync_" + std::to_string(frame) + "_" + std::to_string(g.slot);
	if (FILE *f = std::fopen((base + ".bin").c_str(), "wb"))
	{
		std::fwrite(slot.data.data(), 1, slot.data.size(), f);
		std::fclose(f);
	}
	if (FILE *f = std::fopen((g.dump_dir + "/items.txt").c_str(), "w"))
	{
		size_t pos = 32;
		for (int i = 0; i < g.machine->save().registration_count(); i++)
		{
			void *base_ptr;
			u32 valsize, valcount, blockcount, stride;
			const char *name = g.machine->save().indexed_item(i, base_ptr, valsize, valcount, blockcount, stride);
			if (!name)
				continue;
			size_t const size = size_t(valsize) * valcount * blockcount;
			std::fprintf(f, "%zu %zu %s\n", pos, size, name);
			pos += size;
		}
		std::fprintf(f, "%zu %zu extras\n", g.state_size, extra_size());
		std::fclose(f);
	}
}

void compare_crc(int frame)
{
	if (frame < g.crc_floor || g.xout.active || g.xin.active)
		return;
	auto const mine = g.local_crc.find(frame);
	auto const theirs = g.remote_crc.find(frame);
	if (mine == g.local_crc.end() || theirs == g.remote_crc.end() || frame <= g.last_checked_crc)
		return;
	g.last_checked_crc = frame;
	if (mine->second != theirs->second)
	{
		g.desyncs++;
		dump_state(frame);
		emit("\"event\":\"desync\",\"frame\":%d", frame);
		if (g.slot == 0)
			g.resync_wanted = frame;
	}
}

void handle_input(reader &r)
{
	int const first = r.geti32();
	int const count = r.get8();
	uint16_t inputs[256];
	for (int i = 0; i < count; i++)
		inputs[i] = r.get16();
	int const ack = r.geti32();
	int const remote_frame = r.geti32();
	int16_t const adv = r.geti16();
	uint32_t const ts = r.get32();
	uint32_t const echo = r.get32();
	uint16_t const hold = r.get16();
	int const crc_frame = r.geti32();
	uint32_t const crc = r.get32();
	if (!r.ok())
		return;

	note_received(ts);
	update_rtt(echo, hold);

	for (int i = 0; i < count; i++)
	{
		int const f = first + i;
		if (f != g.remote_last + 1)
			continue;
		if (f - g.frame >= HISTORY / 2)
			break;
		g.remote[idx(f)] = inputs[i];
		g.remote_last = f;
		check_misprediction(f);
	}
	if (ack > g.peer_ack)
		g.peer_ack = std::min(ack, g.local_last);
	if (remote_frame > g.remote_frame)
	{
		g.remote_frame = remote_frame;
		g.remote_frame_ms = net::now_ms();
	}
	g.remote_adv = g.remote_adv * 0.8f + (float(adv) / 100.0f) * 0.2f;

	if (crc_frame >= 0 && crc_frame >= g.crc_floor)
	{
		g.remote_crc[crc_frame] = crc;
		while (g.remote_crc.size() > 64)
			g.remote_crc.erase(g.remote_crc.begin());
		compare_crc(crc_frame);
	}
}


//**************************************************************************
//  TRANSFERÊNCIA DE ESTADO (começo da partida e ressincronia)
//**************************************************************************

void send_state_done(uint16_t id)
{
	writer w(PKT_STATE_DONE, g.tag);
	w.put16(id);
	w.puti32(g.frame);
	send_packet(w);
}

bool begin_transfer(uint8_t purpose, int frame, const std::vector<uint8_t> &state)
{
	transfer_out &x = g.xout;
	uLongf packed_size = compressBound(uLong(state.size()));
	x.packed.resize(packed_size);
	if (compress2(x.packed.data(), &packed_size, state.data(), uLong(state.size()), 1) != Z_OK)
		return false;
	x.packed.resize(packed_size);
	x.active = true;
	x.id = g.next_xfer_id++;
	x.purpose = purpose;
	x.frame = frame;
	x.raw_size = uint32_t(state.size());
	x.raw_crc = crc_of(state.data(), state.size());
	x.count = int((x.packed.size() + CHUNK_BYTES - 1) / CHUNK_BYTES);
	x.next = 0;
	x.resend.clear();
	x.last_send_ms = net::now_ms();
	x.started_ms = x.last_send_ms;
	x.last_heard_ms = x.last_send_ms;
	emit("\"event\":\"state_send\",\"purpose\":\"%s\",\"frame\":%d,\"bytes\":%u,\"packed\":%u",
			purpose == XFER_INITIAL ? "initial" : "resync", frame, x.raw_size, uint32_t(x.packed.size()));
	return true;
}

void send_chunk(int index)
{
	transfer_out &x = g.xout;
	writer w(PKT_STATE_CHUNK, g.tag);
	w.put16(x.id);
	w.put8(x.purpose);
	w.puti32(x.frame);
	w.put8(uint8_t(g.delay));
	w.put32(x.raw_size);
	w.put32(x.raw_crc);
	w.put32(uint32_t(x.packed.size()));
	w.put16(uint16_t(index));
	w.put16(uint16_t(x.count));
	size_t const offset = size_t(index) * CHUNK_BYTES;
	size_t const size = std::min<size_t>(CHUNK_BYTES, x.packed.size() - offset);
	w.put(x.packed.data() + offset, size);
	send_packet(w);
}

// envia pedaços no ritmo de ~2 MB/s (uns 2 por ms), primeiro a passada completa e depois os pedidos de novo
void pump_transfer()
{
	transfer_out &x = g.xout;
	if (!x.active)
		return;
	uint32_t const now = net::now_ms();
	int budget = std::clamp(int(now - x.last_send_ms) * 2, 1, 48);
	x.last_send_ms = now;
	while (budget > 0 && !x.resend.empty())
	{
		send_chunk(x.resend.back());
		x.resend.pop_back();
		budget--;
	}
	while (budget > 0 && x.next < x.count)
	{
		send_chunk(x.next++);
		budget--;
	}
	// passada completa e o convidado sem responder: manda tudo de novo
	if (x.next >= x.count && x.resend.empty() && now - x.started_ms > 3000 && now - x.last_heard_ms > 1000)
	{
		x.next = 0;
		x.started_ms = now;
	}
}

void handle_state_chunk(reader &r)
{
	uint16_t const id = r.get16();
	uint8_t const purpose = r.get8();
	int const frame = r.geti32();
	int const delay = r.get8();
	uint32_t const raw_size = r.get32();
	uint32_t const raw_crc = r.get32();
	uint32_t const packed_size = r.get32();
	int const index = r.get16();
	int const count = r.get16();
	if (!r.ok() || g.slot != 1)
		return;
	g.last_recv_ms = net::now_ms();

	transfer_in &x = g.xin;
	if (id == x.done_id)
	{
		// o anfitrião não recebeu o DONE: repete
		send_state_done(id);
		return;
	}
	if (!x.active || x.id != id)
	{
		if (raw_size != g.blob_size || packed_size == 0 || packed_size > compressBound(uLong(g.blob_size))
				|| uint64_t(count) != (uint64_t(packed_size) + CHUNK_BYTES - 1) / CHUNK_BYTES)
		{
			end_session("state_mismatch");
			return;
		}
		uint16_t const done_id = x.done_id;
		x = transfer_in();
		x.done_id = done_id;
		x.active = true;
		x.id = id;
		x.purpose = purpose;
		x.frame = frame;
		x.delay = delay;
		x.raw_size = raw_size;
		x.raw_crc = raw_crc;
		x.packed_size = packed_size;
		x.count = count;
		x.packed.assign(packed_size, 0);
		x.have.assign(count, false);
		x.last_ack_ms = net::now_ms();
	}
	if (raw_size != x.raw_size || packed_size != x.packed_size || count != x.count || index >= x.count || x.have[index])
		return;
	size_t const offset = size_t(index) * CHUNK_BYTES;
	size_t const size = std::min<size_t>(CHUNK_BYTES, x.packed_size - offset);
	const uint8_t *data = r.take(size);
	if (!data)
		return;
	std::memcpy(x.packed.data() + offset, data, size);
	x.have[index] = true;
	x.received++;
	if (x.received == x.count)
		x.complete = true;
}

void send_state_ack()
{
	transfer_in &x = g.xin;
	writer w(PKT_STATE_ACK, g.tag);
	w.put16(x.id);
	std::vector<uint16_t> missing;
	for (int i = 0; i < x.count && missing.size() < 200; i++)
		if (!x.have[i])
			missing.push_back(uint16_t(i));
	w.put16(uint16_t(missing.size()));
	for (uint16_t m : missing)
		w.put16(m);
	send_packet(w);
	x.last_ack_ms = net::now_ms();
}

void handle_state_ack(reader &r)
{
	uint16_t const id = r.get16();
	int const n = r.get16();
	if (!r.ok() || !g.xout.active || id != g.xout.id)
		return;
	g.last_recv_ms = net::now_ms();
	g.xout.last_heard_ms = g.last_recv_ms;
	// os pedaços que faltam e já passaram na primeira passada voltam para a fila
	std::vector<uint16_t> missing;
	for (int i = 0; i < n; i++)
	{
		uint16_t const m = r.get16();
		if (r.ok() && m < g.xout.next)
			missing.push_back(m);
	}
	std::reverse(missing.begin(), missing.end());
	g.xout.resend = missing;
}

void handle_state_done(reader &r)
{
	uint16_t const id = r.get16();
	int const guest_frame = r.geti32();
	if (!r.ok() || !g.xout.active || id != g.xout.id)
		return;
	g.last_recv_ms = net::now_ms();
	uint8_t const purpose = g.xout.purpose;
	g.xout.active = false;
	g.xout.packed.clear();
	if (purpose == XFER_INITIAL && g.phase == phase_t::SYNC_SEND)
	{
		// o anfitrião começa carregando o mesmo estado que mandou: os dois lados partem de um
		// carregamento idêntico (o que o carregamento recalcula fica igual nas duas máquinas)
		if (!load_from(*g.machine, g.scratch))
		{
			end_session("state_load_failed");
			return;
		}
		g.phase = phase_t::RUNNING;
		emit("\"event\":\"running\",\"delay\":%d,\"rtt\":%d", g.delay, int(g.rtt + 0.5f));
	}
	else if (purpose == XFER_RESYNC)
	{
		// os CRCs que o convidado mandou antes de carregar o estado são da linha do tempo errada
		g.crc_floor = std::max(g.crc_floor, guest_frame);
		g.remote_crc.clear();
		emit("\"event\":\"resynced\",\"frame\":%d", guest_frame);
	}
}

// convidado: a transferência chegou inteira; carrega na fronteira de quadro
void apply_transfer(running_machine &machine)
{
	transfer_in &x = g.xin;
	if (!x.active || !x.complete)
		return;
	std::vector<uint8_t> state(x.raw_size);
	uLongf size = x.raw_size;
	bool ok = uncompress(state.data(), &size, x.packed.data(), x.packed_size) == Z_OK && size == x.raw_size && crc_of(state.data(), state.size()) == x.raw_crc;
	if (!ok || !load_from(machine, state, true))
	{
		end_session("state_load_failed");
		return;
	}

	if (x.purpose == XFER_INITIAL)
	{
		g.delay = x.delay;
		g.frame = x.frame;
		// as primeiras entradas (antes do atraso) são neutras dos dois lados
		g.local_last = g.frame + g.delay - 1;
		for (int f = 0; f <= g.local_last; f++)
			g.local[idx(f)] = 0;
		g.phase = phase_t::RUNNING;
		emit("\"event\":\"running\",\"delay\":%d,\"rtt\":%d", g.delay, int(g.rtt + 0.5f));
	}
	else
	{
		// ressincronia: o estado do anfitrião vale; refaz até o presente com as entradas que já temos
		int const loaded = x.frame;
		if (loaded >= g.frame)
		{
			g.frame = loaded;
			int const local_last = std::max(g.local_last, g.frame + g.delay - 1);
			for (int f = g.local_last + 1; f <= local_last; f++)
				g.local[idx(f)] = 0;
			g.local_last = local_last;
		}
		else
		{
			int const target = g.frame;
			g.frame = loaded;
			for (int f = loaded; f < target; f++)
				run_net_frame(machine, f, true);
			g.frame = target;
		}
		g.local_crc.clear();
		g.next_checksum = ((g.frame / CHECKSUM_INTERVAL) + 1) * CHECKSUM_INTERVAL;
		g.crc_floor = g.frame;
		g.rollback_floor = loaded;
		emit("\"event\":\"resynced\",\"frame\":%d", loaded);
	}
	g.first_mispredicted = -1;

	x.done_id = x.id;
	x.active = false;
	x.complete = false;
	x.packed.clear();
	x.have.clear();
	for (int i = 0; i < 3; i++)
		send_state_done(x.done_id);
}

// anfitrião: manda o estado confirmado mais recente para o convidado carregar
void start_resync(int reason_frame)
{
	uint32_t const now = net::now_ms();
	if (g.xout.active || now - g.last_resync_ms < 2000)
		return;
	int frame = std::min(g.remote_last + 1, g.frame - 1);
	if (frame < 0 || g.ring[frame % RING].frame != frame)
	{
		emit("\"event\":\"error\",\"reason\":\"resync_unavailable\",\"frame\":%d", reason_frame);
		return;
	}
	if (begin_transfer(XFER_RESYNC, frame, g.ring[frame % RING].data))
	{
		g.last_resync_ms = now;
		g.crc_floor = std::max(g.crc_floor, frame);
	}
}

void poll(running_machine &machine)
{
	uint8_t buffer[2048];
	net::endpoint from;
	int got;
	while ((got = net::receive(from, buffer, sizeof(buffer))) >= 0)
	{
		reader r(buffer, size_t(got));
		if (r.get32() != MAGIC || r.get32() != g.tag)
			continue;
		uint8_t const type = r.get8();
		if (!r.ok())
			continue;
		// depois de conectado, só o parceiro (ou ele com outra porta, se o NAT mudou: o HELLO segue)
		if (g.peer_locked && from != g.peer && type != PKT_HELLO)
			continue;
		switch (type)
		{
		case PKT_HELLO: handle_hello(r, from); break;
		case PKT_INPUT: if (g.heard_peer) handle_input(r); break;
		case PKT_STATE_CHUNK: handle_state_chunk(r); break;
		case PKT_STATE_ACK: handle_state_ack(r); break;
		case PKT_STATE_DONE: handle_state_done(r); break;
		case PKT_BYE:
			if (g.heard_peer)
				partner_gone("partner_left");
			break;
		default: break;
		}
		if (g.phase == phase_t::SOLO || g.phase == phase_t::ENDED)
			return;
	}
}


//**************************************************************************
//  PASSOS DO LAÇO
//**************************************************************************

void update_checksums()
{
	// estado confirmado: as entradas dos dois para todos os quadros antes dele já chegaram
	while (g.next_checksum <= g.remote_last + 1 && g.next_checksum <= g.frame - 1)
	{
		int const f = g.next_checksum;
		g.next_checksum += CHECKSUM_INTERVAL;
		state_slot &slot = g.ring[f % RING];
		if (slot.frame != f || f < g.crc_floor)
			continue;
		g.local_crc[f] = state_crc(slot.data);
		while (g.local_crc.size() > 64)
			g.local_crc.erase(g.local_crc.begin());
		compare_crc(f);
	}
}

void report_stats()
{
	uint32_t const now = net::now_ms();
	if (now - g.last_stats_ms < STATS_INTERVAL_MS)
		return;
	g.last_stats_ms = now;
	emit("\"event\":\"stats\",\"frame\":%d,\"rtt\":%d,\"delay\":%d,\"rollbacks\":%d,\"resimulated\":%d,\"max_rollback\":%d,\"stall_ms\":%d,\"desyncs\":%d,\"ahead\":%.2f,\"worst_rollback_ms\":%.2f,\"unsettled\":%d",
			g.frame, int(g.rtt + 0.5f), g.delay, g.rollbacks, g.resimulated, g.max_rollback, g.stalls, g.desyncs, (g.remote_adv - g.local_adv) / 2.0f, g.worst_rollback_ms, g_unsettled);
	g.worst_rollback_ms = 0.0;
}

void check_timeouts()
{
	uint32_t const now = net::now_ms();
	if (g.phase == phase_t::CONNECTING)
	{
		if (now - g.started_ms > CONNECT_TIMEOUT_MS)
			end_session("connect_failed");
		return;
	}
	uint32_t const silent = now - g.last_recv_ms;
	if (silent > DISCONNECT_MS)
		partner_gone("timeout");
	else if (silent > UNSTABLE_MS && !g.unstable_reported)
	{
		g.unstable_reported = true;
		emit("\"event\":\"unstable\",\"silent_ms\":%u", silent);
	}
}

int auto_delay()
{
	// rollback cobre até ~4 quadros de ida; acima disso um pouco de atraso evita voltas longas
	double const one_way = (g.rtt_known ? g.rtt : 60.0f) / 2.0 / g.frame_ms;
	int const delay = int(one_way + 0.999) - 4;
	return std::clamp(delay, 0, 4);
}

void net_connecting(running_machine &machine)
{
	uint32_t const now = net::now_ms();
	if (now - g.last_hello_ms >= HELLO_INTERVAL_MS)
		send_hello();

	if (g.heard_peer && g.peer_heard_us)
	{
		emit("\"event\":\"connected\",\"peer\":\"%s\",\"rtt\":%d", net::to_string(g.peer).c_str(), int(g.rtt + 0.5f));
		if (g.slot == 0)
		{
			// mais uns HELLOs medem melhor o ping antes de escolher o atraso
			for (int i = 0; i < 4; i++)
			{
				send_hello();
				for (int j = 0; j < 30 && g.phase == phase_t::CONNECTING; j++)
				{
					net::wait_packet(1000);
					poll(machine);
				}
			}
			if (g.phase != phase_t::CONNECTING)
				return;
			int const option = machine.options().int_value(OPTION_SHMUPX_NETPLAY_DELAY);
			g.delay = option >= 0 ? std::min(option, 8) : auto_delay();
			if (!save_into(machine, g.scratch) || !begin_transfer(XFER_INITIAL, 0, g.scratch))
			{
				end_session("state_save_failed");
				return;
			}
			g.local_last = g.delay - 1;
			for (int f = 0; f <= g.local_last; f++)
				g.local[idx(f)] = 0;
			g.phase = phase_t::SYNC_SEND;
		}
		else
		{
			g.phase = phase_t::SYNC_RECV;
		}
		return;
	}
	idle_wait();
	pump_window();
}

void net_running(running_machine &machine)
{
	if (g.slot == 1)
	{
		apply_transfer(machine);
		if (g.xin.active && net::now_ms() - g.xin.last_ack_ms >= 30)
			send_state_ack();
	}
	pump_transfer();
	if (net::now_ms() - g.last_hello_ms >= RUNNING_HELLO_MS)
		send_hello();

	bool const stalled = g.frame - (g.remote_last + 1) >= MAX_PREDICTION;
	if (!stalled && g.local_last < g.frame + g.delay)
	{
		uint16_t const in = g.autoinput ? auto_input(g.frame + g.delay, g.slot) : sample_local(machine);
		while (g.local_last < g.frame + g.delay)
		{
			g.local_last++;
			g.local[idx(g.local_last)] = in;
		}
		send_input();
	}

	if (g.first_mispredicted >= 0)
	{
		int const from = g.first_mispredicted;
		g.first_mispredicted = -1;
		rollback(machine, from);
	}
	update_checksums();
	if (g.resync_wanted >= 0)
	{
		int const wanted = g.resync_wanted;
		g.resync_wanted = -1;
		start_resync(wanted);
	}

	// janela de previsão cheia: espera a entrada do parceiro
	if (stalled)
	{
		g.stalls++;
		if (net::now_ms() - g.last_input_send_ms >= 5)
			send_input();
		forgive_wait(1000, true);
		pump_window();
		return;
	}

	// sincronia de tempo: quem está na frente desacelera um pouco a cada quadro
	uint32_t const now = net::now_ms();
	if (g.remote_frame >= 0)
	{
		double const remote_now = g.remote_frame + (double(now - g.remote_frame_ms) + g.rtt / 2.0) / g.frame_ms;
		g.local_adv = g.local_adv * 0.9f + float(remote_now - g.frame) * 0.1f;
	}
	float const ahead = (g.remote_adv - g.local_adv) / 2.0f;
	if (ahead > 0.6f)
		forgive_wait(int64_t(std::min(ahead, 3.0f) * 1500.0f));

	run_net_frame(machine, g.frame, false);
	g.frame++;
	report_stats();
}

// One frame without the partner: this player keeps their side (the host is player 1, the guest player
// 2) with the same controls, and the partner's controls stay released. No prediction, no input delay.
void solo_frame(running_machine &machine)
{
	uint16_t const mine = g.autoinput ? auto_input(g.frame, g.slot) : sample_local(machine);
	latch(machine, g.slot == 0 ? mine : 0, g.slot == 0 ? 0 : mine);
	emulate_frame(machine, false);
	g.frame++;
}

void net_iteration(running_machine &machine)
{
	if (g.phase == phase_t::SOLO)
	{
		solo_frame(machine);
		return;
	}
	poll(machine);
	// the partner may have just left: the next step is already a solo frame
	if (g.phase == phase_t::SOLO)
		return;
	if (g.phase == phase_t::ENDED)
	{
		pump_window();
		idle_wait();
		return;
	}
	check_timeouts();
	if (g.phase == phase_t::SOLO || g.phase == phase_t::ENDED)
		return;

	switch (g.phase)
	{
	case phase_t::CONNECTING:
		net_connecting(machine);
		break;

	case phase_t::SYNC_SEND:
		pump_transfer();
		if (net::now_ms() - g.last_input_send_ms >= 50)
		{
			send_hello();
			g.last_input_send_ms = net::now_ms();
		}
		idle_wait();
		pump_window();
		break;

	case phase_t::SYNC_RECV:
		if (g.xin.active && g.xin.complete)
		{
			apply_transfer(machine);
		}
		else
		{
			if (g.xin.active && net::now_ms() - g.xin.last_ack_ms >= 30)
				send_state_ack();
			if (!g.xin.active && net::now_ms() - g.last_hello_ms >= HELLO_INTERVAL_MS)
				send_hello();
			idle_wait();
			pump_window();
		}
		break;

	case phase_t::RUNNING:
		net_running(machine);
		break;

	default:
		break;
	}
}


//**************************************************************************
//  SYNCTEST
//**************************************************************************

void synctest_fail(running_machine &machine, int frame, const std::string &items)
{
	emit("\"event\":\"synctest\",\"result\":\"fail\",\"game\":\"%s\",\"frame\":%d,\"checked\":%d,\"items\":\"%s\"",
			machine.system().name, frame, g.synctest_checked, items.c_str());
	g.synctest_failed = true;
	machine.schedule_exit();
}

// entrada "prevista errada" do SyncTest: outra direção e outros botões e, às vezes, START ou COIN
// (o que mais muda o jogo: foi um START atrasado que expôs a divergência do Batsugun)
uint16_t mispredicted(uint16_t real, uint32_t noise)
{
	uint16_t wrong = real ^ uint16_t(noise & (BIT_UP | BIT_DOWN | BIT_LEFT | BIT_RIGHT | BIT_BUTTON1 | (BIT_BUTTON1 << 1) | (BIT_BUTTON1 << 2)));
	if ((noise >> 20) % 4 == 0)
		wrong ^= BIT_START;
	if ((noise >> 24) % 16 == 0)
		wrong ^= BIT_COIN;
	return clean_socd(wrong);
}

// fronteira de quadro como a da partida (escalonador numa fronteira neutra), sem guardar no anel
bool synctest_boundary(running_machine &machine)
{
	bool const settled = settle(machine, g.frame_attos);
	if (!save_into(machine, g.scratch) || (!settled && !load_from(machine, g.scratch)))
	{
		synctest_fail(machine, g.frame, "boundary_failed");
		return false;
	}
	mark_suspend_changes(machine);
	return true;
}

void synctest_iteration(running_machine &machine)
{
	if (g.synctest_failed)
	{
		emulate_frame(machine, false);
		return;
	}
	if (g.frame == 0)
	{
		if (!save_into(machine, g.scratch) || !load_from(machine, g.scratch))
		{
			synctest_fail(machine, 0, "load_failed");
			return;
		}
		save_slot(machine, 0);
		g.synctest_crc[0] = state_crc(g.ring[0].data);
	}

	int const f = g.frame;
	uint16_t const p1 = auto_input(f, 0);
	uint16_t const p2 = auto_input(f, 1);
	g.synctest_inputs[0][idx(f)] = p1;
	g.synctest_inputs[1][idx(f)] = p2;
	latch(machine, p1, p2);
	emulate_frame(machine, false);
	// fim do teste (-str ou janela fechada): o quadro pode ter sido cortado no meio
	if (machine.exit_pending())
		return;
	g.frame++;

	// estado no começo do quadro seguinte, o original
	save_slot(machine, g.frame);
	state_slot &original = g.ring[g.frame % RING];
	g.synctest_crc[idx(g.frame)] = state_crc(original.data);

	// volta só a cada N+1 quadros: entre uma volta e outra a linha original segue sem carregar
	// estado, e a comparação pega o que um carregamento muda (como entre um PC que fez rollback e
	// outro que não fez)
	if (g.frame <= g.synctest_depth || g.frame % (g.synctest_depth + 1) != 0)
		return;

	// volta de 1 a N quadros e refaz
	g.synctest_rng = g.synctest_rng * 1664525u + 1013904223u;
	int const depth = 1 + int((g.synctest_rng >> 16) % uint32_t(g.synctest_depth));
	int const back = g.frame - depth;
	auto const load_back = [&]() {
		if (load_slot(machine, back))
			return true;
		synctest_fail(machine, back, "load_failed");
		return false;
	};
	if (!load_back())
		return;
	// previsão errada, como na partida: os quadros rodam com a entrada errada do parceiro (às vezes
	// dos dois), e só depois a volta carrega o estado e refaz com a certa. O que não entra no save
	// state e "vaza" da linha descartada aparece na comparação com a linha original.
	for (int rf = back; rf < g.frame; rf++)
	{
		g.synctest_rng = g.synctest_rng * 1664525u + 1013904223u;
		uint32_t const noise = g.synctest_rng;
		uint16_t const p1 = g.synctest_inputs[0][idx(rf)];
		uint16_t const p2 = g.synctest_inputs[1][idx(rf)];
		latch(machine, (noise >> 30) == 0 ? mispredicted(p1, noise * 2654435761u) : p1, mispredicted(p2, noise));
		emulate_frame(machine, false);
		if (machine.exit_pending())
			return;
		if (rf + 1 < g.frame && !synctest_boundary(machine))
			return;
	}
	if (!load_back())
		return;
	for (int rf = back; rf < g.frame; rf++)
	{
		latch(machine, g.synctest_inputs[0][idx(rf)], g.synctest_inputs[1][idx(rf)]);
		emulate_frame(machine, true);
		if (machine.exit_pending())
			return;
		if (!synctest_boundary(machine))
			return;
		g.synctest_checked++;
		if (state_crc(g.scratch) != g.synctest_crc[idx(rf + 1)])
		{
			state_slot &want = g.ring[(rf + 1) % RING];
			synctest_fail(machine, rf + 1, describe_difference(machine, g.scratch, want.frame == rf + 1 ? want.data : g.scratch));
			return;
		}
	}
	g.resimulated += depth;
	g.rollbacks++;

	uint32_t const now = net::now_ms();
	if (now - g.last_stats_ms >= STATS_INTERVAL_MS)
	{
		g.last_stats_ms = now;
		emit("\"event\":\"synctest_progress\",\"frame\":%d,\"checked\":%d", g.frame, g.synctest_checked);
	}
}

} // anonymous namespace


//**************************************************************************
//  INTERFACE
//**************************************************************************

void start(running_machine &machine)
{
	g_profile.clear();
	g_profile_start = osd_ticks();
	g = session();
	g.machine = &machine;
	g_resimulating = false;
	g_frame_done = false;
	g_forgiven_ticks = 0;

	const emu_options &options = machine.options();
	std::string const netplay = options.shmupx_netplay();
	int const synctest = options.shmupx_synctest();
	if (netplay.empty() && synctest <= 0)
		return;

	screen_device *screen = screen_device_enumerator(machine.root_device()).first();
	if (!screen)
	{
		emit("\"event\":\"ended\",\"reason\":\"no_screen\"");
		machine.schedule_exit();
		return;
	}
	g.frame_ms = screen->frame_period().as_double() * 1000.0;
	g.frame_attos = screen->frame_period().as_attoseconds();
	if (g.frame_ms <= 1.0 || g.frame_ms > 100.0)
		g.frame_ms = 1000.0 / 60.0;

	// sem nada registrado não há estado para guardar; um dispositivo marcado como "save state não
	// suportado" ainda pode servir (o SyncTest decide se o jogo entra na dupla)
	if (machine.save().registration_count() == 0)
	{
		emit("\"event\":\"ended\",\"reason\":\"no_save_state\",\"game\":\"%s\"", machine.system().name);
		machine.schedule_exit();
		return;
	}
	if (!machine.save().supported())
		emit("\"event\":\"warning\",\"reason\":\"save_unsupported_device\",\"game\":\"%s\"", machine.system().name);

	build_fieldmap(machine);
	g.state_size = compute_state_size(machine);
	for (device_rtc_interface &rtc : rtc_interface_enumerator(machine.root_device()))
		g.rtcs.push_back(&rtc);
	g_execs.clear();
	for (device_execute_interface &exec : execute_interface_enumerator(machine.root_device()))
		g_execs.push_back(&exec);
	g.blob_size = g.state_size + extra_size();
	settle(machine, g.frame_attos);
	build_regions(machine);
	g_dsp_ticks = 0;
	g.dump_dir = options.value(OPTION_SHMUPX_NETPLAY_DUMP);
	CHECKSUM_INTERVAL = g.dump_dir.empty() ? 30 : 1;
	g.next_checksum = CHECKSUM_INTERVAL;
	find_ignored_ranges(machine);
	g.local.assign(HISTORY, 0);
	g.remote.assign(HISTORY, 0);
	g.used_remote.assign(HISTORY, 0);
	g.last_stats_ms = net::now_ms();

	if (synctest > 0)
	{
		g.mode = run_mode::SYNCTEST;
		g.synctest_depth = std::clamp(synctest, 1, RING - 2);
		g.synctest_crc.assign(HISTORY, 0);
		g.synctest_inputs[0].assign(HISTORY, 0);
		g.synctest_inputs[1].assign(HISTORY, 0);
		emit("\"event\":\"synctest_start\",\"game\":\"%s\",\"depth\":%d,\"state_bytes\":%u,\"frame_ms\":%.3f",
				machine.system().name, g.synctest_depth, unsigned(g.state_size), g.frame_ms);
		return;
	}

	if (netplay != "host" && netplay != "guest")
	{
		emit("\"event\":\"ended\",\"reason\":\"bad_mode\"");
		machine.schedule_exit();
		return;
	}
	g.slot = (netplay == "host") ? 0 : 1;
	g.autoinput = options.bool_value(OPTION_SHMUPX_NETPLAY_AUTOINPUT);

	std::string const key = options.value(OPTION_SHMUPX_NETPLAY_KEY);
	g.tag = crc_of_string("shmupx-netplay:" + key);
	g.version = crc_of_string(std::string("shmupx-netplay/") + std::to_string(PROTOCOL) + "/" + __DATE__ + " " + __TIME__);

	// ROMs: os dois têm que ter exatamente os mesmos dados
	{
		std::vector<std::pair<std::string, memory_region *>> regions;
		for (auto &region : machine.memory().regions())
			regions.emplace_back(region.first, region.second.get());
		std::sort(regions.begin(), regions.end(), [] (auto const &a, auto const &b) { return a.first < b.first; });
		uLong crc = crc32(0L, Z_NULL, 0);
		for (auto const &[name, region] : regions)
		{
			crc = crc32(crc, reinterpret_cast<const Bytef *>(name.data()), uInt(name.size()));
			if (region->base() && region->bytes())
			{
				uint32_t const region_crc = crc_of(region->base(), region->bytes());
				crc = crc32(crc, reinterpret_cast<const Bytef *>(&region_crc), sizeof(region_crc));
			}
		}
		g.romhash = uint32_t(crc);
	}

	{
		std::string const simulate = options.value(OPTION_SHMUPX_NETPLAY_SIMULATE);
		int delay = 0, jitter = 0, loss = 0;
		if (!simulate.empty() && std::sscanf(simulate.c_str(), "%d,%d,%d", &delay, &jitter, &loss) >= 1)
			net::simulate(delay, jitter, loss);
	}

	std::string error;
	int const port = options.int_value(OPTION_SHMUPX_NETPLAY_PORT);
	g.candidates = net::parse_list(options.value(OPTION_SHMUPX_NETPLAY_PEER));
	// parceiro só no mesmo PC (testes, certificação): a porta fica no 127.0.0.1 e o Windows não pede
	// permissão no firewall. Com qualquer endereço de fora, a porta escuta em todas as redes.
	bool const loopback = !g.candidates.empty() && std::all_of(g.candidates.begin(), g.candidates.end(),
			[] (const net::endpoint &ep) { return (ep.ip >> 24) == 127; });
	if (!net::open(uint16_t(std::clamp(port, 0, 65535)), error, loopback))
	{
		emit("\"event\":\"ended\",\"reason\":\"socket\",\"detail\":\"%s\"", error.c_str());
		machine.schedule_exit();
		return;
	}
	if (g.candidates.empty() && g.slot == 1)
	{
		emit("\"event\":\"ended\",\"reason\":\"no_peer\"");
		net::close();
		machine.schedule_exit();
		return;
	}

	g.mode = run_mode::NET;
	g.phase = phase_t::CONNECTING;
	g.started_ms = net::now_ms();
	g.last_recv_ms = g.started_ms;
	emit("\"event\":\"connecting\",\"slot\":%d,\"port\":%u,\"candidates\":%d,\"state_bytes\":%u,\"game\":\"%s\"",
			g.slot, net::local_port(), int(g.candidates.size()), unsigned(g.state_size), machine.system().name);
}


void emit_profile(running_machine &machine)
{
	if (!g_profiling)
		return;
	double const per_ms = 1000.0 / double(osd_ticks_per_second());
	double const frames = std::max(1.0, machine.time().as_double() * 60.0);
	// CPUs, som de cada dispositivo (o que roda dentro de uma CPU conta nela também) e desenho das telas
	std::string list;
	int64_t total = 0;
	for (device_t &device : device_enumerator(machine.root_device()))
	{
		auto const found = g_profile.find(&device);
		if (found == g_profile.end())
			continue;
		bool const cpu = dynamic_cast<device_execute_interface *>(&device) != nullptr;
		if (cpu)
			total += found->second;
		list += string_format("%s{\"%s\":\"%s\",\"ms_per_60hz_frame\":%.3f}", list.empty() ? "" : ",",
				cpu ? "cpu" : "device", device.tag(), double(found->second) * per_ms / frames);
	}
	double const wall = double(osd_ticks() - g_profile_start) * per_ms;
	std::fprintf(stdout, "SHMUPX_PROFILE {\"game\":\"%s\",\"emulated_s\":%.2f,\"wall_ms_per_60hz_frame\":%.3f,\"cpus_ms_per_60hz_frame\":%.3f,\"cpus\":[%s]}\n",
			machine.system().name, machine.time().as_double(), wall / frames, double(total) * per_ms / frames, list.c_str());
	std::fflush(stdout);
}

void stop(running_machine &machine)
{
	emit_profile(machine);
	if (g.mode == run_mode::NET)
	{
		if (g.heard_peer && g.phase != phase_t::SOLO && g.phase != phase_t::ENDED)
		{
			for (int i = 0; i < 3; i++)
			{
				writer w(PKT_BYE, g.tag);
				send_packet(w);
			}
			emit("\"event\":\"ended\",\"reason\":\"local_exit\",\"frame\":%d", g.frame);
		}
		std::string depths;
		for (int n : g.depth_hist)
			depths += (depths.empty() ? "" : ",") + std::to_string(n);
		emit("\"event\":\"summary\",\"frames\":%d,\"rollbacks\":%d,\"resimulated\":%d,\"max_rollback\":%d,\"stall_ms\":%d,\"desyncs\":%d,\"rtt\":%d,\"worst_rollback_ms\":%.2f,\"frame_ms\":%.3f,"
				"\"slow_rollbacks\":%d,\"rollback_p50_ms\":%d,\"rollback_p95_ms\":%d,\"rollback_p99_ms\":%d,\"avg_save_ms\":%.3f,\"avg_load_ms\":%.3f,\"avg_resim_frame_ms\":%.3f,\"dsp_ms_per_frame\":%.3f,\"depths\":[%s]",
				g.frame, g.rollbacks, g.resimulated, g.max_rollback, g.stalls, g.desyncs, int(g.rtt + 0.5f), g.worst_rollback_total, g.frame_ms,
				g.slow_rollbacks, rollback_percentile(50), rollback_percentile(95), rollback_percentile(99),
				g.save_n ? g.save_ms_sum / g.save_n : 0.0, g.load_n ? g.load_ms_sum / g.load_n : 0.0, g.resim_n ? g.resim_ms_sum / g.resim_n : 0.0,
				(g.frame + g.resimulated) ? double(g_dsp_ticks) * 1000.0 / double(osd_ticks_per_second()) / double(g.frame + g.resimulated) : 0.0,
				depths.c_str());
		net::close();
	}
	else if (g.mode == run_mode::SYNCTEST && !g.synctest_failed)
	{
		emit("\"event\":\"synctest\",\"result\":\"%s\",\"game\":\"%s\",\"frames\":%d,\"checked\":%d,\"rollbacks\":%d,\"state_bytes\":%u",
				g.synctest_checked > 0 ? "ok" : "empty", machine.system().name, g.frame, g.synctest_checked, g.rollbacks, unsigned(g.state_size));
	}
	g_execs.clear();
	g.mode = run_mode::NONE;
}


bool active()
{
	return g.mode != run_mode::NONE;
}


void run_iteration(running_machine &machine)
{
	if (g.mode == run_mode::SYNCTEST)
		synctest_iteration(machine);
	else if (g.mode == run_mode::NET)
		net_iteration(machine);
}


bool resimulating()
{
	return g_resimulating;
}


void count_dsp_ticks(int64_t ticks)
{
	g_dsp_ticks += ticks;
}


bool profiling()
{
	return g_profiling;
}


void profile_add(const void *device, int64_t ticks)
{
	g_profile[device] += ticks;
}


int64_t profile_ticks()
{
	return osd_ticks();
}


void frame_done()
{
	g_frame_done = true;
}


int64_t take_forgiven_ticks()
{
	int64_t const ticks = g_forgiven_ticks;
	g_forgiven_ticks = 0;
	return ticks;
}


void forgive_ticks(int64_t ticks)
{
	g_forgiven_ticks += ticks;
}


bool field_state(const ioport_field &field, bool &state)
{
	if (g.mode == run_mode::NONE)
		return false;
	auto const found = g.fieldmap.find(&field);
	if (found == g.fieldmap.end() || found->second == 0xffff)
	{
		state = false;
		return true;
	}
	int const slot = found->second >> 8;
	int const bit = found->second & 0xff;
	state = (g.current[slot] >> bit) & 1;
	return true;
}

} // namespace shmupx_netplay
