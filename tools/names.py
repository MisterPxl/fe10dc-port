#!/usr/bin/env python3
"""Readable names for the game's functions (docs/port/NAMES.md).

The sources call `unitAddItemAndEquip`, the object files still say `fn_8012A0F4`: src/game/names.h has one
`#define unitAddItemAndEquip fn_8012A0F4` for each name. So the linker, the generated data, the Windows
wrappers, crash reports and the tools that read the DOL keep the address names, and the compiler sees the
same tokens as before the renaming.

  tools/names.py apply [PATH...]      write names for addresses, in the working tree (default: src/game,
                                      port, docs/port, docs/formats). Safe to run again.
  tools/names.py find NAME|ADDRESS    the other name (fn_8012A0F4, 8012A0F4 or unitAddItemAndEquip)
  tools/names.py addresses FILE       print a file with address names, as the tools want it
  tools/names.py rev REV [PARENT...]  a commit with the tree of REV after `apply` and names.h; prints its ID.
                                      For merging upstream work that still has address names.
  tools/names.py import SYMBOLS       write names.h from the symbols.txt of another decompilation of
                                      RFEE01 revision 1: same address, same size, real name there

What keeps its address name: file names, #include lines, string literals (link names, log texts), the name
that a #define, #undef or #ifdef is about, names glued with ## or handed to a macro that does, and fenced
blocks in documents.
"""
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
HEADER = "src/game/names.h"
PORT_HEADER = "port/include/fe10/names.h"
DIRS = ("src/game", "port", "docs/port", "docs/formats")
CODE = (".c", ".cpp", ".h", ".hpp", ".mm")
SKIP = {HEADER, PORT_HEADER, "docs/port/NAMES.md"}
# names of theirs that already mean something in this repository
OTHER = {"fontLoad": "gameFontLoad", "heapFree": "gameHeapFree", "listSize": "gameListSize"}

ADDR = re.compile(r"(?<![\w/])fn_[0-9A-F]{8}(?!\w|\.(?:c|cpp|h|hpp|inc|o|s|json|md)\b)")
TOKEN = re.compile(
    r"""(?P<comment>/\*.*?\*/|//(?:[^\n\\]|\\.)*)"""
    r"""|(?P<string>"(?:[^"\\\n]|\\.)*"|'(?:[^'\\\n]|\\.){1,8}')"""
    r"""|(?P<include>(?m:^)[ \t]*\#[ \t]*include[^\n]*)"""
    r"""|(?P<about>(?m:^)[ \t]*\#[ \t]*(?:define|undef|ifdef|ifndef)[ \t]+\w+|\bdefined[ \t]*\(?[ \t]*\w+)"""
    r"""|(?P<glued>\w+[ \t]*\#\#[ \t]*\w+|\#\#[ \t]*\w+|\w+[ \t]*\#\#)"""
    r"""|(?P<word>\w+)""", re.S)
QUOTED = re.compile(r'"[^"\n]*"')
_table = None


def table(text=None):
    """({name: address name}, {address name: name})"""
    global _table
    if text is None and _table:
        return _table
    if text is None:
        with open(os.path.join(ROOT, HEADER), encoding="utf-8") as f:
            text = f.read()
    to_addr = dict(re.findall(r"^#define (\w+) (fn_[0-9A-F]{8})$", text, re.M))
    _table = (to_addr, {a: n for n, a in to_addr.items()})
    return _table


def _prose(text, names):
    """comments and documents: what stands in double quotes is data for a tool"""
    out, pos = [], 0
    for m in QUOTED.finditer(text):
        out += [ADDR.sub(lambda a: names.get(a[0], a[0]), text[pos:m.start()]), m[0]]
        pos = m.end()
    out.append(ADDR.sub(lambda a: names.get(a[0], a[0]), text[pos:]))
    return "".join(out)


def _glued(text):
    """spans of the calls of macros that glue an argument to something or make a string of it"""
    macros = set()
    for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)\(([^)\n]*)\)((?:[^\n\\]|\\.)*)", text, re.M | re.S):
        for p in (x.strip() for x in m[2].split(",")):
            if p.isidentifier() and re.search(r"#[ \t]*%s\b|\b%s[ \t]*##" % (p, p), m[3]):
                macros.add(m[1])
    if not macros:
        return []
    return [m.span() for m in re.finditer(r"\b(?:%s)[ \t]*\([^()]*\)" % "|".join(sorted(macros)), text)]


