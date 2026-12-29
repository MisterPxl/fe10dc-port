#!/usr/bin/env python3
"""Find Wii tail-call forwarders whose host drafts may drop arguments.

A tiny Wii function like

    lwz r12, 0x4(r3)      # vptr
    lwz r12, 0x90(r12)    # slot
    mtctr r12
    bctr                  # tail call, r4..r10 / f1..f8 untouched

passes its caller's 2nd.. arguments on to the virtual callee unchanged.  C/C++
drafts often spell that `o->v90();`, so on the host the callee gets garbage.

This scans build/RFEE01/asm (`.fn` blocks) for functions that end in a `bctr`
reached without a call (bl) and without writing r4..r10 or f1..f8, resolves the
ctr target symbolically (this / member object / adjusted this, vptr offset,
slot), looks up the host source in build/port-gfx/hostgen/selection.tsv and
the parameter count of the definition the host compiles (TARGET_PC branch),
and estimates which argument registers the slot's implementations read.

usage: tools/port/forwarders.py [--tsv] [--all]
  default output: one line per forwarder
  --tsv           tab-separated (for scripting)
  --all           also list forwarders whose host source could not be parsed
"""
import os
import re
import sys
from collections import defaultdict
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from names import addresses  # noqa: E402  (the sources call functions by name, this tool by address)

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ASM = os.path.join(ROOT, "build/RFEE01/asm")
SEL = os.path.join(ROOT, "build/port-gfx/hostgen/selection.tsv")

ARG_GPR = ["r%d" % i for i in range(4, 11)]
ARG_FPR = ["f%d" % i for i in range(1, 9)]
ARG_REGS = set(ARG_GPR + ARG_FPR)

INS_RE = re.compile(r"^/\*\s*([0-9A-F]{8})\s+[0-9A-F]+\s+(?:[0-9A-F]{2}\s+){4}\*/\s*(\S+)\s*(.*)$")
FN_RE = re.compile(r"^\.fn\s+(\S+?),")
OBJ_RE = re.compile(r"^\.obj\s+(\S+?),")
SIZE_RE = re.compile(r"size:\s*0x([0-9A-Fa-f]+)")
MEM_RE = re.compile(r"^(-?(?:0x[0-9A-Fa-f]+|\d+))\((r\d+)\)$")

# mnemonics whose first operand is not a destination register
NO_DEST = re.compile(r"^(st|cmp|tw|dc|ic|sync|isync|eieio|mt|b|crxor|crset|crclr|cror|crand|crnot|psq_st|nop|sc|rfi)")


def parse_int(s):
    s = s.strip()
    neg = s.startswith("-")
    if neg:
        s = s[1:]
    v = int(s, 16) if s.lower().startswith("0x") else int(s)
    return -v if neg else v


def load_asm():
    """name -> (size, [(addr, mnem, [ops])]); data objects: label -> [(off, sym)]"""
    funcs, objs = {}, {}
    for dp, _, fs in os.walk(ASM):
        for f in sorted(fs):
            if not f.endswith(".s"):
                continue
            cur = cur_obj = None
            size = 0
            off = 0
            for line in open(os.path.join(dp, f), errors="replace"):
                line = line.rstrip("\n")
                m = SIZE_RE.search(line) if line.startswith("#") else None
                if m:
                    size = int(m.group(1), 16)
                    continue
                m = FN_RE.match(line)
                if m:
                    cur = m.group(1)
                    ins = []
                    continue
                if line.startswith(".endfn"):
                    if cur and cur not in funcs:
                        funcs[cur] = (size, ins)
                    cur = None
                    continue
                m = OBJ_RE.match(line)
                if m:
                    cur_obj = m.group(1)
                    ents, off = [], 0
                    continue
                if line.startswith(".endobj"):
                    if cur_obj and cur_obj not in objs:
                        objs[cur_obj] = ents
                    cur_obj = None
                    continue
                if cur:
                    m = INS_RE.match(line.strip())
                    if m:
                        ops = [o.strip() for o in m.group(3).split(",")] if m.group(3) else []
                        ins.append((int(m.group(1), 16), m.group(2), ops))
                elif cur_obj:
                    s = line.strip()
                    if s.startswith(".4byte"):
                        ents.append((off, s.split(None, 1)[1].strip()))
                        off += 4
                    elif s.startswith(".2byte"):
                        off += 2
                    elif s.startswith(".byte"):
                        off += len(s.split(None, 1)[1].split(","))
                    elif s.startswith(".float"):
                        off += 4
                    elif s.startswith(".double"):
                        off += 8
                    elif s.startswith(".skip"):
                        try:
                            off += parse_int(s.split(None, 1)[1])
                        except ValueError:
                            pass
                    elif s.startswith(".string") or s.startswith(".asciz") or s.startswith(".incbin"):
                        off = None if off is None else off  # offsets beyond are unreliable
                        ents.append((None, None))
    return funcs, objs


