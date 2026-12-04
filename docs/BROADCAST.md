# Match broadcast (spectator mode)

Other players watch a live ranked match inside their own ShmupX Emulator. No video is streamed: the
viewer's engine replays the match from the player's inputs, with its own picture and sound.

**The rule above everything else: broadcasting must not change the player's game in any way, whatever
the audience.** Same emulation, frame pacing and input lag, no work that grows with viewers. When the
player's smoothness and the viewer's experience conflict, the player wins.

## How it works

```
player's engine ──ring──▶ writer thread ──▶ stream.bin ──▶ Client uploads ──▶ relay ──▶ public bucket ──▶ viewers' Clients ──▶ stream.bin ──▶ viewer's engine
(emulation thread)       (low priority)    (local disk)    (~1 s batches)              (segments, CDN)                     (appended)
```

- Every ranked match starts from the fixed state `states/<game>/shmupx_ranked.sta` shipped with the
  engine. **Frame 0** is the first input latch after that state loads, on the player and on the viewer.
- Player (`-shmupx_broadcast_out <dir>`): at every latch the emulation thread copies each input port's
  `defvalue` and `digital` and each analog field's state (the same values MAME's `-record` saves) and the last score the plugin reported
  into a pre-allocated single-producer/single-consumer ring. That is all the emulation thread does: no
  allocation, lock, system call, file or network I/O, compression, logging or save state. A thread at the
  lowest priority drains the ring every 100 ms into `<dir>/stream.bin`. No keyframes are ever taken.
- Viewer (`-shmupx_broadcast_in <dir>`): loads the same start state (it is locked like a ranked match:
  default DIP switches, fresh NVRAM, default BIOS, no menus) and, at every latch, puts the player's values
  into the ports after MAME latched them from the viewer's own (ignored) controls, exactly where
  `-playback` does. The plugin reports the viewer's score too; a different score at the same frame is a
  desync.
- The player never talks to viewers and nothing flows back to it. Fan-out happens in the cloud
  (`shmupx-cast` in the ecosystem repository).

## Failure is silent for the player

| What happens | Player's engine |
|---|---|
| Disk full / write error | writer stops; one `stopped` line (`write_failed`); match goes on |
| Writer stalled ~136 s (ring of 8192 frames full) | the next frame is not recorded, broadcast ends (`ring_overflow`), emulation never waits |
| Start state unreadable, folder cannot be created | `stopped` (`start_state_unreadable`, `open_failed`) |
| Online co-op or SyncTest | broadcast off (`netplay`) |
| Network down, relay down, kill switch | the Client stops uploading; the engine keeps a small local file (~0.5 KB/s at most) |

The writer is the only thread that prints, once at start (`recording`) and once at the end.

## Stream file

Little-endian. One file per match, append only.

### Header

| Offset | Bytes | Field |
|---|---|---|
| 0 | 4 | magic `SXBR` |
| 4 | 2 | protocol version (1) |
| 6 | 2 | header size (64 + 1 + name length + 1 + 28 × clocks) |
| 8 | 8 | engine build id: FNV-1a of `SHMUPX_ENGINE_BUILD_ID` (the build workflow hashes `upstream.env`, `src`, `patches`) |
| 16 | 4 | ROM hash: CRC-32 over every ROM region (name, then the CRC of its data), by region name |
| 20 | 4 | start state hash: CRC-32 of the start state file the match loaded |
| 24 | 4 | options hash: CRC-32 of the system name, `bios`, `ramsize` and every slot option |
| 28 | 2 | input channel count (see below) |
| 30 | 2 | reserved (0) |
| 32 | 8 | frame period of the primary screen, attoseconds |
| 40 | 8 | plugin id: FNV-1a of `SHMUPX_PLUGIN_BUILD_ID` (the build workflow hashes `plugins`) |
| 48 | 16 | reserved (0) |
| 64 | 1 + n | game (system) name |
| 65 + n | 1 + 28 × c | real-time clock count, then the 7 calendar registers (`i32`) of each clock at frame 0 |

MAME keeps the calendar of a real-time clock (`device_rtc_interface`) out of the save state and every
engine sets it from the PC's clock at boot; the Neo Geo's uPD4990A rebuilds its saved time counter from it
every second, so two engines loading the same start state drift apart after one second of emulated time.
The player copies the registers once, when the start state loads (never per frame); the viewer writes them
into its own clocks right after checking the header, before frame 0. Online co-op does the same.

A recording stays watchable across releases as long as the emulation is the same: only `upstream.env`, `src`
or `patches` change the build id, and a regenerated start state only affects its own game. The plugin and its
maps must therefore never write emulated memory or read addresses with side effects.

