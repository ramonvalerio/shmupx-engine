// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_broadcast_format.h

    ShmupX Engine match broadcast: the stream format (docs/BROADCAST.md)
    and the lock-free single-producer/single-consumer ring that carries
    each latched frame from the emulation thread to the writer thread.

    Header-only and free of MAME headers, so tools/broadcast can build
    and test it on its own.

***************************************************************************/

#ifndef MAME_EMU_SHMUPX_BROADCAST_FORMAT_H
#define MAME_EMU_SHMUPX_BROADCAST_FORMAT_H

#pragma once

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

namespace shmupx_broadcast {

//**************************************************************************
//  STREAM FORMAT
//**************************************************************************

// "SXBR": deliberately different from the first attempt's "SXCS" so an old
// stream is never mistaken for this one
constexpr uint8_t STREAM_MAGIC[4] = { 'S', 'X', 'B', 'R' };
constexpr uint16_t PROTOCOL_VERSION = 1;
constexpr size_t FIXED_HEADER_BYTES = 64;
constexpr size_t MAX_PORTS = 255;

enum record_type : uint8_t
{
	RECORD_PORTS = 1,   // u32 frame, u8 count, count x (u8 port, u32 defvalue, u32 digital)
	RECORD_SCORE = 2,   // u32 frame, i64 score
	RECORD_SYNC = 3,    // u32 frame: every record up to this frame has been written
	RECORD_END = 4      // u32 frame, u8 reason
};

enum end_reason : uint8_t
{
	END_GAME_CLOSED = 0,    // the machine stopped (match over or game closed)
	END_RING_OVERFLOW = 1,  // the writer fell behind; the player's emulation was never blocked
	END_WRITE_FAILED = 2    // the disk refused a write (full, removed)
};

struct stream_header
{
	uint16_t protocol = PROTOCOL_VERSION;
	uint64_t engine_build = 0;      // emulation build id (upstream tag, sources, patches)
	uint64_t plugin_build = 0;      // id of the plugin that read the score; it never changes emulation
	uint32_t rom_hash = 0;          // every ROM region of the system
	uint32_t start_state_hash = 0;  // the start state file the match began from
	uint32_t options_hash = 0;      // launch options that change emulation
	uint16_t port_count = 0;
	uint64_t frame_attoseconds = 0; // primary screen frame period
	std::string game;
	// calendar registers of each real-time clock at frame 0: MAME keeps them out of the save state and
	// sets them from the PC's clock at boot, so the viewer takes the player's
	std::vector<int32_t> rtc_registers;     // RTC_REGISTERS per clock
};

constexpr size_t RTC_REGISTERS = 7;

// Input channels of two words: every port (defvalue, digital), then every analog field of every port, in
// port order, as ANALOG_CHANNELS channels (accumulated, previous; sensitivity, reverse). The header's
// port_count is the channel count.
constexpr size_t ANALOG_CHANNELS = 2;

inline void put_u16(std::vector<uint8_t> &out, uint16_t v) { out.push_back(uint8_t(v)); out.push_back(uint8_t(v >> 8)); }
inline void put_u32(std::vector<uint8_t> &out, uint32_t v) { put_u16(out, uint16_t(v)); put_u16(out, uint16_t(v >> 16)); }
inline void put_u64(std::vector<uint8_t> &out, uint64_t v) { put_u32(out, uint32_t(v)); put_u32(out, uint32_t(v >> 32)); }
inline uint16_t get_u16(const uint8_t *p) { return uint16_t(p[0] | (p[1] << 8)); }
inline uint32_t get_u32(const uint8_t *p) { return uint32_t(get_u16(p)) | (uint32_t(get_u16(p + 2)) << 16); }
inline uint64_t get_u64(const uint8_t *p) { return uint64_t(get_u32(p)) | (uint64_t(get_u32(p + 4)) << 32); }

inline void encode_header(const stream_header &h, std::vector<uint8_t> &out)
{
	size_t const name = std::min<size_t>(h.game.size(), 255);
	size_t const start = out.size();
	out.insert(out.end(), STREAM_MAGIC, STREAM_MAGIC + 4);
	put_u16(out, h.protocol);
	put_u16(out, 0);    // header size, filled in below
	put_u64(out, h.engine_build);
	put_u32(out, h.rom_hash);
	put_u32(out, h.start_state_hash);
	put_u32(out, h.options_hash);
	put_u16(out, h.port_count);
	put_u16(out, 0);
	put_u64(out, h.frame_attoseconds);
	put_u64(out, h.plugin_build);
	out.resize(start + FIXED_HEADER_BYTES, 0);
	out.push_back(uint8_t(name));
	out.insert(out.end(), h.game.begin(), h.game.begin() + name);
	size_t const clocks = std::min<size_t>(h.rtc_registers.size() / RTC_REGISTERS, 255);
	out.push_back(uint8_t(clocks));
	for (size_t i = 0; i < clocks * RTC_REGISTERS; i++)
		put_u32(out, uint32_t(h.rtc_registers[i]));
	size_t const total = out.size() - start;
	out[start + 6] = uint8_t(total);
	out[start + 7] = uint8_t(total >> 8);
}

enum class parse_result { NEED_MORE, OK, BAD };

// parses the header at the start of `data`; `used` gets its size
inline parse_result decode_header(const uint8_t *data, size_t size, stream_header &h, size_t &used)
{
	if (size < FIXED_HEADER_BYTES + 1)
		return parse_result::NEED_MORE;
	if (std::memcmp(data, STREAM_MAGIC, 4) != 0)
		return parse_result::BAD;
	size_t const total = get_u16(data + 6);
	if (total < FIXED_HEADER_BYTES + 1)
		return parse_result::BAD;
	if (size < total)
		return parse_result::NEED_MORE;
	h.protocol = get_u16(data + 4);
	h.engine_build = get_u64(data + 8);
	h.rom_hash = get_u32(data + 16);
	h.start_state_hash = get_u32(data + 20);
	h.options_hash = get_u32(data + 24);
	h.port_count = get_u16(data + 28);
	h.frame_attoseconds = get_u64(data + 32);
	h.plugin_build = get_u64(data + 40);
	size_t const name = data[FIXED_HEADER_BYTES];
	size_t const clocks_at = FIXED_HEADER_BYTES + 1 + name;
	if (clocks_at + 1 > total)
		return parse_result::BAD;
	size_t const clocks = data[clocks_at];
	if (clocks_at + 1 + clocks * RTC_REGISTERS * 4 != total)
		return parse_result::BAD;
	h.game.assign(reinterpret_cast<const char *>(data + FIXED_HEADER_BYTES + 1), name);
	h.rtc_registers.resize(clocks * RTC_REGISTERS);
	for (size_t i = 0; i < h.rtc_registers.size(); i++)
		h.rtc_registers[i] = int32_t(get_u32(data + clocks_at + 1 + i * 4));
	used = total;
	return parse_result::OK;
}

struct port_change
{
	uint8_t port;
	uint32_t defvalue;
	uint32_t digital;
};

struct record
{
	record_type type = RECORD_SYNC;
	uint32_t frame = 0;
	int64_t score = 0;
	uint8_t reason = 0;
	std::vector<port_change> changes;
};

// parses one record at `data`; `used` gets its size
inline parse_result decode_record(const uint8_t *data, size_t size, uint16_t port_count, record &r, size_t &used)
{
	if (size < 5)
		return parse_result::NEED_MORE;
	r.type = record_type(data[0]);
	r.frame = get_u32(data + 1);
	switch (r.type)
	{
	case RECORD_PORTS:
	{
		if (size < 6)
			return parse_result::NEED_MORE;
		size_t const count = data[5];
		if (size < 6 + count * 9)
			return parse_result::NEED_MORE;
		r.changes.resize(count);
		for (size_t i = 0; i < count; i++)
		{
			const uint8_t *q = data + 6 + i * 9;
			r.changes[i] = { q[0], get_u32(q + 1), get_u32(q + 5) };
			if (r.changes[i].port >= port_count)
				return parse_result::BAD;
		}
		used = 6 + count * 9;
		return parse_result::OK;
	}
	case RECORD_SCORE:
		if (size < 13)
			return parse_result::NEED_MORE;
		r.score = int64_t(get_u64(data + 5));
		used = 13;
		return parse_result::OK;
	case RECORD_SYNC:
		used = 5;
		return parse_result::OK;
	case RECORD_END:
		if (size < 6)
			return parse_result::NEED_MORE;
		r.reason = data[5];
		used = 6;
		return parse_result::OK;
	}
	return parse_result::BAD;
}


//**************************************************************************
//  FRAME RING
//**************************************************************************

// One slot per latched frame: frame number, the score the plugin last
// reported, then (defvalue, digital) of every input port. The emulation
// thread is the only producer and the writer thread the only consumer.
// The buffer is allocated once, before the match; pushing a frame is a
// copy and two atomic operations (plain loads/stores on x86), with no
// allocation, lock or system call. A full ring returns nullptr: the
// caller drops the broadcast instead of waiting.
class frame_ring
{
public:
	static constexpr size_t HEADER_WORDS = 4;   // frame, unused, score (2 words)

