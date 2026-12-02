static std::mt19937_64 rng(12345);
static uint64_t rnd() { return rng(); }

static uint8_t reg_aleatorio(bool pequeno)
{
	int k = rnd() % 10;
	if (k < 7) return uint8_t(rnd() % (pequeno ? 16 : 0xc0));
	if (k < 9) return uint8_t(234 + rnd() % 22);
	return uint8_t(0xc0 + rnd() % 64);
}

static void preparar(es5510_device &e, uint64_t semente, bool pequeno)
{
	rng.seed(semente);
	e.gpr = std::make_unique<int32_t[]>(257);
	e.instr = std::make_unique<uint64_t[]>(160);
	e.dram = std::make_unique<int16_t[]>(es5510_device::DRAM_SIZE);
	for (int i = 0; i < 0xc0; i++) e.gpr[i] = int32_t(rnd() & (pequeno ? 0x3f : 0xffffff));
	for (uint32_t i = 0; i < es5510_device::DRAM_SIZE; i++) e.dram[i] = int16_t(rnd());
	int fim = 4 + rnd() % 150;
	for (int pc = 0; pc < 160; pc++)
	{
		uint64_t in = rnd() & 0xffffffffffffULL;
		in &= ~(0xffULL << 16) & ~(0xffULL << 24) & ~(0xffULL << 32) & ~(0xffULL << 40) & ~(0xfULL << 12);
		in |= uint64_t(reg_aleatorio(pequeno)) << 16 | uint64_t(reg_aleatorio(pequeno)) << 24
			| uint64_t(reg_aleatorio(pequeno)) << 32 | uint64_t(reg_aleatorio(pequeno)) << 40;
		uint64_t op = pc == fim ? 0xf : rnd() % 15;
		in |= op << 12;
		e.instr[pc] = in;
	}
	if (const char *prog = getenv("PROGRAMA")) {   // programa real, estado aleatório
		FILE *f = fopen(prog, "rb");
		if (!f || fread(e.instr.get(), 8, 160, f) != 160) { std::fprintf(stderr, "não li 160 instruções de %s\n", prog); std::exit(1); }
		fclose(f);
		// pipeline de entrada também aleatório (ciclos e E/S)
	}
	e.icount = 0;
	e.halt_asserted = true;
	e.pc = 0;
	e.state = es5510_device::STATE_HALTED;
	e.ser0r = rnd(); e.ser0l = rnd(); e.ser1r = rnd(); e.ser1l = rnd();
	e.ser2r = rnd(); e.ser2l = rnd(); e.ser3r = rnd(); e.ser3l = rnd();
	e.machl = util::sext(int64_t(rnd()), 48);
	e.mac_overflow = rnd() & 1;
	e.dil = rnd();
	e.write_reg(244, int32_t(rnd() & ((1u << (rnd() % 8)) - 1)));   // MEMSIZ
	e.dlength = int32_t(rnd() & (pequeno ? 0x7f : 0xffffff));
	e.dbase = int32_t(rnd() % (uint32_t(e.dlength) + 1)) & e.memmask;
	e.abase = int32_t(rnd() & 0xffffff);
	e.bbase = int32_t(rnd() & 0xffffff);
	e.write_reg(249, int32_t(rnd() & 0xffffff));
	e.ccr = int8_t(rnd() & 0xf8);
	e.cmr = int8_t(rnd() & 0xfc);
	e.dol[0] = rnd(); e.dol[1] = rnd();
	e.dol_count = rnd() % 3;
	e.alu.aReg = rnd(); e.alu.bReg = rnd(); e.alu.op = rnd() % 15; e.alu.aValue = rnd() & 0xffffff; e.alu.bValue = rnd() & 0xffffff;
	e.alu.result = rnd(); e.alu.update_ccr = rnd() & 1; e.alu.write_result = rnd() & 1;
	e.alu.src = es5510_device::SRC_DST_REG; e.alu.dst = es5510_device::SRC_DST_BOTH;
	e.mulacc.cReg = rnd(); e.mulacc.dReg = rnd(); e.mulacc.accumulate = rnd() & 1; e.mulacc.cValue = rnd() & 0xffffff;
	e.mulacc.dValue = rnd() & 0xffffff; e.mulacc.product = 0; e.mulacc.result = 0; e.mulacc.write_result = rnd() & 1;
	e.mulacc.src = es5510_device::SRC_DST_REG; e.mulacc.dst = es5510_device::SRC_DST_BOTH;
	e.ram.address = rnd() & 0xfffff; e.ram.io = rnd() & 1; e.ram.cycle = es5510_device::ram_cycle_t(rnd() % 3);
	e.ram_p.address = rnd() & 0xfffff; e.ram_p.io = rnd() & 1; e.ram_p.cycle = es5510_device::ram_cycle_t(rnd() % 3);
	e.ram_pp = e.ram;
	e.alu.src = (rnd() & 1) ? es5510_device::SRC_DST_REG : es5510_device::SRC_DST_DELAY;
	e.alu.dst = es5510_device::op_src_dst_t(1 + rnd() % 3);
	e.mulacc.src = (rnd() & 1) ? es5510_device::SRC_DST_REG : es5510_device::SRC_DST_DELAY;
	e.mulacc.dst = es5510_device::op_src_dst_t(1 + rnd() % 3);
	e.host_control = 0;
	e.memsiz = e.memsiz;
}

