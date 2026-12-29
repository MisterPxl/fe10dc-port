#!/usr/bin/env python3
"""Build the "battle-models" mod (map animations for "Battle models on the map") in one go.

Started by the mod menu (Mods > Generate / Regenerate Battle Models, port/rvl-extra/modtools.cpp)
and usable by hand:

  build_battle_models.py --files DISC_FILES --mods MODS_DIR [--jobs N] [--status FILE]

Writes MODS_DIR/battle-models/{mod.ini, motions/} in the approved final state of the review
(tools/port/bmreview/README.md "Final state"): every folder from battle_retarget.py, then the
Black Knight (armor_2hi, battle_retarget_bk.py with BM_RARM_DOWN=0.5, weapon ^1.9) and Sanaki
(battle_retarget_r1.py) with the tools of their review round. N workers (default: one per CPU) take
one model after the other, the biggest first: its motions, then standing and running like in battle
(battle_stances.py), then the attacks (battle_attacks.py).

The new motions are built next to the old ones and swapped in at the end; the previous motions
folder is kept as motions.bak_regen (one generation back). Progress lines go to --status
("progress DONE TOTAL", then "done" or "error TEXT") for the menu. Pure Python, no packages.
Game data: never commit the output.
"""
import argparse
import gc
import json
import os
import re
import shutil
import subprocess
import sys
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')   # (see build_all.py)
sys.path.insert(0, HERE)
import battle_attacks  # noqa: E402
import battle_stances  # noqa: E402
import mod_versions  # noqa: E402
from fullspeed import full_speed  # noqa: E402  (tools/formats)

SPECIAL = {
    # folder: (tool, extra environment)
    "armor_2hi": ("battle_retarget_bk.py", {"BM_RARM_DOWN": "0.5"}),
    "sanaki": ("battle_retarget_r1.py", {}),
}
BK_WEAPON = "^1.9"   # Black Knight: weapon scale added to the tool's armor_2hi line

MOD_INI = """[mod]
name = Battle Models: Map Animations
description = Poses and animations of the map models, carried over to the battle models (setting Graphics > Battle models on the map). Built with tools/mods/build_battle_models.py.
"""


def status(path, text):
    print(text, flush=True)
    if not path:
        return
    tmp = path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        f.write(text + "\n")
    # Windows: a file that is open (build_all.py and the game read it) cannot be replaced. A line
    # of progress may be missing, the result not
    for k in range(5 if text.startswith("progress ") else 100):
        try:
            os.replace(tmp, path)
            return
        except PermissionError:
            time.sleep(0.05)
    if not text.startswith("progress "):
        raise PermissionError("cannot write %s" % path)


def base(key):
    """the map model's folder of a units.txt key ("<folder>~...": a named unit in a shared folder)"""
    return key.split("~")[0]


def one_model(a, k, todo):
    """everything for map model k into <a.worker>/<k>/ (units.txt and a folder per key)"""
    import battle_retarget
    out = os.path.join(a.worker, k)
    args = [out, "--files", a.files, "--only", k]
    if k in SPECIAL:
        tool, env = SPECIAL[k]
        os.environ.update(env)   # (read by that tool alone)
        __import__(tool[:-3]).main(args)
    else:
        battle_retarget.main(args, {q: v for q, v in todo.items() if base(q) == k})
    ut = os.path.join(out, "units.txt")
    lines = []
    with open(ut, encoding="utf-8") as f:
        for ln in f:
            ln = ln.rstrip("\n")
            if not ln or ln.startswith("#"):
                continue
            if ln.split("=", 1)[0] == "armor_2hi" and BK_WEAPON not in ln:
                # the Black Knight tool leaves out the review size (main tool REVIEW) and
                # the weapon scale: armor_2hi=black:ja*1.98^1.9 as approved
                size = battle_retarget.REVIEW.get("armor_2hi", {}).get("size", 1.0)
                ln = re.sub(r"^(armor_2hi=[^;]*?\*)([0-9.]+)",
                            lambda m: "%s%.2f%s" % (m.group(1), float(m.group(2)) * size, BK_WEAPON), ln, count=1)
            lines.append(ln)
    with open(ut, "w", encoding="utf-8", newline="\n") as f:
        f.writelines(ln + "\n" for ln in lines)
    # standing and running like in battle, where the review chose it, and then the attacks
    for tool, keys in ((battle_stances, set(battle_stances.STANCES) | set(battle_stances.HAIR)), (battle_attacks, battle_attacks.ATTACKS)):
        lst = sorted(q for q in (ln.split("=", 1)[0] for ln in lines) if q in keys)
        if lst:
            tool.main([out, "--files", a.files, "--only", ",".join(lst)])


