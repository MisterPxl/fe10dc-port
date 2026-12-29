#!/usr/bin/env python3
"""Prove that host-only edits do not change what MWCC compiles.

For every edited game source file (default: `git diff --name-only HEAD -- src/game`, .c/.cpp/.h),
preprocess the version of HEAD (with the headers of HEAD: `git archive HEAD src` into
build/port/orig_tree) and the working-tree version (with the working-tree headers), both with
the MWCC include paths and defines and TARGET_PC undefined (`clang -E -P -undef`), and compare
the token streams. A header is checked through every .c/.cpp file of src/game that includes it
(directly), and on its own.

Usage:
  tools/port/ppcheck.py                 # all edited files
  tools/port/ppcheck.py FILE...         # these files (repo-relative)
  tools/port/ppcheck.py --jobs 8 -v

Exit code 0 when every token stream is identical. Also reported (WARN-CHUNKS, not an error):
files where tools/build/gen_tu.py's chunker, which reads both branches of an #if, would see
a different list of function definitions (host versions of functions defined in a TARGET_PC
branch) or a new declaration in a .c file without FE10_PROTO.
"""
import argparse
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from names import read_source as by_address  # noqa: E402  (tools/names.py)

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
ORIG = os.path.join(ROOT, "build", "port", "orig_tree")

# MWCC: -i include -i src (check_func.py), -i build/RFEE01/include, configure.py defines.
DEFS = ["-D__MWERKS__=0x4302", "-D__PPC__", "-D__PPCGEKKO__", "-D__POWERPC__", "-D__BIG_ENDIAN__",
        "-DBUILD_VERSION=0", "-DVERSION_RFEE01", "-DNDEBUG=1", "-UTARGET_PC"]

TOKEN = re.compile(r"""
    [A-Za-z_]\w* | \.?\d(?:[eEpP][+-]|[\w.])* | "(?:\\.|[^"\\])*" | '(?:\\.|[^'\\])*'
  | \.\.\. | <<=|>>=|->\*|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||::|\#\#|[-+*/%&|^!=<>]=? | \S
""", re.X)


def prepare_orig():
    stamp = os.path.join(ORIG, ".head")
    head = subprocess.run(["git", "rev-parse", "HEAD"], cwd=ROOT, stdout=subprocess.PIPE,
                          check=True).stdout.decode().strip()
    if os.path.exists(stamp) and open(stamp).read().strip() == head:
        return head
    if os.path.isdir(ORIG):
        subprocess.run(["rm", "-rf", ORIG], check=True)
    os.makedirs(ORIG)
    arch = subprocess.Popen(["git", "archive", "HEAD", "src"], cwd=ROOT, stdout=subprocess.PIPE)
    subprocess.run(["tar", "-x", "-C", ORIG], stdin=arch.stdout, check=True)
    if arch.wait() != 0:
        sys.exit("git archive failed")
    with open(stamp, "w") as f:
        f.write(head + "\n")
    return head


def lang(path):
    return ["-x", "c++", "-std=gnu++98"] if path.endswith((".cpp", ".hpp")) else ["-x", "c", "-std=gnu99"]


