#!/usr/bin/env python3
"""Match broadcast guard: proves that broadcasting does not change the player's game, and that a viewer
replays the match exactly.

For each game, starting from its ranked start state with the same scripted inputs (play.lua):

  equality  two runs without broadcast and one with -shmupx_broadcast_out save a state every 600 frames;
            the broadcasting run must match byte for byte (bytes that differ between the two plain runs,
            if any, are reported as noise and left out)
  replay    a viewer (-shmupx_broadcast_in) replays the broadcast run's stream from frame 0; the CRC of
            the whole machine state must match the player's every 600 frames and the final scores must agree
  late      (with --late-seconds) a viewer joins the same match late, catches up, then follows it live
  desync    a viewer replays the stream with the inputs of a frame range altered and must report a desync
  pacing    alternating runs without and with broadcast, unthrottled: per-frame wall time (p50, p99, max,
            frames over budget), process CPU time, peak memory and bytes written

    python tools/broadcast/guard.py --engine dist/teste --roms D:/ShmupXClient/roms --games dariusg ket sonicwi2
"""
from __future__ import annotations

import argparse
import ctypes
import json
import os
import re
import shutil
import statistics
import subprocess
import sys
import time
import zlib
from dataclasses import dataclass, field
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import stream  # noqa: E402

P99_TOLERANCE_MS = 0.05


@dataclass
class RunResult:
    name: str
    returncode: int
    log: Path
    seconds: float
    cpu_seconds: float = 0.0
    peak_memory_mb: float = 0.0
    written_mb: float = 0.0
    events: list[dict] = field(default_factory=list)


def process_stats(proc: subprocess.Popen, result: RunResult) -> None:
    """CPU time, peak working set and bytes written of a finished process (Windows only)."""
    if os.name != "nt":
        return
    handle = int(proc._handle)  # type: ignore[attr-defined]
    kernel32 = ctypes.windll.kernel32
    creation, exit_, kernel, user = (ctypes.c_ulonglong() for _ in range(4))
    if kernel32.GetProcessTimes(handle, ctypes.byref(creation), ctypes.byref(exit_), ctypes.byref(kernel), ctypes.byref(user)):
        result.cpu_seconds = (kernel.value + user.value) / 1e7

    class MemoryCounters(ctypes.Structure):
        _fields_ = [("cb", ctypes.c_ulong), ("PageFaultCount", ctypes.c_ulong)] + [
            (name, ctypes.c_size_t) for name in ("PeakWorkingSetSize", "WorkingSetSize", "QuotaPeakPagedPoolUsage",
                                                 "QuotaPagedPoolUsage", "QuotaPeakNonPagedPoolUsage",
                                                 "QuotaNonPagedPoolUsage", "PagefileUsage", "PeakPagefileUsage")]

    counters = MemoryCounters()
    counters.cb = ctypes.sizeof(MemoryCounters)
    if ctypes.windll.psapi.GetProcessMemoryInfo(handle, ctypes.byref(counters), counters.cb):
        result.peak_memory_mb = counters.PeakWorkingSetSize / 2**20

    class IoCounters(ctypes.Structure):
        _fields_ = [(name, ctypes.c_ulonglong) for name in ("ReadOperationCount", "WriteOperationCount", "OtherOperationCount",
                                                            "ReadTransferCount", "WriteTransferCount", "OtherTransferCount")]

    io_counters = IoCounters()
    if kernel32.GetProcessIoCounters(handle, ctypes.byref(io_counters)):
        result.written_mb = io_counters.WriteTransferCount / 2**20


def broadcast_events(log: Path) -> list[dict]:
    events = []
    for line in log.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith("SHMUPX_BROADCAST "):
            try:
                events.append(json.loads(line[len("SHMUPX_BROADCAST "):]))
            except json.JSONDecodeError:
                events.append({"event": "unparsable", "line": line})
    return events