def name_code(text, names):
    """(text with names, whether code and not only comments has some)"""
    used = False
    glued = _glued(text)

    def one(m):
        nonlocal used
        if m.lastgroup == "comment":
            return _prose(m[0], names)
        if m.lastgroup == "word" and m[0] in names and not any(a <= m.start() < b for a, b in glued):
            used = True
            return names[m[0]]
        return m[0]
    return TOKEN.sub(one, text), used


def name_document(text, names):
    parts = re.split(r"(?ms)(^[ \t]*```.*?^[ \t]*```[ \t]*$)", text)
    return "".join(p if i % 2 else _prose(p, names) for i, p in enumerate(parts))


def addresses(text):
    """The reverse, for tools that look for fn_XXXXXXXX in the text of a source. Lines stay where they are."""
    to_addr, _ = table()
    return re.sub(r"\b[A-Za-z_]\w*\b", lambda m: to_addr.get(m[0], m[0]), text)


def read_source(path):
    """a game source with address names and without the #include of names.h (its line stays, empty)"""
    with open(path, encoding="utf-8", errors="replace", newline="") as f:
        text = f.read()
    return addresses(text.replace('#include "game/names.h"', "", 1))


def _with_include(rel, text, original):
    if rel.startswith("src/game/"):
        line = '#include "game/names.h"'
        if line in text:
            return text
        nl = "\r\n" if "\r\n" in text[:4000] else "\n"
        return line + nl + text
    line = '#include "fe10/names.h"'
    if line in text:
        return text
    # after the last #include outside any #if that stands before the first use of a name
    lines, before = text.split("\n"), original.split("\n")
    guard = int(bool(re.search(r"^#ifndef (\w+)\s*\n#define \1\b", text, re.M)))
    at, depth, block, includes, comment = -1, 0, 0, False, False
    for i, l in enumerate(lines):
        s = l.lstrip()
        if comment or s.startswith("/*"):
            comment = "*/" not in l
        elif re.match(r"#\s*if", s):
            if depth == guard:
                block, includes = i, False
            depth += 1
        elif re.match(r"#\s*endif", s):
            depth -= 1
            if depth == guard and includes:
                at = i
        elif re.match(r"#\s*include", s):
            includes = True
            if depth <= guard:
                at = i
        elif ADDR.search(before[i]):
            break
    if at < 0:
        at = next((i for i, l in enumerate(lines) if re.match(r"#(pragma once|define \w+\s*$)", l)), -1)
    lines.insert(at + 1, line + ("\r" if lines[0].endswith("\r") else ""))
    return "\n".join(lines)


def renamed(rel, text, names):
    if rel in SKIP or not ADDR.search(text):
        return text
    if rel.endswith(".md"):
        return name_document(text, names) if rel.startswith("docs/") else text
    if not rel.endswith(CODE):
        return text
    new, used = name_code(text, names)
    return _with_include(rel, new, text) if used else new


def git(*args, data=None, env=None):
    return subprocess.run(["git", "-C", ROOT, *args], input=data, stdout=subprocess.PIPE, check=True, env=env).stdout


def wanted(rel, dirs=DIRS):
    return any(rel == d or rel.startswith(d.rstrip("/") + "/") for d in dirs) and rel.endswith(CODE + (".md",))


def cmd_apply(paths):
    _, names = table()
    dirs = tuple(os.path.relpath(os.path.abspath(p), ROOT).replace(os.sep, "/") for p in paths) or DIRS
    listed = git("ls-files", "-z", "--cached", "--others", "--exclude-standard", "--", *dirs).decode().split("\0")
    n = 0
    for rel in filter(None, listed):
        p = os.path.join(ROOT, rel)
        if not wanted(rel, dirs) or not os.path.isfile(p):
            continue
        with open(p, "rb") as f:
            raw = f.read()
        text = raw.decode("utf-8", "surrogateescape")
        new = renamed(rel, text, names)
        if new != text:
            with open(p, "wb") as f:
                f.write(new.encode("utf-8", "surrogateescape"))
            n += 1
    print("names: %d files changed" % n)


