#!/usr/bin/env python3
"""Cross-TU signature checker for the native (LP64) host build of the game code.

Every game source file declares the functions and data it uses with its own local
`extern` declarations and its own struct copies. On the Wii (ILP32) a pointer and a
32-bit integer travel the same way, so the matching build cannot see mismatches; on the
64-bit host most of them are silent bugs (docs/port/M1_NOTES.md). This tool asks clang
what each file really declares, from the host build's point of view, and compares every
declaration of a `fn_XXXXXXXX` / `lbl_XXXXXXXX` symbol with its definition.

How it works
  For each file (src/game/**.c/.cpp: exact files, equiv/ and wip/ drafts) clang is run
  with the host build's flags (port/CMakeLists.txt FE10_GAME_FLAGS: -fms-extensions,
  -include mwcc_compat.h, which defines TARGET_PC=1, -Isrc -Iport/include) and
      -ast-dump -ast-dump-filter=_8 -ast-dump-decl-types -fdump-record-layouts-complete
  which prints every declaration whose name contains "_8" with its full type tree, the
  bodies of matching definitions, and the host layout (size, align, field offsets) of
  every complete record. For .cpp files a second run (-ast-dump=json, same filter) gives
  the mangled name, i.e. C or C++ linkage. The text is reduced per file to canonical
  types (typedefs, elaboration, decay resolved; records by name + host layout), call
  sites of the symbols (argument types, whether the result is used), and for definitions
  which integer parameters are cast to pointers in the body and whether a pointer is
  returned as an integer. The per-file result is cached in build/port/sigcheck/<mode>/
  keyed by the file's hash (plus a hash of all headers and of this script).

  The definition of a symbol is taken from an exact file, else equiv/, else wip/. Data
  only defined in asm (no C definition) is compared with the dtk asm split
  (build/RFEE01/asm: does the object hold relocations, i.e. pointers?) and with its
  size in config/RFEE01/symbols.base.txt; functions without a C definition are compared
  with the most common declaration.

Classes (one per finding, the worst one wins; details list every slot):
  ok                  same canonical type, or differences that cannot matter on LP64
                      (signedness, const, typedef names, generic pointee void/char/u8,
                      same-named records with equal host layout, compat wrappers:
                      p32arg == pointer, ptr32<T>/bptr32<T>/be32 == u32)
  ptr-int             pointer (or reference/array) vs 32-bit integer: argument, return,
                      variable, or one level down (void** vs u32*, array of pointers vs
                      u32 array). The critical class.
  fnptr-int           function pointer vs 32-bit integer
  arr-ptr             global declared as array in one place and as pointer in another
  ret                 void vs value return (only when a caller uses the value)
  arity               different parameter count / variadic, or calls through an
                      unprototyped declaration with a different argument count
  struct-byval        record passed/returned by value vs pointer/integer: PPC EABI passes
                      structs by reference, AAPCS64 in registers
  float-int           float vs integer in a slot
  float-promo         f32 parameter reached through an unprototyped declaration: the
                      caller passes a double (works on PPC, garbage on arm64)
  linkage             C vs C++ linkage (host link error, not silent)
  struct-size-diff    different records (or same-named copies) with different host size
  struct-layout-diff  same host size, different field offsets
  struct-opaque       one side is an incomplete record of another name
  struct              different record names, same host size and field offsets
  struct-raw          a global declared as a struct in one place and as bytes/integer in
                      another: raw offsets are only right while host layout == Wii layout
  int-width           integers of different size (s16 vs s32, u32 vs u64/LP64 long)
  float-width         f32 vs f64 in a prototype
  ptr-int64           pointer vs 64-bit integer (fits, but semantic mismatch)
  fnptr-void          function pointer vs void* (fine on the host, but a 32-bit slot
                      for it needs the handle table)
  fnptr-sig           function pointers with different signatures
  noproto             unprototyped declaration whose calls look compatible (info)
  kind                function in one place, variable in another
Rows with class ok are not written.

Fix column (how the finding can be repaired):
  auto      the definition's type is known and simple (builtins, pointers to builtins,
            function pointers of those): the declaration can be rewritten
  auto+fwd  as auto, but needs a forward declaration of a record name
  header    the declaration needs the definition's record type (by value, or a local
            copy with the same name and another layout): shared header
  def       the definition looks wrong: an integer parameter is cast to a pointer in
            its body, or a pointer is returned as an integer -> fix the definition first
  conflict  the symbol has several C definitions that disagree
  nodef     no C definition; reference is the asm data (or the majority of declarations)
  call      the problem is a call through an unprototyped declaration: add a prototype

Usage
  tools/port/sigcheck.py                      # whole game, TARGET_PC=1 (host view)
  tools/port/sigcheck.py --orig               # original code (TARGET_PC undefined)
  tools/port/sigcheck.py --jobs 8 --files 'src/game/rP_*/**' --symbol fn_8011AEA0
  tools/port/sigcheck.py --validate-m1        # M1 check (both modes, see SIGCHECK.md)
Options
  --jobs N        parallel clang processes (default: CPU count), run under nice
  --files GLOB    only analyse matching files (repeatable; fnmatch on the path relative
                  to the repo root). The definition index still covers all files.
  --symbol NAME   only report these symbols (repeatable, regex allowed)
  --tsv / --md    outputs (default build/port/sigcheck.tsv, docs/port/SIGCHECK.md section
                  between the AUTOGEN markers); --no-write to print the summary only
  --orig          analyse the original code: a copy of mwcc_compat.h without
                  `#define TARGET_PC` is put first on the include path
Python 3.9 standard library only; needs clang (Apple clang 21 tested).
"""
import argparse
import collections
import fnmatch
import glob
import hashlib
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
CACHE = os.path.join(ROOT, "build", "port", "sigcheck")
VERSION = "sigcheck-6"
SYMRE = re.compile(r"^(fn|lbl)_[0-9A-F]{8}$")

COMMON = ["-fsyntax-only", "-fms-extensions", "-fms-compatibility", "-include", "mwcc_compat.h",
          "-Wno-unknown-pragmas", "-Wno-deprecated-non-prototype", "-Wno-microsoft-cast",
          "-Wno-int-conversion", "-Wno-incompatible-pointer-types",
          "-Wno-implicit-function-declaration", "-Wno-return-type", "-Wno-main-return-type",
          "-Wno-pointer-sign", "-Wno-register", "-fno-strict-aliasing", "-fwrapv",
          "-fno-exceptions", "-w", "-ferror-limit=0"]
if sys.platform == "win32":
    # as in host_sources.py: -fms-compatibility clears __GNUC__, which breaks MinGW's <vadefs.h>
    COMMON.append("-fgnuc-version=4.2.1")
DUMP = ["-Xclang", "-ast-dump", "-Xclang", "-ast-dump-filter=_8", "-Xclang",
        "-ast-dump-decl-types", "-Xclang", "-fdump-record-layouts-complete"]
JDUMP = ["-Xclang", "-ast-dump=json", "-Xclang", "-ast-dump-filter=_8"]

BUILTIN = {
    "void": ("void",), "bool": ("int", 1, "u"), "_Bool": ("int", 1, "u"),
    "char": ("int", 1, "s"), "signed char": ("int", 1, "s"), "unsigned char": ("int", 1, "u"),
    "char8_t": ("int", 1, "u"), "short": ("int", 2, "s"), "unsigned short": ("int", 2, "u"),
    "char16_t": ("int", 2, "u"), "wchar_t": ("int", 4, "s"), "char32_t": ("int", 4, "u"),
    "int": ("int", 4, "s"), "unsigned int": ("int", 4, "u"), "long": ("int", 8, "s"),
    "unsigned long": ("int", 8, "u"), "long long": ("int", 8, "s"),
    "unsigned long long": ("int", 8, "u"), "__int128": ("int", 16, "s"),
    "unsigned __int128": ("int", 16, "u"), "float": ("float", 4), "double": ("float", 8),
    "long double": ("float", 8), "__fp16": ("float", 2), "_Float16": ("float", 2),
    "std::nullptr_t": ("ptr", ("void",)), "nullptr_t": ("ptr", ("void",)),
}

# ---------------------------------------------------------------------------------------
# per-file extraction (runs in worker processes)


class Node:
    __slots__ = ("kind", "text", "kids", "line", "file")

    def __init__(self, kind, text, line, file):
        self.kind, self.text, self.kids, self.line, self.file = kind, text, [], line, file


QUOTED = re.compile(r"'[^']*'")
LOCTOK = re.compile(r"line:(\d+):\d+|col:\d+|([^\s<>,()]+?\.(?:c|cpp|h|hpp|inc)):(\d+):\d+")