class Guard:
    def __init__(self, args: argparse.Namespace):
        self.engine_dir = args.engine.resolve()
        self.exe = next(self.engine_dir.glob("shmupx-engine*.exe"), None) or next(self.engine_dir.glob("shmupx-engine*"))
        self.roms = str(args.roms.resolve())
        self.work = args.work.resolve()
        self.frames = args.frames
        self.perf_pairs = args.perf_pairs
        self.late_seconds = args.late_seconds
        self.failures: list[str] = []
        self.report: dict = {"engine": str(self.exe), "frames": self.frames, "games": {}}

    def fail(self, game: str, message: str) -> None:
        print(f"  FAIL {game}: {message}", flush=True)
        self.failures.append(f"{game}: {message}")

    def run_dir(self, game: str, name: str) -> Path:
        d = self.work / game / name
        shutil.rmtree(d, ignore_errors=True)
        d.mkdir(parents=True)
        return d

    def player(self, game: str, name: str, broadcast: bool, env_extra: dict[str, str]) -> tuple[subprocess.Popen, RunResult, Path]:
        """A scripted run from the ranked start state; it records a broadcast into <dir>/out when asked."""
        d = self.run_dir(game, name)
        states = d / "states" / game
        states.mkdir(parents=True)
        shutil.copy(self.engine_dir / "states" / game / "shmupx_ranked.sta", states / "shmupx_ranked.sta")
        args = [str(self.exe), game, "-rompath", self.roms, "-state_directory", str(d / "states"), "-state", "shmupx_ranked",
                "-cfg_directory", str(d / "cfg"), "-nvram_directory", str(d / "nvram"), "-snapshot_directory", str(d / "snap"),
                "-skip_gameinfo", "-autoboot_script", str(HERE / "play.lua"), "-plugin", "shmupx",
                "-video", "none", "-sound", "none", "-nothrottle", "-window"]
        if broadcast:
            (d / "out").mkdir()
            args += ["-shmupx_broadcast_out", str(d / "out")]
        env = dict(os.environ, FRAMES=str(self.frames), TIMES=str(d / "times.txt"), **env_extra)
        log = d / "engine.log"
        start = time.monotonic()
        proc = subprocess.Popen(args, cwd=self.engine_dir, env=env, stdout=open(log, "w"), stderr=subprocess.STDOUT)
        return proc, RunResult(name, -1, log, start), d

    def viewer(self, game: str, name: str, feed_args: list[str], source: Path) -> tuple[RunResult, Path]:
        d = self.run_dir(game, name)
        (d / "in").mkdir()
        feeder = subprocess.Popen([sys.executable, str(HERE / "feed.py"), str(source), str(d / "in" / "stream.bin"), *feed_args],
                                  stdout=open(d / "feed.log", "w"), stderr=subprocess.STDOUT)
        args = [str(self.exe), game, "-rompath", self.roms, "-shmupx_broadcast_in", str(d / "in"),
                "-cfg_directory", str(d / "cfg"), "-nvram_directory", str(d / "nvram"),
                "-skip_gameinfo", "-video", "none", "-sound", "none", "-window"]
        (d / "dump").mkdir()
        env = dict(os.environ, SHMUPX_BROADCAST_STATE_CRC="600", SHMUPX_BROADCAST_EXIT_AT_END="1",
                   SHMUPX_BROADCAST_STATE_DUMP=str(d / "dump"))
        log = d / "engine.log"
        start = time.monotonic()
        proc = subprocess.Popen(args, cwd=self.engine_dir, env=env, stdout=open(log, "w"), stderr=subprocess.STDOUT)
        timeout = self.frames / 60.0 * 3 + 600
        try:
            proc.wait(timeout=timeout)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
        feeder.wait()
        result = RunResult(name, proc.returncode, log, time.monotonic() - start)
        process_stats(proc, result)
        result.events = broadcast_events(log)
        return result, d

    @staticmethod
    def finish(proc: subprocess.Popen, result: RunResult) -> RunResult:
        proc.wait()
        result.returncode = proc.returncode
        result.seconds = time.monotonic() - result.seconds
        process_stats(proc, result)
        result.events = broadcast_events(result.log)
        return result

    # ------------------------------------------------------------------ equality

    def equality(self, game: str) -> dict:
        env = {"SAVE_EVERY": "600"}
        runs = [self.player(game, "plain1", False, env), self.player(game, "plain2", False, env), self.player(game, "broadcast", True, env)]
        results = [self.finish(p, r) for p, r, _ in runs]
        dirs = [d for _, _, d in runs]
        states = sorted(p.name for p in (dirs[0] / "states" / game).glob("f*.sta"))
        expected = self.frames // 600
        if len(states) < expected:
            self.fail(game, f"equality: only {len(states)} of {expected} states saved (see {results[0].log})")
        compared, noise, different = 0, 0, []
        for name in states:
            blobs = []
            for d in dirs:
                path = d / "states" / game / name
                if not path.exists():
                    self.fail(game, f"equality: {path} missing")
                    break
                blobs.append(zlib.decompress(path.read_bytes()[32:]))
            if len(blobs) != 3:
                continue
            a1, a2, b = blobs
            compared += 1
            if len({len(a1), len(a2), len(b)}) != 1:
                different.append(f"{name}: sizes {len(a1)} / {len(b)}")
                continue
            if a1 == b:
                noise += sum(x != y for x, y in zip(a1, a2)) if a1 != a2 else 0
                continue
            unstable = sum(1 for x, y in zip(a1, a2) if x != y)
            diff = sum(1 for x, y, z in zip(a1, a2, b) if x == y and x != z)
            noise += unstable
            if diff:
                different.append(f"{name}: {diff} bytes")
        if different:
            self.fail(game, "equality: broadcasting changed the emulation: " + ", ".join(different[:5]))
        recording = [e for e in results[2].events if e.get("event") == "recording"]
        if not recording:
            self.fail(game, f"equality: the broadcast run did not record (events {results[2].events})")
        out = {"states_compared": compared, "identical": compared - len(different), "unstable_bytes_between_plain_runs": noise}
        print(f"  equality: {out}", flush=True)
        return out

    # ------------------------------------------------------------------ replay, late join, desync

    def replay(self, game: str) -> dict:
        source_dump = self.work / game / "source_dump"
        shutil.rmtree(source_dump, ignore_errors=True)
        source_dump.mkdir(parents=True)
        proc, result, d = self.player(game, "source", True, {"SHMUPX_BROADCAST_STATE_CRC": "600",
                                                              "SHMUPX_BROADCAST_STATE_DUMP": str(source_dump)})
        player = self.finish(proc, result)
        source = d / "out" / "stream.bin"
        if not source.exists():
            self.fail(game, f"replay: no stream written ({player.events})")
            return {}
        header, records, data = stream.load(source)
        player_frames = stream.stream_frames(records)
        scores = [r.score for r in records if r.type == stream.RECORD_SCORE]
        out: dict = {"stream_frames": player_frames, "stream_bytes": len(data),
                     "bytes_per_frame": round(len(data) / max(player_frames, 1), 2), "final_score": scores[-1] if scores else 0}
        player_crcs = {e["frame"]: e["crc"] for e in player.events if e.get("event") == "state_crc"}

        def check_viewer(label: str, viewer: RunResult, viewer_dir: Path) -> None:
            crcs = {e["frame"]: e["crc"] for e in viewer.events if e.get("event") == "state_crc"}
            errors = [e for e in viewer.events if e.get("event") in ("error", "desync")]
            ended = [e for e in viewer.events if e.get("event") == "ended"]
            common = sorted(set(crcs) & set(player_crcs))
            mismatched = [f for f in common if crcs[f] != player_crcs[f]]
            out[label] = {"seconds": round(viewer.seconds, 1), "crc_checks": len(common), "crc_mismatches": len(mismatched),
                          "ended": bool(ended), "score": ended[0].get("score") if ended else None,
                          "events": sorted({e.get("event") for e in viewer.events})}
            if errors:
                self.fail(game, f"{label}: viewer reported {errors[0]}")
            if mismatched:
                diff = subprocess.run([sys.executable, str(HERE / "state_diff.py"), str(source_dump), str(viewer_dir / "dump"),
                                       "--frames", str(mismatched[0])], capture_output=True, text=True).stdout.strip()
                out[label]["first_difference"] = diff
                self.fail(game, f"{label}: machine state differs from the player's at frame {mismatched[0]}: {diff}")
            if not ended or str(ended[0].get("score")) != str(ended[0].get("player_score")):
                self.fail(game, f"{label}: viewer did not reach the player's final score ({ended})")
            if len(common) < max(1, len(player_crcs) // 2):
                self.fail(game, f"{label}: only {len(common)} state checks of {len(player_crcs)}")
            print(f"  {label}: {out[label]}", flush=True)

        viewer, viewer_dir = self.viewer(game, "viewer_from_start", ["--all"], source)
        check_viewer("viewer_from_start", viewer, viewer_dir)

        if self.late_seconds > 0:
            fps = 1e18 / header.frame_attoseconds
            join_at = max(0.0, player_frames / fps - self.late_seconds)
            late, late_dir = self.viewer(game, "viewer_late_join", ["--join-at", f"{join_at:.1f}", "--segment", "2", "--latency", "3"], source)
            check_viewer("viewer_late_join", late, late_dir)
            caught = [e for e in late.events if e.get("event") in ("catching_up", "live")]
            out["viewer_late_join"]["pacing"] = [(e["event"], e.get("frame")) for e in caught]

        altered = self.work / game / "altered.bin"
        first = player_frames // 3
        subprocess.run([sys.executable, str(HERE / "stream.py"), "alter", str(source), str(altered),
                        "--from-frame", str(first), "--to-frame", str(first + 1800)], check=True, stdout=subprocess.DEVNULL)
        desync, _ = self.viewer(game, "viewer_altered", ["--all"], altered)
        detected = [e for e in desync.events if e.get("event") == "desync"]
        out["altered_stream"] = {"desync_detected": bool(detected), "at_frame": detected[0].get("frame") if detected else None,
                                 "altered_from": first}
        if not detected:
            self.fail(game, f"desync: altered inputs from frame {first} were not detected ({desync.events[-3:]})")
        print(f"  altered: {out['altered_stream']}", flush=True)

        # the same stream marked as recorded with another plugin: it must play to the end, unchecked
        other = self.work / game / "other_plugin.bin"
        subprocess.run([sys.executable, str(HERE / "stream.py"), "alter", str(source), str(other), "--other-plugin",
                        "--from-frame", str(first), "--to-frame", str(first + 1800)], check=True, stdout=subprocess.DEVNULL)
        unchecked, _ = self.viewer(game, "viewer_other_plugin", ["--all"], other)
        seen = {e.get("event") for e in unchecked.events}
        out["other_plugin"] = {"score_check_off": "score_check_off" in seen, "ended": "ended" in seen,
                               "desync": "desync" in seen}
        if "score_check_off" not in seen or "ended" not in seen or "desync" in seen:
            self.fail(game, f"other plugin: the viewer must play to the end without a score check ({unchecked.events[-3:]})")
        print(f"  other plugin: {out['other_plugin']}", flush=True)
        return out

    # ------------------------------------------------------------------ pacing

    @staticmethod
    def frame_stats(times_path: Path, budget_ms: float) -> dict:
        values = sorted(float(x) / 1000.0 for x in times_path.read_text().split() if x)
        if not values:
            return {}
        def pct(p: float) -> float:
            return values[min(len(values) - 1, int(p / 100.0 * len(values)))]
        return {"frames": len(values), "mean_ms": round(statistics.fmean(values), 4), "p50_ms": round(pct(50), 4),
                "p99_ms": round(pct(99), 4), "max_ms": round(values[-1], 3), "over_budget": sum(v > budget_ms for v in values)}

    def pacing(self, game: str) -> dict:
        budget_ms = 1000.0 / 60.0
        header_source = self.work / game / "source" / "out" / "stream.bin"
        if header_source.exists():
            budget_ms = stream.parse_header(header_source.read_bytes()).frame_attoseconds / 1e15
        runs: dict[str, list[dict]] = {"plain": [], "broadcast": []}
        for pair in range(self.perf_pairs):
            order = [("plain", False), ("broadcast", True)] if pair % 2 == 0 else [("broadcast", True), ("plain", False)]
            for kind, broadcast in order:
                proc, result, d = self.player(game, f"pacing_{kind}{pair}", broadcast, {})
                result = self.finish(proc, result)
                stats = self.frame_stats(d / "times.txt", budget_ms)
                stats.update(cpu_s=round(result.cpu_seconds, 2), peak_mb=round(result.peak_memory_mb, 1),
                             written_mb=round(result.written_mb, 3), wall_s=round(result.seconds, 1))
                runs[kind].append(stats)
                print(f"  pacing {kind} #{pair}: {stats}", flush=True)
        summary: dict = {"budget_ms": round(budget_ms, 3), "runs": runs}
        if not runs["plain"] or not runs["broadcast"] or not all(runs["plain"]) or not all(runs["broadcast"]):
            self.fail(game, "pacing: missing frame times")
            return summary
        for key in ("mean_ms", "p50_ms", "p99_ms", "max_ms", "over_budget", "cpu_s", "peak_mb"):
            plain = statistics.median(r[key] for r in runs["plain"])
            broadcast = statistics.median(r[key] for r in runs["broadcast"])
            summary[key] = {"plain": plain, "broadcast": broadcast, "difference": round(broadcast - plain, 4)}
        # noise: how far apart runs of the same kind land on this machine
        noise_p99 = max(max(r["p99_ms"] for r in runs[k]) - min(r["p99_ms"] for r in runs[k]) for k in runs)
        noise_mean = max(max(r["mean_ms"] for r in runs[k]) - min(r["mean_ms"] for r in runs[k]) for k in runs)
        summary["noise"] = {"p99_ms": round(noise_p99, 4), "mean_ms": round(noise_mean, 4)}
        if summary["p99_ms"]["difference"] > max(P99_TOLERANCE_MS, noise_p99):
            self.fail(game, f"pacing: p99 frame time worse by {summary['p99_ms']['difference']} ms (noise {noise_p99:.4f} ms)")
        if summary["mean_ms"]["difference"] > max(P99_TOLERANCE_MS, noise_mean):
            self.fail(game, f"pacing: mean frame time worse by {summary['mean_ms']['difference']} ms (noise {noise_mean:.4f} ms)")
        if summary["over_budget"]["difference"] > 0:
            self.fail(game, f"pacing: {summary['over_budget']['difference']} more frames over budget")
        print(f"  pacing summary: { {k: v for k, v in summary.items() if k != 'runs'} }", flush=True)
        return summary

    def run(self, games: list[str], parts: set[str]) -> int:
        for game in games:
            print(f"== {game}", flush=True)
            if not (self.engine_dir / "states" / game / "shmupx_ranked.sta").exists():
                self.fail(game, "no ranked start state in the engine package")
                continue
            entry = {}
            if "equality" in parts:
                entry["equality"] = self.equality(game)
            if "replay" in parts:
                entry["replay"] = self.replay(game)
            if "pacing" in parts:
                entry["pacing"] = self.pacing(game)
            self.report["games"][game] = entry
        self.report["failures"] = self.failures
        (self.work / "guard.json").write_text(json.dumps(self.report, indent=2))
        print(f"report: {self.work / 'guard.json'}")
        if self.failures:
            print("GUARD FAILED:\n  " + "\n  ".join(self.failures))
            return 1
        print("GUARD PASSED")
        return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--engine", type=Path, required=True, help="engine folder (shmupx-engine.exe, plugins, states)")
    parser.add_argument("--roms", type=Path, required=True)
    parser.add_argument("--work", type=Path, default=Path(os.environ.get("TMP", ".")) / "shmupx-broadcast-guard")
    parser.add_argument("--games", nargs="+", required=True)
    parser.add_argument("--frames", type=int, default=36000, help="frames per scripted run (36000 = 10 minutes)")
    parser.add_argument("--perf-pairs", type=int, default=3, help="pacing runs of each kind")
    parser.add_argument("--late-seconds", type=float, default=0, help="late joiner follows the last N seconds live (0 = skip)")
    parser.add_argument("--parts", default="equality,replay,pacing")
    args = parser.parse_args()
    return Guard(args).run(args.games, set(args.parts.split(",")))


if __name__ == "__main__":
    sys.exit(main())
