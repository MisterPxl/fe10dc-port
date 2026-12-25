#!/usr/bin/env python3
"""Build the "battle-models" mod (map animations for "Battle models on the map") in one go.

Started by the mod menu (Mods > Generate / Regenerate Battle Models, port/rvl-extra/modtools.cpp)
and usable by hand:

  build_battle_models.py --files DISC_FILES --mods MODS_DIR [--jobs N] [--status FILE]

Writes MODS_DIR/battle-models/{mod.ini, motions/} in the approved final state of the review
(tools/port/bmreview/README.md "Final state"): every folder from battle_retarget.py, then the
Black Knight (armor_2hi, battle_retarget_bk.py with BM_RARM_DOWN=0.5, weapon ^1.9) and Sanaki
(battle_retarget_r1.py) generated separately and merged over it. The work runs in N parallel
parts (default: CPU count - 1), about 5 minutes on 10 cores, an hour on one.

The new motions are built next to the old ones and swapped in at the end; the previous motions
folder is kept as motions.bak_regen (one generation back). Progress lines go to --status
("progress DONE TOTAL", then "done" or "error TEXT") for the menu. Pure Python, no packages.
Game data: never commit the output.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mod_versions  # noqa: E402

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


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--files", required=True, help="the disc's files/ folder")
    ap.add_argument("--mods", required=True, help="mods folder (gets battle-models/)")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument("--status", help="status file for the game's menu")
    ap.add_argument("--only", help="tests: only these map models (comma list)")
    ap.add_argument("--remove-files", action="store_true",
                    help="the game wrote --files out of a disc image for this run: remove it at the end")
    a = ap.parse_args()
    st = a.status
    procs = []
    try:
        if not os.path.isdir(os.path.join(a.files, "ymu")) or not os.path.isdir(os.path.join(a.files, "zu")):
            raise RuntimeError("%s is not Radiant Dawn's files/ folder" % a.files)
        status(st, "progress 0 1")
        import battle_retarget  # noqa: E402  (slow import: the tool's tables)
        keys = sorted({k.split("~")[0] for k in battle_retarget.build_mapping(a.files)})
        if a.only:
            keys = [k for k in keys if k in a.only.split(",")]
        main_keys = [k for k in keys if k not in SPECIAL]
        specials = [k for k in SPECIAL if k in keys]
        mod = os.path.join(a.mods, "battle-models")
        work = os.path.join(a.mods, ".battle-models.building")
        shutil.rmtree(work, ignore_errors=True)
        os.makedirs(work)
        jobs = max(1, a.jobs)
        total = len(main_keys) + len(specials)

        def weight(k):   # the time a model takes goes about with the size of its map model
            try:
                return max(1, os.path.getsize(os.path.join(a.files, "ymu", k, "pack.cmp")))
            except OSError:
                return 1

        # a free core takes the biggest models left: at first many at a time (each process needs a
        # second to start), fewer towards the end, so that all cores end at about the same time
        weights = {k: weight(k) for k in main_keys}
        todo = sorted(main_keys, key=lambda k: (-weights[k], k))
        waiting = list(specials)

        def start(name, tool, lst, env):
            out = os.path.join(work, name)
            log = open(os.path.join(work, name + ".log"), "w", encoding="utf-8")
            e = dict(os.environ, **env)
            e["PYTHONIOENCODING"] = "utf-8"
            cmd = [sys.executable, "-B", os.path.join(HERE, tool), out, "--files", a.files, "--only", ",".join(lst)]
            procs.append((name, subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT, env=e), log, out))

        def start_next():
            if waiting:
                k = waiting.pop(0)
                start("special_" + k, SPECIAL[k][0], [k], SPECIAL[k][1])
                return
            share = sum(weights[k] for k in todo) / (2 * jobs)
            lst = [todo.pop(0)]
            while todo and sum(weights[k] for k in lst) + weights[todo[0]] <= share:
                lst.append(todo.pop(0))
            start("part%d" % len(procs), "battle_retarget.py", lst, {})

        # progress: finished model folders (a folder appears when its first motion is written;
        # count only the ones of finished parts plus the folders of running parts minus one)
        while True:
            running = [p for p in procs if p[1].poll() is None]
            failed = any(p[1].returncode for p in procs)
            while (waiting or todo) and len(running) < jobs and not failed:
                start_next()
                running.append(procs[-1])
            done = 0
            for name, p, _, out in procs:
                n = len([d for d in os.listdir(out) if os.path.isdir(os.path.join(out, d))]) if os.path.isdir(out) else 0
                done += n if p.poll() is not None else max(0, n - 1)
            status(st, "progress %d %d" % (min(done, total), total))
            if not running:
                break
            time.sleep(0.5)
        for name, p, log, out in procs:
            log.close()
            if p.returncode != 0:
                raise RuntimeError("%s failed (exit %d), see %s.log" % (name, p.returncode, os.path.join(work, name)))
        # merge: main parts first, the special folders over them (a main part can produce one too)
        motions = os.path.join(work, "motions")
        os.makedirs(motions)
        lines = {}
        for name, _, _, out in sorted(procs, key=lambda p: p[0].startswith("special_")):
            special = name.startswith("special_")
            ut = os.path.join(out, "units.txt")
            if os.path.exists(ut):
                for ln in open(ut, encoding="utf-8"):
                    ln = ln.rstrip("\n")
                    if not ln or ln.startswith("#"):
                        continue
                    key = ln.split("=", 1)[0]
                    if key in SPECIAL and not special:
                        continue
                    if key == "armor_2hi" and special and BK_WEAPON not in ln:
                        # the Black Knight tool leaves out the review size (main tool REVIEW) and
                        # the weapon scale: armor_2hi=black:ja*1.98^1.9 as approved
                        size = battle_retarget.REVIEW.get("armor_2hi", {}).get("size", 1.0)
                        ln = re.sub(r"^(armor_2hi=[^;]*?\*)([0-9.]+)",
                                    lambda m: "%s%.2f%s" % (m.group(1), float(m.group(2)) * size, BK_WEAPON), ln, count=1)
                    lines[key] = ln
            for d in sorted(os.listdir(out)):
                src = os.path.join(out, d)
                if not os.path.isdir(src):
                    continue
                dst = os.path.join(motions, d)
                if os.path.exists(dst):
                    if not special:
                        continue
                    shutil.rmtree(dst)
                os.replace(src, dst)
        with open(os.path.join(motions, "units.txt"), "w", encoding="utf-8", newline="\n") as f:
            f.write("# generated by tools/mods/build_battle_models.py\n")
            for ln in sorted(lines.values()):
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
            if p[1].poll() is None:
                p[1].kill()
        status(st, "error %s" % str(e).replace("\n", " "))
        return 1
    finally:
        # only the folder the game makes for this, whatever is passed
        if a.remove_files and os.path.basename(os.path.normpath(a.files)) == "battle-models-disc":
            for p in procs:
                p[1].wait()
            shutil.rmtree(a.files, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