class LocTracker:
    """The text dumper prints a file/line only when it changes; replay that state."""

    def __init__(self):
        self.file, self.line = "", 0

    def feed(self, text):
        """Update from one dump line; return (file, line) of the node's own location (last token)."""
        s = QUOTED.sub("", text)
        last = None
        for m in LOCTOK.finditer(s):
            if m.group(1):
                self.line = int(m.group(1))
            elif m.group(2):
                self.file, self.line = m.group(2), int(m.group(3))
            last = (self.file, self.line)
        return last or (self.file, self.line)


def parse_tree(lines, loc):
    """lines of one top-level node in dumper notation -> Node tree."""
    root = None
    stack = []
    for raw in lines:
        i = 0
        n = len(raw)
        while i < n and raw[i] in "| `-":
            i += 1
        depth = i // 2
        text = raw[i:]
        kind = text.split(" ", 1)[0]
        f, ln = loc.feed(text)
        node = Node(kind, text, ln, f)
        if root is None:
            root = node
            stack = [node]
            continue
        while len(stack) > depth:
            stack.pop()
        if stack:
            stack[-1].kids.append(node)
        stack.append(node)
    return root


def quoted(text):
    m = QUOTED.findall(text)
    return [q[1:-1] for q in m]


def is_type_node(n):
    return n.kind.endswith("Type") or n.kind == "QualType"


def canon(n):
    """Type node -> canonical tuple."""
    k = n.kind
    tk = [c for c in n.kids if is_type_node(c)]
    q = quoted(n.text)
    if k == "BuiltinType":
        return BUILTIN.get(q[0] if q else "", ("other", q[0] if q else "?"))
    if k in ("PointerType", "BlockPointerType", "ObjCObjectPointerType"):
        return ("ptr", canon(tk[0]) if tk else ("other", "?"))
    if k in ("LValueReferenceType", "RValueReferenceType"):
        return ("ptr", canon(tk[0]) if tk else ("other", "?"))
    if k == "MemberPointerType":
        return ("mptr", q[0] if q else "?")
    if k in ("ConstantArrayType", "IncompleteArrayType", "VariableArrayType", "DependentSizedArrayType"):
        cnt = None
        if k == "ConstantArrayType":
            m = re.search(r"' (\d+)\s*$", n.text)
            cnt = int(m.group(1)) if m else None
        return ("arr", canon(tk[0]) if tk else ("other", "?"), cnt)
    if k == "FunctionProtoType":
        ts = [canon(c) for c in tk]
        variadic = " variadic" in n.text.split("'")[-1]
        return ("fn", ts[0] if ts else ("void",), tuple(ts[1:]), variadic)
    if k == "FunctionNoProtoType":
        return ("fn", canon(tk[0]) if tk else ("int", 4, "s"), None, False)
    if k in ("RecordType", "InjectedClassNameType"):
        name = q[0] if q else "?"
        name = re.sub(r"^(struct|class|union) ", "", name)
        key = name
        for c in n.kids:
            if c.kind in ("Record", "CXXRecord", "ClassTemplateSpecialization",
                          "ClassTemplatePartialSpecialization"):
                cq = quoted(c.text)
                if cq and cq[0]:
                    key = cq[0]
                else:
                    m = re.search(r"<([^<>,]+?\.(?:c|cpp|h|hpp)):(\d+):(\d+)", c.text)
                    if m:
                        key = "(unnamed at %s:%s:%s)" % (m.group(1), m.group(2), m.group(3))
                    elif c.file:
                        m2 = re.search(r"<(?:line:(\d+):(\d+)|col:(\d+))", c.text)
                        if m2 and m2.group(1):
                            key = "(unnamed at %s:%s:%s)" % (c.file, m2.group(1), m2.group(2))
                        elif m2:
                            key = "(unnamed at %s:%s:%s)" % (c.file, c.line, m2.group(3))
        return ("rec", name, key)
    if k == "EnumType":
        return ("int", 4, "e")
    if k == "QualType":
        return canon(tk[0]) if tk else ("other", "?")
    if " sugar" in n.text or k in ("ElaboratedType", "TypedefType", "ParenType", "DecayedType",
                                   "AdjustedType", "AttributedType", "MacroQualifiedType",
                                   "UsingType", "SubstTemplateTypeParmType", "DecltypeType",
                                   "TypeOfExprType", "TypeOfType", "AutoType",
                                   "TemplateSpecializationType", "CountAttributedType",
                                   "BTFTagAttributedType"):
        if tk:
            return canon(tk[-1])
    if k == "TemplateSpecializationType":
        return ("rec", q[0] if q else "?", q[0] if q else "?")
    if k in ("TemplateTypeParmType", "DependentNameType", "DependentTemplateSpecializationType",
             "PackExpansionType", "UnresolvedUsingType"):
        return ("dep",)
    return ("other", q[0] if q else k)


def walk(n):
    st = [n]
    while st:
        x = st.pop()
        yield x
        st.extend(reversed(x.kids))


PARMREF = re.compile(r"ParmVar (0x[0-9a-f]+) '")
FUNCREF = re.compile(r"\b(?:Function|CXXMethod) 0x[0-9a-f]+ '((?:fn|lbl)_[0-9A-F]{8})'")


def coarse(tstr):
    """Coarse kind of an expression type string 'T':'desugared'."""
    m = re.search(r"'([^']*)'(?::'([^']*)')?", tstr)
    if not m:
        return ("other", "?")
    t = m.group(2) if m.group(2) is not None else m.group(1)
    t = re.sub(r"\b(const|volatile|struct|union|class|enum)\b", "", t).strip()
    t = re.sub(r"\s+", " ", t)
    if "(*)" in t or "(^)" in t:
        return ("ptr", ("fn", ("other", "?"), None, False))
    if t.endswith("*") or t.endswith("]") or t.endswith("&"):
        return ("ptr", ("other", "?"))
    if t in BUILTIN:
        return BUILTIN[t]
    return ("other", t)


def analyse_body(fn_node, params):
    """Definition body: indices of integer params cast to pointers, pointer-returned-as-int."""
    addr = {}
    for i, p in enumerate(params):
        m = re.match(r"ParmVarDecl (0x[0-9a-f]+)", p.text)
        if m:
            addr[m.group(1)] = i
    cast_params = set()
    ret_ptr = False
    for x in walk(fn_node):
        if "<IntegralToPointer>" in x.text:
            for y in walk(x):
                m = PARMREF.search(y.text)
                if m and m.group(1) in addr:
                    cast_params.add(addr[m.group(1)])
        if x.kind == "ReturnStmt" and x.kids:
            c = x.kids[0]
            while c.kind in ("ImplicitCastExpr", "CStyleCastExpr", "ParenExpr", "CXXStaticCastExpr",
                             "CXXReinterpretCastExpr", "CXXFunctionalCastExpr"):
                if "<PointerToIntegral>" in c.text:
                    ret_ptr = True
                    break
                if not c.kids:
                    break
                c = c.kids[0]
    return sorted(cast_params), ret_ptr


def collect_calls(root, out):
    """CallExpr nodes in a body -> out[name] list of (argkinds, result_used)."""
    parent = {}
    for x in walk(root):
        for c in x.kids:
            parent[id(c)] = x
    for x in walk(root):
        if x.kind != "CallExpr" or not x.kids:
            continue
        callee = x.kids[0]
        name = None
        for y in walk(callee):
            m = FUNCREF.search(y.text)
            if m:
                name = m.group(1)
                break
            if y.kind in ("CallExpr", "MemberExpr", "ArraySubscriptExpr", "UnaryOperator"):
                break
        if not name:
            continue
        args = [coarse(a.text) for a in x.kids[1:] if not a.kind.startswith("CXXDefaultArg")]
        p = parent.get(id(x))
        used = True
        while p is not None and p.kind in ("ParenExpr", "ExprWithCleanups"):
            p = parent.get(id(p))
        if p is None or p.kind in ("CompoundStmt", "ForStmt", "WhileStmt", "DoStmt", "IfStmt",
                                   "CaseStmt", "DefaultStmt", "LabelStmt", "SwitchStmt"):
            used = p is not None and p.kind in ("IfStmt", "WhileStmt", "DoStmt", "SwitchStmt", "ForStmt") \
                and p.kids and (p.kids[0] is x or (len(p.kids) > 1 and p.kids[-2] is x and p.kind != "IfStmt"))
            if p is not None and p.kind == "CompoundStmt":
                used = False
        elif "<ToVoid>" in p.text:
            used = False
        out.setdefault(name, []).append((args, used))


