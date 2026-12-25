#!/usr/bin/env python3
"""The in-app mod builder ("Mods from your disc", docs/port/RELEASE.md): makes the mods that come
from the player's own game files, into the player's mods folder. Run by the app with the Python
it bundles (port/rvl-extra/modbuild.cpp); also usable by hand. tools/macos/make_mods.sh does the
same from a checkout.

    build_all.py --files FILES --mods MODSDIR [--only font,icons,props,models,movies]
                 [--latin FONT[,BOLD]] [--jp FONT] [--glyphs DIR] [--hd DIR] [--work DIR]
                 [--movies FOLDER] [--ffmpeg PROGRAM]

FILES    the files/ folder of the extracted disc the game uses
MODSDIR  the mods folder; each mod is written to a folder next to its final one and moved in
         place when it is complete, so a cancelled build leaves the old mod as it was. Its mod.ini
         gets the version from mod_versions.tsv
font     sharp-font: the game fonts redrawn at 4x with --latin / --jp (macOS default: Palatino
         and Hiragino Sans; elsewhere fonts the package ships, modbuilder/fonts); the Ancient
         Language script is traced from the game's own glyphs at 8x (font_trace.py)
icons    button-icons: Xbox / PlayStation / Switch glyphs (Kenney Input Prompts, CC0; --glyphs
         is the Kenney folder, with .svg or the pre-rendered .png next to each .svg)
props    refined-props: round barrels, wheels and columns on the maps (up to 8 cores)
models   battle-models: the map animations for "Battle models on the map" (uses every core but one: about a minute on 16 cores, 14 CPU minutes)
movies   hd-movies: the long movies from the Blu-ray files in --movies (hd_movies.py); not a build
         from the disc, so only on request. Movies already there are kept

Progress for the app on stdout, one line each:
    STEP <id> <title>            a step starts
    PROGRESS <id> <done> <total>
    NOTE <id> <text>             what the step is doing, for the player
    OK <id> | FAIL <id> <message>
    DONE <ok count> <fail count>

The scripts run with -E -s (not -I: -I drops the script's own folder from sys.path, and the
builder scripts import their siblings).
"""
import argparse
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time

import mod_versions

HERE = os.path.dirname(os.path.abspath(__file__))
PY = sys.executable
STEPS = {
    'font': ('sharp-font', 'Sharp font'),
    'icons': ('button-icons', 'Controller button icons'),
    'props': ('refined-props', 'Rounder map props'),
    'models': ('battle-models', 'Battle models on the map'),
    'movies': ('hd-movies', 'HD movies'),
}
FONT_DEFAULTS = {
    'darwin': ('/System/Library/Fonts/Palatino.ttc', '/System/Library/Fonts/Palatino.ttc#2',
               '/System/Library/Fonts/ヒラギノ角ゴシック W3.ttc'),
}
FONT_FILES = ('alpha', 'alpha_w', 'bigkana', 'bigkana_w', 'ruby', 'system', 'system_w', 'talk', 'talk_w')


def say(*a):
    print(*a, flush=True)


def run(argv):
    """a builder script: its PROGRESS lines go to the app, the rest to stderr (the app's log)"""
    # its own process group, so that a cancelled build stops its worker processes too (Windows:
    # the app's job object does that)
    p = subprocess.Popen([PY, '-B', '-E', '-s', '-X', 'utf8'] + argv, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, encoding='utf-8', errors='replace',
                         start_new_session=os.name != 'nt')
    last = ''
    try:
        for line in p.stdout:
            if line.startswith(('PROGRESS ', 'NOTE ')):
                say(line.rstrip())
                continue
            sys.stderr.write(line)
            last = line.strip() or last
        p.wait()
    except BaseException:
        if os.name != 'nt':
            os.killpg(p.pid, signal.SIGKILL)
        else:
            p.kill()
        p.wait()
        raise
    if p.returncode:
        raise RuntimeError('%s: %s' % (os.path.basename(argv[0]), (last or 'exit %d' % p.returncode)[:200]))


def stopped(*_):
    """the app's Cancel or its end (SIGTERM): leave through the finally blocks, which clean up"""
    signal.signal(signal.SIGTERM, signal.SIG_IGN)
    sys.exit(143)


def build_font(files, out, a):
    d = FONT_DEFAULTS.get(sys.platform, (None, None, None))
    reg, bold = (a.latin.split(',', 1) + [None])[:2] if a.latin else (d[0], d[1])
    bold = bold or reg
    jp = a.jp or d[2]
    for f in (reg, bold, jp):
        if not f or not os.path.exists(f.split('#')[0]):
            raise RuntimeError('no vector fonts for the sharp font (--latin / --jp)')
    fb = os.path.join(HERE, 'font_build.py')
    jobs = [(var, font, f) for var, font in (('Regular', reg), ('Bold', bold)) for f in FONT_FILES]
    for k, (var, font, f) in enumerate(jobs):
        say('PROGRESS font %d %d' % (k, len(jobs) + 1))
        run([fb, os.path.join(files, 'Fonts', f + '.cms'), os.path.join(out, var), jp, '--latin', font])
    say('PROGRESS font %d %d' % (len(jobs), len(jobs) + 1))
    run([os.path.join(HERE, 'font_trace.py'), os.path.join(files, 'Fonts'), os.path.join(out, 'Regular'), os.path.join(out, 'Bold')])
    name = os.path.splitext(os.path.basename(reg.split('#')[0]))[0]
    for suffix in ('-regular', '_regular', ' regular', '-Regular', '_Regular', ' Regular'):
        if name.endswith(suffix):
            name = name[:-len(suffix)]
    if name.lower() in ('texgyrepagella', 'latin'):
        name = 'TeX Gyre Pagella'
    with open(os.path.join(out, 'mod.ini'), 'w', encoding='utf-8') as f:
        f.write('[mod]\nname = Sharp Font\ndescription = Game fonts redrawn at 4x (%s)\ndefault = on\n'
                'variants = Regular, Bold\nlabels = %s, %s Bold\n' % (name, name, name))


