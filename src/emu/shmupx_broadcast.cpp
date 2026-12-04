// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_broadcast.cpp

    ShmupX Engine match broadcast (spectator mode). Format and design:
    docs/BROADCAST.md.

    Frame numbering: frame 0 is the first input latch after the start
    state loads, on the player and on the viewer alike. The score in a
    frame is the last one the plugin reported before that latch.

***************************************************************************/

#include "emu.h"
#include "shmupx_broadcast.h"
#include "shmupx_broadcast_format.h"
#include "shmupx_broadcast_io.h"
#include "shmupx_netplay.h"

#include "dirtc.h"
#include "emuopts.h"
#include "fileio.h"
#include "input.h"
#include "screen.h"

#include "osdepend.h"

#include <zlib.h>

#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <memory>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#if defined(__has_include)
#if __has_include("shmupx_build_id.h")
#include "shmupx_build_id.h"    // written by the build workflow: emulation and plugin ids
#endif
#endif

// Analog inputs, as MAME's own input recording keeps them (ioport_manager::record_port): accumulated and
// previous value, sensitivity and reverse flag, in two channels of two words. analog_field names this
// struct a friend (patch 0027).
struct shmupx_analog_access
{
	static void read(const analog_field &a, uint32_t *out)
	{
		out[0] = uint32_t(a.m_accum);
		out[1] = uint32_t(a.m_previous);
		out[2] = uint32_t(a.m_sensitivity);
		out[3] = a.m_reverse ? 1 : 0;
	}
	static void write(analog_field &a, const uint32_t *in)
	{
		a.m_accum = s32(in[0]);
		a.m_previous = s32(in[1]);
		a.m_sensitivity = s32(in[2]);
		a.m_reverse = in[3] != 0;
	}
};

#ifndef SHMUPX_ENGINE_BUILD_ID
#define SHMUPX_ENGINE_BUILD_ID "dev " __DATE__ " " __TIME__
#endif
#ifndef SHMUPX_PLUGIN_BUILD_ID
#define SHMUPX_PLUGIN_BUILD_ID "dev"
#endif
// older build ids whose emulation is identical to this one (replay-compat.txt, build workflow),
// separated by spaces
#ifndef SHMUPX_ENGINE_COMPATIBLE_BUILD_IDS
#define SHMUPX_ENGINE_COMPATIBLE_BUILD_IDS ""
#endif