def parse_layouts(lines):
    """-fdump-record-layouts text -> {name: (size, align, sig)}"""
    out = {}
    i = 0
    n = len(lines)
    while i < n:
        if not lines[i].startswith("*** Dumping AST Record Layout"):
            i += 1
            continue
        i += 1
        head = None
        fields = []
        size = align = None
        while i < n:
            ln = lines[i]
            i += 1
            if "|" not in ln:
                if not ln.strip():
                    continue
                break
            off, _, rest = ln.partition("|")
            if head is None:
                head = re.sub(r"^\s*(struct|class|union) ", "", rest.strip())
                continue
            m = re.search(r"sizeof=(\d+)", rest)
            if m:
                size = int(m.group(1))
                m2 = re.search(r"\balign=(\d+)", rest)
                align = int(m2.group(1)) if m2 else None
                if not rest.rstrip().endswith("]"):
                    i += 1
                break
            ind = len(rest) - len(rest.lstrip(" "))
            if ind == 3:   # direct members only
                t = rest.strip()
                fk = "f" if "(*)" in t else "p" if "*" in t else "v"
                fields.append((off.strip(), fk))
        if head is not None and size is not None and "MacOSX.sdk" not in head and not head.startswith("_"):
            sig = (size, align, tuple(fields))
            if head in out and out[head] != sig:
                out[head] = ("ambiguous",)
            else:
                out[head] = sig
    return out


def mangled_names(text):
    """concatenated JSON objects -> list of (name, mangledName)"""
    dec = json.JSONDecoder()
    res = []
    i = 0
    n = len(text)
    while i < n:
        while i < n and text[i] in " \r\n\t":
            i += 1
        if i >= n:
            break
        if text.startswith("Dumping", i):
            i = text.find("\n", i) + 1 or n
            continue
        try:
            obj, j = dec.raw_decode(text, i)
        except ValueError:
            break
        res.append((obj.get("name", ""), obj.get("mangledName", "")))
        i = j
    return res


def flags_for(path, orig):
    lang = ["-x", "c++", "-std=gnu++17", "-fno-rtti"] if path.endswith((".cpp", ".cc", ".hpp")) \
        else ["-x", "c", "-std=gnu99"]
    inc = []
    if orig:
        inc += ["-I", os.path.relpath(os.path.join(CACHE, "orig_include"), ROOT)]
    inc += ["-Isrc", "-Iport/include"]
    return lang + inc + COMMON