def cmd_rev(rev, parents):
    """the tree of REV with names, as a commit on top of REV (and PARENT...)"""
    with open(os.path.join(ROOT, HEADER), "rb") as f:
        header = f.read()
    with open(os.path.join(ROOT, PORT_HEADER), "rb") as f:
        port_header = f.read()
    _, names = table()
    rev = git("rev-parse", rev + "^{commit}").decode().strip()
    todo = []
    for e in git("ls-tree", "-r", "-z", rev).decode("utf-8", "surrogateescape").split("\0"):
        if e:
            meta, rel = e.split("\t", 1)
            mode, kind, oid = meta.split()
            if kind == "blob" and wanted(rel):
                todo.append((mode, oid, rel))
    blobs = git("cat-file", "--batch", data="".join(o + "\n" for _, o, _ in todo).encode())
    info, pos = [], 0
    with tempfile.TemporaryDirectory() as tmp:
        new = []
        for mode, oid, rel in todo:
            end = blobs.index(b"\n", pos)
            size = int(blobs[pos:end].split()[2])
            raw = blobs[end + 1:end + 1 + size]
            pos = end + 2 + size
            text = raw.decode("utf-8", "surrogateescape")
            out = renamed(rel, text, names)
            if out != text:
                new.append((mode, rel, out.encode("utf-8", "surrogateescape")))
        new += [("100644", HEADER, header), ("100644", PORT_HEADER, port_header)]
        paths = []
        for i, (_, _, data) in enumerate(new):
            paths.append(os.path.join(tmp, str(i)))
            with open(paths[-1], "wb") as f:
                f.write(data)
        oids = git("hash-object", "-w", "--no-filters", "--stdin-paths", data="\n".join(paths).encode()).decode().split()
        info = ["%s %s\t%s" % (m, o, r) for (m, r, _), o in zip(new, oids)]
        env = dict(os.environ, GIT_INDEX_FILE=os.path.join(tmp, "index"))
        git("read-tree", rev, env=env)
        git("update-index", "-z", "--index-info", data="\0".join(info).encode("utf-8", "surrogateescape") + b"\0", env=env)
        tree = git("write-tree", env=env).decode().strip()
    args = [x for p in [rev, *parents] for x in ("-p", p)]
    subject = git("log", "-1", "--format=%h %s", rev).decode().strip()
    print(git("commit-tree", tree, *args, "-m", "Names for the functions of " + subject).decode().strip())


def symbols(path):
    out = {}
    with open(path, encoding="utf-8", errors="replace") as f:
        for l in f:
            m = re.match(r"(\S+) = \.\w+:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)", l)
            if m:
                out[int(m[2], 16)] = (m[1], int(m[3], 16))
    return out


def cmd_import(path):
    theirs, ours = symbols(path), symbols(os.path.join(ROOT, "config/RFEE01/symbols.txt"))
    lines, seen = [], set()
    for a, (n, size) in sorted(ours.items()):
        name, their_size = theirs.get(a, ("", 0))
        name = OTHER.get(name, name)
        if n != "fn_%08X" % a or size != their_size or not re.match(r"[A-Za-z_]\w*$", name) \
                or re.match(r"(?:fn|sub|lbl|zz|func)_[0-9A-Fa-f]{6,8}|.*_8[0-9A-Fa-f]{7}$", name):
            continue
        if name in seen:
            sys.exit("two functions are called " + name)
        seen.add(name)
        lines.append("#define %s %s" % (name, n))
    with open(os.path.join(ROOT, HEADER), "w", encoding="utf-8", newline="\n") as f:
        f.write("/* Names of the game's functions, by address in RFEE01 revision 1. Written by tools/names.py import;\n"
                "   docs/port/NAMES.md says where they come from and how to change one. */\n"
                "#ifndef FE10_NAMES_H\n#define FE10_NAMES_H\n" + "\n".join(lines) + "\n#endif\n")
    print("names: %d functions" % len(lines))


def cmd_find(what):
    to_addr, names = table()
    a = what if what.startswith("fn_") else "fn_" + what.upper().replace("0X", "")
    r = to_addr.get(what) or names.get(a)
    print(r or "no function has this name or address in " + HEADER)
    return 0 if r else 1


def main():
    a = sys.argv[1:]
    if not a or a[0] not in ("apply", "find", "addresses", "rev", "import") or (a[0] != "apply" and len(a) < 2):
        sys.exit(__doc__)
    if a[0] == "apply":
        cmd_apply(a[1:])
    elif a[0] == "rev":
        cmd_rev(a[1], a[2:])
    elif a[0] == "import":
        cmd_import(a[1])
    elif a[0] == "find":
        sys.exit(cmd_find(a[1]))
    else:
        sys.stdout.write(read_source(a[1]))


if __name__ == "__main__":
    main()
