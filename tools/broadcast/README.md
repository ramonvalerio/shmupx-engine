# Match broadcast tools

Format and design: `docs/BROADCAST.md`.

| File | What it does |
|---|---|
| `format_test.cpp` | unit test of `src/emu/shmupx_broadcast_format.h` (stream format, delta encoder, lock-free ring) |
| `guard.py` | regression guard: equality of save states with and without broadcast, viewer replay, late join, desync detection, frame pacing |
| `play.lua` | scripted ranked-like run used by `guard.py` (`-autoboot_script`) |
| `stream.py` | `info` summarizes a stream, `alter` changes the inputs of a frame range |
| `feed.py` | viewer simulator: appends a player's stream to a viewer's file like the relay would |

```sh
# format and ring (MSYS2 g++ or any C++17 compiler)
g++ -std=c++17 -O2 -pthread -I src/emu tools/broadcast/format_test.cpp -o format_test && ./format_test

# guard on this PC (heavy files on D:)
python tools/broadcast/guard.py --engine dist/teste --roms D:/ShmupXClient/roms \
  --work D:/tmp-build/broadcast-guard --games dariusg ket sonicwi2 --late-seconds 60
python tools/broadcast/guard.py ... --parts pacing --perf-pairs 5     # only frame times
```

`guard.py` writes `guard.json` in the work folder and exits 1 on any failure.
