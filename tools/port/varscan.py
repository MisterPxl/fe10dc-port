#!/usr/bin/env python3
"""P4 (Wii->Mac sweep): Wii-layout wrapper objects passed through `...`.

printf-style game functions (sprintf / text drawing with a format) read each variadic argument
with va_arg as an int or a pointer. A ptr32 / be32 / bptr32 / be16 member passed there is a
4-byte struct; under the Apple arm64 ABI every variadic argument takes an 8-byte stack slot and
`va_arg(ap, char*)` reads 8 bytes: the window offset without the window base (plus garbage),
so `%s` with a ptr32 name crashes or prints garbage, and be32 prints the byte-swapped value.

The scan compiles every C++ file the link selects with -DFE10_VARARG_SCAN, which gives the
wrappers a user-provided destructor (fe10/endian.h FE10_SCAN_DTOR): clang then rejects each
such argument ("cannot pass object of non-trivial type ... through variadic function").
Diagnostics inside selected functions are listed; --write converts the argument in a
TARGET_PC line hunk: ptr32 / bptr32 -> `(T*)(expr)` (the pointer), be32 / be16 / bef32 /
bes16 / fe10_wii_u64 -> the value (`(u32)(expr)` etc.).

Usage: tools/port/varscan.py [--write] [--build build/port-gfx] [FILE...]
"""
import argparse
import json
import os
import re
import shlex
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from names import addresses  # noqa: E402  (the sources call functions by name, this tool by address)

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from m2cptr import hunk  # noqa: E402

DIAG = re.compile(r"(.*?):(\d+):(\d+): (?:error|warning): cannot pass object of non-trivial type "
                  r"'(.*?)'(?: \(aka '.*?'\))? through variadic (?:function|method|constructor)")
VALUE = {"be32": "uint32_t", "be16": "uint16_t", "bef32": "double", "bes16": "int",
         "fe10_wii_u64": "uint64_t", "be64": "uint64_t"}


def commands(build):
    db = json.load(open(os.path.join(ROOT, build, "compile_commands.json")))
    out = {}
    for e in db:
        src = os.path.realpath(e["file"])
        rel = os.path.relpath(src, ROOT)
        m = re.search(r"/cxxwrap/(src/game/.*\.c)\.cpp$", src)
        if m:
            rel = m.group(1)
        elif not rel.startswith("src/game/") or not rel.endswith(".cpp"):
            continue
        a = shlex.split(e["command"])
        i = a.index("-o")
        del a[i:i + 2]
        a = [x for x in a if x != "-c"] + ["-fsyntax-only", "-DFE10_VARARG_SCAN", "-ferror-limit=0",
                                           "-fno-color-diagnostics", "-fno-caret-diagnostics"]
        out[rel] = (a, e.get("directory", ROOT))
    return out


def selection(build):
    sel = set()
    for l in open(os.path.join(ROOT, build, "hostgen", "selection.tsv")):
        c = l.rstrip("\n").split("\t")
        if len(c) > 1 and c[1].startswith("src/"):
            sel.add((c[0], c[1]))
    return sel


FUNC = re.compile(r"^(?:static\s+|inline\s+|extern\s+\"C\"\s+)*[\w\s\*&:<>,]*?\b(fn_[0-9A-F]{8})\s*\((.*)$")


def enclosing(lines, ln):
    for i in range(ln - 1, -1, -1):
        m = FUNC.match(addresses(lines[i]))
        if m and not lines[i].rstrip().endswith(";"):
            return m.group(1)
    return None


def arg_at(text, col):
    """the whole call argument around column col (clang points at the member of `p->name`)
    -> (start index, text)"""
    i = col - 1
    d = 0
    k = i - 1
    while k >= 0:                       # back to the `(` or `,` that opens this argument
        c = text[k]
        if c in ")]":
            d += 1
        elif c in "([":
            if d == 0:
                break
            d -= 1
        elif c == "," and d == 0:
            break
        k -= 1
    start = k + 1
    while start < len(text) and text[start] == " ":
        start += 1
    d = 0
    j = i
    while j < len(text):
        c = text[j]
        if c in "([":
            d += 1
        elif c in ")]":
            if d == 0:
                break
            d -= 1
        elif c == "," and d == 0:
            break
        j += 1
    return start, text[start:j].rstrip()


def scan(item):
    rel, (argv, cwd) = item
    p = subprocess.run(argv, cwd=cwd, capture_output=True, text=True)
    out = []
    for l in p.stderr.split("\n"):
        m = DIAG.match(l)
        if m and os.path.realpath(m.group(1)) == os.path.realpath(os.path.join(ROOT, rel)):
            out.append((int(m.group(2)), int(m.group(3)), m.group(4)))
    return rel, out


def conv(ty, expr):
    base = re.match(r"(?:const |volatile )*(\w+)", ty).group(1)
    if base in ("ptr32", "bptr32"):
        inner = ty[ty.index("<") + 1:ty.rindex(">")].strip()
        return "(%s*)(%s)" % (inner, expr)
    if base in VALUE:
        return "(%s)(%s)" % (VALUE[base], expr)
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--build", default="build/port-gfx")
    ap.add_argument("files", nargs="*")
    a = ap.parse_args()
    sel = selection(a.build)
    live = {f for _, f in sel}
    cmds = {f: c for f, c in commands(a.build).items() if f in live}
    if a.files:
        want = {os.path.relpath(os.path.realpath(f), ROOT) for f in a.files}
        cmds = {f: c for f, c in cmds.items() if f in want}
    with ThreadPoolExecutor(os.cpu_count() or 8) as ex:
        res = dict(ex.map(scan, cmds.items()))
    n = left = 0
    for rel in sorted(res):
        if not res[rel]:
            continue
        lines = open(os.path.join(ROOT, rel)).read().split("\n")
        edits = defaultdict(list)
        for ln, col, ty in res[rel]:
            fn = enclosing(lines, ln - 1)
            if fn and (fn, rel) not in sel:
                continue
            st, expr = arg_at(lines[ln - 1], col)
            c = conv(ty, expr)
            print("%s:%d %s %s `%s`%s" % (rel, ln, fn or "?", ty, expr[:60], "" if c else "  (left)"))
            if c and not lines[ln - 1].rstrip().endswith("\\"):
                if (st, expr, c) not in edits[ln - 1]:
                    edits[ln - 1].append((st, expr, c))
            else:
                left += 1
        if a.write and edits:
            out = []
            for i, l in enumerate(lines):
                if i in edits:
                    h = l
                    for c0, e, c in sorted(edits[i], reverse=True):
                        if h[c0:c0 + len(e)] == e:
                            h = h[:c0] + c + h[c0 + len(e):]
                    out += hunk(h, l) if h != l else [l]
                    n += 1
                else:
                    out.append(l)
            open(os.path.join(ROOT, rel), "w").write("\n".join(out))
    print("lines rewritten: %d, left: %d%s" % (n, left, "" if a.write else " (dry run)"), file=sys.stderr)


if __name__ == "__main__":
    main()