namespace shmupx_broadcast {

bool g_recording = false;
bool g_spectating = false;
bool g_skip_present = false;

namespace {

// ~136 s of frames at 60 Hz: the writer drains every 100 ms, so only a writer stalled for minutes overflows
constexpr size_t RING_FRAMES = 8192;
constexpr int WRITER_PERIOD_MS = 100;

// viewer pacing, in seconds of match
constexpr double LIVE_TARGET_S = 3.0;       // normal speed at or below this much buffered
constexpr double CATCH_UP_ABOVE_S = 8.0;    // unthrottled above this much buffered
constexpr double REBUFFER_S = 3.0;          // after running dry, wait for this much before playing on
constexpr uint32_t CATCH_UP_PRESENT_EVERY = 8;

int64_t g_score = 0;
uint32_t g_state_crc_every = 0;     // test only (SHMUPX_BROADCAST_STATE_CRC): CRC of the machine state every N frames
std::string g_state_dump_dir;       // test only (SHMUPX_BROADCAST_STATE_DUMP): raw state and item index at each CRC frame
bool g_exit_at_end = false;         // test only (SHMUPX_BROADCAST_EXIT_AT_END): the viewer quits when the match ends


//**************************************************************************
//  SHARED
//**************************************************************************

// one line on standard output, read by the Client (and its log); never called per frame on the player
void emit(const char *format, ...)
{
	char body[1024];
	va_list args;
	va_start(args, format);
	std::vsnprintf(body, sizeof(body), format, args);
	va_end(args);
	std::fprintf(stdout, "SHMUPX_BROADCAST {%s}\n", body);
	std::fflush(stdout);
}

// a path or name inside a JSON string
std::string json_text(const std::string &text)
{
	std::string out;
	for (char c : text)
	{
		if (c == '\\' || c == '"')
			out += '\\';
		if (uint8_t(c) >= 0x20)
			out += c;
	}
	return out;
}

uint32_t crc_of(uint32_t crc, const void *data, size_t size)
{
	const uint8_t *p = reinterpret_cast<const uint8_t *>(data);
	while (size > 0)
	{
		uInt const n = uInt(std::min<size_t>(size, 1u << 30));
		crc = uint32_t(crc32(crc, p, n));
		p += n;
		size -= n;
	}
	return crc;
}

uint64_t fnv1a64(const std::string &text)
{
	uint64_t h = 1469598103934665603ull;
	for (unsigned char c : text)
	{
		h ^= c;
		h *= 1099511628211ull;
	}
	return h;
}

uint64_t engine_build()
{
	return fnv1a64(SHMUPX_ENGINE_BUILD_ID);
}

uint64_t plugin_build()
{
	return fnv1a64(SHMUPX_PLUGIN_BUILD_ID);
}

// a recording of this build, or of an earlier one with the same emulation
bool replays_on_this_build(uint64_t recorded)
{
	if (recorded == engine_build())
		return true;
	std::string const ids = SHMUPX_ENGINE_COMPATIBLE_BUILD_IDS;
	for (size_t at = 0; at < ids.size(); )
	{
		size_t const end = std::min(ids.find(' ', at), ids.size());
		if (end > at && recorded == fnv1a64(ids.substr(at, end - at)))
			return true;
		at = end + 1;
	}
	return false;
}

// every ROM region, in name order (the same data on both sides or nothing matches)
uint32_t rom_hash(running_machine &machine)
{
	std::vector<std::pair<std::string, memory_region *>> regions;
	for (auto &region : machine.memory().regions())
		regions.emplace_back(region.first, region.second.get());
	std::sort(regions.begin(), regions.end(), [] (auto const &a, auto const &b) { return a.first < b.first; });
	uint32_t crc = uint32_t(crc32(0L, Z_NULL, 0));
	for (auto const &[name, region] : regions)
	{
		crc = crc_of(crc, name.data(), name.size());
		if (region->base() && region->bytes())
		{
			uint32_t const region_crc = crc_of(uint32_t(crc32(0L, Z_NULL, 0)), region->base(), region->bytes());
			crc = crc_of(crc, &region_crc, sizeof(region_crc));
		}
	}
	return crc;
}

// launch options that change emulation and are not already pinned by the ranked locks
uint32_t options_hash(running_machine &machine)
{
	emu_options const &options = machine.options();
	std::string text = std::string(machine.system().name) + "|bios=" + options.bios() + "|ramsize=" + options.ram_size();
	std::vector<std::string> slots;
	for (device_slot_interface &slot : slot_interface_enumerator(machine.root_device()))
	{
		::slot_option const *option = options.find_slot_option(slot.device().tag() + 1);
		if (option)
			slots.push_back(std::string(slot.device().tag()) + "=" + option->value());
	}
	std::sort(slots.begin(), slots.end());
	for (std::string const &slot : slots)
		text += "|" + slot;
	return crc_of(uint32_t(crc32(0L, Z_NULL, 0)), text.data(), text.size());
}

bool file_hash(const std::string &path, uint32_t &hash)
{
	std::FILE *file = io::open_shared(path, false);
	if (!file)
		return false;
	uint32_t crc = uint32_t(crc32(0L, Z_NULL, 0));
	std::vector<uint8_t> buffer(1 << 16);
	size_t got;
	while ((got = std::fread(buffer.data(), 1, buffer.size(), file)) > 0)
		crc = crc_of(crc, buffer.data(), got);
	bool const ok = !std::ferror(file);
	std::fclose(file);
	hash = crc;
	return ok;
}

uint64_t frame_attoseconds(running_machine &machine)
{
	screen_device *screen = screen_device_enumerator(machine.root_device()).first();
	return screen ? uint64_t(screen->frame_period().as_attoseconds()) : 0;
}

// analog fields are read from the local device when the game reads the port, not at the latch, so
// replaying latched values cannot reproduce them
// test only: CRC of the whole machine state at a frame, to compare player and viewer
void emit_state_crc(running_machine &machine, uint32_t frame)
{
	size_t total = 32;
	for (int i = 0; i < machine.save().registration_count(); i++)
	{
		void *base;
		u32 valsize, valcount, blockcount, stride;
		if (machine.save().indexed_item(i, base, valsize, valcount, blockcount, stride))
			total += size_t(valsize) * valcount * blockcount;
	}
	std::vector<uint8_t> state(total);
	if (machine.save().write_buffer(state.data(), state.size()) != STATERR_NONE)
		return;
	if (!g_state_dump_dir.empty())
	{
		std::string const base = g_state_dump_dir + "/";
		if (std::FILE *out = io::open_shared(base + std::to_string(frame) + ".bin", true))
		{
			std::fwrite(state.data(), 1, state.size(), out);
			std::fclose(out);
		}
		if (std::FILE *items = (frame == 0) ? io::open_shared(base + "items.txt", true) : nullptr)
		{
			size_t pos = 32;
			for (int i = 0; i < machine.save().registration_count(); i++)
			{
				void *item_base;
				u32 valsize, valcount, blockcount, stride;
				const char *name = machine.save().indexed_item(i, item_base, valsize, valcount, blockcount, stride);
				size_t const size = size_t(valsize) * valcount * blockcount;
				std::fprintf(items, "%zx %zu %s\n", pos, size, name ? name : "?");
				pos += size;
			}
			std::fclose(items);
		}
	}
	emit("\"event\":\"state_crc\",\"frame\":%u,\"crc\":\"%08x\"", frame, crc_of(uint32_t(crc32(0L, Z_NULL, 0)), state.data(), state.size()));
}


// The calendar of each real-time clock (device_rtc_interface::m_register) is not in MAME's save state
// and every engine sets it from the PC's clock at boot; the Neo Geo's uPD4990A rebuilds its saved time
// counter from it every second. The player sends its registers at frame 0 and the viewer takes them,
// as online co-op does (protected member reached through a derived class).
struct rtc_access : device_rtc_interface
{
	using registers_t = int (device_rtc_interface::*)[RTC_REGISTERS];
	static registers_t registers() { return &rtc_access::m_register; }
};

std::vector<device_rtc_interface *> find_rtcs(running_machine &machine)
{
	std::vector<device_rtc_interface *> found;
	for (device_rtc_interface &rtc : rtc_interface_enumerator(machine.root_device()))
		found.push_back(&rtc);
	return found;
}


//**************************************************************************
//  PLAYER
//**************************************************************************

struct recorder
{
	running_machine *machine = nullptr;
	std::string stream_path;
	std::vector<ioport_port *> ports;
	std::vector<analog_field *> analogs;    // after the ports, ANALOG_CHANNELS channels each
	frame_ring ring;
	stream_header header;
	uint32_t frame = 0;                     // emulation thread only
	std::vector<device_rtc_interface *> rtcs;