	frame_ring() = default;
	frame_ring(const frame_ring &) = delete;
	frame_ring &operator=(const frame_ring &) = delete;

	// capacity is rounded up to a power of two
	void allocate(size_t ports, size_t capacity)
	{
		size_t cap = 1;
		while (cap < capacity)
			cap <<= 1;
		m_stride = HEADER_WORDS + ports * 2;
		m_mask = uint32_t(cap - 1);
		m_capacity = uint32_t(cap);
		m_slots = std::make_unique<uint32_t[]>(cap * m_stride);
		m_head.store(0, std::memory_order_relaxed);
		m_tail.store(0, std::memory_order_relaxed);
		m_cached_tail = 0;
	}

	bool allocated() const { return bool(m_slots); }
	size_t stride() const { return m_stride; }
	uint32_t capacity() const { return m_capacity; }

	// producer: the slot to fill, or nullptr when the consumer is a full ring behind
	uint32_t *begin_write()
	{
		uint32_t const head = m_head.load(std::memory_order_relaxed);
		if (head - m_cached_tail >= m_capacity)
		{
			m_cached_tail = m_tail.load(std::memory_order_acquire);
			if (head - m_cached_tail >= m_capacity)
				return nullptr;
		}
		return &m_slots[size_t(head & m_mask) * m_stride];
	}