def extract(path, orig, extra=()):
    """Run clang on one file (relative path) and reduce the dump."""
    fl = flags_for(path, orig) + list(extra)
    p = subprocess.run(["nice", "-n", "10", "clang"] + fl + DUMP + [path], cwd=ROOT,
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    out = p.stdout.decode("utf-8", "replace")
    err = p.stderr.decode("utf-8", "replace")
    errors = [l for l in err.splitlines() if " error: " in l or l.startswith("error:")]
    res = {"file": path, "rc": p.returncode, "nerr": len(errors), "errors": errors[:5],
           "decls": [], "calls": {}, "layouts": {}}
    lines = out.split("\n")
    # split: layout blocks and Dumping blocks
    lay_lines = []
    blocks = []
    cur = None
    in_lay = False
    for ln in lines:
        if ln.startswith("*** Dumping AST Record Layout"):
            in_lay = True
            lay_lines.append(ln)
            continue
        if in_lay:
            lay_lines.append(ln)
            if ln.rstrip().endswith("]") and ("sizeof=" in ln or "nvsize=" in ln):
                in_lay = False
            continue
        if ln.startswith("Dumping ") and ln.endswith(":"):
            cur = [ln[8:-1], []]
            blocks.append(cur)
            continue
        if cur is not None:
            cur[1].append(ln)
    res["layouts"] = {k: list(v) if v[0] != "ambiguous" else None
                      for k, v in parse_layouts(lay_lines).items()}
    mangled = None
    if path.endswith(".cpp"):
        pj = subprocess.run(["nice", "-n", "10", "clang"] + fl + JDUMP + [path], cwd=ROOT,
                            stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        mangled = mangled_names(pj.stdout.decode("utf-8", "replace"))
    seen = collections.Counter()
    mq = collections.defaultdict(list)
    if mangled is not None:
        for nm, mg in mangled:
            mq[nm].append(mg)
    loc = LocTracker()
    for qname, blines in blocks:
        name = qname.split("::")[-1]
        # top-level nodes: split at lines with no tree prefix
        tops = []
        for ln in blines:
            if not ln:
                continue
            if ln[0] not in "| `":
                tops.append([ln])
            elif tops:
                tops[-1].append(ln)
        if not tops:
            continue
        trees = [parse_tree(t, loc) for t in tops]
        d = trees[0]
        seen[name] += 1
        if not SYMRE.match(name):
            continue
        k = d.kind
        if k not in ("FunctionDecl", "VarDecl", "CXXMethodDecl"):
            continue
        tnode = trees[1] if len(trees) > 1 else None
        typ = canon(tnode) if tnode is not None else ("other", "?")
        m = re.search(r"\b" + name + r" '(.*)$", d.text)
        tail = m.group(1) if m else ""
        flags = tail.rsplit("'", 1)[-1].split()
        pre = d.text[:m.start()] if m else d.text
        spelled = quoted(d.text[m.start():])[0] if m else ""
        static = "static" in flags and k != "CXXMethodDecl"
        params = [c for c in d.kids if c.kind == "ParmVarDecl"]
        body = [c for c in d.kids if c.kind == "CompoundStmt"]
        is_def = bool(body) if k != "VarDecl" else ("extern" not in flags or "cinit" in flags or "callinit" in flags or "listinit" in flags)
        rec = {"name": name, "kind": "var" if k == "VarDecl" else "fn", "def": is_def,
               "file": d.file, "line": d.line, "type": typ, "spelled": spelled,
               "static": static, "implicit": " implicit " in pre,
               "used": " used " in pre or " referenced " in pre, "method": k == "CXXMethodDecl"}
        if k == "CXXMethodDecl" and typ[0] == "fn" and "static" not in flags:
            # implicit this: an integer-register pointer argument in front
            cls = qname.split("::")[-2] if "::" in qname else "?"
            ps = typ[2]
            rec["type"] = ("fn", typ[1], (("ptr", ("rec", cls, cls)),) + (ps or ()), typ[3])
        if mangled is not None:
            lst = mq.get(qname.split("::")[-1]) or mq.get(qname)
            idx = seen[name] - 1
            mg = lst[idx] if lst and idx < len(lst) else (lst[-1] if lst else "")
            rec["cxx"] = mg.startswith("_Z") or mg.startswith("__Z") or mg.startswith("?")
        else:
            rec["cxx"] = False
        if is_def and k != "VarDecl" and body:
            rec["cast_params"], rec["ret_ptr"] = analyse_body(d, params)
            collect_calls(body[0], res["calls"])
        elif k == "VarDecl":
            for c in d.kids:   # initialisers may call things
                collect_calls(c, res["calls"])
        res["decls"].append(rec)
    # calls: tag with this file; json-friendly
    res["calls"] = {k: v for k, v in res["calls"].items()}
    return res


def jsonable(o):
    if isinstance(o, tuple):
        return [jsonable(x) for x in o]
    if isinstance(o, list):
        return [jsonable(x) for x in o]
    if isinstance(o, dict):
        return {k: jsonable(v) for k, v in o.items()}
    return o


def tup(o):
    if isinstance(o, list):
        return tuple(tup(x) for x in o)
    return o


def work(args):
    path, orig, key, extra = args
    d = os.path.join(CACHE, "orig" if orig else "pc", key[:2])
    cp = os.path.join(d, key + ".json")
    if os.path.exists(cp):
        try:
            with open(cp) as f:
                return json.load(f)
        except (OSError, ValueError):
            pass
    try:
        r = extract(path, orig, extra)
    except Exception as e:   # keep going; report
        r = {"file": path, "rc": -1, "nerr": 1, "errors": ["sigcheck: %r" % (e,)], "decls": [],
             "calls": {}, "layouts": {}}
    os.makedirs(d, exist_ok=True)
    tmp = cp + ".%d.tmp" % os.getpid()
    with open(tmp, "w") as f:
        json.dump(jsonable(r), f)
    os.replace(tmp, cp)
    return json.loads(json.dumps(jsonable(r)))


# ---------------------------------------------------------------------------------------
# comparison

SEV = ["ok", "noproto", "fn-as-data", "ret-ignored", "arity-extra", "fnptr-sig", "fnptr-void",
       "ptr-int64", "float-width", "int-width", "struct", "struct-raw", "struct-opaque", "struct-layout-diff",
       "struct-size-diff", "linkage", "kind", "float-int", "float-promo", "arity", "ret",
       "struct-byval", "arr-ptr", "fnptr-int", "ptr-int"]
RANK = {c: i for i, c in enumerate(SEV)}
CRITICAL = {"ptr-int", "fnptr-int", "arr-ptr", "struct-byval", "ret", "arity", "float-int", "float-promo",
            "kind", "linkage"}
LAYOUT = {"struct-size-diff", "struct-layout-diff", "struct-opaque", "struct", "struct-raw"}
MINOR = {"int-width", "float-width", "ptr-int64", "fnptr-void", "fnptr-sig", "noproto", "arity-extra",
         "ret-ignored", "fn-as-data"}
GENERIC_PTEE = {("void",), ("int", 1, "s"), ("int", 1, "u"), ("other", "?")}


def wrapper(t):
    """compat wrappers of endian.h -> what they are for the ABI"""
    if t and t[0] == "rec":
        n = t[1]
        if n in ("p32arg", "p32ret"):
            return ("ptr", ("void",))
        if n.startswith("ptr32<") or n.startswith("bptr32<") or n in ("be32", "i32arg"):
            return ("int", 4, "u")
        if n == "be16":
            return ("int", 2, "u")
    return t


def render(t):
    if t is None:
        return "?"
    k = t[0]
    if k == "void":
        return "void"
    if k == "int":
        if t[2] == "e":
            return "enum"
        return ("s" if t[2] == "s" else "u") + str(8 * t[1])
    if k == "float":
        return "f%d" % (8 * t[1])
    if k == "ptr":
        if t[1][0] == "fn":
            return "fnptr " + render(t[1])
        return render(t[1]) + "*"
    if k == "arr":
        return "%s[%s]" % (render(t[1]), "" if t[2] is None else t[2])
    if k == "rec":
        return "struct " + t[1]
    if k == "fn":
        if t[2] is None:
            return "%s()noproto" % render(t[1])
        return "%s(%s%s)" % (render(t[1]), ", ".join(render(p) for p in t[2]), ", ..." if t[3] else "")
    if k == "call":
        return "call(%s)" % ", ".join(render(p) for p in t[1])
    return "/".join(str(x) for x in t[1:]) or k


class Ctx:
    """record layouts of the two files whose types are compared"""

    def __init__(self, lay_a, lay_b):
        self.a, self.b = lay_a, lay_b


def rec_info(lay, key, name):
    if lay is None:
        return None
    v = lay.get(key)
    if v is None and key != name:
        v = lay.get(name)
    if v is None:
        cand = [x for x in lay if x.endswith("::" + name)]
        if len(cand) == 1:
            v = lay[cand[0]]
    return tuple(tup(v)) if v else None


def cmp_rec(a, b, ctx, out, where):
    ia = rec_info(ctx.a, a[2], a[1])
    ib = rec_info(ctx.b, b[2], b[1])
    if a[1] == b[1]:
        if ia is None or ib is None or ia == ib:
            return
        cls = "struct-size-diff" if ia[0] != ib[0] else "struct-layout-diff"
    else:
        if ia is None or ib is None:
            cls = "struct-opaque"
        elif ia[0] != ib[0]:
            cls = "struct-size-diff"
        elif ia != ib:
            cls = "struct-layout-diff"
        else:
            cls = "struct"
    out.append((cls, "%s: %s(%s) vs %s(%s)" % (where, a[1], ia[0] if ia else "opaque",
                                                b[1], ib[0] if ib else "opaque")))


def cmp_type(a, b, ctx, out, where, depth=0):
    """a = declaration, b = reference (definition). Appends (class, detail)."""
    a, b = wrapper(a), wrapper(b)
    if a == b:
        return
    ka, kb = a[0], b[0]
    if "dep" in (ka, kb) or "other" in (ka, kb) and depth > 0:
        return
    if depth == 0 and where.startswith("var") and (ka == "rec") != (kb == "rec"):
        o_ = b if ka == "rec" else a
        if o_[0] == "ptr":
            out.append(("arr-ptr", "%s: %s vs %s (object vs pointer variable)" % (where, render(a), render(b))))
        else:
            out.append(("struct-raw", "%s: %s vs %s (global seen as raw bytes and as a struct)" % (
                where, render(a), render(b))))
        return
    if depth > 0 and (ka == "arr") != (kb == "arr"):
        # pointer to array vs pointer to element: compare the innermost elements
        while a[0] == "arr":
            a = wrapper(a[1])
        while b[0] == "arr":
            b = wrapper(b[1])
        if a == b:
            return
        ka, kb = a[0], b[0]
    # arrays inside pointees/params behave as pointers
    if depth > 0 or not where.startswith("var"):
        if ka == "arr" and depth == 0:
            a, ka = ("ptr", a[1]), "ptr"
        if kb == "arr" and depth == 0:
            b, kb = ("ptr", b[1]), "ptr"
    pa = ka in ("ptr", "arr", "mptr")
    pb = kb in ("ptr", "arr", "mptr")
    fa = ka == "ptr" and a[1][0] == "fn"
    fb = kb == "ptr" and b[1][0] == "fn"
    sfx = "" if depth == 0 else " (pointee)"
    if pa and pb:
        if ka == "arr" and kb == "arr":
            cmp_type(a[1], b[1], ctx, out, where + "[]", depth + 1)
            return
        if ka != kb and "mptr" not in (ka, kb):
            if depth > 0:
                return
            out.append(("arr-ptr", "%s: %s vs %s" % (where, render(a), render(b))))
            return
        if fa and fb:
            sub = []
            cmp_fn(a[1], b[1], ctx, sub, where + " fnptr")
            if any(RANK[c] >= RANK["int-width"] for c, _ in sub):
                out.append(("fnptr-sig", "%s: %s vs %s" % (where, render(a), render(b))))
            return
        if fa != fb:
            other = b[1] if fa else a[1]
            if other in GENERIC_PTEE:
                out.append(("fnptr-void", "%s: %s vs %s" % (where, render(a), render(b))))
            return
        if depth >= 2:
            return
        ta, tb = wrapper(a[1]), wrapper(b[1])
        if ta in GENERIC_PTEE or tb in GENERIC_PTEE:
            return
        cmp_type(ta, tb, ctx, out, where, depth + 1)
        return
    if pa or pb:
        p, o = (a, b) if pa else (b, a)
        if o[0] == "int":
            if p[0] == "ptr" and p[1][0] == "fn":
                cls = "fnptr-int" if o[1] <= 4 else "ptr-int64"
            else:
                cls = "ptr-int" if o[1] <= 4 else "ptr-int64"
            out.append((cls, "%s: %s vs %s%s%s" % (where, render(a), render(b), sfx,
                                                   " [def int]" if pa and not where.startswith("call") else "")))
        elif o[0] == "rec" and depth > 0:
            return
        elif o[0] == "rec":
            # PPC EABI passes a struct argument by reference, AAPCS64 by value (registers)
            out.append(("struct-byval", "%s: %s vs %s" % (where, render(a), render(b))))
        elif o[0] == "float":
            out.append(("float-int", "%s: %s vs %s%s" % (where, render(a), render(b), sfx)))
        return
    if ka == "int" and kb == "int":
        if a[1] != b[1]:
            out.append(("int-width", "%s: %s vs %s%s" % (where, render(a), render(b), sfx)))
        return
    if ka == "float" and kb == "float":
        if a[1] != b[1]:
            out.append(("float-width", "%s: %s vs %s%s" % (where, render(a), render(b), sfx)))
        return
    if {ka, kb} == {"int", "float"}:
        out.append(("float-int", "%s: %s vs %s%s" % (where, render(a), render(b), sfx)))
        return
    if ka == "rec" and kb == "rec":
        cmp_rec(a, b, ctx, out, where)
        return
    if "void" in (ka, kb):
        out.append(("ret" if where == "ret" else "kind", "%s: %s vs %s" % (where, render(a), render(b))))
        return
    if ka == "rec" or kb == "rec":
        if depth == 0:
            out.append(("struct-byval", "%s: %s vs %s" % (where, render(a), render(b))))
        return
    if ka == "fn" or kb == "fn":
        out.append(("kind", "%s: %s vs %s" % (where, render(a), render(b))))


def abi_seqs(params):
    """Split parameters by register class: (integer-register params, float-register params),
    each as [(position, type)]. PPC (r3-r10 / f1-f8) and AAPCS64 (x0-x7 / v0-v7) both assign
    the two classes independently, so only the order within a class matters."""
    ints, flts = [], []
    for i, p in enumerate(params):
        (flts if wrapper(p)[0] == "float" else ints).append((i, p))
    return ints, flts


def cmp_seq(da, db, ctx, out, cls_name):
    for (ia, ta), (ib, tb) in zip(da, db):
        lab = "arg%d" % (ib + 1) if ia == ib else "arg%d(decl arg%d)" % (ib + 1, ia + 1)
        cmp_type(ta, tb, ctx, out, lab)


def cmp_fn(a, b, ctx, out, where="", ret_used=True):
    if a[0] != "fn" or b[0] != "fn":
        out.append(("kind", "%s %s vs %s" % (where, render(a), render(b))))
        return
    ra, rb = wrapper(a[1]), wrapper(b[1])
    if ra != rb:
        sub = []
        if ra[0] == "void" and rb[0] != "void":
            sub.append(("ret-ignored", "ret: void vs %s" % render(rb)))
        elif ra[0] != "void" and rb[0] == "void":
            if ret_used:
                sub.append(("ret", "ret: %s vs void" % render(ra)))
        else:
            cmp_type(ra, rb, ctx, sub, "ret")
            if not ret_used:
                sub = [(c, d) for c, d in sub if c in LAYOUT]
        out.extend(sub)
    if a[2] is None or b[2] is None:
        if a[2] is None and b[2] is not None and len(b[2]) > 0 and not where:
            out.append(("noproto", "unprototyped declaration"))
        return
    if a[3] != b[3]:
        # variadic in the declaration only: the named arguments travel as usual (registers),
        # the definition never reads the variadic part (extra arguments of m2c callers)
        out.append(("arity-extra" if a[3] else "arity",
                    "%svariadic in %s only (Apple arm64 passes variadic arguments on the stack)"
                    % (where + " " if where else "", "declaration" if a[3] else "definition")))
    ia, fa = abi_seqs(a[2])
    ib, fb = abi_seqs(b[2])
    cmp_seq(ia, ib, ctx, out, "int")
    cmp_seq(fa, fb, ctx, out, "float")
    if (len(ia), len(fa)) != (len(ib), len(fb)):
        if len(a[2]) == len(b[2]):
            out.append(("float-int", "%sint/float params %d/%d vs %d/%d" % (
                where + " " if where else "", len(ia), len(fa), len(ib), len(fb))))
        elif len(ia) < len(ib) or len(fa) < len(fb):
            if not (b[3] and len(ia) >= len(ib) - 0 and len(fa) >= len(fb)):
                out.append(("arity", "%sdefinition reads %d int/%d float params, declaration passes %d/%d" % (
                    where + " " if where else "", len(ib), len(fb), len(ia), len(fa))))
        else:
            out.append(("arity-extra", "%sdeclaration passes %d int/%d float params, definition reads %d/%d" % (
                where + " " if where else "", len(ia), len(fa), len(ib), len(fb))))


def cmp_call(args, ref, ctx, out):
    """call through an unprototyped declaration: argument kinds vs the definition's params"""
    if ref[0] != "fn" or ref[2] is None:
        return
    ia, fa = abi_seqs(args)
    ib, fb = abi_seqs(ref[2])
    for (xa, x), (xb, p) in zip(fa, fb):
        if wrapper(p) == ("float", 4) and x == ("float", 8):
            out.append(("float-promo", "call arg%d: double passed, definition takes f32" % (xb + 1)))
    for (xa, x), (xb, p) in zip(ia, ib):
        p = wrapper(p)
        if x[0] == "other" or p[0] in ("other", "dep"):
            continue
        sub = []
        cmp_type(x if x[0] != "ptr" or x[1][0] == "fn" else ("ptr", ("void",)),
                 p if p[0] != "ptr" or p[1][0] == "fn" else ("ptr", ("void",)), ctx, sub, "call arg%d" % (xb + 1))
        out.extend((c, d) for c, d in sub if c in ("ptr-int", "fnptr-int", "struct-byval", "ptr-int64"))
    if len(ia) < len(ib) or len(fa) < len(fb):
        if not ref[3]:
            out.append(("arity", "call passes %d int/%d float args, definition reads %d/%d" % (
                len(ia), len(fa), len(ib), len(fb))))


def worst(classes):
    return max(classes, key=lambda c: RANK[c]) if classes else "ok"


def simple(t, depth=0):
    """(fixable mechanically, needs record forward decls)"""
    k = t[0]
    if k in ("void", "int", "float"):
        return True, False
    if k == "ptr":
        if t[1][0] == "rec":
            return True, True
        return simple(t[1], depth + 1)
    if k == "arr":
        return simple(t[1], depth + 1)
    if k == "fn":
        if t[2] is None:
            return False, False
        ok, fwd = simple(t[1], depth + 1)
        for p in t[2]:
            o, f = simple(p, depth + 1)
            ok, fwd = ok and o, fwd or f
        return ok, fwd
    return False, False


HOSTREF = os.path.join("port", "include", "fe10", "host_decls.h")


def rank_path(p):
    if p.startswith("port/"):
        return 3   # fe10/host_decls.h: only for symbols without a C definition
    return 2 if "/wip/" in p else 1 if "/equiv/" in p else 0


def region_of(p):
    parts = p.split("/")
    if len(parts) > 2 and parts[0] == "src" and parts[1] == "game":
        r = parts[2]
        return "auto" if r == "auto" else r.split("_")[0]
    return "?"


def load_symbols():
    syms = {}
    path = os.path.join(ROOT, "config", "RFEE01", "symbols.base.txt")
    if not os.path.exists(path):
        path = os.path.join(ROOT, "config", "RFEE01", "symbols.txt")
    for line in open(path):
        m = re.match(r"(\S+) = \.(\w+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?", line)
        if m:
            syms[m.group(1)] = (m.group(2), int(m.group(5) or "0", 16), m.group(4))
    return syms


def asm_kinds():
    """lbl name -> 'ptr' (only relocation words), 'vtable', 'mixed', 'plain', 'bss'"""
    asm = os.path.join(ROOT, "build", "RFEE01", "asm")
    if not os.path.isdir(asm):
        return {}
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from gen_data import parse_asm_objects   # noqa: E402
    out = {}
    for name, o in parse_asm_objects(asm).items():
        items = o["items"]
        rel = sum(1 for k, _ in items if k == "reloc")
        if o["section"] in (".bss", ".sbss", ".sbss2") or not items:
            out[name] = "bss"
        elif rel == 0:
            out[name] = "plain"
        elif rel == len(items):
            out[name] = "ptr" if rel > 0 else "plain"
        else:
            # MWCC vtable: two zero words, then slots
            if len(items) >= 3 and all(k == "reloc" for k, _ in items[2:]):
                out[name] = "vtable"
            else:
                out[name] = "mixed"
    return out


def header_hash():
    h = hashlib.sha1(VERSION.encode())
    with open(os.path.abspath(__file__), "rb") as f:
        h.update(f.read())
    for p in sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.h"), recursive=True) +
                    glob.glob(os.path.join(ROOT, "port", "include", "**", "*.h"), recursive=True)):
        if "/src/tu/" in p:
            continue
        with open(p, "rb") as f:
            h.update(p.encode() + f.read())
    return h.hexdigest()


def prepare_orig():
    d = os.path.join(CACHE, "orig_include")
    os.makedirs(d, exist_ok=True)
    src = open(os.path.join(ROOT, "port", "include", "mwcc_compat.h")).read()
    dst = re.sub(r"(?m)^#define TARGET_PC\b.*$", "/* TARGET_PC left undefined: original code */", src)
    p = os.path.join(d, "mwcc_compat.h")
    if not os.path.exists(p) or open(p).read() != dst:
        with open(p, "w") as f:
            f.write(dst)


def game_files():
    fs = []
    for p in glob.glob(os.path.join(ROOT, "src", "game", "**", "*"), recursive=True):
        if p.endswith((".c", ".cpp")) and os.path.isfile(p):
            fs.append(os.path.relpath(p, ROOT))
    return sorted(fs)


def run_files(files, orig, jobs, quiet=False, extra=()):
    hh = header_hash()
    tasks = []
    for p in files:
        with open(os.path.join(ROOT, p), "rb") as f:
            k = hashlib.sha1(hh.encode() + p.encode() + f.read() + (b"orig" if orig else b"pc")
                             + " ".join(extra).encode()).hexdigest()
        tasks.append((p, orig, k, tuple(extra)))
    res = {}
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=jobs) as ex:
        for i, r in enumerate(ex.map(work, tasks, chunksize=4)):
            res[r["file"]] = r
            if not quiet and (i + 1) % 200 == 0:
                print("  %d/%d files (%.0fs)" % (i + 1, len(tasks), time.time() - t0), file=sys.stderr)
    if not orig and os.path.exists(os.path.join(ROOT, HOSTREF)):
        # host types of asm-only symbols (P2 step 3a): treated as their definitions
        r = extract(HOSTREF, False, extra)
        for d in r["decls"]:
            d["def"] = True
            d["hostref"] = True
        r["calls"] = {}
        res[HOSTREF] = r
    return res