	std::string start_state_path;           // written before `armed` is released
	std::atomic<bool> armed{ false };
	std::atomic<bool> quit{ false };
	std::atomic<bool> overflowed{ false };
	std::thread writer;
};

std::unique_ptr<recorder> g_recorder;

bool write_all(std::FILE *file, const std::vector<uint8_t> &bytes)
{
	return bytes.empty() || (std::fwrite(bytes.data(), 1, bytes.size(), file) == bytes.size() && std::fflush(file) == 0);
}

// Low-priority thread: hashes, header, then every 100 ms the frames in the ring become records on
// disk. Any failure ends the broadcast with one log line; the match never notices.
void writer_main(recorder *r)
{
	io::lower_current_thread_priority();
	while (!r->armed.load(std::memory_order_acquire))
	{
		if (r->quit.load(std::memory_order_acquire))
			return;
		io::sleep_ms(50);
	}

	r->header.rom_hash = rom_hash(*r->machine);
	if (!file_hash(r->start_state_path, r->header.start_state_hash))
	{
		emit("\"event\":\"stopped\",\"reason\":\"start_state_unreadable\",\"log\":\"broadcast stopped: cannot read the start state %s\"", json_text(r->start_state_path).c_str());
		return;
	}
	std::FILE *file = io::open_shared(r->stream_path, true);
	if (!file)
	{
		emit("\"event\":\"stopped\",\"reason\":\"open_failed\",\"log\":\"broadcast stopped: cannot create %s\"", json_text(r->stream_path).c_str());
		return;
	}

	std::vector<uint8_t> out;
	out.reserve(1 << 16);
	encode_header(r->header, out);
	if (!write_all(file, out))
	{
		std::fclose(file);
		emit("\"event\":\"stopped\",\"reason\":\"write_failed\",\"log\":\"broadcast stopped: cannot write %s\"", json_text(r->stream_path).c_str());
		return;
	}
	out.clear();
	emit("\"event\":\"recording\",\"game\":\"%s\",\"ports\":%u,\"path\":\"%s\"", r->header.game.c_str(), unsigned(r->header.port_count), json_text(r->stream_path).c_str());

	frame_encoder encoder;
	encoder.reset(r->header.port_count);
	uint32_t written = 0;
	uint32_t synced = 0;
	for (;;)
	{
		bool const quitting = r->quit.load(std::memory_order_acquire);
		while (const uint32_t *slot = r->ring.peek())
		{
			encoder.encode(slot, out);
			r->ring.pop();
			written++;
		}
		bool const overflow = r->overflowed.load(std::memory_order_acquire);
		if (written != synced)
		{
			encode_sync(written, out);
			synced = written;
		}
		if (overflow || quitting)
			encode_end(written, overflow ? END_RING_OVERFLOW : END_GAME_CLOSED, out);
		if (!write_all(file, out))
		{
			emit("\"event\":\"stopped\",\"reason\":\"write_failed\",\"frames\":%u,\"log\":\"broadcast stopped: write to %s failed (disk full?)\"", written, json_text(r->stream_path).c_str());
			break;
		}
		out.clear();
		if (overflow)
		{
			emit("\"event\":\"stopped\",\"reason\":\"ring_overflow\",\"frames\":%u,\"log\":\"broadcast stopped: the writer fell %u frames behind\"", written, r->ring.capacity());
			break;
		}
		if (quitting)
		{
			emit("\"event\":\"ended\",\"frames\":%u", written);
			break;
		}
		io::sleep_ms(WRITER_PERIOD_MS);
	}
	std::fclose(file);
}

void recorder_start(running_machine &machine, const std::string &folder)
{
	auto r = std::make_unique<recorder>();
	r->machine = &machine;
	r->stream_path = folder + "/stream.bin";
	for (auto &port : machine.ioport().ports())
	{
		r->ports.push_back(port.second.get());
		for (analog_field &analog : port.second->live().analoglist)
			r->analogs.push_back(&analog);
	}
	size_t const channels = r->ports.size() + r->analogs.size() * ANALOG_CHANNELS;
	if (channels > MAX_PORTS)
	{
		emit("\"event\":\"stopped\",\"reason\":\"too_many_ports\",\"log\":\"broadcast off: %u input channels\"", unsigned(channels));
		return;
	}
	r->ring.allocate(channels, RING_FRAMES);
	r->header.engine_build = engine_build();
	r->header.plugin_build = plugin_build();
	r->header.options_hash = options_hash(machine);
	r->header.port_count = uint16_t(channels);
	r->header.frame_attoseconds = frame_attoseconds(machine);
	r->header.game = machine.system().name;
	r->rtcs = find_rtcs(machine);
	r->rtcs.resize(std::min<size_t>(r->rtcs.size(), 255));
	r->header.rtc_registers.resize(r->rtcs.size() * RTC_REGISTERS);
	r->writer = std::thread(writer_main, r.get());
	g_recorder = std::move(r);
}

void recorder_armed(const std::string &path)
{
	recorder &r = *g_recorder;
	r.start_state_path = path;
	// once, at the start state load: into space reserved at start, read by the writer after `armed`
	for (size_t i = 0; i < r.rtcs.size(); i++)
		for (size_t k = 0; k < RTC_REGISTERS; k++)
			r.header.rtc_registers[i * RTC_REGISTERS + k] = int32_t((r.rtcs[i]->*rtc_access::registers())[k]);
	r.frame = 0;
	g_score = 0;
	r.armed.store(true, std::memory_order_release);
	g_recording = true;
}

void recorder_stop()
{
	g_recording = false;
	recorder &r = *g_recorder;
	r.quit.store(true, std::memory_order_release);
	if (r.writer.joinable())
		r.writer.join();
	g_recorder.reset();
}


//**************************************************************************
//  VIEWER
//**************************************************************************

struct spectator
{
	running_machine *machine = nullptr;
	std::string stream_path;
	std::FILE *file = nullptr;
	std::vector<uint8_t> data;
	size_t pos = 0;

