// license:GPL-2.0-or-later
// copyright-holders:ShmupX
//
// Tests for src/emu/shmupx_broadcast_format.h: header and record round trips, the delta encoder,
// parsing from every possible split of the stream, and the lock-free ring under a real producer
// and consumer thread pair.
//
//   g++ -std=c++17 -O2 -pthread -I src/emu tools/broadcast/format_test.cpp -o format_test && ./format_test

#include "shmupx_broadcast_format.h"

#include <cstdio>
#include <cstdlib>
#include <random>
#include <thread>

using namespace shmupx_broadcast;

namespace {

int g_failures = 0;

void check(bool ok, const char *what)
{
	if (!ok)
	{
		std::fprintf(stderr, "FAIL: %s\n", what);
		g_failures++;
	}
}

stream_header sample_header()
{
	stream_header h;
	h.engine_build = 0x0123456789abcdefull;
	h.plugin_build = 0xfedcba9876543210ull;
	h.rom_hash = 0xdeadbeef;
	h.start_state_hash = 0x12345678;
	h.options_hash = 0xcafef00d;
	h.port_count = 7;
	h.frame_attoseconds = 16'666'666'666'666'667ull;
	h.game = "dariusg";
	h.rtc_registers = { 15, 30, 12, 3, 4, 2, 26 };
	return h;
}

void test_header()
{
	stream_header const h = sample_header();
	std::vector<uint8_t> bytes;
	encode_header(h, bytes);
	check(bytes.size() == FIXED_HEADER_BYTES + 1 + h.game.size() + 1 + RTC_REGISTERS * 4, "header size");
	for (size_t cut = 0; cut < bytes.size(); cut++)
	{
		stream_header out;
		size_t used = 0;
		check(decode_header(bytes.data(), cut, out, used) == parse_result::NEED_MORE, "partial header needs more");
	}
	stream_header out;
	size_t used = 0;
	check(decode_header(bytes.data(), bytes.size(), out, used) == parse_result::OK, "header parses");
	check(used == bytes.size(), "header used");
	check(out.engine_build == h.engine_build && out.rom_hash == h.rom_hash && out.start_state_hash == h.start_state_hash
			&& out.plugin_build == h.plugin_build && out.options_hash == h.options_hash && out.port_count == h.port_count && out.frame_attoseconds == h.frame_attoseconds
			&& out.game == h.game && out.protocol == PROTOCOL_VERSION && out.rtc_registers == h.rtc_registers, "header round trip");
	bytes[0] = 'X';
	check(decode_header(bytes.data(), bytes.size(), out, used) == parse_result::BAD, "bad magic");
}

struct frame_values
{
	std::vector<uint32_t> ports;
	int64_t score;
};

// random player: ports change now and then, like buttons and a joystick
std::vector<frame_values> make_frames(size_t ports, size_t count, uint32_t seed)
{
	std::mt19937 rng(seed);
	std::vector<frame_values> frames(count);
	std::vector<uint32_t> current(ports * 2);
	for (auto &v : current)
		v = rng();
	int64_t score = 0;
	for (size_t f = 0; f < count; f++)
	{
		for (size_t i = 0; i < ports * 2; i++)
			if (rng() % 16 == 0)
				current[i] ^= 1u << (rng() % 32);
		if (rng() % 30 == 0)
			score += int64_t(rng() % 5000) * 10;
		frames[f] = { current, score };
	}
	return frames;
}

std::vector<uint8_t> encode_frames(const std::vector<frame_values> &frames, size_t ports)
{
	frame_ring ring;
	ring.allocate(ports, 4);
	frame_encoder encoder;
	encoder.reset(ports);
	std::vector<uint8_t> out;
	encode_header(sample_header(), out);
	uint32_t f = 0;
	for (frame_values const &v : frames)
	{
		uint32_t *slot = ring.begin_write();
		slot[0] = f;
		slot[1] = 0;
		std::memcpy(slot + 2, &v.score, sizeof(v.score));
		std::memcpy(slot + frame_ring::HEADER_WORDS, v.ports.data(), v.ports.size() * 4);
		ring.commit_write();
		encoder.encode(ring.peek(), out);
		ring.pop();
		f++;
		if (f % 6 == 0)
			encode_sync(f, out);
	}
	encode_sync(f, out);
	encode_end(f, END_GAME_CLOSED, out);
	return out;
}

// replays a stream like the viewer: apply every record of frame k before frame k
bool replay(const std::vector<uint8_t> &bytes, size_t ports, const std::vector<frame_values> &frames, size_t feed_step)
{
	stream_header h;
	size_t used = 0;
	size_t pos = 0;
	size_t avail = 0;
	bool header = false;
	std::vector<record> pending;
	uint32_t synced = 0;
	int64_t end = -1;
	while (avail < bytes.size() || pos < avail)
	{
		avail = std::min(bytes.size(), avail + feed_step);
		for (;;)
		{
			if (!header)
			{
				parse_result const r = decode_header(bytes.data() + pos, avail - pos, h, used);
				if (r == parse_result::BAD)
					return false;
				if (r == parse_result::NEED_MORE)
					break;
				header = true;
				pos += used;
				continue;
			}
			record rec;
			parse_result const r = decode_record(bytes.data() + pos, avail - pos, h.port_count, rec, used);
			if (r == parse_result::BAD)
				return false;
			if (r == parse_result::NEED_MORE)
				break;
			pos += used;
			if (rec.type == RECORD_SYNC)
				synced = rec.frame;
			else if (rec.type == RECORD_END)
				end = rec.frame;
			else
				pending.push_back(rec);
		}
		if (avail == bytes.size() && pos == avail)
			break;
	}
	if (end != int64_t(frames.size()) || synced != frames.size())
		return false;
	std::vector<uint32_t> values(ports * 2, 0);
	int64_t score = 0;
	size_t next = 0;
	for (size_t f = 0; f < frames.size(); f++)
	{
		while (next < pending.size() && pending[next].frame <= f)
		{
			if (pending[next].type == RECORD_PORTS)
				for (port_change const &c : pending[next].changes)
				{
					values[c.port * 2] = c.defvalue;
					values[c.port * 2 + 1] = c.digital;
				}
			else
				score = pending[next].score;
			next++;
		}
		if (values != frames[f].ports || score != frames[f].score)
			return false;
	}
	return true;
}

void test_stream()
{
	size_t const ports = 7;
	auto const frames = make_frames(ports, 20000, 42);
	auto const bytes = encode_frames(frames, ports);
	std::printf("stream: %zu frames, %zu bytes (%.1f bytes per frame)\n", frames.size(), bytes.size(), double(bytes.size()) / frames.size());
	check(replay(bytes, ports, frames, bytes.size()), "replay whole stream");
	for (size_t step : { size_t(1), size_t(3), size_t(13), size_t(4096) })
		check(replay(bytes, ports, frames, step), "replay fed in pieces");

	// an altered input changes what the viewer reconstructs
	auto altered = frames;
	altered[12345].ports[3] ^= 0x10;
	check(!replay(bytes, ports, altered, bytes.size()), "altered frames differ");

	// a corrupted record type is rejected
	auto broken = bytes;
	std::vector<uint8_t> header_bytes;
	encode_header(sample_header(), header_bytes);
	broken[header_bytes.size()] = 0x7f;
	check(!replay(broken, ports, frames, broken.size()), "bad record rejected");
}

void test_ring_threads()
{
	size_t const ports = 9;
	uint32_t const total = 3'000'000;
	frame_ring ring;
	ring.allocate(ports, 1024);
	check(ring.capacity() == 1024, "capacity");
	std::atomic<bool> bad{ false };
	std::thread consumer([&] {
		uint32_t expect = 0;
		while (expect < total)
		{
			const uint32_t *slot = ring.peek();
			if (!slot)
			{
				std::this_thread::yield();
				continue;
			}
			if (frame_ring::slot_frame(slot) != expect || frame_ring::slot_score(slot) != int64_t(expect) * 3)
				bad = true;
			const uint32_t *p = frame_ring::slot_ports(slot);
			for (size_t i = 0; i < ports * 2; i++)
				if (p[i] != expect + uint32_t(i))
					bad = true;
			ring.pop();
			expect++;
		}
	});
	uint32_t f = 0;
	uint64_t full = 0;
	while (f < total)
	{
		uint32_t *slot = ring.begin_write();
		if (!slot)
		{
			full++;
			continue;
		}
		slot[0] = f;
		int64_t const score = int64_t(f) * 3;
		std::memcpy(slot + 2, &score, sizeof(score));
		uint32_t *p = slot + frame_ring::HEADER_WORDS;
		for (size_t i = 0; i < ports * 2; i++)
			p[i] = f + uint32_t(i);
		ring.commit_write();
		f++;
	}
	consumer.join();
	check(!bad, "ring order and contents across threads");
	std::printf("ring: %u frames through a 1024-slot ring, producer saw it full %llu times\n", total, (unsigned long long)full);

	// a stalled consumer: the producer gets nullptr instead of waiting
	frame_ring stalled;
	stalled.allocate(2, 8);
	int accepted = 0;
	while (stalled.begin_write())
	{
		stalled.commit_write();
		accepted++;
	}
	check(accepted == 8, "full ring refuses the next frame");
}

} // anonymous namespace

int main()
{
	test_header();
	test_stream();
	test_ring_threads();
	if (g_failures)
	{
		std::fprintf(stderr, "%d check(s) failed\n", g_failures);
		return 1;
	}
	std::printf("format_test: all checks passed\n");
	return 0;
}
