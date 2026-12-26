"""Compare packaged cold, seeded and warm startup on the same GPU."""

import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess


SEED_NAME = "initial_pipeline_cache.db"
TRACE = re.compile(r"^fe10-pipelines: frame=(\d+) ms=(\d+) queued=(\d+) created=(\d+)$", re.M)


def package(path: Path) -> tuple[Path, Path]:
    path = path.resolve()
    if path.suffix == ".app":
        return path / "Contents/MacOS/fe10_host", path / "Contents/Resources" / SEED_NAME
    return path / "fe10_host.exe", path / SEED_NAME


def measure(exe: Path, profile: Path, log: Path, args: argparse.Namespace, *, seeded: bool):
    # Keep ambient game settings, automation and cache overrides out of the samples.
    env = {key: value for key, value in os.environ.items() if not key.upper().startswith("FE10_")}
    profile.mkdir(exist_ok=True)
    env.update(FE10_USER_DIR=str(profile), FE10_NAND_DIR=str(profile / "nand"),
               FE10_DISC=str(args.disc), FE10_OFFSCREEN="640x480", FE10_FAST="1", FE10_SND_OUT="null",
               FE10_TRACE_PIPELINES="1", FE10_CLOSE_FRAME=str(args.frame + 1))
    if args.bot:
        env["FE10_BOT"] = str(args.bot)
    with log.open("wb") as stream:
        result = subprocess.run([str(exe)], cwd=exe.parent, env=env, stdout=stream,
                                stderr=subprocess.STDOUT, timeout=180)
    output = log.read_text(encoding="utf-8", errors="replace")
    samples = {int(frame): (int(ms), int(queued), int(created))
               for frame, ms, queued, created in TRACE.findall(output)}
    if result.returncode or "fe10: window closed" not in output or not {0, args.frame} <= samples.keys():
        raise ValueError(f"run did not complete through frame {args.frame}; see {log}")
    apis = re.findall(r"^  API: (\w+)$", output, re.M)
    if not apis or apis[-1] != args.backend:
        raise ValueError(f"expected {args.backend}, got {apis[-1] if apis else 'no adapter'}; see {log}")
    merged = re.search(r"Seeded pipeline cache from .* \(([1-9]\d*) rows merged, 0 rows skipped\)", output)
    if seeded and not merged:
        raise ValueError(f"bundled descriptors could not all be merged; see {log}")
    if not (profile / "cache/pipeline_cache.db").is_file():
        raise ValueError(f"pipeline database missing from the test profile; see {log}")
    return samples[0], samples[args.frame]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("cold", type=Path, help="unseeded .app or Windows distribution folder")
    parser.add_argument("seeded", type=Path, help="seeded package of the same build")
    parser.add_argument("disc", type=Path, help="extracted RFEE01 tree containing sys/ and files/")
    parser.add_argument("out", type=Path, help="new directory for scratch profiles and logs")
    parser.add_argument("--backend", required=True, choices=("D3D12", "Metal"))
    parser.add_argument("--frame", type=int, default=6600, help="sample frame, a positive multiple of 300")
    parser.add_argument("--bot", type=Path, help="optional FE10_BOT script used in all three runs")
    args = parser.parse_args()
    args.disc = args.disc.resolve()
    if args.bot:
        args.bot = args.bot.resolve()
    if args.frame < 300 or args.frame % 300:
        parser.error("--frame must be a positive multiple of 300")
    if not (args.disc / "sys/main.dol").is_file() or not (args.disc / "files").is_dir():
        parser.error("disc must be an extracted RFEE01 tree")
    if args.bot and not args.bot.is_file():
        parser.error("bot script does not exist")
    cold, cold_seed = package(args.cold)
    seeded, seed = package(args.seeded)
    if not cold.is_file() or not seeded.is_file() or cold_seed.exists() or not seed.is_file():
        parser.error(f"provide packages with executables and {SEED_NAME} in only the seeded package")
    out = args.out.resolve()
    try:
        out.mkdir(parents=True)
        print(f"Cache   Init (ms, queued, created)   Frame {args.frame} (ms, queued, created)", flush=True)
        for case, exe in (("cold", cold), ("seeded", seeded), ("warm", cold)):
            profile = out / case
            if case == "warm":
                # The cold process has exited. Preserve committed WAL data and let SQLite rebuild its index.
                shutil.copytree(out / "cold/cache", profile / "cache", ignore=shutil.ignore_patterns("*-shm"))
            log = out / f"{case}.log"
            init, frame = measure(exe, profile, log, args, seeded=case == "seeded")
            if case != "cold" and init[1:] == (0, 0):
                raise ValueError(f"no cached pipelines scheduled by initialization; see {log}")
            print(f"{case:6}  {str(init):<26}   {frame}", flush=True)
    except (OSError, ValueError, subprocess.TimeoutExpired) as error:
        parser.exit(1, f"{error}\nLogs and profiles directory: {out}\n")


if __name__ == "__main__":
    main()