	stream_header mine;
	stream_header theirs;
	bool header_ok = false;

	std::vector<ioport_port *> ports;
	std::vector<device_rtc_interface *> rtcs;
	std::unordered_map<const ioport_port *, size_t> port_index;
	// analog fields of each port and their first channel
	std::unordered_map<const ioport_port *, std::vector<std::pair<analog_field *, size_t>>> analog_index;
	std::vector<uint32_t> values;           // two words per channel for the next latch
	std::deque<record> pending;             // PORTS and SCORE records not applied yet
	uint32_t synced = 0;                    // frames below this are complete in the stream
	int64_t end = -1;                       // frame count once the player stopped
	uint8_t end_reason = 0;

	uint32_t next = 0;                      // frame of the next latch
	bool prepared = false;                  // the records of `next` are applied
	int64_t expected_score = 0;
	bool check_score = true;                // the player's score was read by this same plugin
	double fps = 60.0;
	bool catching_up = false;
	bool announced_live = false;
	bool failed = false;
	bool ended = false;
};

std::unique_ptr<spectator> g_spectator;

void spectator_fail(const char *reason, const char *detail = "")
{
	spectator &s = *g_spectator;
	if (s.failed)
		return;
	s.failed = true;
	g_spectating = false;
	g_skip_present = false;
	emit("\"event\":\"error\",\"reason\":\"%s\",\"frame\":%u,\"detail\":\"%s\"", reason, s.next, detail);
	s.machine->schedule_exit();
}

void spectator_scan()
{
	spectator &s = *g_spectator;
	while (!s.failed)
	{
		const uint8_t *p = s.data.data() + s.pos;
		size_t const avail = s.data.size() - s.pos;
		size_t used = 0;
		if (!s.header_ok)
		{
			parse_result const result = decode_header(p, avail, s.theirs, used);
			if (result == parse_result::NEED_MORE)
				break;
			if (result == parse_result::BAD)
				return spectator_fail("bad_stream", "header");
			s.header_ok = true;
			s.pos += used;
			continue;
		}
		record r;
		parse_result const result = decode_record(p, avail, s.theirs.port_count, r, used);
		if (result == parse_result::NEED_MORE)
			break;
		if (result == parse_result::BAD)
			return spectator_fail("bad_stream", "record");
		s.pos += used;
		if (r.type == RECORD_SYNC)
			s.synced = std::max(s.synced, r.frame);
		else if (r.type == RECORD_END)
		{
			s.end = r.frame;
			s.end_reason = r.reason;
		}
		else
			s.pending.push_back(std::move(r));
	}
	if (s.pos > (1u << 20))
	{
		s.data.erase(s.data.begin(), s.data.begin() + s.pos);
		s.pos = 0;
	}
}

// what the Client appended to the stream since the last read
void spectator_read()
{
	spectator &s = *g_spectator;
	if (!s.file)
	{
		s.file = io::open_shared(s.stream_path, false);
		if (!s.file)
			return;
	}
	uint8_t buffer[1 << 16];
	for (;;)
	{
		size_t const got = std::fread(buffer, 1, sizeof(buffer), s.file);
		s.data.insert(s.data.end(), buffer, buffer + got);
		if (got < sizeof(buffer))
		{
			std::clearerr(s.file);  // the file keeps growing
			break;
		}
	}
	spectator_scan();
}

uint32_t spectator_ahead()
{
	spectator &s = *g_spectator;
	return s.synced > s.next ? s.synced - s.next : 0;
}

// Waits without freezing the window; the time spent waiting is not made up later by running fast.
template <typename Ready>
void spectator_wait(Ready ready, const char *state, bool pump)
{
	spectator &s = *g_spectator;
	osd_ticks_t const before = osd_ticks();
	osd_ticks_t const report_after = osd_ticks_per_second() * 3 / 10;
	osd_ticks_t last_pump = 0;
	bool reported = false;
	while (!s.failed && !s.machine->exit_pending())
	{
		spectator_read();
		if (ready())
			break;
		osd_ticks_t const now = osd_ticks();
		if (state && !reported && now - before >= report_after)
		{
			emit("\"event\":\"%s\",\"frame\":%u", state, s.next);
			reported = true;
		}
		if (pump && now - last_pump >= osd_ticks_per_second() / 60)
		{
			last_pump = now;
			// input_update is what dispatches the window's messages: without it Windows marks the
			// viewer's window as not responding and it cannot even be closed
			s.machine->osd().input_update(false);
			s.machine->osd().update(false);
			if (s.machine->input().code_pressed(s.machine->input().code_from_token("KEYCODE_ESC")))
				s.machine->schedule_exit();
		}
		io::sleep_ms(5);
	}
	shmupx_netplay::forgive_ticks(int64_t(osd_ticks() - before));
	if (reported && ready() && !s.ended)
		emit("\"event\":\"playing\",\"frame\":%u", s.next);
}

void spectator_set_catching_up(bool on)
{
	spectator &s = *g_spectator;
	if (s.catching_up == on)
		return;
	s.catching_up = on;
	s.machine->video().set_throttled(!on);
	s.machine->sound().ui_mute(on);
	if (!on)
		g_skip_present = false;
	emit("\"event\":\"%s\",\"frame\":%u,\"ahead_s\":%.1f", on ? "catching_up" : "live", s.next, double(spectator_ahead()) / s.fps);
	if (!on)
		s.announced_live = true;
}

void spectator_pace()
{
	spectator &s = *g_spectator;
	double const ahead = double(spectator_ahead()) / s.fps;
	if (!s.catching_up && ahead > CATCH_UP_ABOVE_S)
		spectator_set_catching_up(true);
	else if (s.catching_up && ahead <= LIVE_TARGET_S)
		spectator_set_catching_up(false);
	else if (!s.catching_up && !s.announced_live)
	{
		s.announced_live = true;
		emit("\"event\":\"live\",\"frame\":%u,\"ahead_s\":%.1f", s.next, ahead);
	}
	if (s.catching_up)
		g_skip_present = (s.next % CATCH_UP_PRESENT_EVERY) != 0;
}

void spectator_on_end()
{
	spectator &s = *g_spectator;
	if (s.ended)
		return;
	s.ended = true;
	spectator_set_catching_up(false);
	emit("\"event\":\"ended\",\"frame\":%u,\"reason\":%u,\"score\":%s,\"player_score\":%s",
			s.next, unsigned(s.end_reason), std::to_string(g_score).c_str(), std::to_string(s.expected_score).c_str());
}

// makes the records of frame `next` current, waiting for them if they have not arrived
void spectator_prepare(bool pump)
{
	spectator &s = *g_spectator;
	if (s.prepared || s.failed)
		return;
	spectator_read();
	if (s.end >= 0 && int64_t(s.next) >= s.end)
	{
		spectator_on_end();
		if (g_exit_at_end)
			s.machine->schedule_exit();
		// the picture stays on the last frame: paused, MAME's own loop keeps the window answering,
		// redrawing and closing with Esc
		else if (!s.machine->paused())
			s.machine->pause();
		return;
	}
	if (s.next >= s.synced)
	{
		uint32_t const wanted = uint32_t(REBUFFER_S * s.fps);
		spectator_wait([&s, wanted] {
			return s.failed || (s.end >= 0 && int64_t(s.next) >= s.end) || (s.next < s.synced && (s.synced - s.next >= wanted || s.end >= 0));
		}, "buffering", pump);
		if (s.failed || s.machine->exit_pending())
			return;
		if (s.end >= 0 && int64_t(s.next) >= s.end)
			return spectator_prepare(pump);
	}
	while (!s.pending.empty() && s.pending.front().frame <= s.next)
	{
		record &r = s.pending.front();
		if (r.type == RECORD_PORTS)
		{
			for (port_change const &c : r.changes)
			{
				s.values[size_t(c.port) * 2] = c.defvalue;
				s.values[size_t(c.port) * 2 + 1] = c.digital;
			}
		}
		else if (r.type == RECORD_SCORE)
			s.expected_score = r.score;
		s.pending.pop_front();
	}
	s.prepared = true;
	spectator_pace();
}

void spectator_start(running_machine &machine, const std::string &folder)
{
	auto s = std::make_unique<spectator>();
	s->machine = &machine;
	s->stream_path = folder + "/stream.bin";
	for (auto &port : machine.ioport().ports())
	{
		s->port_index[port.second.get()] = s->ports.size();
		s->ports.push_back(port.second.get());
	}
	size_t channels = s->ports.size();
	for (ioport_port *port : s->ports)
		for (analog_field &analog : port->live().analoglist)
		{
			s->analog_index[port].emplace_back(&analog, channels);
			channels += ANALOG_CHANNELS;
		}
	s->values.assign(channels * 2, 0);
	s->rtcs = find_rtcs(machine);
	s->mine.engine_build = engine_build();
	s->mine.plugin_build = plugin_build();
	s->mine.rom_hash = rom_hash(machine);
	s->mine.options_hash = options_hash(machine);
	s->mine.port_count = uint16_t(std::min<size_t>(channels, 0xffff));
	s->mine.frame_attoseconds = frame_attoseconds(machine);
	s->mine.game = machine.system().name;
	if (s->mine.frame_attoseconds)
		s->fps = 1e18 / double(s->mine.frame_attoseconds);
	g_spectator = std::move(s);
	emit("\"event\":\"watching\",\"game\":\"%s\"", machine.system().name);

	// the viewer replays from the same start state as the ranked match; without it there is nothing to replay
	emu_file file(machine.options().state_directory(), OPEN_FLAG_READ);
	if (*machine.options().state() == 0 || file.open(std::string(machine.system().name) + "/" + machine.options().state() + ".sta"))
		spectator_fail("no_start_state");
}

// the viewer's start state is loaded: check the stream is for this exact match setup, then play
void spectator_armed(const std::string &path)
{
	spectator &s = *g_spectator;
	if (s.failed)
		return;
	if (!file_hash(path, s.mine.start_state_hash))
		return spectator_fail("no_start_state", "unreadable");
	spectator_wait([&s] { return s.failed || s.header_ok; }, "waiting", true);
	if (s.failed || s.machine->exit_pending())
		return;
	stream_header const &t = s.theirs;
	stream_header const &m = s.mine;
	if (t.protocol != PROTOCOL_VERSION || !replays_on_this_build(t.engine_build))
		return spectator_fail("version_mismatch");
	if (t.game != m.game)
		return spectator_fail("game_mismatch");
	if (t.rom_hash != m.rom_hash)
		return spectator_fail("rom_mismatch");
	if (t.start_state_hash != m.start_state_hash)
		return spectator_fail("start_state_mismatch");
	if (t.options_hash != m.options_hash || t.port_count != m.port_count || t.frame_attoseconds != m.frame_attoseconds)
		return spectator_fail("options_mismatch");
	if (t.rtc_registers.size() != std::min<size_t>(s.rtcs.size(), 255) * RTC_REGISTERS)
		return spectator_fail("options_mismatch");
	for (size_t i = 0; i < t.rtc_registers.size() / RTC_REGISTERS; i++)
		for (size_t k = 0; k < RTC_REGISTERS; k++)
			(s.rtcs[i]->*rtc_access::registers())[k] = int(t.rtc_registers[i * RTC_REGISTERS + k]);
	// another plugin may read the score differently: the replay still plays, but a score difference
	// no longer proves that the emulation diverged
	s.check_score = t.plugin_build == m.plugin_build;
	if (!s.check_score)
		emit("\"event\":\"score_check_off\",\"reason\":\"plugin_changed\"");
	s.next = 0;
	s.prepared = false;
	g_score = 0;
	g_spectating = true;
	spectator_prepare(true);
}

void spectator_stop()
{
	spectator &s = *g_spectator;
	g_spectating = false;
	g_skip_present = false;
	if (s.file)
		std::fclose(s.file);
	emit("\"event\":\"summary\",\"frame\":%u,\"score\":%s,\"player_score\":%s,\"ended\":%s,\"failed\":%s",
			s.next, std::to_string(g_score).c_str(), std::to_string(s.expected_score).c_str(), s.ended ? "true" : "false", s.failed ? "true" : "false");
	g_spectator.reset();
}

} // anonymous namespace


//**************************************************************************
//  INTERFACE
//**************************************************************************

void start(running_machine &machine)
{
	g_recording = false;
	g_spectating = false;
	g_skip_present = false;
	g_score = 0;
	g_recorder.reset();
	g_spectator.reset();
	char const *const every = std::getenv("SHMUPX_BROADCAST_STATE_CRC");
	g_state_crc_every = every ? uint32_t(std::max(0, std::atoi(every))) : 0;
	g_exit_at_end = std::getenv("SHMUPX_BROADCAST_EXIT_AT_END") != nullptr;
	char const *const dump = std::getenv("SHMUPX_BROADCAST_STATE_DUMP");
	g_state_dump_dir = dump ? dump : "";

	emu_options const &options = machine.options();
	std::string const out = options.value(OPTION_SHMUPX_BROADCAST_OUT);
	std::string const in = options.value(OPTION_SHMUPX_BROADCAST_IN);
	if (out.empty() && in.empty())
		return;
	// online co-op and the SyncTest own the main loop and the ports
	if (options.shmupx_netplay_configured())
	{
		emit("\"event\":\"stopped\",\"reason\":\"netplay\",\"log\":\"broadcast off: online co-op match\"");
		return;
	}
	if (!in.empty())
		spectator_start(machine, in);
	else
		recorder_start(machine, out);
}

void stop(running_machine &machine)
{
	if (g_recorder)
		recorder_stop();
	if (g_spectator)
		spectator_stop();
}

void initial_state_loaded(running_machine &machine, const std::string &path)
{
	if (g_recorder && !g_recorder->armed.load(std::memory_order_relaxed))
		recorder_armed(path);
	else if (g_spectator && !g_spectating)
		spectator_armed(path);
}

void report_score(int64_t score)
{
	g_score = score;
}

// Player, emulation thread, once per frame: copy the latched ports into the ring. Nothing else.
void record_frame()
{
	recorder &r = *g_recorder;
	uint32_t *slot = r.ring.begin_write();
	if (!slot)
	{
		// the writer is a full ring behind: give up the broadcast, never wait for it
		g_recording = false;
		r.overflowed.store(true, std::memory_order_release);
		return;
	}
	slot[0] = r.frame;
	slot[1] = 0;
	std::memcpy(slot + 2, &g_score, sizeof(g_score));
	uint32_t *p = slot + frame_ring::HEADER_WORDS;
	for (ioport_port *port : r.ports)
	{
		ioport_port_live const &live = port->live();
		p[0] = live.defvalue;
		p[1] = live.digital;
		p += 2;
	}
	for (analog_field *analog : r.analogs)
	{
		shmupx_analog_access::read(*analog, p);
		p += ANALOG_CHANNELS * 2;
	}
	r.ring.commit_write();
	if (g_state_crc_every && r.frame % g_state_crc_every == 0)
		emit_state_crc(*r.machine, r.frame);
	r.frame++;
}

// Viewer: the port was latched from the local (neutral) controls; replace it with the player's.
void spectator_override_port(ioport_port &port)
{
	spectator &s = *g_spectator;
	if (!s.prepared)
		spectator_prepare(false);
	auto const found = s.port_index.find(&port);
	if (found == s.port_index.end() || !s.prepared)
		return;
	ioport_port_live &live = port.live();
	live.defvalue = s.values[found->second * 2];
	live.digital = s.values[found->second * 2 + 1];
	auto const analogs = s.analog_index.find(&port);
	if (analogs != s.analog_index.end())
		for (auto const &[analog, channel] : analogs->second)
			shmupx_analog_access::write(*analog, &s.values[channel * 2]);
}

void spectator_frame_latched(running_machine &machine)
{
	spectator &s = *g_spectator;
	// paused on the last frame: a latch after the viewer unpauses changes nothing
	if (s.ended)
		return;
	if (s.check_score && g_score != s.expected_score)
	{
		emit("\"event\":\"desync\",\"frame\":%u,\"score\":%s,\"player_score\":%s", s.next, std::to_string(g_score).c_str(), std::to_string(s.expected_score).c_str());
		spectator_fail("desync");
		return;
	}
	if (g_state_crc_every && s.next % g_state_crc_every == 0)
		emit_state_crc(machine, s.next);
	s.next++;
	s.prepared = false;
}

void spectator_boundary(running_machine &machine)
{
	if (!g_spectator->prepared)
		spectator_prepare(true);
}

} // namespace shmupx_broadcast
