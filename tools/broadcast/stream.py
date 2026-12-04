#!/usr/bin/env python3
"""Reads, summarizes and alters ShmupX match broadcast streams (docs/BROADCAST.md).

    python tools/broadcast/stream.py info stream.bin
    python tools/broadcast/stream.py alter stream.bin altered.bin --from-frame 3000 --to-frame 4200
"""
from __future__ import annotations

import argparse
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path

MAGIC = b"SXBR"
FIXED_HEADER_BYTES = 64
PLUGIN_BUILD_OFFSET = 40
RTC_REGISTERS = 7
RECORD_PORTS, RECORD_SCORE, RECORD_SYNC, RECORD_END = 1, 2, 3, 4
END_REASONS = {0: "game_closed", 1: "ring_overflow", 2: "write_failed"}


@dataclass
class Header:
    protocol: int
    engine_build: int
    plugin_build: int
    rom_hash: int
    start_state_hash: int
    options_hash: int
    port_count: int
    frame_attoseconds: int
    game: str
    rtc_registers: list[int]
    raw: bytes


@dataclass
class Record:
    type: int
    frame: int
    offset: int
    size: int
    changes: list[tuple[int, int, int]] = field(default_factory=list)
    score: int = 0
    reason: int = 0


def parse_header(data: bytes) -> Header:
    if len(data) < FIXED_HEADER_BYTES + 1 or data[:4] != MAGIC:
        raise ValueError("not a ShmupX broadcast stream")
    protocol, total = struct.unpack_from("<HH", data, 4)
    engine_build, rom_hash, start_state_hash, options_hash, port_count = struct.unpack_from("<QIIIH", data, 8)
    (frame_attoseconds,) = struct.unpack_from("<Q", data, 32)
    (plugin_build,) = struct.unpack_from("<Q", data, PLUGIN_BUILD_OFFSET)
    name_length = data[FIXED_HEADER_BYTES]
    game = data[FIXED_HEADER_BYTES + 1 : FIXED_HEADER_BYTES + 1 + name_length].decode("ascii")
    clocks_at = FIXED_HEADER_BYTES + 1 + name_length
    clocks = data[clocks_at]
    rtc_registers = list(struct.unpack_from(f"<{clocks * RTC_REGISTERS}i", data, clocks_at + 1))
    return Header(protocol, engine_build, plugin_build, rom_hash, start_state_hash, options_hash, port_count,
                  frame_attoseconds, game, rtc_registers, data[:total])


def parse_records(data: bytes, start: int, port_count: int) -> list[Record]:
    records: list[Record] = []
    pos = start
    while pos < len(data):
        if len(data) - pos < 5:
            break
        kind = data[pos]
        (frame,) = struct.unpack_from("<I", data, pos + 1)
        if kind == RECORD_PORTS:
            if len(data) - pos < 6:
                break
            count = data[pos + 5]
            size = 6 + count * 9
            if len(data) - pos < size:
                break
            changes = []
            for i in range(count):
                port, defvalue, digital = struct.unpack_from("<BII", data, pos + 6 + i * 9)
                if port >= port_count:
                    raise ValueError(f"port {port} out of range at byte {pos}")
                changes.append((port, defvalue, digital))
            records.append(Record(kind, frame, pos, size, changes=changes))
        elif kind == RECORD_SCORE:
            size = 13
            if len(data) - pos < size:
                break
            (score,) = struct.unpack_from("<q", data, pos + 5)
            records.append(Record(kind, frame, pos, size, score=score))
        elif kind == RECORD_SYNC:
            size = 5
            records.append(Record(kind, frame, pos, size))
        elif kind == RECORD_END:
            size = 6
            if len(data) - pos < size:
                break
            records.append(Record(kind, frame, pos, size, reason=data[pos + 5]))
        else:
            raise ValueError(f"unknown record type {kind} at byte {pos}")
        pos += size
    return records


def load(path: Path) -> tuple[Header, list[Record], bytes]:
    data = path.read_bytes()
    header = parse_header(data)
    return header, parse_records(data, len(header.raw), header.port_count), data


def frame_values(header: Header, records: list[Record], frames: int) -> list[tuple[list[int], int]]:
    """Port values (defvalue, digital pairs) and score at every frame, as the viewer applies them."""
    values = [0] * (header.port_count * 2)
    score = 0
    out = []
    index = 0
    data_records = [r for r in records if r.type in (RECORD_PORTS, RECORD_SCORE)]
    for frame in range(frames):
        while index < len(data_records) and data_records[index].frame <= frame:
            record = data_records[index]
            if record.type == RECORD_PORTS:
                for port, defvalue, digital in record.changes:
                    values[port * 2] = defvalue
                    values[port * 2 + 1] = digital
            else:
                score = record.score
            index += 1
        out.append((list(values), score))
    return out


