#!/usr/bin/env python3
"""Viewer simulator: plays the relay's part for a viewer engine.

Takes a finished player stream and appends it to the viewer's stream file the way the relay and the
Client would deliver it live: everything the player had recorded when the viewer joined, then one
segment every few seconds, a little behind the player.

    python tools/broadcast/feed.py player/stream.bin viewer/stream.bin --join-at 300 --segment 2 --latency 3
"""
from __future__ import annotations

import argparse
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import stream  # noqa: E402


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("source", type=Path, help="complete stream written by the player's engine")
    parser.add_argument("dest", type=Path, help="stream file the viewer's engine reads")
    parser.add_argument("--join-at", type=float, default=0.0, help="seconds of match already played when the viewer joins")
    parser.add_argument("--segment", type=float, default=2.0, help="seconds of match per delivered segment")
    parser.add_argument("--latency", type=float, default=3.0, help="seconds a segment takes to reach the viewer")
    parser.add_argument("--speed", type=float, default=1.0, help="match seconds per wall second (1 = live)")
    parser.add_argument("--all", action="store_true", help="write the whole stream at once")
    args = parser.parse_args()

    data = args.source.read_bytes()
    header = stream.parse_header(data)
    records = stream.parse_records(data, len(header.raw), header.port_count)
    fps = 1e18 / header.frame_attoseconds if header.frame_attoseconds else 60.0
    total = stream.stream_frames(records)
    # byte offset just after each SYNC record, by frame count
    cuts = [(r.frame, r.offset + r.size) for r in records if r.type == stream.RECORD_SYNC]
    end_offset = len(data)

    args.dest.parent.mkdir(parents=True, exist_ok=True)
    written = 0
    with open(args.dest, "wb") as out:
        def deliver_until(frame_limit: float) -> None:
            nonlocal written
            target = written
            for frame, offset in cuts:
                if frame <= frame_limit:
                    target = offset
            if frame_limit >= total:
                target = end_offset
            if target > written:
                out.write(data[written:target])
                out.flush()
                written = target

        if args.all:
            deliver_until(total)
            print(f"feed: wrote {written} bytes ({total} frames) at once")
            return 0

        start = time.monotonic()
        segment_frames = args.segment * fps
        while written < end_offset:
            match_now = args.join_at + (time.monotonic() - start) * args.speed
            available = (match_now - args.latency) * fps
            # the relay publishes whole segments only
            available = (available // segment_frames) * segment_frames
            deliver_until(available)
            time.sleep(0.1)
    print(f"feed: delivered {written} bytes ({total} frames)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