def writes(mnem, ops):
    """registers written by an instruction (approximate)"""
    m = mnem.rstrip(".")
    if not ops or NO_DEST.match(m):
        out = set()
        if m.startswith("st") and re.match(r"^st\w*u$", m) or m.startswith("stwux") or m.startswith("stfdu"):
            mm = MEM_RE.match(ops[-1]) if ops else None
            if mm:
                out.add(mm.group(2))
        if m in ("mflr",):
            out.add(ops[0])
        if m.startswith("bl") or m in ("bctrl", "blrl"):
            out |= ARG_REGS | {"r3", "r0", "r11", "r12", "f0"}
        return out
    if m.startswith("mf"):
        return {ops[0]}
    out = {ops[0]}
    if m == "lmw":
        n = int(ops[0][1:])
        out = {"r%d" % i for i in range(n, 32)}
    if re.match(r"^l\w*u$", m) or re.match(r"^l\w*ux$", m):
        mm = MEM_RE.match(ops[-1])
        if mm:
            out.add(mm.group(2))
        elif len(ops) >= 2:
            out.add(ops[1])
    return out


def reads(mnem, ops):
    m = mnem.rstrip(".")
    regs = set()
    srcs = ops if NO_DEST.match(m) else ops[1:]
    for o in srcs:
        mm = MEM_RE.match(o)
        if mm:
            regs.add(mm.group(2))
        elif re.match(r"^[rf]\d+$", o):
            regs.add(o)
    if m.startswith("st") or m.startswith("psq_st"):
        if ops and re.match(r"^[rf]\d+$", ops[0]):
            regs.add(ops[0])
    if m == "stmw":
        regs |= {"r%d" % i for i in range(int(ops[0][1:]), 32)}
    if m in ("rlwimi",) and ops:
        regs.add(ops[0])
    return regs


def analyse_forwarder(ins):
    """None, or dict describing the bctr tail call reached with r4..r10/f1..f8 intact"""
    val = {"r3": "this", "r1": "sp", "r2": "sda2", "r13": "sda"}
    for r in ARG_REGS:
        val[r] = r
    ctr = None
    written = set()
    for i, (addr, mnem, ops) in enumerate(ins):
        m = mnem.rstrip(".")
        if m == "bctr":
            if ctr is None:
                return None
            if written & ARG_REGS:
                return None
            return {"ctr": ctr, "r3": val.get("r3", "?"), "bctr_at": i, "n": len(ins)}
        if m.startswith("bl") and m not in ("blr", "bltlr", "blelr", "blr+", "blr-") and not m.endswith("lr"):
            return None  # a real call: not a pure forwarder
        if m in ("bctrl",):
            return None
        if m == "mtctr":
            ctr = val.get(ops[0], "?")
            continue
        if m.endswith("x") and m.startswith("l"):  # lwzx: switch jump table / indexed
            for r in writes(mnem, ops):
                val[r] = "jumptable"
                written.add(r)
            continue
        w = writes(mnem, ops)
        written |= w
        if m in ("lwz", "lwzu") and len(ops) == 2:
            ms = re.match(r"^(\w+)@sda21\(r\d+\)$", ops[1])
            if ms:
                val[ops[0]] = "*" + ms.group(1)
                continue
            mm = MEM_RE.match(ops[1])
            if mm:
                base = val.get(mm.group(2), "?")
                off = parse_int(mm.group(1))
                val[ops[0]] = "*(%s+0x%x)" % (base, off) if off >= 0 else "*(%s-0x%x)" % (base, -off)
                continue
        if m == "mr" and len(ops) == 2:
            val[ops[0]] = val.get(ops[1], "?")
            continue
        if m == "addi" and len(ops) == 3 and re.match(r"^r\d+$", ops[1]):
            try:
                imm = parse_int(ops[2])
                val[ops[0]] = "(%s+0x%x)" % (val.get(ops[1], "?"), imm) if imm >= 0 else "(%s-0x%x)" % (val.get(ops[1], "?"), -imm)
            except ValueError:
                val[ops[0]] = ops[2]  # symbol@l
            continue
        if m == "lis":
            val[ops[0]] = ops[1]
            continue
        for r in w:
            val[r] = "?"
    return None