def encode(header: Header, frames: list[tuple[list[int], int]], sync_every: int, end_reason: int | None) -> bytes:
    out = bytearray(header.raw)
    last: list[int] | None = None
    last_score: int | None = None
    for frame, (values, score) in enumerate(frames):
        changes = [i for i in range(header.port_count)
                   if last is None or values[i * 2] != last[i * 2] or values[i * 2 + 1] != last[i * 2 + 1]]
        if changes:
            out += struct.pack("<BIB", RECORD_PORTS, frame, len(changes))
            for i in changes:
                out += struct.pack("<BII", i, values[i * 2], values[i * 2 + 1])
        if score != last_score:
            out += struct.pack("<BIq", RECORD_SCORE, frame, score)
        last, last_score = values, score
        if (frame + 1) % sync_every == 0:
            out += struct.pack("<BI", RECORD_SYNC, frame + 1)
    out += struct.pack("<BI", RECORD_SYNC, len(frames))
    if end_reason is not None:
        out += struct.pack("<BIB", RECORD_END, len(frames), end_reason)
    return bytes(out)


def stream_frames(records: list[Record]) -> int:
    synced = max((r.frame for r in records if r.type == RECORD_SYNC), default=0)
    ends = [r.frame for r in records if r.type == RECORD_END]
    return ends[-1] if ends else synced


def command_info(args: argparse.Namespace) -> int:
    header, records, data = load(args.stream)
    frames = stream_frames(records)
    fps = 1e18 / header.frame_attoseconds if header.frame_attoseconds else 60.0
    end = [r for r in records if r.type == RECORD_END]
    scores = [r.score for r in records if r.type == RECORD_SCORE]
    print(f"game {header.game}, protocol {header.protocol}, build {header.engine_build:016x}, plugin {header.plugin_build:016x}")
    print(f"rom {header.rom_hash:08x}, start state {header.start_state_hash:08x}, options {header.options_hash:08x}, "
          f"{header.port_count} ports, {fps:.4f} Hz")
    for i in range(0, len(header.rtc_registers), RTC_REGISTERS):
        print(f"real-time clock {i // RTC_REGISTERS}: registers {header.rtc_registers[i:i + RTC_REGISTERS]}")
    print(f"{frames} frames ({frames / fps:.1f} s), {len(data)} bytes ({len(data) / max(frames, 1):.2f} bytes per frame)")
    print(f"records: {sum(r.type == RECORD_PORTS for r in records)} ports, {len(scores)} score, "
          f"{sum(r.type == RECORD_SYNC for r in records)} sync")
    print(f"final score {scores[-1] if scores else 0}; "
          f"end: {END_REASONS.get(end[-1].reason, end[-1].reason) if end else 'none (still live or cut)'}")
    return 0


def command_alter(args: argparse.Namespace) -> int:
    """Replaces the player's digital inputs in a frame range, keeping the recorded scores: the viewer
    must report a desync."""
    header, records, _ = load(args.stream)
    frames = stream_frames(records)
    values = frame_values(header, records, frames)
    first, last = args.from_frame, min(args.to_frame, frames - 1)
    for frame in range(first, last + 1):
        ports, score = values[frame]
        ports = list(ports)
        for i in range(header.port_count):
            ports[i * 2 + 1] ^= args.xor_mask
        values[frame] = (ports, score)
    end = [r for r in records if r.type == RECORD_END]
    altered = bytearray(encode(header, values, 6, end[-1].reason if end else None))
    if args.other_plugin:
        struct.pack_into("<Q", altered, PLUGIN_BUILD_OFFSET, header.plugin_build ^ 1)
    args.output.write_bytes(altered)
    print(f"altered frames {first}..{last} (digital ^ 0x{args.xor_mask:x}) -> {args.output}")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    info = sub.add_parser("info", help="summarize a stream")
    info.add_argument("stream", type=Path)
    alter = sub.add_parser("alter", help="change the inputs of a frame range (desync test)")
    alter.add_argument("stream", type=Path)
    alter.add_argument("output", type=Path)
    alter.add_argument("--from-frame", type=int, required=True)
    alter.add_argument("--to-frame", type=int, required=True)
    alter.add_argument("--xor-mask", type=lambda v: int(v, 0), default=0xFFFF)
    alter.add_argument("--other-plugin", action="store_true",
                       help="mark the stream as recorded with another plugin (no score check)")
    args = parser.parse_args()
    return {"info": command_info, "alter": command_alter}[args.command](args)


if __name__ == "__main__":
    sys.exit(main())