ERRKINDS = [
    ("operator new(u32): size_t is 64-bit", r"'operator new(\[\])?' takes type size_t"),
    ("MWCC absolute-address variable (`x : 0xCC008000`)", r"expected ';' after top level declarator"),
    ("MWCC asm block", r"MS-style inline assembly|expected '\(' after 'asm'"),
    ("goto/case jumps over C++ initialisation", r"cannot jump from"),
    ("fn->void* (C++ implicit conversion)", r"assigning to '(const )?void \*' from incompatible type '[^']*\('|" r"cannot initialize a parameter of type '(const )?void \*' with an (l|r)value of type '.*\(.*\)'|no matching function for call|cannot initialize .* of type '(const )?void \*' with an (l|r)value of type '[^']*\([^']*\)"),
    ("MWCC asm block", r"asm|expected '\(' after 'asm'|unknown register name|invalid instruction|instruction"),
    ("__builtin_va_info / va_list", r"va_info|va_list|__va_arg"),
    ("alloca", r"alloca"),
    ("templates in extern \"C\"", r"templates must have C\+\+ linkage|template.*linkage"),
    ("redefinition / conflicting types", r"redefinition|conflicting types|functions that differ only in their return type"),
]


def classify_err(e):
    for k, rx in ERRKINDS:
        if re.search(rx, e):
            return k
    return "other"