A change to `src` or `patches` that leaves the emulation untouched (the viewer's window, the in-game
overlay) can keep the earlier recordings watchable: `replay-compat.txt` maps a build id to the older
ids it replays. The line names the new build, so the next change drops it until someone confirms again.

A viewer whose build, ROMs, start state, options, port count or frame period differ stops with
`version_mismatch`, `rom_mismatch`, `start_state_mismatch`, `options_mismatch` or `game_mismatch`; the
Client tells the player in plain words to update (or that the match cannot be watched).

### Input channels

A channel is two `u32` words. First one channel per input port, in MAME's tag order: `defvalue` and
`digital` of `ioport_port_live`. Then two channels per analog field, ports in the same order and fields
in each port's order: accumulated and previous value, then sensitivity and reverse flag. These are the
values MAME's own `-record` keeps (`ioport_manager::record_port`), copied at the same point of the frame;
the viewer writes them where `-playback` would (`analog_field` befriends `shmupx_analog_access`). At most
255 channels; a machine with more is not broadcast (`too_many_ports`).

### Records

Each starts with a type byte and a `u32` frame.

| Type | Body | Meaning |
|---|---|---|
| 1 `PORTS` | `u8 n`, n × (`u8 channel`, `u32`, `u32`) | channels that changed at this frame's latch (all of them at frame 0). A frame without changes has no record |
| 2 `SCORE` | `i64 score` | the score the plugin reported last before this frame's latch, when it changes (and at frame 0) |
| 3 `SYNC` | — | every frame below this number is complete: a viewer may play frames `< frame` |
| 4 `END` | `u8 reason` | the player's broadcast ended after `frame` frames: 0 game closed, 1 ring overflow, 2 write failed |

The writer appends a `SYNC` every 100 ms, so a stream cut anywhere after a `SYNC` is valid. The relay
cuts segments on `SYNC` boundaries. Typical size: 6–15 bytes per second of match plus 50 bytes per
second of `SYNC` records.

## Viewer

1. Waits for the header, checks it against its own build, ROMs, start state and options.
2. Replays from frame 0. With more than 8 s of match buffered it runs unthrottled and muted, drawing every
   frame (drivers such as the PGM's change game state while drawing, so frames cannot be skipped) but
   presenting one in eight; at 3 s or less it plays at normal speed (`catching_up`, `live`).
3. Without the next frame it waits (`buffering`) until 3 s are buffered or the match ended. The time spent
   waiting is not made up later by the throttle.
4. At every frame it compares its score with the player's; a difference is a `desync` and the viewer stops
   (there are no keyframes to recover from; the Client says the match cannot be followed). When the stream
   was recorded with another plugin id, a map may read the score differently, so the comparison is off
   (`score_check_off`) and `ended` still reports both final scores.
5. At `END` it pauses on the last frame (`ended`, with both scores) until the window closes. While it
   waits for data and after the end the window keeps answering, and Esc closes it.

A late joiner replays the whole match from frame 0 in fast forward. Viewer-made keyframes are a later
phase, only if catch-up on the heaviest boards turns out too slow.

### Events (standard output, `SHMUPX_BROADCAST {json}`)

- player: `recording` (`game`, `ports`, `path`), `ended` (`frames`), `stopped` (`reason`, `log`);
- viewer: `watching`, `waiting`, `score_check_off`, `live`, `catching_up`, `buffering`, `playing`, `desync` (`frame`,
  `score`, `player_score`), `ended`, `summary`, `error` (`reason`).

## Determinism

Replaying inputs reproduces the match only if the game is deterministic in this engine from a loaded
state: the online co-op certification (SyncTest plus two engines, `docs/NETPLAY.md`) is the proof. Only
games proven this way are offered for watching (the allowed list lives on the server, next to the
broadcast kill switch).

## Tests

- `tools/broadcast/format_test.cpp`: header and records round trip, parsing from every split, the ring
  across two threads, a full ring refusing frames.
- `tools/broadcast/guard.py`: the regression guard (`.github/workflows/broadcast-guard.yml` runs it on
  every pull request that touches `src/`, `patches/` or the plugin). Same scripted ranked with and without
  broadcast: save states byte-identical every 600 frames, frame times within noise; a viewer from frame 0
  and a late joiner match the player's machine state every 600 frames and reach the final score; an
  altered stream is reported as a desync, unless it is marked as recorded with another plugin.
- `tools/broadcast/stream.py` (`info`, `alter`) and `tools/broadcast/feed.py` (plays the relay for a
  viewer: late join, 2 s segments, latency).

Test-only environment variables (never set by the Client): `SHMUPX_BROADCAST_STATE_CRC=<n>` prints the
CRC of the machine state every n frames on both sides (it saves a state, so it is never used when
measuring the player), `SHMUPX_BROADCAST_EXIT_AT_END=1` makes the viewer quit at the end.