def build_icons(files, out, a, work):
    if not a.glyphs or not os.path.isdir(a.glyphs):
        raise RuntimeError('no button glyphs (--glyphs)')
    keys = os.path.join(work, 'texkeys_window.tsv')
    src = os.path.join(work, 'src')
    say('PROGRESS icons 0 3')
    run([os.path.join(HERE, 'texkeys.py'), '--files', files, keys, 'window/'])
    say('PROGRESS icons 1 3')
    run([os.path.join(HERE, 'extract_textures.py'), '--files', files, src, 'window/icon', 'window/ctrlinfo'])
    say('PROGRESS icons 2 3')
    run([os.path.join(HERE, 'button_icons', 'build_button_icons.py'), '--kenney', a.glyphs,
         '--keys', keys, '--src', src, '--out', out] + (['--hd', a.hd] if a.hd and os.path.isdir(a.hd) else []))


def build_props(files, out):
    say('PROGRESS props 0 1')
    run([os.path.join(HERE, 'refined_props.py'), files, out, '--progress'])


def build_models(files, mods, work):
    """build_battle_models.py writes <mods>/battle-models itself (keeps one generation back) and
    reports in a status file: polled here"""
    status = os.path.join(work, 'battle_models_status.txt')
    done = threading.Event()

    def poll():
        last = ''
        while not done.wait(1.0):
            try:
                with open(status, encoding='utf-8') as f:
                    t = f.read().strip()
            except OSError:
                continue
            if t != last and t.startswith('progress '):
                last = t
                say('PROGRESS models ' + t[9:])
    th = threading.Thread(target=poll, daemon=True)
    th.start()
    try:
        run([os.path.join(HERE, 'build_battle_models.py'), '--files', files, '--mods', mods, '--status', status])
    finally:
        done.set()
    with open(status, encoding='utf-8') as f:
        t = f.read().strip()
    if not t.startswith('done'):
        raise RuntimeError(t[6:] if t.startswith('error ') else 'the battle models were not built')


def build_movies(files, mods, a):
    if not a.movies:
        raise RuntimeError('no folder with the Blu-ray (--movies)')
    argv = [os.path.join(HERE, 'hd_movies.py'), '--files', files, '--mods', mods, '--src', a.movies]
    try:
        run(argv + (['--ffmpeg', a.ffmpeg] if a.ffmpeg else []))
    except RuntimeError as e:
        raise RuntimeError(str(e).replace('hd_movies.py: ', '', 1))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--files', required=True)
    ap.add_argument('--mods', required=True)
    ap.add_argument('--only', default='font,icons,props,models')
    ap.add_argument('--latin')
    ap.add_argument('--jp')
    ap.add_argument('--glyphs')
    ap.add_argument('--hd', help='an HD pack folder (button cells pasted into its icon sheet)')
    ap.add_argument('--movies', help='a folder (or file) with the Blu-ray, for the step movies')
    ap.add_argument('--ffmpeg')
    ap.add_argument('--work')
    a = ap.parse_args()
    signal.signal(signal.SIGTERM, stopped)
    steps = [s for s in a.only.split(',') if s in STEPS]
    if not os.path.isdir(os.path.join(a.files, 'Fonts')) or not os.path.isdir(os.path.join(a.files, 'window')):
        say('FAIL disc %s is not the files/ folder of Radiant Dawn' % a.files)
        say('DONE 0 %d' % len(steps))
        return 1
    say('OK disc')
    os.makedirs(a.mods, exist_ok=True)
    work = a.work or tempfile.mkdtemp(prefix='fe10-modbuild-')
    os.makedirs(work, exist_ok=True)
    ok = fail = 0
    try:
        for s in steps:
            mod, title = STEPS[s]
            say('STEP %s %s' % (s, title))
            t0 = time.time()
            final = os.path.join(a.mods, mod)
            stage = os.path.join(a.mods, '.building')
            shutil.rmtree(stage, ignore_errors=True)
            out = os.path.join(stage, mod)
            os.makedirs(out)
            try:
                if s == 'models':
                    build_models(a.files, a.mods, work)
                elif s == 'movies':
                    build_movies(a.files, a.mods, a)
                else:
                    if s == 'font':
                        build_font(a.files, out, a)
                    elif s == 'icons':
                        build_icons(a.files, out, a, work)
                    else:
                        build_props(a.files, out)
                    mod_versions.stamp(out)
                    old = final + '.old'
                    shutil.rmtree(old, ignore_errors=True)
                    if os.path.lexists(final):
                        os.replace(final, old) if not os.path.islink(final) else os.unlink(final)
                    os.replace(out, final)
                    shutil.rmtree(old, ignore_errors=True)
                say('OK %s' % s)
                sys.stderr.write('%s: %.0f s\n' % (mod, time.time() - t0))
                ok += 1
            except Exception as e:  # noqa: BLE001
                say('FAIL %s %s' % (s, str(e).replace('\n', ' ')))
                fail += 1
            except BaseException:   # cancelled (stopped); Windows: modbuild.cpp removes it
                shutil.rmtree(os.path.join(a.mods, '.battle-models.building'), ignore_errors=True)
                raise
            finally:
                shutil.rmtree(stage, ignore_errors=True)
    finally:
        if not a.work:
            shutil.rmtree(work, ignore_errors=True)
    say('DONE %d %d' % (ok, fail))
    return 1 if fail else 0


if __name__ == '__main__':
    sys.exit(main())