def load_defok():
    """tools/port/sigcheck_defok.txt: definitions reviewed against the asm (P2 step 3a) whose
    host types are authoritative: never `fix=def` (body evidence and majority vote ignored),
    so the declarations become `auto` rows for sigfix.py."""
    out = set()
    p = os.path.join(ROOT, "tools", "port", "sigcheck_defok.txt")
    if os.path.exists(p):
        for line in open(p):
            line = line.split("#", 1)[0].strip()
            if line:
                out.add(line.split()[0])
    return out


def analyse(results, symfilter=None):
    """results: file -> extraction. Returns (rows, info)."""
    syms = load_symbols()
    akind = asm_kinds()
    defok = load_defok()
    decls = collections.defaultdict(list)    # name -> [(file_of_tu, rec)]
    calls = collections.defaultdict(list)    # name -> [(tu file, args, used)]
    lay = {}
    for f, r in results.items():
        lay[f] = {k: tup(v) if v else None for k, v in r["layouts"].items()}
        for d in r["decls"]:
            d = dict(d)
            d["type"] = tup(d["type"])
            d["tu"] = f
            if not d["file"]:
                d["file"] = f
            decls[d["name"]].append(d)
        for n, lst in r["calls"].items():
            for args, used in lst:
                calls[n].append((f, tup(args), used))
    rows = []
    info = collections.Counter()
    symstat = {}
    for name in sorted(decls):
        if symfilter and not any(re.fullmatch(s, name) for s in symfilter):
            continue
        ds = [d for d in decls[name] if not d["static"]]
        if not ds:
            continue
        # unique per (declaring file, line, type): headers are seen from many TUs
        uniq = {}
        for d in ds:
            key = (d["file"], d["line"], d["def"], json.dumps(d["type"]))
            uniq.setdefault(key, d)
        ds = list(uniq.values())
        if any(d["def"] and not d.get("hostref") for d in ds):
            ds = [d for d in ds if not d.get("hostref")]
        defs = [d for d in ds if d["def"]]
        defs.sort(key=lambda d: (rank_path(d["file"]), d["file"]))
        ref = defs[0] if defs else None
        conflict = False
        fixbase = None
        ref_type = None
        ref_lay = None
        if ref:
            ref_type = ref["type"]
            ref_lay = lay.get(ref["tu"])
            for o in defs[1:]:
                sub = []
                if ref["kind"] == "fn":
                    cmp_fn(o["type"], ref_type, Ctx(lay.get(o["tu"]), ref_lay), sub)
                else:
                    cmp_type(o["type"], ref_type, Ctx(lay.get(o["tu"]), ref_lay), sub, "var")
                if any(c in CRITICAL for c, _ in sub):
                    conflict = True
        else:
            # no C definition: the most common declaration, preferring one that fits the asm
            # object (a single 4-byte relocation is a pointer variable, anything larger an array)
            cnt = collections.Counter(json.dumps(d["type"]) for d in ds)
            ak0, sym0 = akind.get(name), syms.get(name)

            def fits(t):
                t = wrapper(tup(json.loads(t)))
                if not ak0 or not sym0 or t[0] == "fn":
                    return 0
                if ak0 == "ptr" and sym0[1] == 4:
                    return 1 if t[0] == "ptr" else 0
                if ak0 == "ptr":
                    return 1 if t[0] == "arr" and wrapper(t[1])[0] in ("ptr", "arr") else 0
                if ak0 in ("plain", "mixed", "vtable") and sym0[1] > 4:
                    return 1 if t[0] in ("arr", "rec") else 0
                return 0
            best = max(cnt, key=lambda t: (fits(t), cnt[t]))
            ref_type = tup(json.loads(best))
            refd = [d for d in ds if json.dumps(d["type"]) == best][0]
            ref_lay = lay.get(refd["tu"])
            fixbase = "nodef"
        defwrong = bool(ref and (ref.get("cast_params") or ref.get("ret_ptr"))) and name not in defok
        sym = syms.get(name)
        ak = akind.get(name)
        cxx_ref = ref["cxx"] if ref else None
        # per-declaration comparison
        used_by_file = collections.defaultdict(lambda: False)
        noproto_calls = collections.defaultdict(list)
        for tu, args, used in calls.get(name, []):
            if used:
                used_by_file[tu] = True
            noproto_calls[tu].append(args)
        nbad = 0
        row0 = len(rows)
        for d in ds:
            if ref is not None and d is ref:
                continue
            out = []
            ctx = Ctx(lay.get(d["tu"]), ref_lay)
            if d["kind"] == "fn" and ref_type and ref_type[0] == "fn":
                ruse = used_by_file[d["tu"]] or d["tu"] not in noproto_calls
                cmp_fn(d["type"], ref_type, ctx, out, "", ruse)
                if d["type"][2] is None:
                    # judge the calls made through this unprototyped declaration
                    callout = []
                    for args in noproto_calls.get(d["tu"], []):
                        cmp_call(args, ref_type, ctx, callout)
                    out = [x for x in out if x[0] != "noproto"] + callout
                    if not callout and ref_type[2]:
                        out.append(("noproto", "unprototyped, calls look compatible"))
            elif d["kind"] == "var" and ref_type and ref_type[0] != "fn":
                cmp_type(d["type"], ref_type, ctx, out, "var")
            elif ref_type and (ref_type[0] == "fn") != (d["kind"] == "fn"):
                if d["kind"] == "var" and d["type"][0] == "arr":
                    out.append(("fn-as-data", "array declaration of a function (address use)"))
                else:
                    out.append(("kind", "%s %s vs %s" % (d["kind"], render(d["type"]), render(ref_type))))
            # asm-only data: check against the object's contents
            if not ref and d["kind"] == "var" and ak:
                t = wrapper(d["type"])
                el = t[1] if t[0] == "arr" else t
                if ak == "ptr" and t[0] == "int" and t[1] <= 4:
                    out.append(("ptr-int", "var: %s, asm object holds pointers" % render(t)))
                elif ak == "ptr" and t[0] == "arr" and el[0] == "int" and el[1] <= 4:
                    out.append(("ptr-int", "var: %s, asm object holds pointers" % render(t)))
            if ref is not None and d["cxx"] != cxx_ref and not d["method"] and not ref["method"]:
                out.append(("linkage", "%s vs %s" % ("C++" if d["cxx"] else "C", "C++" if cxx_ref else "C")))
            # collapse: worst per class
            classes = collections.OrderedDict()
            for c, det in out:
                classes.setdefault(c, []).append(det)
            if not classes:
                info["ok"] += 1
                continue
            cls = worst(classes)
            if cls == "ok":
                info["ok"] += 1
                continue
            nbad += 1 if cls not in MINOR else 0
            # how to fix
            if conflict:
                fix = "conflict"
            elif defwrong and ref and ref["kind"] == "fn" and any(
                    re.search(r"\barg%d[:(]" % (i + 1), det) for i in ref.get("cast_params", [])
                    for dets in classes.values() for det in dets) \
                    or (defwrong and ref.get("ret_ptr") and any(det.startswith("ret") for dets in classes.values() for det in dets)):
                fix = "def"
            elif fixbase:
                fix = fixbase
            elif ref and "/wip/" in ref["file"] and cls in CRITICAL:
                fix = "draft-def"   # the only definition is a wip/ draft: its signature is a guess
            elif cls in ("noproto",) or (d["kind"] == "fn" and d["type"][2] is None):
                fix = "call"
            elif cls == "linkage":
                fix = "auto"
            else:
                ok, fwd = simple(ref_type)
                if cls in LAYOUT and not ok:
                    fix = "header"
                elif cls in LAYOUT and any(det for dets in classes.values() for det in dets
                                           if re.search(r": (\S+)\(.*\) vs \1\(", det)):
                    fix = "header"   # same-named local copy with another layout
                else:
                    fix = ("auto+fwd" if fwd else "auto") if ok else "header"
            detail = "; ".join("%s" % det for c in sorted(classes, key=lambda c: -RANK[c]) for det in classes[c])
            rows.append({
                "symbol": name, "file": d["file"], "line": d["line"], "region": region_of(d["file"]),
                "draft": "wip" if "/wip/" in d["file"] else "equiv" if "/equiv/" in d["file"] else "",
                "class": cls, "fix": fix,
                "decl_type": render(d["type"]) if not (d["kind"] == "fn" and d["type"][2] is None and noproto_calls.get(d["tu"]))
                else render(d["type"]) + " calls " + " | ".join(sorted(set(render(("call", a)) for a in noproto_calls[d["tu"]])))[:300],
                "def_type": render(ref_type) if ref_type else "",
                "def_file": (ref["file"] if ref else ("asm:%s" % ak if ak else "majority")),
                "detail": detail, "cxx": d["cxx"],
            })
        # majority vote: most prototyped declarations disagree with the definition in a
        # critical way -> the definition is the suspect side (typical m2c `s32 arg0` pointer,
        # or a `void` draft that drops a tail call's result)
        mine = rows[row0:] if ref else []
        proto = [d for d in ds if d is not ref and not (d["kind"] == "fn" and d["type"][2] is None)]
        crit = [r for r in mine if r["class"] in CRITICAL and r["fix"] not in ("call", "conflict")
                and ("[def int]" in r["detail"] or re.search(r"\bret: \S.* vs void\b", r["detail"]))]
        defmaj = bool(ref) and len(crit) >= 2 and len(crit) * 2 >= len(proto) and len(proto) > 0 \
            and name not in defok and not ref.get("hostref")
        if defmaj:
            for r in crit:
                r["fix"] = "def"
                r["detail"] += " [definition disagrees with %d of %d declarations]" % (len(crit), len(proto))
        symstat[name] = {"ndecl": len(ds), "def": bool(ref) and not ref.get("hostref"), "conflict": conflict, "defwrong": defwrong,
                         "defmaj": defmaj, "deffile": ref["file"] if ref else "",
                         "cxx": any(d["cxx"] for d in ds), "nbad": nbad}
    return rows, info, symstat, lay