VCALL_RE = re.compile(r"^\*\(\*\((.+)\+0x([0-9a-f]+)\)\+0x([0-9a-f]+)\)$")


def arg_use(ins, funcs=None, depth=0):
    """argument registers read while still holding the caller's value.
    Forward data flow over the branch graph (may-be-untouched sets); a call
    clobbers r4..r10/f1..f8, a tail branch `b fn_X` / bctr adds what the
    target reads (bctr targets are unknown here and add nothing)."""
    if not ins:
        return set()
    idx = {a: i for i, (a, _, _) in enumerate(ins)}
    live = [None] * len(ins)
    live[0] = set(ARG_REGS)
    work = [0]
    used = set()
    while work:
        i = work.pop()
        st = live[i]
        addr, mnem, ops = ins[i]
        m = mnem.rstrip(".").rstrip("+-")
        used |= reads(mnem, ops) & st
        nxt = []
        tgt = None
        if ops:
            t = ops[-1]
            mm = re.match(r"^\.L_([0-9A-Fa-f]{8})$", t)
            if mm:
                tgt = int(mm.group(1), 16)
        if m == "blr" or m == "bctr" or m == "rfi":
            pass
        elif m == "b":
            if tgt is not None and tgt in idx:
                nxt = [(idx[tgt], st)]
            elif ops and funcs and ops[0] in funcs and depth < 4:
                used |= arg_use(funcs[ops[0]][1], funcs, depth + 1) & st
        elif m.startswith("bl") and not m.endswith("lr") and not m.endswith("lrl") or m == "bctrl":
            nxt = [(i + 1, st - ARG_REGS)]
        elif m.startswith("b") and m.endswith("lr"):  # conditional return
            nxt = [(i + 1, st)]
        elif m.startswith("b") and tgt is not None:  # conditional branch
            nxt = [(i + 1, st)]
            if tgt in idx:
                nxt.append((idx[tgt], st))
        else:
            nxt = [(i + 1, st - writes(mnem, ops))]
        for j, s2 in nxt:
            if j >= len(ins):
                continue
            if live[j] is None:
                live[j] = set(s2)
                work.append(j)
            elif not s2 <= live[j]:
                live[j] |= s2
                work.append(j)
    return used


def load_selection():
    sel = {}
    for line in open(SEL):
        if line.startswith("#"):
            continue
        p = line.rstrip("\n").split("\t")
        if len(p) >= 2:
            sel[p[0]] = (p[1], p[2] if len(p) > 2 else "")
    return sel


def host_definition(path, name):
    """(param string, body) of the definition active with TARGET_PC=1"""
    full = os.path.join(ROOT, path)
    try:
        lines = addresses(open(full, errors="replace").read()).split("\n")
    except OSError:
        return None
    # mark lines inactive for TARGET_PC=1
    stack = []  # (active_here, any_taken)
    active_lines = []
    for ln in lines:
        s = ln.strip()
        if re.match(r"^#\s*if", s):
            cond = s
            if re.match(r"^#\s*if\s+TARGET_PC\b", s) or re.match(r"^#\s*ifdef\s+TARGET_PC\b", s):
                a = True
            elif re.match(r"^#\s*if\s+!\s*TARGET_PC\b", s) or re.match(r"^#\s*ifndef\s+TARGET_PC\b", s):
                a = False
            elif re.match(r"^#\s*if\s+0\b", s):
                a = False
            else:
                a = None  # unknown: keep both
            stack.append([a, a is True])
            active_lines.append(False)
            continue
        if re.match(r"^#\s*elif", s) and stack:
            top = stack[-1]
            top[0] = None if top[0] is None else (not top[1] and None)
            active_lines.append(False)
            continue
        if re.match(r"^#\s*else", s) and stack:
            top = stack[-1]
            top[0] = None if top[0] is None else (not top[1])
            active_lines.append(False)
            continue
        if re.match(r"^#\s*endif", s) and stack:
            stack.pop()
            active_lines.append(False)
            continue
        act = all(t[0] is not False for t in stack)
        active_lines.append(act)
    text = "\n".join(l if a else "" for l, a in zip(lines, active_lines))
    for m in re.finditer(r"\b%s\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*(?:const\s*)?\{" % re.escape(name), text):
        start = m.end()
        depth = 1
        j = start
        while j < len(text) and depth:
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
            j += 1
        return m.group(1).strip(), text[start:j - 1].strip()
    return None


