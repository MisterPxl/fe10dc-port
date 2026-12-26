#!/usr/bin/env python3
"""Frame-time benchmark for map mods (e.g. round props): runs the port in fast forward without a
window (FE10_FAST + FE10_OFFSCREEN, so every frame is produced as fast as CPU + GPU allow), from
a battle save, and timestamps the port's FE10_TRACE_FRAMES lines ("aurora frame N", every 60
frames). Reports ms per frame over a window of frames where the map just sits on screen.

  frametime.py --nand ch2_4_late --mods hd-textures,sharp-font[,refined-props] \\
      [--from 4500 --to 10500] [--runs 3] [--bot SCRIPT]

Runs of several configurations alternate (--compare MODS_A MODS_B) so thermal or background
load hits both alike. Only the benchmark's own child process is ever stopped.
"""
import argparse
import os
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
TOP = os.path.dirname(REPO)
RESUME = "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"   # movie, title, Resume Chapter, slot


def run_once(a, mods, work):
    user = os.path.join(work, "user")
    nand = os.path.join(work, "nand")
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(os.path.join(user, "mods"))
    os.makedirs(nand)
    for m in filter(None, mods.split(",")):
        os.symlink(os.path.realpath(os.path.join(a.mods_from, m)), os.path.join(user, "mods", m))
    env = dict(os.environ)
    env.update({
        "FE10_NAND_TEMPLATE": os.path.join(a.saves, a.nand),
        "FE10_NAND_DIR": nand,
        "FE10_USER_DIR": user,
        "FE10_AUTOPRESS": RESUME,
        "FE10_FAST": "1",
        "FE10_OFFSCREEN": "1",
        "FE10_SND_OUT": "null",
        "FE10_TRACE_FRAMES": "1",
        "FE10_QUIT_FRAME": str(a.to + 120),
        "FE10_ASPECT": "stretch",
    })
    if a.bot:
        env["FE10_BOT"] = os.path.abspath(a.bot)
    stamps = {}
    pat = re.compile(rb"aurora frame (\d+)")
    p = subprocess.Popen([a.bin, a.files], env=env, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE,
                         cwd=work)
    t0 = time.time()
    try:
        for line in p.stderr:
            m = pat.search(line)
            if m:
                stamps[int(m.group(1))] = time.perf_counter()
            if time.time() - t0 > a.timeout:
                break
    finally:
        if p.poll() is None:          # only our own child
            p.terminate()
            try:
                p.wait(5)
            except subprocess.TimeoutExpired:
                p.kill()
                p.wait()
    fr = sorted(f for f in stamps if a.frm <= f <= a.to)
    if len(fr) < 2:
        return None
    ms = (stamps[fr[-1]] - stamps[fr[0]]) * 1000.0 / (fr[-1] - fr[0])
    # per 60-frame block, for the worst block
    blocks = [(stamps[f2] - stamps[f1]) * 1000.0 / (f2 - f1) for f1, f2 in zip(fr, fr[1:])]
    return ms, max(blocks)


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--bin", default=os.path.join(REPO, "build", "port-gfx", "fe10_host"))
    ap.add_argument("--files", default=os.path.join(TOP, "fe10-decomp", "orig", "RFEE01", "files"))
    ap.add_argument("--saves", default=os.path.join(TOP, "private", "saves"))
    ap.add_argument("--mods-from", default=os.path.expanduser("~/Library/Application Support/fe10_host/mods"))
    ap.add_argument("--nand", required=True)
    ap.add_argument("--bot", default="")
    ap.add_argument("--compare", nargs="+", required=True, metavar="MODS", help="mod lists to compare")
    ap.add_argument("--from", dest="frm", type=int, default=4500)
    ap.add_argument("--to", type=int, default=10500)
    ap.add_argument("--runs", type=int, default=3)
    ap.add_argument("--timeout", type=float, default=600)
    a = ap.parse_args(argv)
    work = tempfile.mkdtemp(prefix="fe10_ft_")
    res = {m: [] for m in a.compare}
    for r in range(a.runs):
        for m in a.compare:
            v = run_once(a, m, work)
            res[m].append(v)
            print("run %d %-45s %s" % (r + 1, m or "(no mods)",
                                       "%.3f ms/frame (worst 60-frame block %.3f)" % v if v else "no data"),
                  flush=True)
    shutil.rmtree(work, ignore_errors=True)
    print("summary (%d runs each, frames %d..%d, fast forward, offscreen 2560x1660):" % (a.runs, a.frm, a.to))
    for m, vs in res.items():
        vs = [v for v in vs if v]
        if vs:
            best = min(v[0] for v in vs)    # least disturbed by other load on the machine
            print("  %-45s best %.3f ms/frame (%.0f fps uncapped), median %.3f, worst block %.3f ms" % (
                m or "(no mods)", best, 1000.0 / best, statistics.median(v[0] for v in vs),
                max(v[1] for v in vs)))


if __name__ == "__main__":
    main(sys.argv[1:])