static bool iguais(es5510_device &a, es5510_device &b, const char *&campo)
{
#define C(x) if (a.x != b.x) { campo = #x; return false; }
	C(icount) C(halt_asserted) C(pc) C(state) C(ser0r) C(ser0l) C(ser1r) C(ser1l) C(ser2r) C(ser2l) C(ser3r) C(ser3l)
	C(machl) C(mac_overflow) C(dil) C(memsiz) C(memmask) C(memincrement) C(memshift) C(dlength) C(abase) C(bbase)
	C(dbase) C(sigreg) C(mulshift) C(ccr) C(cmr) C(dol[0]) C(dol[1]) C(dol_count) C(host_control)
	C(alu.aReg) C(alu.bReg) C(alu.op) C(alu.aValue) C(alu.bValue) C(alu.result) C(alu.update_ccr) C(alu.write_result)
	C(alu.src) C(alu.dst)
	C(mulacc.cReg) C(mulacc.dReg) C(mulacc.accumulate) C(mulacc.cValue) C(mulacc.dValue) C(mulacc.product)
	C(mulacc.result) C(mulacc.write_result) C(mulacc.src) C(mulacc.dst)
	C(ram.address) C(ram.io) C(ram.cycle) C(ram_p.address) C(ram_p.io) C(ram_p.cycle) C(ram_pp.address) C(ram_pp.io) C(ram_pp.cycle)
#undef C
	if (std::memcmp(a.gpr.get(), b.gpr.get(), 0xc0 * 4)) { campo = "gpr"; return false; }
	if (std::memcmp(a.dram.get(), b.dram.get(), es5510_device::DRAM_SIZE * 2)) { campo = "dram"; return false; }
	return true;
}

int main(int argc, char **argv)
{
	int casos = argc > 1 ? atoi(argv[1]) : 300;
	int amostras = argc > 2 ? atoi(argv[2]) : 200;
	es5510_device a, b;
	long instrucoes = 0;
	for (int caso = 0; caso < casos; caso++)
	{
		bool pequeno = caso & 1;
		preparar(a, 1000 + caso, pequeno);
		preparar(b, 1000 + caso, pequeno);
		std::mt19937 entradas(caso);
		for (int s = 0; s < amostras; s++)
		{
			int16_t i0 = entradas(), i1 = entradas(), i2 = entradas();
			for (es5510_device *e : { &a, &b }) { e->ser0l = i0; e->ser0r = i1; e->ser1l = i2; }
			// upstream + patch 0020
			a.halt_asserted = false; a.icount = 1; a.execute_run(); a.halt_asserted = true;
			while (a.state != es5510_device::STATE_HALTED) { a.icount = std::max(1, 0xa0 - int(a.pc)); a.execute_run(); instrucoes++; }
			// ShmupX
			b.halt_asserted = false; b.icount = 1; b.execute_run(); b.halt_asserted = true;
			if (b.state != es5510_device::STATE_HALTED && !b.run_dariusg()) b.run_program();
			const char *campo = nullptr;
			if (!iguais(a, b, campo))
			{
				std::printf("DIFERENTE: caso %d amostra %d campo %s\n", caso, s, campo);
				return 1;
			}
		}
	}
	std::printf("iguais: %d casos x %d amostras\n", casos, amostras);
	return 0;
}