# ---------------------------------------------------------------------------------------
# reporting

def write_tsv(rows, path):
    cols = ["symbol", "file", "line", "region", "draft", "class", "fix", "decl_type", "def_type", "def_file", "detail"]
    with open(path, "w") as f:
        f.write("\t".join(cols) + "\n")
        for r in sorted(rows, key=lambda r: (-RANK[r["class"]], r["symbol"], r["file"])):
            f.write("\t".join(str(r[c]).replace("\t", " ") for c in cols) + "\n")


def struct_copies(results):
    """record name -> {layout sig: [files]} over all files' complete records (game files only)"""
    seen = collections.defaultdict(lambda: collections.defaultdict(set))
    for f, r in results.items():
        for name, sig in r["layouts"].items():
            if sig is None or name.startswith("(unnamed") or "<" in name or name.startswith("__"):
                continue
            seen[name][json.dumps(sig)].add(f)
    return seen


def summary(rows, info, symstat, results, args, elapsed, mode):
    L = []
    files = list(results)
    nerr = [f for f in files if results[f]["nerr"]]
    L.append("Mode: %s; files analysed: %d (%d exact, %d equiv, %d wip); clang time %.0f s with %d jobs."
             % (mode, len(files), sum(1 for f in files if rank_path(f) == 0),
                sum(1 for f in files if rank_path(f) == 1), sum(1 for f in files if rank_path(f) == 2),
                elapsed, args.jobs))
    nsym = len(symstat)
    nfn = sum(1 for s in symstat if s.startswith("fn_"))
    L.append("Symbols declared: %d (%d fn_, %d lbl_); with a C definition: %d; declarations compared: %d "
             "(ok %d, findings %d)." % (nsym, nfn, nsym - nfn, sum(1 for s in symstat.values() if s["def"]),
                                         info["ok"] + len(rows), info["ok"], len(rows)))
    cxx = sum(1 for s in symstat.values() if s["cxx"])
    L.append("C++-mangled symbols (some declaration has C++ linkage): %d; linkage mismatches: %d rows." %
             (cxx, sum(1 for r in rows if r["class"] == "linkage")))
    L.append("")
    L.append("### Findings per class")
    L.append("")
    L.append("| class | tier | rows | symbols | rows in non-draft files | fix: auto / auto+fwd / header / def / draft-def / conflict / nodef / call |")
    L.append("|---|---|---|---|---|---|")
    byc = collections.defaultdict(list)
    for r in rows:
        byc[r["class"]].append(r)
    for c in sorted(byc, key=lambda c: -RANK[c]):
        rs = byc[c]
        fx = collections.Counter(r["fix"] for r in rs)
        tier = "critical" if c in CRITICAL else "layout" if c in LAYOUT else "minor"
        L.append("| %s | %s | %d | %d | %d | %s |" % (
            c, tier, len(rs), len(set(r["symbol"] for r in rs)), sum(1 for r in rs if not r["draft"]),
            " / ".join(str(fx[k]) for k in ("auto", "auto+fwd", "header", "def", "draft-def", "conflict", "nodef", "call"))))
    L.append("")
    L.append("### Per region (rows; critical / layout / minor)")
    L.append("")
    L.append("| region | critical | layout | minor | ptr-int | files with findings |")
    L.append("|---|---|---|---|---|---|")
    byr = collections.defaultdict(list)
    for r in rows:
        byr[r["region"]].append(r)
    for reg in sorted(byr):
        rs = byr[reg]
        L.append("| %s | %d | %d | %d | %d | %d |" % (
            reg, sum(1 for r in rs if r["class"] in CRITICAL), sum(1 for r in rs if r["class"] in LAYOUT),
            sum(1 for r in rs if r["class"] in MINOR), sum(1 for r in rs if r["class"] == "ptr-int"),
            len(set(r["file"] for r in rs))))
    L.append("")
    L.append("### Fixability (critical + layout rows)")
    L.append("")
    imp = [r for r in rows if r["class"] not in MINOR]
    fx = collections.Counter(r["fix"] for r in imp)
    for k, txt in (("auto", "declaration can be rewritten from the definition"),
                   ("auto+fwd", "same, plus a forward declaration of a record name"),
                   ("header", "needs the definition's record type (shared header)"),
                   ("def", "definition looks wrong (int parameter cast to pointer / pointer returned as int)"),
                   ("draft-def", "the only C definition is a wip/ draft (its signature may be the wrong side)"),
                   ("conflict", "several C definitions disagree"),
                   ("nodef", "no C definition (asm data or majority of declarations)"),
                   ("call", "call through an unprototyped declaration")):
        L.append("* `%s`: %d -- %s" % (k, fx[k], txt))
    L.append("")
    L.append("### Top 40 symbols by critical/layout declarations")
    L.append("")
    L.append("| symbol | bad decls | classes | definition | def type |")
    L.append("|---|---|---|---|---|")
    bys = collections.defaultdict(list)
    for r in imp:
        bys[r["symbol"]].append(r)
    for s, rs in sorted(bys.items(), key=lambda kv: -len(kv[1]))[:40]:
        cc = collections.Counter(r["class"] for r in rs)
        L.append("| %s | %d | %s | %s | `%s` |" % (s, len(rs), ", ".join("%s %d" % kv for kv in cc.most_common()),
                                                 rs[0]["def_file"], rs[0]["def_type"][:80]))
    L.append("")
    L.append("### Definitions that look wrong (integer parameter used as pointer, pointer returned as int)")
    L.append("")
    dw = [s for s, v in symstat.items() if v["defwrong"]]
    dm = [s for s, v in symstat.items() if v["defmaj"]]
    auto_defs = {s for s, v in symstat.items() if v["deffile"].startswith("src/game/auto/")}
    wip_defs = {s for s, v in symstat.items() if "/wip/" in v["deffile"]}
    L.append("* body evidence (integer parameter cast to a pointer, or pointer returned as integer): "
             "%d definitions, %d of them with findings" % (len(dw), sum(1 for s in dw if s in bys)))
    L.append("* majority vote (at least 2 and half of the prototyped declarations have a pointer where the "
             "definition has a 32-bit integer, or use a value the definition does not return): "
             "%d definitions (%d in auto/, %d in wip/)" % (len(dm), sum(1 for s in dm if s in auto_defs),
                                                          sum(1 for s in dm if s in wip_defs)))
    L.append("* symbols with several C definitions that disagree critically: %d" %
             sum(1 for v in symstat.values() if v["conflict"]))
    L.append("")
    L.append("### Struct copies with diverging host layouts (top 30 names)")
    L.append("")
    sc = struct_copies(results)
    div = [(n, v) for n, v in sc.items() if len(v) > 1]
    L.append("%d record names are defined in more than one file with different host layouts "
             "(names compared, so unrelated structs that share a name are counted too)." % len(div))
    L.append("")
    L.append("| record | layouts | files | host sizes |")
    L.append("|---|---|---|---|")
    for n, v in sorted(div, key=lambda kv: (-len(kv[1]), -sum(len(x) for x in kv[1].values())))[:30]:
        sizes = sorted(set(json.loads(k)[0] for k in v))
        L.append("| %s | %d | %d | %s |" % (n, len(v), sum(len(x) for x in v.values()), ", ".join(map(str, sizes))))
    L.append("")
    L.append("### Files clang cannot parse")
    L.append("")
    ek = collections.Counter()
    for f in nerr:
        ek[classify_err(results[f]["errors"][0] if results[f]["errors"] else "")] += 1
    L.append("%d files with errors (%d non-draft). First error by kind: %s." % (
        len(nerr), sum(1 for f in nerr if rank_path(f) == 0), ", ".join("%s %d" % kv for kv in ek.most_common())))
    L.append("")
    oth = collections.Counter(re.sub(r"'[^']*'", "'X'", results[f]["errors"][0].split(" error: ", 1)[-1])
                              for f in nerr if results[f]["errors"] and classify_err(results[f]["errors"][0]) == "other")
    if oth:
        L.append("")
        L.append("Most common `other` first errors: " + "; ".join("%s (%d)" % kv for kv in oth.most_common(6)) + ".")
        L.append("")
    L.append("Their declarations are still analysed (clang keeps the AST), but types that failed are")
    L.append("unreliable. Full list with first error: `build/port/sigcheck/errors-%s.tsv`." % mode)
    return "\n".join(L)