def preprocess(base, rel, as_lang=None):
    inc = ["-I", os.path.join(base, "include"), "-I", os.path.join(base, "src"),
           "-I", os.path.join(ROOT, "build", "RFEE01", "include")]
    p = subprocess.run(["clang", "-E", "-P", "-undef", "-nostdinc", "-w", "-Wno-everything"]
                       + lang(as_lang or rel) + inc + DEFS + [os.path.join(base, rel)],
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    return p.returncode, p.stdout.decode("utf-8", "replace"), p.stderr.decode("utf-8", "replace")


def tokens(text):
    return TOKEN.findall(text)


def includers(header):
    """.c/.cpp files of src/game that #include this header (by its path below src/ or its name)."""
    rel_src = os.path.relpath(header, "src")
    name = os.path.basename(header)
    pat = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
    out = []
    hdir = os.path.dirname(header)
    for dp, _dn, fns in os.walk(os.path.join(ROOT, "src", "game")):
        for fn in fns:
            if not fn.endswith((".c", ".cpp")):
                continue
            p = os.path.join(dp, fn)
            try:
                txt = open(p, encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            if name not in txt:
                continue
            rp = os.path.relpath(p, ROOT)
            for m in pat.finditer(txt):
                inc = m.group(1)
                if inc == rel_src or os.path.normpath(os.path.join(os.path.dirname(rp), inc)) == header \
                        or (os.path.dirname(rp) == hdir and inc == name):
                    out.append(rp)
                    break
    return sorted(out)


def check_one(rel, unit=None):
    """Compare the preprocessed token streams of `unit` (default rel) in HEAD and the work tree."""
    unit = unit or rel
    in_orig = os.path.exists(os.path.join(ORIG, unit))
    rc1, o1, e1 = preprocess(ORIG, unit) if in_orig else (0, "", "")
    rc2, o2, e2 = preprocess(ROOT, unit)
    if not in_orig:
        return unit, "new-file", ""
    if rc1 != rc2:
        return unit, "rc-differs", (e1 + e2)[-400:]
    t1, t2 = tokens(o1), tokens(o2)
    if t1 == t2:
        return unit, "identical" if rc1 == 0 else "identical(pp-errors)", ""
    i = next((k for k in range(min(len(t1), len(t2))) if t1[k] != t2[k]), min(len(t1), len(t2)))
    return unit, "DIFFERS", "token %d: %r vs %r" % (i, " ".join(t1[max(0, i - 8):i + 8]), " ".join(t2[max(0, i - 8):i + 8]))


def chunk_check(rel):
    """tools/build/gen_tu.py splits each file into top-level chunks from the raw text (both
    branches of an #if): the same functions must be found in the same order, and in .c files
    (de-duplicated by text across a C unit) every new declaration chunk must carry FE10_PROTO
    or be a forward declaration, so it can never stand in for an active original."""
    sys.path.insert(0, os.path.join(ROOT, "tools", "build"))
    import gen_tu as G
    try:
        a = G.split_chunks(by_address(os.path.join(ORIG, rel)))
    except OSError:
        return ""
    b = G.split_chunks(by_address(os.path.join(ROOT, rel)))
    fa = [c.name for c in a if c.kind == "func"]
    fb = [c.name for c in b if c.kind == "func"]
    if fa != fb:
        return "function chunks differ: %s vs %s" % (fa[:6], fb[:6])
    if rel.endswith(".c"):
        key = lambda c: re.sub(r"\s+", " ", G.strip_comments(c.text))
        old = {key(c) for c in a if c.kind == "decl"}
        for c in b:
            if c.kind == "decl" and key(c) not in old and "FE10_PROTO" not in c.text \
                    and not re.fullmatch(r"(struct|union)\s+\w+\s*;", key(c).strip()):
                return "new declaration chunk without FE10_PROTO: %r" % key(c)[:80]
    return ""


def edited_files():
    p = subprocess.run(["git", "diff", "--name-only", "HEAD", "--", "src/game"], cwd=ROOT,
                       stdout=subprocess.PIPE, check=True)
    return [l for l in p.stdout.decode().split("\n") if l.endswith((".c", ".cpp", ".h"))]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("files", nargs="*")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--no-includers", action="store_true", help="headers: check only the header itself")
    args = ap.parse_args()
    os.chdir(ROOT)
    head = prepare_orig()
    files = args.files or edited_files()
    units = []
    for f in files:
        if f.endswith(".h"):
            units.append((f, f))
            if not args.no_includers:
                units += [(f, u) for u in includers(f)]
        else:
            units.append((f, f))
    units = sorted(set(units))
    bad = 0
    stat = {}
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        for (src, unit), (u, st, det) in zip(units, ex.map(lambda t: check_one(t[0], t[1] if t[1] != t[0] else None), units)):
            stat[st] = stat.get(st, 0) + 1
            if st not in ("identical", "identical(pp-errors)"):
                bad += 1
                print("%s %s (via %s) %s" % (st, u, src, det))
            elif args.verbose:
                print("%s %s" % (st, u))
    nchunk = 0
    for f in files:
        if f.endswith((".c", ".cpp")):
            why = chunk_check(f)
            if why:
                nchunk += 1
                print("WARN-CHUNKS %s: %s" % (f, why))
    print("gen_tu chunk check: %d of %d source files differ" % (nchunk, sum(1 for f in files if f.endswith((".c", ".cpp")))))
    print("ppcheck: HEAD %s, %d edited files, %d preprocessed units: %s" % (
        head[:10], len(files), len(units), ", ".join("%s %d" % kv for kv in sorted(stat.items()))))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
