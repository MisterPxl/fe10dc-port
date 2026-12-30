#!/usr/bin/env python3
"""The in-app mod builder ("Mods from your disc", docs/port/RELEASE.md): makes the mods that come
from the player's own game files, into the player's mods folder. Run by the app with the Python
it bundles (port/rvl-extra/modbuild.cpp); also usable by hand. tools/macos/make_mods.sh does the
same from a checkout.

    build_all.py --files FILES --mods MODSDIR [--only font,icons,props,models,movies]
                 [--latin FONT] [--jp FONT] [--glyphs DIR] [--hd DIR] [--work DIR]
                 [--movies FOLDER] [--ffmpeg PROGRAM]

FILES    the files/ folder of the extracted disc the game uses
MODSDIR  the mods folder; each mod is written to a folder next to its final one and moved in
         place when it is complete, so a cancelled build leaves the old mod as it was. Its mod.ini
         gets the version from mod_versions.tsv
font     sharp-font: the game fonts redrawn at 8x with --latin / --jp (macOS default: Palatino
         and Hiragino Sans; elsewhere fonts the package ships, modbuilder/fonts); the Ancient
         Language script is traced from the game's own glyphs at 8x (font_trace.py)
icons    button-icons: Xbox / PlayStation / Switch glyphs (Kenney Input Prompts, CC0; --glyphs
         is the Kenney folder, with .svg or the pre-rendered .png next to each .svg)
props    refined-props: round barrels, wheels and columns on the maps (up to 8 cores)
models   battle-models: the map animations for "Battle models on the map" (uses every core)
movies   hd-movies: the long movies from the Blu-ray files in --movies (hd_movies.py); not a build
         from the disc, so only on request. Movies already there are kept

The steps run at the same time (the movies after them): models keeps every core busy, at a lower
priority, so that the other three are done long before it. Each builds in its own folder below
MODSDIR/.building.

Progress for the app on stdout, one line each (the steps' lines mixed):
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
from concurrent.futures import ThreadPoolExecutor, as_completed

# numpy's OpenBLAS sets memory aside for every core in every process (Windows, 24 threads: 0.7 GB each)
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')

import mod_versions  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
FORMATS = os.path.normpath(os.path.join(HERE, '..', 'formats'))
sys.path.insert(0, FORMATS)
import lz10  # noqa: E402
from fullspeed import full_speed  # noqa: E402

PY = sys.executable
STEPS = {
    'font': ('sharp-font', 'Sharp font'),
    'icons': ('button-icons', 'Controller button icons'),
    'props': ('refined-props', 'Rounder map props'),
    'models': ('battle-models', 'Battle models on the map'),
    'movies': ('hd-movies', 'HD movies'),
}
FONT_DEFAULTS = {
    'darwin': ('/System/Library/Fonts/Palatino.ttc',
               '/System/Library/Fonts/ヒラギノ角ゴシック W3.ttc'),
}
FONT_FILES = ('alpha', 'alpha_w', 'bigkana', 'bigkana_w', 'ruby', 'system', 'system_w', 'talk', 'talk_w')


LOCK = threading.RLock()  # RUNNING, STOP, whole output lines, moving a finished mod in place
RUNNING = set()           # the builder scripts at work
STOP = False              # cancelled: start and install nothing more


class Stopped(Exception):
    """the build was cancelled while this step ran"""


def say(*a):
    with LOCK:
        print(*a, flush=True)


def kill(p):
    if os.name != 'nt':
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except (ProcessLookupError, PermissionError):   # it has just ended
            pass
    else:
        p.kill()


def stop_all():
    """a cancelled build: end the builder scripts of every step"""
    global STOP
    STOP = True   # (at once: a thread that starts a script right now looks again after it)
    with LOCK:
        for p in RUNNING:
            kill(p)


MOVE_TRIES = 40           # a folder another program holds for a moment: up to ~4 s, then the error as before
MOVE_WAIT = 0.1


def move(a, b):
    """os.replace a -> b while the build is not cancelled. Windows refuses to rename a folder while another
    program has one of its files open (a virus scanner reading the thousands of new files, a search indexer):
    PermissionError, tried again for a few seconds. LOCK is let go between the tries, so Skip stays at once."""
    for k in range(MOVE_TRIES):
        with LOCK:
            if STOP:
                raise Stopped
            try:
                os.replace(a, b)
                return
            except PermissionError:
                if k == MOVE_TRIES - 1:
                    raise
        time.sleep(MOVE_WAIT)


def run(argv):
    """a builder script: its PROGRESS lines go to the app, the rest to stderr (the app's log)"""
    with LOCK:
        if STOP:
            raise Stopped
        # its own process group, so that a cancelled build stops its worker processes too (Windows:
        # the app's job object does that)
        p = subprocess.Popen([PY, '-E', '-s', '-X', 'utf8', '-X', 'pycache_prefix=' + PYC] + argv, stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, encoding='utf-8', errors='replace',
                             start_new_session=os.name != 'nt')
        RUNNING.add(p)
    full_speed(p)
    last = ''
    try:
        for line in p.stdout:
            if line.startswith(('PROGRESS ', 'NOTE ')):
                say(line.rstrip())
                continue
            with LOCK:
                sys.stderr.write(line)
            last = line.strip() or last
    except BaseException:
        kill(p)
        raise
    finally:
        p.stdout.close()
        p.wait()
        with LOCK:
            RUNNING.discard(p)
    if STOP:
        raise Stopped
    if p.returncode:
        raise RuntimeError('%s: %s' % (os.path.basename(argv[0]), (last or 'exit %d' % p.returncode)[:200]))


PYC = ''   # the scripts' compiled modules (the packages ship them as source): one folder for all processes
WARM = """
import sys
sys.path[:0] = sys.argv[2:]
for m in sys.argv[1].split(','):
    try:
        __import__(m)
    except Exception as e:
        print('%s: %s' % (m, e))
"""
MODULES = {
    'font': 'numpy,PIL.Image,PIL.ImageDraw,PIL.ImageFont,PIL.PngImagePlugin,font_trace,font_build',
    'icons': 'numpy,PIL.Image,PIL.PngImagePlugin,texkeys,extract_textures,build_button_icons',
    'props': 'refined_props,mapdata,multiprocessing.spawn,concurrent.futures.process',
    'models': 'build_battle_models,battle_retarget,battle_retarget_bk,battle_retarget_r1',
}


def warm(step):
    """loads a step's modules once before its scripts start side by side: Python keeps them compiled in
    the work folder, which saves each of the processes to come the work"""
    run(['-c', WARM, MODULES[step], HERE, FORMATS, os.path.join(HERE, 'button_icons')])


def side_by_side(scripts, done=None):
    """several builder scripts at the same time, each writes its own files; done(how many are ready)"""
    with ThreadPoolExecutor(min(len(scripts), max(2, os.cpu_count() or 2))) as ex:
        fs = [ex.submit(run, x) for x in scripts]
        try:
            for k, f in enumerate(as_completed(fs)):
                f.result()
                if done:
                    done(k + 1)
        except BaseException:
            for f in fs:
                f.cancel()
            raise


def stopped(*_):
    """the app's Cancel or its end (SIGTERM): leave through the finally blocks, which clean up"""
    signal.signal(signal.SIGTERM, signal.SIG_IGN)
    sys.exit(143)


def build_font(files, out, a):
    d = FONT_DEFAULTS.get(sys.platform, (None, None))
    reg = a.latin or d[0]
    jp = a.jp or d[1]
    for f in (reg, jp):
        if not f or not os.path.exists(f.split('#')[0]):
            raise RuntimeError('no vector fonts for the sharp font (--latin / --jp)')
    fb = os.path.join(HERE, 'font_build.py')
    # the slowest first: the traced script, then the fonts with the most letters
    size = lambda f: os.path.getsize(os.path.join(files, 'Fonts', f + '.cms'))  # noqa: E731
    scripts = [[os.path.join(HERE, 'font_trace.py'), os.path.join(files, 'Fonts'), os.path.join(out, 'Regular')]]
    scripts += [[fb, os.path.join(files, 'Fonts', f + '.cms'), os.path.join(out, 'Regular'), jp, '--latin', reg]
                for f in sorted(FONT_FILES, key=lambda f: -size(f))]
    side_by_side(scripts, lambda k: say('PROGRESS font %d %d' % (k, len(scripts))))
    name = os.path.splitext(os.path.basename(reg.split('#')[0]))[0]
    for suffix in ('-regular', '_regular', ' regular', '-Regular', '_Regular', ' Regular'):
        if name.endswith(suffix):
            name = name[:-len(suffix)]
    if name.lower() in ('texgyrepagella', 'latin'):
        name = 'TeX Gyre Pagella'
    with open(os.path.join(out, 'mod.ini'), 'w', encoding='utf-8') as f:
        f.write('[mod]\nname = Sharp Font\ndescription = Game fonts redrawn at 8x (%s)\ndefault = on\n'
                'variants = Regular\nlabels = %s\n' % (name, name))


def build_icons(files, out, a, work):
    if not a.glyphs or not os.path.isdir(a.glyphs):
        raise RuntimeError('no button glyphs (--glyphs)')
    keys = os.path.join(work, 'texkeys_window.tsv')
    src = os.path.join(work, 'src')
    # the names and pictures of the sheets the builder reads, then the three styles
    sheets = ['window/icon', 'window/ctrlinfo']
    say('PROGRESS icons 0 4')
    side_by_side([[os.path.join(HERE, 'texkeys.py'), '--files', files, keys] + sheets,
                  [os.path.join(HERE, 'extract_textures.py'), '--files', files, src] + sheets])
    say('PROGRESS icons 1 4')
    side_by_side([[os.path.join(HERE, 'button_icons', 'build_button_icons.py'), '--kenney', a.glyphs,
                   '--keys', keys, '--src', src, '--out', out, '--style', s] +
                  (['--hd', a.hd] if a.hd and os.path.isdir(a.hd) else []) for s in ('Xbox', 'PlayStation', 'Switch')],
                 lambda k: say('PROGRESS icons %d 4' % (1 + k)))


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


def build_step(s, a, work):
    """one mod, built below MODSDIR/.building and moved in place when it is complete; True = built"""
    mod, title = STEPS[s]
    say('STEP %s %s' % (s, title))
    t0 = time.time()
    mods = a.mods if s == 'movies' else a.new
    final = os.path.join(mods, mod)
    stage = os.path.join(mods, '.building')
    out = os.path.join(stage, mod)
    try:
        if s in MODULES:
            warm(s)
        if s == 'models':
            build_models(a.files, a.new, work)
        elif s == 'movies':
            os.makedirs(stage, exist_ok=True)
            build_movies(a.files, a.mods, a)
        else:
            os.makedirs(out)
            if s == 'font':
                build_font(a.files, out, a)
            elif s == 'icons':
                build_icons(a.files, out, a, work)
            else:
                build_props(a.files, out)
            mod_versions.stamp(out)
            old = final + '.old'
            with LOCK:
                if STOP:
                    raise Stopped
                shutil.rmtree(old, ignore_errors=True)
                if os.path.islink(final):
                    os.unlink(final)
            if os.path.lexists(final):
                move(final, old)
            try:
                move(out, final)
            except (Stopped, OSError):
                if os.path.isdir(old) and not os.path.lexists(final):   # the mod that was there stays
                    try:
                        os.replace(old, final)
                    except OSError:
                        pass
                raise
            shutil.rmtree(old, ignore_errors=True)
        say('OK %s' % s)
        with LOCK:
            sys.stderr.write('%s: %.1f s\n' % (mod, time.time() - t0))
        return True
    except Stopped:
        return False
    except Exception as e:  # noqa: BLE001
        say('FAIL %s %s' % (s, str(e).replace('\n', ' ')))
        return False


def fail_all(steps, why):
    """nothing can be built: the reason at every step, where the app shows it"""
    for s in steps:
        say('FAIL %s %s' % (s, why.replace('\n', ' ')))
    say('DONE 0 %d' % len(steps))
    return 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--files', required=True)
    ap.add_argument('--mods', required=True)
    ap.add_argument('--new', metavar='DIR', help='finished mods (all but the movies) go here instead: the app moves them '
                                                  'into MODSDIR at its next start, the running game may be using the old ones')
    ap.add_argument('--only', default='font,icons,props,models')
    ap.add_argument('--latin')
    ap.add_argument('--jp')
    ap.add_argument('--glyphs')
    ap.add_argument('--hd', help='an HD pack folder (button cells pasted into its icon sheet)')
    ap.add_argument('--movies', help='a folder (or file) with the Blu-ray, for the step movies')
    ap.add_argument('--ffmpeg')
    ap.add_argument('--work')
    a = ap.parse_args()
    a.new = a.new or a.mods
    signal.signal(signal.SIGTERM, stopped)
    steps = [s for s in a.only.split(',') if s in STEPS]
    if not os.path.isdir(os.path.join(a.files, 'Fonts')) or not os.path.isdir(os.path.join(a.files, 'window')):
        return fail_all(steps, '%s is not the files/ folder of Radiant Dawn' % a.files)
    say('OK disc')
    where = a.mods
    try:
        os.makedirs(a.mods, exist_ok=True)
        where = a.new
        os.makedirs(a.new, exist_ok=True)
        where = a.work or tempfile.gettempdir()
        work = a.work or tempfile.mkdtemp(prefix='fe10-modbuild-')
        os.makedirs(work, exist_ok=True)
    except OSError as e:
        return fail_all(steps, 'The folder %s cannot be used: %s' % (where, e.strerror or e))
    full_speed()
    global PYC
    PYC = os.path.join(work, 'pyc')
    ok = 0
    stages = {os.path.join(d, '.building') for d in (a.mods, a.new)}
    try:
        lz10.fast_lib()   # the C functions, before the steps share them (a checkout compiles them on first use)
        for d in stages:
            shutil.rmtree(d, ignore_errors=True)
        results = {}
        try:
            for group in ([s for s in steps if s != 'movies'], [s for s in steps if s == 'movies']):
                threads = [threading.Thread(target=lambda s=s: results.update({s: build_step(s, a, work)})) for s in group]
                for t in threads:
                    t.start()
                for t in threads:
                    t.join()
        except BaseException:   # cancelled (stopped); Windows: modbuild.cpp removes it
            stop_all()
            for t in threading.enumerate():
                if t is not threading.current_thread() and not t.daemon:
                    t.join()
            shutil.rmtree(os.path.join(a.new, '.battle-models.building'), ignore_errors=True)
            raise
        finally:
            for d in stages:
                shutil.rmtree(d, ignore_errors=True)
        ok = sum(1 for s in steps if results.get(s))
    finally:
        if not a.work:
            shutil.rmtree(work, ignore_errors=True)
    say('DONE %d %d' % (ok, len(steps) - ok))
    return 0 if ok == len(steps) else 1


if __name__ == '__main__':
    sys.exit(main())