def nparams(p):
    p = p.strip()
    if p in ("", "void"):
        return 0
    depth = 0
    n = 1
    for c in p:
        if c in "(<":
            depth += 1
        elif c in ")>":
            depth -= 1
        elif c == "," and depth == 0:
            n += 1
    return n


def main():
    tsv = "--tsv" in sys.argv
    funcs, objs = load_asm()
    sel = load_selection()

    # vtables: data objects with >= 2 fn_ entries
    vt = {}
    where = defaultdict(list)  # fn -> [(vtable, off)]
    for lab, ents in objs.items():
        fns = [(o, s) for o, s in ents if o is not None and s and (s.startswith("fn_") or s.startswith("__"))]
        if len(fns) >= 2:
            vt[lab] = dict((o, s) for o, s in ents if o is not None and s)
            for o, s in fns:
                where[s].append((lab, o))

    fw = {}
    for name, (size, ins) in funcs.items():
        r = analyse_forwarder(ins)
        if r:
            fw[name] = r

    use_cache = {}

    def callee_use(fn, depth=0):
        if fn in use_cache:
            return use_cache[fn]
        if fn not in funcs:
            return None
        if fn in fw and depth < 4:
            u = set()
            for c in impls(fn):
                cu = callee_use(c, depth + 1)
                if cu:
                    u |= cu
            use_cache[fn] = u
            return u
        u = arg_use(funcs[fn][1], funcs)
        use_cache[fn] = u
        return u

    def impls(fn):
        r = fw[fn]
        m = VCALL_RE.match(r["ctr"])
        if not m:
            return []
        base, vo, slot = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
        out = set()
        if base == "this":
            # same object (whatever the vptr offset): the vtables that hold this
            # forwarder are the object's own, so they hold the target too
            for lab, _ in where.get(fn, []):
                s = vt[lab].get(slot)
                if s and s.startswith("fn_") and s != fn:
                    out.add(s)
        return sorted(out)

    rows = []
    for name in sorted(fw):
        r = fw[name]
        size = funcs[name][0]
        m = VCALL_RE.match(r["ctr"])
        if m:
            base, vo, slot = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
            tgt = "%s vptr+0x%x slot 0x%x" % (base, vo, slot)
        else:
            tgt = r["ctr"]
        src, kind = sel.get(name, ("-", "-"))
        d = host_definition(src, name) if src != "-" else None
        if d:
            params, body = d
            np = nparams(params)
            body1 = " ".join(body.split())[:90]
        else:
            np, params, body1 = "?", "?", "?"
        cands = impls(name)
        used = set()
        for c in cands:
            u = callee_use(c)
            if u:
                used |= u
        own = sorted(set("0x%x" % o for _, o in where.get(name, [])))
        # host arguments needed: this + every GPR/FPR argument the impls read
        need = 1 + sum(1 for u in used)
        cand = "CANDIDATE" if (np != "?" and used and np < need) else ""
        rows.append((name, size, tgt, src, kind, np, params, body1, cands, used, r["r3"], own, cand))

    for row in rows:
        name, size, tgt, src, kind, np, params, body1, cands, used, r3, own, cand = row
        if not ("--all" in sys.argv) and (np == "?" or tgt in ("?", "jumptable")):
            continue
        u = ",".join(sorted(used, key=lambda x: (x[0], int(x[1:])))) or "-"
        if tsv:
            print("\t".join(map(str, [name, "0x%x" % size, ",".join(own) or "-", tgt, src, kind, np, params, body1, " ".join(cands) or "-", u, cand])))
        else:
            print("%s 0x%x own=%s  %-34s params=%s(%s) uses=%s impls=%s %s\n    %s [%s] {%s}" % (
                name, size, ",".join(own) or "-", tgt, np, params, u, ",".join(cands[:4]) or "-", cand, src, kind, body1))


if __name__ == "__main__":
    main()
