#!/usr/bin/env python3
"""Functions declared with `f32` in one file and `f64` in another (parameters or result).

A PowerPC register holds both the same way, so the original code does not care. A host register
does not: `sin` declared `f64 (f32)` reads the float's bits as a double and returns 0.

Reads the declarations that `tools/port/sigcheck.py` caches: run it first. Cached results of older
versions of a file are skipped when the line no longer names the function. Drafts (wip/) are read
only when the host build links them: pass its `hostgen/selection.tsv` with --selection. Declarations
without any call or definition in the file are only counted.

  tools/port/fltwidth.py [--selection build/port-gfx/hostgen/selection.tsv]
"""
import argparse
import collections
import glob
import json
import os
import re

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
W = {4: 'f32', 8: 'f64'}
_lines = {}


def lines(rel):
    if rel not in _lines:
        try:
            _lines[rel] = open(os.path.join(ROOT, rel), encoding='utf-8', errors='ignore').read().split('\n')
        except OSError:
            _lines[rel] = []
    return _lines[rel]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--selection', help='selection.tsv of a host build: also read the drafts it links')
    args = ap.parse_args()
    linked = set()
    if args.selection:
        linked = {l.split('\t')[1] for l in open(args.selection, encoding='utf-8') if l.count('\t') >= 2}
    files = set()
    seen = collections.defaultdict(lambda: collections.defaultdict(set))
    for path in glob.glob(os.path.join(ROOT, 'build/port/sigcheck/pc/*/*.json')):
        for d in json.load(open(path, encoding='utf-8'))['decls']:
            rel = d['file'].replace('\\', '/')
            if d['kind'] != 'fn' or d['implicit'] or not rel.startswith('src/') or ('/wip/' in rel and rel not in linked):
                continue
            files.add(rel)
            src = lines(rel)
            if not 0 < d['line'] <= len(src) or d['name'] not in src[d['line'] - 1]:
                continue
            _, ret, params = d['type'][:3]
            # `f64 sin(f32)` as written, against the cached type: the line may have changed since
            if re.search(r'\bf32|float\b', d['spelled'].replace('float', 'f32')) and not re.search(r'\bf32\b|\bfloat\b', src[d['line'] - 1]):
                continue
            key = (W.get(ret[1]) if ret and ret[0] == 'float' else None,
                   tuple(W.get(p[1]) for p in params or [] if p and p[0] == 'float'))
            calls = sum(len(re.findall(r'\b%s\s*\(' % d['name'], s)) for s in src)
            decls = sum(1 for s in src if re.match(r'\s*(extern\s+)?[\w ]+\**\s*\b%s\s*\([^;]*\);' % d['name'], s)
                        and not s.strip().startswith('return'))
            seen[d['name']][key].add(('%s:%d' % (rel, d['line']), d['def'], calls > decls))
    bad = unused = 0
    for name, kinds in sorted(seen.items()):
        rets = {k[0] for k in kinds if k[0]}
        n = max(len(k[1]) for k in kinds)
        if len(rets) < 2 and all(len({k[1][i] for k in kinds if len(k[1]) > i}) < 2 for i in range(n)):
            continue
        live = [k for k, v in kinds.items() if any(d or used for _, d, used in v)]
        if len(live) < 2:
            unused += 1
            continue
        bad += 1
        print(name)
        for k, v in kinds.items():
            print('   %s (%s): %d, %s' % (k[0], ', '.join(k[1]), len(v), ', '.join(sorted(f for f, _, _ in v)[:6])))
    if not files:
        raise SystemExit('no cached declarations: run tools/port/sigcheck.py first')
    print('%d functions with mixed float widths in use, %d only declared' % (bad, unused))


if __name__ == '__main__':
    main()