def m1_sources():
    txt = open(os.path.join(ROOT, "port", "CMakeLists.txt")).read()
    m = re.search(r"set\(FE10_M1_SOURCES(.*?)\n\)", txt, re.S)
    out = []
    for line in m.group(1).splitlines():
        line = line.split("#")[0].strip()
        if line:
            out.append("src/game/" + line)
    return out


def validate_m1(args, all_files):
    """Run both modes; symbols whose declarations in M1 files change between modes are the
    M1 prototype fixes. Count their findings in each mode."""
    m1 = m1_sources()
    tp = [f for f in all_files if "TARGET_PC" in open(os.path.join(ROOT, f), errors="replace").read()]
    pc = run_files(all_files, False, args.jobs, True)
    prepare_orig()
    orig_sub = run_files(tp, True, args.jobs, True)
    orig = dict(pc)
    orig.update(orig_sub)
    # symbols whose declaration/definition types differ between the modes in M1 files
    changed = set()
    for f in tp:
        a = {(d["name"], d["line"] if False else 0, d["def"], d["file"]): json.dumps(d["type"]) for d in pc[f]["decls"]}
        b = {(d["name"], 0, d["def"], d["file"]): json.dumps(d["type"]) for d in orig[f]["decls"]}
        for k in set(a) | set(b):
            if a.get(k) != b.get(k):
                changed.add(k[0])
    rows_pc, _, _, _ = analyse(pc, None)
    rows_or, _, _, _ = analyse(orig, None)
    m1set = set(m1) | set(tp)

    def bad(rows):
        out = collections.defaultdict(list)
        for r in rows:
            if r["symbol"] in changed and r["class"] not in MINOR and r["file"] in m1set:
                out[r["symbol"]].append(r)
        return out
    bp, bo = bad(rows_pc), bad(rows_or)
    L = ["M1 validation: %d files with TARGET_PC blocks, %d symbols whose declarations differ between "
         "TARGET_PC=1 and the original code." % (len(tp), len(changed)),
         "* original code (TARGET_PC undefined): %d of them flagged (%d critical/layout rows in M1 files)"
         % (len(bo), sum(len(v) for v in bo.values())),
         "* TARGET_PC=1: %d of them still flagged (%d rows)" % (len(bp), sum(len(v) for v in bp.values())),
         ""]
    L.append("| symbol | original: classes | TARGET_PC=1: classes |")
    L.append("|---|---|---|")
    for s in sorted(changed):
        co = collections.Counter(r["class"] for r in bo.get(s, []))
        cp = collections.Counter(r["class"] for r in bp.get(s, []))
        L.append("| %s | %s | %s |" % (s, ", ".join("%s %d" % kv for kv in co.items()) or "ok",
                                      ", ".join("%s %d" % kv for kv in cp.items()) or "ok"))
    return "\n".join(L), bp, bo


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--files", action="append", help="fnmatch glob on repo-relative paths (repeatable)")
    ap.add_argument("--symbol", action="append", help="symbol name or regex (repeatable)")
    ap.add_argument("--orig", action="store_true", help="original code: TARGET_PC undefined")
    ap.add_argument("--tsv", default=os.path.join(ROOT, "docs", "port", "sigcheck.tsv"))
    ap.add_argument("--md", default=os.path.join(ROOT, "docs", "port", "SIGCHECK.md"))
    ap.add_argument("--no-write", action="store_true")
    ap.add_argument("--cflags", default="", help="extra clang flags (space separated), e.g. -fms-compatibility")
    ap.add_argument("--validate-m1", action="store_true")
    args = ap.parse_args()
    if not os.path.isdir(os.path.join(ROOT, "src", "game")):
        sys.exit("run from the repository (src/game missing)")
    files = game_files()
    if args.validate_m1:
        txt, _, _ = validate_m1(args, files)
        print(txt)
        if not args.no_write:
            replace_section(args.md, "M1", txt)
        return
    if args.orig:
        prepare_orig()
    t0 = time.time()
    # all files are needed for the definition index; --files restricts the reported decls
    res = run_files(files, args.orig, args.jobs, extra=args.cflags.split())
    elapsed = time.time() - t0
    rows, info, symstat, _ = analyse(res, args.symbol)
    if args.files:
        rows = [r for r in rows if any(fnmatch.fnmatch(r["file"], g) for g in args.files)]
    mode = "orig" if args.orig else "pc"
    os.makedirs(CACHE, exist_ok=True)
    errname = "errors-%s%s.tsv" % (mode, "-" + re.sub(r"[^\w=-]+", "_", args.cflags.strip()) if args.cflags.strip() else "")
    with open(os.path.join(CACHE, errname), "w") as f:
        f.write("file\tnerr\tkind\tfirst error\n")
        for p in sorted(res):
            if res[p]["nerr"]:
                e = res[p]["errors"][0] if res[p]["errors"] else ""
                f.write("%s\t%d\t%s\t%s\n" % (p, res[p]["nerr"], classify_err(e), e))
    txt = summary(rows, info, symstat, res, args, elapsed, mode)
    print(txt)
    if not args.no_write and not args.files and not args.symbol:
        if args.orig or args.cflags.strip():
            p = os.path.join(CACHE, "sigcheck-%s%s.tsv" % (mode, "-extra" if args.cflags.strip() else ""))
            write_tsv(rows, p)
            print("rows written to", os.path.relpath(p, ROOT))
        else:
            write_tsv(rows, args.tsv)
            replace_section(args.md, "SUMMARY-" + mode.upper(), txt)
    elif not args.no_write:
        p = os.path.join(CACHE, "sigcheck-filtered.tsv")
        write_tsv(rows, p)
        print("rows written to", os.path.relpath(p, ROOT))


def replace_section(md, tag, txt):
    begin, end = "<!-- AUTOGEN %s BEGIN -->" % tag, "<!-- AUTOGEN %s END -->" % tag
    body = open(md).read() if os.path.exists(md) else ""
    block = "%s\n%s\n%s" % (begin, txt, end)
    if begin in body and end in body:
        body = body[:body.index(begin)] + block + body[body.index(end) + len(end):]
    else:
        body = body.rstrip("\n") + "\n\n" + block + "\n"
    with open(md, "w") as f:
        f.write(body)


if __name__ == "__main__":
    main()