def worker(a):
    """one of the N processes: map models by name on stdin, "ok" for each on stdout, the rest to stderr (its log)"""
    answer, sys.stdout = sys.stdout, sys.stderr
    full_speed()
    try:
        if os.name == "nt":
            import ctypes
            ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x4000)   # BELOW_NORMAL
        else:
            os.nice(5)   # the game and the short steps of build_all.py go first
    except (OSError, AttributeError):
        pass
    with open(os.path.join(a.worker, "mapping.json"), encoding="utf-8") as f:
        todo = json.load(f)
    gc.disable()   # millions of small lists and hardly any circles: looking for those takes longer than the work
    for ln in sys.stdin:
        one_model(a, ln.strip(), todo)
        gc.collect()
        sys.stdout.flush()
        print("ok", file=answer, flush=True)
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--files", required=True, help="the disc's files/ folder")
    ap.add_argument("--mods", help="mods folder (gets battle-models/)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 1)
    ap.add_argument("--status", help="status file for the game's menu")
    ap.add_argument("--only", help="tests: only these map models (comma list)")
    ap.add_argument("--remove-files", action="store_true",
                    help="the game wrote --files out of a disc image for this run: remove it at the end")
    ap.add_argument("--worker", help=argparse.SUPPRESS)   # (work folder) started by this script itself
    a = ap.parse_args()
    if a.worker:
        return worker(a)
    if not a.mods:
        ap.error("--mods is missing")
    st = a.status
    procs = []
    try:
        if not os.path.isdir(os.path.join(a.files, "ymu")) or not os.path.isdir(os.path.join(a.files, "zu")):
            raise RuntimeError("%s is not Radiant Dawn's files/ folder" % a.files)
        status(st, "progress 0 1")
        import battle_retarget  # noqa: E402  (slow import: the tool's tables)
        mapping = battle_retarget.build_mapping(a.files)
        keys = sorted({base(k) for k in mapping})
        if a.only:
            keys = [k for k in keys if k in a.only.split(",")]
        mod = os.path.join(a.mods, "battle-models")
        work = os.path.join(a.mods, ".battle-models.building")
        shutil.rmtree(work, ignore_errors=True)
        os.makedirs(work)
        with open(os.path.join(work, "mapping.json"), "w", encoding="utf-8") as f:
            json.dump(mapping, f)

        slow = {base(q) for q in battle_attacks.ATTACKS}

        def weight(k):   # the time a model takes goes about with the size of its map model, and the battle attacks cost extra
            try:
                n = os.path.getsize(os.path.join(a.files, "ymu", k, "pack.cmp")) * sum(base(q) == k for q in mapping)
            except OSError:
                n = 1
            return n + (100000 if k in slow else 0)

        todo = sorted(keys, key=lambda k: (-weight(k), k))
        done, errors, lock = [], [], threading.Lock()

        def feed(p, log):
            """gives worker p one model after the other"""
            try:
                while True:
                    with lock:
                        if not todo or errors:
                            break
                        k = todo.pop(0)
                    p.stdin.write(k + "\n")
                    p.stdin.flush()
                    if p.stdout.readline().strip() != "ok":
                        raise RuntimeError("%s failed (exit %s), see %s" % (k, p.wait(), log))
                    with lock:
                        done.append(k)
                p.stdin.close()
                p.wait()
            except Exception as e:  # noqa: BLE001
                with lock:
                    errors.append(e)

        threads = []
        for n in range(max(1, min(a.jobs, len(todo)))):
            log = os.path.join(work, "worker%d.log" % n)
            flags = ["-X", "pycache_prefix=" + sys.pycache_prefix] if sys.pycache_prefix else ["-B"]
            with open(log, "w", encoding="utf-8") as f:
                p = subprocess.Popen([sys.executable, "-X", "utf8"] + flags + [os.path.abspath(__file__), "--files", a.files, "--worker", work],
                                     stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=f, encoding="utf-8")
            procs.append(p)
            threads.append(threading.Thread(target=feed, args=(p, log), daemon=True))
        for t in threads:
            t.start()
        shown = None
        while any(t.is_alive() for t in threads):
            if len(done) != shown:
                shown = len(done)
                status(st, "progress %d %d" % (shown, len(keys)))
            threads[0].join(0.2) if threads[0].is_alive() else time.sleep(0.2)
        if errors:
            raise errors[0]
        # together: every model's folders and its lines of units.txt
        motions = os.path.join(work, "motions")
        os.makedirs(motions)
        lines = []
        for k in keys:
            out = os.path.join(work, k)
            with open(os.path.join(out, "units.txt"), encoding="utf-8") as f:
                lines += f.read().splitlines()
            for d in os.listdir(out):
                if os.path.isdir(os.path.join(out, d)):
                    os.replace(os.path.join(out, d), os.path.join(motions, d))
        with open(os.path.join(motions, "units.txt"), "w", encoding="utf-8", newline="\n") as f:
            f.write("# generated by tools/mods/build_battle_models.py\n")
            for ln in sorted(lines):
                f.write(ln + "\n")
        n = len([d for d in os.listdir(motions) if os.path.isdir(os.path.join(motions, d))])
        if n == 0:
            raise RuntimeError("no models were generated (see the logs in %s)" % work)
        # swap in: battle-models/motions -> motions.bak_regen, new motions in
        os.makedirs(mod, exist_ok=True)
        cur = os.path.join(mod, "motions")
        bak = os.path.join(mod, "motions.bak_regen")
        if os.path.isdir(cur):
            shutil.rmtree(bak, ignore_errors=True)
            os.replace(cur, bak)
        os.replace(motions, cur)
        with open(os.path.join(mod, "mod.ini"), "w", encoding="utf-8", newline="\n") as f:
            f.write(MOD_INI)
        if not a.only:
            mod_versions.stamp(mod)
        shutil.rmtree(work, ignore_errors=True)
        status(st, "done %d" % n)
        return 0
    except Exception as e:  # noqa: BLE001
        for p in procs:   # no worker goes on after a failure
            if p.poll() is None:
                p.kill()
        status(st, "error %s" % str(e).replace("\n", " "))
        return 1
    finally:
        # only the folder the game makes for this, whatever is passed
        if a.remove_files and os.path.basename(os.path.normpath(a.files)) == "battle-models-disc":
            for p in procs:
                p.wait()
            shutil.rmtree(a.files, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