	void commit_write()
	{
		m_head.store(m_head.load(std::memory_order_relaxed) + 1, std::memory_order_release);
	}

	// consumer: the oldest unread slot, or nullptr when empty
	const uint32_t *peek()
	{
		uint32_t const tail = m_tail.load(std::memory_order_relaxed);
		if (tail == m_head.load(std::memory_order_acquire))
			return nullptr;
		return &m_slots[size_t(tail & m_mask) * m_stride];
	}

	void pop()
	{
		m_tail.store(m_tail.load(std::memory_order_relaxed) + 1, std::memory_order_release);
	}

	static uint32_t slot_frame(const uint32_t *slot) { return slot[0]; }
	static int64_t slot_score(const uint32_t *slot) { int64_t s; std::memcpy(&s, slot + 2, sizeof(s)); return s; }
	static const uint32_t *slot_ports(const uint32_t *slot) { return slot + HEADER_WORDS; }

private:
	std::unique_ptr<uint32_t[]> m_slots;
	size_t m_stride = 0;
	uint32_t m_mask = 0;
	uint32_t m_capacity = 0;
	alignas(64) std::atomic<uint32_t> m_head{ 0 };
	uint32_t m_cached_tail = 0;     // producer's last view of m_tail
	alignas(64) std::atomic<uint32_t> m_tail{ 0 };
};


//**************************************************************************
//  ENCODER (writer thread)
//**************************************************************************

// Turns ring slots into records: only the ports that changed since the
// previous frame (all of them at the first frame) and the score when it
// changes.
class frame_encoder
{
public:
	void reset(size_t ports)
	{
		m_ports = ports;
		m_last.assign(ports * 2, 0);
		m_first = true;
		m_last_score = 0;
	}

	void encode(const uint32_t *slot, std::vector<uint8_t> &out)
	{
		uint32_t const frame = frame_ring::slot_frame(slot);
		const uint32_t *ports = frame_ring::slot_ports(slot);
		size_t const count_at = out.size() + 5;
		size_t count = 0;
		out.push_back(RECORD_PORTS);
		put_u32(out, frame);
		out.push_back(0);
		for (size_t i = 0; i < m_ports; i++)
		{
			uint32_t const def = ports[i * 2];
			uint32_t const dig = ports[i * 2 + 1];
			if (m_first || def != m_last[i * 2] || dig != m_last[i * 2 + 1])
			{
				m_last[i * 2] = def;
				m_last[i * 2 + 1] = dig;
				out.push_back(uint8_t(i));
				put_u32(out, def);
				put_u32(out, dig);
				count++;
			}
		}
		if (count == 0 && !m_first)
			out.resize(count_at - 5);   // nothing changed: no record, the next SYNC covers the frame
		else
			out[count_at] = uint8_t(count);

		int64_t const score = frame_ring::slot_score(slot);
		if (m_first || score != m_last_score)
		{
			m_last_score = score;
			out.push_back(RECORD_SCORE);
			put_u32(out, frame);
			put_u64(out, uint64_t(score));
		}
		m_first = false;
	}

private:
	size_t m_ports = 0;
	std::vector<uint32_t> m_last;
	bool m_first = true;
	int64_t m_last_score = 0;
};

inline void encode_sync(uint32_t frame, std::vector<uint8_t> &out)
{
	out.push_back(RECORD_SYNC);
	put_u32(out, frame);
}

inline void encode_end(uint32_t frame, end_reason reason, std::vector<uint8_t> &out)
{
	out.push_back(RECORD_END);
	put_u32(out, frame);
	out.push_back(reason);
}

} // namespace shmupx_broadcast

#endif // MAME_EMU_SHMUPX_BROADCAST_FORMAT_H
