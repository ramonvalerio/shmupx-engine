#!/usr/bin/env python3
"""Names the save state items that differ between two state dumps (SHMUPX_BROADCAST_STATE_DUMP).

    python tools/broadcast/state_diff.py player_dump viewer_dump [--frames 600 1200]
"""
from __future__ import annotations

import argparse
import bisect
import sys
from pathlib import Path


def load_items(folder: Path) -> list[tuple[int, int, str]]:
    items = []
    for line in (folder / "items.txt").read_text(encoding="utf-8", errors="replace").splitlines():
        offset, size, name = line.split(" ", 2)
        items.append((int(offset, 16), int(size), name))
    return items


def differing_items(a: bytes, b: bytes, items: list[tuple[int, int, str]]) -> dict[str, int]:
    starts = [i[0] for i in items]
    found: dict[str, int] = {}
    if len(a) != len(b):
        return {f"<size {len(a)} vs {len(b)}>": 0}
    block = 4096
    for start in range(0, len(a), block):
        if a[start:start + block] == b[start:start + block]:
            continue
        for offset in range(start, min(start + block, len(a))):
            if a[offset] != b[offset]:
                index = bisect.bisect_right(starts, offset) - 1
                name = items[index][2] if index >= 0 else "<header>"
                found[name] = found.get(name, 0) + 1
    return found


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("first", type=Path)
    parser.add_argument("second", type=Path)
    parser.add_argument("--frames", type=int, nargs="*")
    args = parser.parse_args()
    items = load_items(args.first)
    frames = args.frames or sorted(int(p.stem) for p in args.first.glob("*.bin"))
    identical = True
    for frame in frames:
        a, b = args.first / f"{frame}.bin", args.second / f"{frame}.bin"
        if not a.exists() or not b.exists():
            continue
        found = differing_items(a.read_bytes(), b.read_bytes(), items)
        if found:
            identical = False
            listed = ", ".join(f"{name} ({count} bytes)" for name, count in sorted(found.items(), key=lambda kv: -kv[1])[:12])
            print(f"frame {frame}: {listed}")
        else:
            print(f"frame {frame}: identical")
    return 0 if identical else 1


if __name__ == "__main__":
    sys.exit(main())
