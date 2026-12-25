#!/usr/bin/env python3
"""Versions of the mods built from the disc (mod_versions.tsv, docs/port/MODS.md).

    mod_versions.py stamp MOD_FOLDER...    the version into the mod.ini of finished mods; the
                                           folder's name is the mod's
    mod_versions.py check MODSDIR          did the output of the builder change since the versions
                                           in the table were set?
    mod_versions.py write MODSDIR          store the digests of MODSDIR in the table

MODSDIR for check and write: mods just built with a macOS release package's Python and no HD
texture folder (fonts and picture libraries of other systems give other bytes; the versions are
the same everywhere). check ends with 1 when a mod differs from its digest: raise its version, say
in its note what is new, and run write. The version line of mod.ini does not count.
"""
import hashlib
import os
import re
import sys

TABLE = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mod_versions.tsv')
FOLDER, VERSION, DIGEST = 1, 2, 3   # columns


def table():
    """mod folder -> version of what this builder makes"""
    with open(TABLE, encoding='utf-8') as f:
        rows = [s.rstrip('\r\n').split('\t') for s in f if s.strip() and s[0] != '#']
    return {r[FOLDER]: int(r[VERSION]) for r in rows}


def stamp(mod, name=None):
    """into MOD_FOLDER/mod.ini: the game offers to rebuild a mod with a lower version"""
    version = table()[name or os.path.basename(os.path.normpath(mod))]
    p = os.path.join(mod, 'mod.ini')
    with open(p, encoding='utf-8') as f:
        lines = [s for s in f.read().splitlines() if s.split('=')[0].strip() != 'version']
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines + ['version = %d' % version]) + '\n')


def digest(mod):
    h = hashlib.sha256()
    names = []
    for d, dirs, files in os.walk(mod):
        dirs[:] = [x for x in dirs if x != 'motions.bak_regen']   # the generation before
        names += [os.path.relpath(os.path.join(d, f), mod).replace(os.sep, '/') for f in files]
    for n in sorted(names):
        with open(os.path.join(mod, n), 'rb') as f:
            b = f.read()
        if n == 'mod.ini':
            b = re.sub(rb'(?m)^version *=.*\n?', b'', b)
        h.update(('%s\0%s\n' % (n, hashlib.sha256(b).hexdigest())).encode())
    return h.hexdigest()


def compare(mods, write):
    with open(TABLE, encoding='utf-8') as f:
        lines = f.read().splitlines()
    bad = 0
    for i, s in enumerate(lines):
        if not s or s[0] == '#':
            continue
        c = s.split('\t')
        mod = os.path.join(mods, c[FOLDER])
        if not os.path.isdir(mod):
            print('%s: not in %s' % (c[FOLDER], mods))
            bad += 1
            continue
        d = digest(mod)
        same = d == c[DIGEST]
        print('%s version %s: %s' % (c[FOLDER], c[VERSION], 'unchanged' if same else 'DIFFERENT (now %s)' % d))
        if write:
            c[DIGEST] = d
            lines[i] = '\t'.join(c)
        else:
            bad += not same
    if write:
        with open(TABLE, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(lines) + '\n')
    return 1 if bad else 0


def main():
    what, args = (sys.argv[1], sys.argv[2:]) if len(sys.argv) > 2 else ('', [])
    if what == 'stamp':
        for m in args:
            stamp(m)
        return 0
    if what in ('check', 'write') and len(args) == 1:
        return compare(args[0], what == 'write')
    sys.exit(__doc__)


if __name__ == '__main__':
    sys.exit(main())
