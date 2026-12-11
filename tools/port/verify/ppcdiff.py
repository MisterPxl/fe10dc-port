#!/usr/bin/env python3
"""Differential test: run the ORIGINAL PowerPC code of main.dol (unicorn emulator) on the port's
game state and compare with what the port's native functions returned for the same calls.

    tools/venv-verify/bin/python tools/port/verify/ppcdiff.py PREFIX [--only KIND] [--max N]

PREFIX.fe10dump and PREFIX.txt come from the bot command `vtest PREFIX SEEDS`
(port/rvl-extra/verify.cpp). Every line of PREFIX.txt is one call with its inputs, the port's
result and the random state after it; the same call is run here on the original code, starting
from the memory in PREFIX.fe10dump, and both results must be identical.

Memory model of the emulator (the port's window uses Wii addresses, docs/port/P3_BOOT.md):
- main.dol text and initialised data: from the disc file (the original bytes).
- DOL .bss/.sbss objects: the port's object (hostgen/host_data.c gives its window address).
- heap, widened statics and the test's scratch block: the port's bytes at the same address.
Port runtime numbers are little-endian. A byte range is converted when the original code
first reads it: the access width (lbz/lhz/lwz/lfs/lfd) says how many bytes to swap. That is
exact for every scalar field read with its own width; a field first read with a narrower load
than its type (e.g. lbz of one byte of a u32 flag word) would be converted wrongly, so every
difference is printed with the reads that touched data never read before (--trace) to tell
such cases from real bugs. FE10Data's file buffer (skill records) stays big-endian.
"""
import argparse
import bisect
import json
import os
import re
import struct
import sys

from unicorn import Uc, UcError, UC_ARCH_PPC, UC_MODE_PPC32, UC_MODE_BIG_ENDIAN, UC_HOOK_MEM_READ, \
    UC_HOOK_MEM_WRITE, UC_HOOK_MEM_UNMAPPED, UC_HOOK_CODE
from unicorn.ppc_const import UC_PPC_REG_PC, UC_PPC_REG_LR, UC_PPC_REG_MSR

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "port", "oracle"))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
import memimg  # noqa: E402

R = {i: getattr(__import__("unicorn.ppc_const", fromlist=["x"]), "UC_PPC_REG_%d" % i) for i in range(32)}
SDA, SDA2 = 0x804D2040, 0x804D4A60
STACK_TOP = 0x817FF000
MAGIC = 0x80001000        # return address: the run stops here
PAGE = 0x1000


class Dol:
    def __init__(self, path):
        d = open(path, "rb").read()
        offs = struct.unpack_from(">18I", d, 0)
        addrs = struct.unpack_from(">18I", d, 0x48)
        sizes = struct.unpack_from(">18I", d, 0x90)
        self.sections = [(a, d[o:o + n]) for o, a, n in zip(offs, addrs, sizes) if n]
        self.bss = struct.unpack_from(">2I", d, 0xD8)

    def inside(self, a):
        for s, b in self.sections:
            if s <= a < s + len(b):
                return True
        return False


def load_symbols(path):
    rx = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?")
    out = []
    for line in open(path):
        m = rx.match(line)
        if m:
            out.append((int(m.group(3), 16), int(m.group(5) or "0", 16), m.group(1), m.group(2), m.group(4)))
    out.sort()
    return out


def load_placement(path):
    # Mach-O (macOS) symbols carry a leading underscore, COFF x64 (Windows) symbols do not.
    rx = re.compile(r'^__asm__\("\.globl \\"_?([^\\]+)\\"\\n\\"_?[^\\]+\\" = 0x([0-9A-Fa-f]+)')
    out = {}
    for line in open(path):
        m = rx.match(line)
        if m:
            out[m.group(1)] = int(m.group(2), 16) & 0xFFFFFFFF
    return out


# Field widths of a Unit record (0x3F0, oracle extract.py): word copies of the record (struct
# assignment, battle copies) must not swap its byte fields. Offsets not listed take the width of
# the first access.
def _unit_widths():
    w = {}
    def f(off, width, n=1):
        for i in range(n):
            w[off + i * width] = width
    f(0x002, 2); f(0x080, 4)
    for o in (0xE4, 0xE8, 0xEC, 0xF0, 0xF4, 0xF8, 0x108, 0x10C, 0x2EC, 0x3B4, 0x3C4):
        f(o, 4)
    f(0x2F0, 4, 3)
    for o in range(0xFC, 0x10C):
        w.setdefault(o, 1)
    f(0x110, 2, 2)
    for o in range(0x114, 0x12C):
        w[o] = 1
    for i in range(18):
        f(0x12C + 8 * i, 4); f(0x130 + 8 * i, 1, 4)
    for i in range(7):
        b = 0x1BC + 0x28 * i
        f(b, 4)
        for o in range(b + 4, b + 0x28):
            w[o] = 1
    f(0x2D4, 2, 12)
    for o in range(0x300, 0x348):
        w[o] = 1
    for o in (0x348, 0x358, 0x368):
        f(o, 4, 4)
    f(0x378, 1, 2); f(0x37A, 2, 3); f(0x380, 1); f(0x382, 2, 6); f(0x38E, 1, 2); f(0x390, 1, 4)
    for o in (0x394, 0x398, 0x39C, 0x3A0, 0x3A4, 0x3AC):
        f(o, 4)
    f(0x3A8, 1); f(0x3B0, 1, 4); f(0x3B8, 2); f(0x3BA, 1, 3); f(0x3C8, 1); f(0x3D0, 1)
    return w


UNIT_W = _unit_widths()


class Emu:
    def __init__(self, dol, syms, place, img, be_ranges, trace=False):
        self.dol, self.img, self.be = dol, img, be_ranges
        self.syms = syms
        self.sym_addrs = [s[0] for s in syms]
        self.place = place
        self.trace = trace
        self.done = {}          # page -> bytearray of flags (byte materialised)
        self.log = []           # undo log for the current call
        self.notes = []         # conversions done in the current call
        self.unplaced = set()
        self.strfns = [(sa, sa + size) for sa, size, name, sec, kind in syms
                       if name in ("strcpy", "strcmp", "strlen", "strncpy", "strcat", "strncmp", "strchr",
                                   "strrchr", "strstr")]
        self.typed = []         # (lo, hi): Unit records (emulator addresses)
        self.typed_lo = []
        u = self.uc = Uc(UC_ARCH_PPC, UC_MODE_PPC32 | UC_MODE_BIG_ENDIAN)
        for lo, hi in ((0x80000000, 0x81800000), (0x84000000, 0x88000000), (0x90000000, 0x94000000)):
            u.mem_map(lo, hi - lo)
        for lo, hi in img.meta.get("extra", []):
            u.mem_map(lo, hi - lo)
        for a, b in dol.sections:
            if a < 0x80360000:   # text: paired-single stack saves/restores (psq_st/psq_l
                # fN,d(r1)) only keep ps1, which plain FP code never uses -> nop
                b = bytearray(b)
                for o in range(0, len(b) - 3, 4):
                    w = struct.unpack_from(">I", b, o)[0]
                    if (w >> 26) in (56, 60) and ((w >> 16) & 31) == 1:
                        struct.pack_into(">I", b, o, 0x60000000)
                b = bytes(b)
            u.mem_write(a, b)
            self.mark(a, len(b))
        self.mark(0x81700000, 0x100000)     # stack and test buffers: emulator-only
        u.mem_write(MAGIC, b"\x48\x00\x00\x00")  # b .
        self.mark(MAGIC, 4)
        u.hook_add(UC_HOOK_MEM_READ, self.on_read)
        u.hook_add(UC_HOOK_MEM_WRITE, self.on_write)
        u.hook_add(UC_HOOK_MEM_UNMAPPED, self.on_unmapped)
        # objects the port keeps as host C++ objects (no window copy): stand-ins whose virtual
        # functions all return at once. lbl_803CD828 = lock of the name hash (rO fn_80075AC0).
        BLR, VT = 0x81790000, 0x81790100
        u.mem_write(BLR, b"\x38\x60\x00\x00\x4e\x80\x00\x20")   # li r3,0; blr
        u.mem_write(VT, struct.pack(">32I", *([BLR] * 32)))
        for obj in (0x803CD828, 0x803E4E88):   # + proc list lock (fn_80083B84)
            u.mem_write(obj, struct.pack(">I", VT) + bytes(0x1C))
            self.mark(obj, 0x20)
        # pointer variables to such objects: lbl_804CB5B8 = the pad object (battle skip checks)
        FAKE = 0x81790200
        u.mem_write(FAKE, struct.pack(">I", VT) + bytes(0x3C))
        self.mark(FAKE, 0x40)
        for var in (0x804CB5B8,):
            u.mem_write(var, struct.pack(">I", FAKE))
            self.mark(var, 4)
        # OS calls that only matter with threads: return at once (blr)
        for name in ("OSLockMutex", "OSUnlockMutex"):
            fa = next(s[0] for s in syms if s[2] == name)
            u.hook_add(UC_HOOK_CODE, self.on_blr, begin=fa, end=fa)

        # the game heap's block headers are host layout in the port: allocations of the original
        # code come from an emulator-only bump area, frees are dropped
        self.bump = 0x817A0000
        # (function, register holding the size, bytes before the returned pointer)
        for name, reg, hdr in (("fn_80077F98", 4, 0), ("__nw__FUl", 3, 0x20), ("fn_800791B0", 3, 0x20),
                               ("fn_80078CCC", 3, 0x20), ("fn_80078D28", 4, 0x20), ("fn_80078D9C", 3, 0x20)):
            fa = next(s[0] for s in syms if s[2] == name)
            u.hook_add(UC_HOOK_CODE, self.on_new, (reg, hdr), begin=fa, end=fa)
        for name in ("__dl__FPv", "fn_80078E24"):
            fa = next(s[0] for s in syms if s[2] == name)
            u.hook_add(UC_HOOK_CODE, self.on_blr, begin=fa, end=fa)

    def on_new(self, uc, a, n, data):
        try:
            self._new(uc, data)
        except Exception as e:  # noqa: BLE001
            print("on_new failed:", repr(e))
            raise

    def _new(self, uc, data):
        reg, hdr = data
        n = uc.reg_read(R[reg]) & 0xFFFFFFFF
        n = (1 << 32) - n if n & 0x80000000 else n   # negative size: from the top of the heap
        size = (n + 0x20 + 31) & ~31   # with room for a 0x20 Block header
        p = self.bump
        self.bump += size
        uc.mem_write(p, bytes(size))
        self.mark(p, size)
        self.notes.append("new %#x -> %08x" % (size, p + hdr))
        uc.reg_write(R[3], p + hdr)
        uc.reg_write(UC_PPC_REG_PC, uc.reg_read(UC_PPC_REG_LR))

    def on_blr(self, uc, a, n, data):
        uc.reg_write(UC_PPC_REG_PC, uc.reg_read(UC_PPC_REG_LR))

    # -- materialisation ---------------------------------------------------------------
    def flags(self, a):
        p = a // PAGE
        f = self.done.get(p)
        if f is None:
            f = self.done[p] = bytearray(PAGE)
        return f

    def mark(self, a, n, v=1):
        while n > 0:
            f = self.flags(a)
            o = a % PAGE
            k = min(n, PAGE - o)
            f[o:o + k] = bytes([v]) * k
            a += k
            n -= k

    def is_done(self, a, n):
        for i in range(n):
            if not self.flags(a + i)[(a + i) % PAGE]:
                return False
        return True

    def port_addr(self, a):
        """window address of Wii address a in the port"""
        if self.dol.bss[0] <= a < self.dol.bss[0] + self.dol.bss[1] and not self.dol.inside(a):
            i = bisect.bisect_right(self.sym_addrs, a) - 1
            if i >= 0:
                sa, size, name, sec, kind = self.syms[i]
                if a < sa + max(size, 1):
                    w = self.place.get(name)
                    if w is None:
                        self.unplaced.add(name)
                        return None, name
                    return w + (a - sa), name
            return None, "?"
        return a, None

    def add_unit(self, lo):
        i = bisect.bisect_left(self.typed_lo, lo)
        self.typed_lo.insert(i, lo)

    def field(self, a):
        """(start, width) of the Unit field at a, or None"""
        i = bisect.bisect_right(self.typed_lo, a) - 1
        if i >= 0 and a < self.typed_lo[i] + 0x3F0:
            o = a - self.typed_lo[i]
            for k in range(4):
                w = UNIT_W.get(o - k)
                if w is not None and w > k:
                    return a - k, w
        return None

    def on_read(self, uc, access, a, n, value, data):
        if self.is_done(a, n):
            return
        if self.strfns:   # MSL string functions read byte data with word loads: no swap
            pc = uc.reg_read(UC_PPC_REG_PC)
            for lo, hi in self.strfns:
                if lo <= pc < hi:
                    for i in range(n):
                        if not self.is_done(a + i, 1):
                            self.materialise(uc, a + i, 1)
                    return
        if self.typed_lo:
            e = a + n
            x = a
            pieces = []
            while x < e:
                fw = self.field(x)
                if fw is None:
                    break
                pieces.append(fw)
                x = fw[0] + fw[1]
            if x >= e and pieces:
                for fa, fwid in pieces:
                    if not self.is_done(fa, fwid):
                        self.materialise(uc, fa, fwid)
                return
        self.materialise(uc, a, n)

    def materialise(self, uc, a, n):
        pa, name = self.port_addr(a)
        if pa is None:
            raw = bytes(n)
        else:
            raw = self.img.read(pa, n)
            if raw is None:
                raw = bytes(n)
        swap = n > 1 and not any(lo <= pa < hi for lo, hi in self.be) if pa is not None else False
        b = raw[::-1] if swap else raw
        # bytes already written by the code in this range stay as they are
        cur = bytearray(uc.mem_read(a, n))
        for i in range(n):
            if not self.flags(a + i)[(a + i) % PAGE]:
                cur[i] = b[i]
        self.log.append(("m", a, n, None))
        uc.mem_write(a, bytes(cur))
        self.mark(a, n)
        if self.trace:
            self.notes.append("pc %08x lr %08x read %08x/%d %s%s -> %s" % (uc.reg_read(UC_PPC_REG_PC), uc.reg_read(UC_PPC_REG_LR), a, n, name + " " if name else "", "swap" if swap else "raw",
                                                         bytes(cur).hex()))

    def render(self, lo, n, plo, n0):
        """the port-form bytes of [lo, lo+n) after the call: the port's bytes with every field
        the original code stored to converted to the port's byte order"""
        cur = bytearray(self.img.read(plo, n) or bytes(n))
        seen = set()
        for kd, wa, wn, _ in self.log[n0:]:
            if kd != "w" or wa + wn <= lo or wa >= lo + n:
                continue
            x = wa
            while x < wa + wn:
                fw = self.field(x) if self.typed_lo else None
                fa, fwid = fw if fw else (wa, wn)
                if (fa, fwid) not in seen:
                    seen.add((fa, fwid))
                    v = bytes(self.uc.mem_read(fa, fwid))
                    v = v[::-1] if fwid > 1 else v
                    for i in range(fwid):
                        if lo <= fa + i < lo + n:
                            cur[fa + i - lo] = v[i]
                x = fa + fwid
        return cur

    def on_write(self, uc, access, a, n, value, data):
        if self.trace:
            self.notes.append("pc %08x write %08x/%d = %x" % (uc.reg_read(UC_PPC_REG_PC), a, n, value))
        old = bytes(uc.mem_read(a, n))
        fl = bytes(self.flags(a + i)[(a + i) % PAGE] for i in range(n))
        if n > 1 and self.strfns and access != 0:
            pc = uc.reg_read(UC_PPC_REG_PC)
            if any(lo <= pc < hi for lo, hi in self.strfns):   # string stores: bytes
                for i in range(n):
                    self.log.append(("w", a + i, 1, (old[i:i + 1], fl[i:i + 1])))
                self.mark(a, n)
                return
        self.log.append(("w", a, n, (old, fl)))
        self.mark(a, n)

    def on_unmapped(self, uc, access, a, n, value, data):
        self.notes.append("unmapped access %08x/%d at pc %08x lr %08x" % (a, n, uc.reg_read(UC_PPC_REG_PC), uc.reg_read(UC_PPC_REG_LR)))
        return False
        raise RuntimeError("unmapped access %08x/%d at pc %08x" % (a, n, uc.reg_read(UC_PPC_REG_PC)))

    def undo(self):
        for kind, a, n, x in reversed(self.log):
            if kind == "m":
                self.mark(a, n, 0)
            else:
                old, fl = x
                self.uc.mem_write(a, old)
                for i in range(n):
                    self.flags(a + i)[(a + i) % PAGE] = fl[i]
        self.log = []
        self.notes = []
        self.bump = 0x817A0000

    # -- calls -------------------------------------------------------------------------
    def poke(self, a, b):
        """emulator-only bytes (test inputs), undone after the call"""
        self.on_write(self.uc, 0, a, len(b), 0, None)
        self.uc.mem_write(a, b)

    def call(self, fn, args, limit=5_000_000):
        u = self.uc
        for i in range(32):
            u.reg_write(R[i], 0)
        u.reg_write(R[1], STACK_TOP)
        u.reg_write(R[2], SDA2)
        u.reg_write(R[13], SDA)
        for i, v in enumerate(args):
            u.reg_write(R[3 + i], v & 0xFFFFFFFF)
        u.reg_write(UC_PPC_REG_LR, MAGIC)
        try:
            u.reg_write(UC_PPC_REG_MSR, u.reg_read(UC_PPC_REG_MSR) | 0x2000)   # FP available
        except UcError:
            pass
        try:
            u.emu_start(fn, MAGIC, count=limit)
        except UcError as e:
            pc, lr = u.reg_read(UC_PPC_REG_PC), u.reg_read(UC_PPC_REG_LR)
            raise RuntimeError("%s at pc %08x (%s) lr %08x (%s) %s" % (e, pc, self.fname(pc), lr, self.fname(lr),
                                                                  self.notes[-1] if self.notes else ""))

        if u.reg_read(UC_PPC_REG_PC) != MAGIC:
            raise RuntimeError("did not return (pc %08x)" % u.reg_read(UC_PPC_REG_PC))
        return u.reg_read(R[3])

    def fname(self, a):
        i = bisect.bisect_right(self.sym_addrs, a) - 1
        return self.syms[i][2] if i >= 0 else "?"

    def rd(self, a, n):
        """value as the original code sees it (materialising like a load would)"""
        self.on_read(self.uc, 0, a, n, 0, None)
        return bytes(self.uc.mem_read(a, n))


def seed(s):
    return ((s * 40503 + 0x1234) & 0xFFFF, (s * 9973 + 0x0777) & 0xFFFF, (s * 31337 + 0x0BAD) & 0xFFFF)


RNG = 0x804CB5D0
BATTLE = 0x803C8E80
DBUF = 0x81780000


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prefix")
    ap.add_argument("--only", help="roll, lv, bexp or auto")
    ap.add_argument("--max", type=int, default=0, help="stop after N calls of each kind")
    ap.add_argument("--trace", action="store_true")
    ap.add_argument("--build", default=os.path.join(ROOT, "build", "port-gfx"))
    a = ap.parse_args()
    img = memimg.load_fe10dump(a.prefix + ".fe10dump")
    meta = img.meta
    lo, hi = meta["scratch"]
    img.meta["extra"] = [(lo, hi)] if hi > lo else []
    if hi > lo:
        img.meta["regions"].append((lo, hi - lo))
    dol = Dol(os.path.join(ROOT, "orig", "RFEE01", "sys", "main.dol"))
    syms = load_symbols(os.path.join(ROOT, "config", "RFEE01", "symbols.txt"))
    place = load_placement(os.path.join(a.build, "hostgen", "host_data.c"))
    # FE10Data file buffer: big-endian. The skill table pointer is the label SkillData + 4.
    import fe10data
    db = fe10data.load(os.path.join(ROOT, "orig", "RFEE01", "files", "FE10Data.cms"))
    skp = struct.unpack("<I", img.read(place["lbl_804CB7AC"], 4))[0]
    fbase = skp - (db.labels["SkillData"] + 4)
    if struct.unpack(">I", img.read(fbase + 4, 4))[0] != fbase + struct.unpack_from(">I", db.data, 4)[0]:
        print("warning: FE10Data buffer not found at %08x" % fbase)
    be = [(fbase, fbase + len(db.data))] + [tuple(r) for r in meta.get("be", [])]
    emu = Emu(dol, syms, place, img, be, a.trace)
    bus = {u: addr for u, addr in meta.get("units", [])}
    utab = struct.unpack("<I", img.read(place["lbl_804CB810"], 4))[0]
    for i in range(254):
        emu.add_unit(utab + i * 0x3F0)
    for k in range(3):
        emu.add_unit(BATTLE + k * 0x4A0)
    for addr in bus.values():
        emu.add_unit(addr)

    def diff(tag, lo, n, plo, n0):
        now = emu.render(lo, n, plo, n0)
        was = img.read(plo, n) or bytes(n)
        return "".join(" %s:%x:%02x" % (tag, o, now[o]) for o in range(n) if now[o] != was[o])
    counts, bad = {}, {}
    for line in open(a.prefix + ".txt"):
        left, rng_after = line.rstrip("\n").split(" | ")
        args, res = left.split(" -> ")
        f = args.split()
        kind = f[0]
        if a.only and kind != a.only:
            continue
        if a.max and counts.get(kind, 0) >= a.max:
            continue
        counts[kind] = counts.get(kind, 0) + 1
        s = int(f[-1])
        ra, rb, rc = seed(s)
        n0 = len(emu.log)
        if kind == "real":   # FE10_BHOOK: the game's own fn_8002B2AC call, RNG as at its entry
            ra, rb, rc = int(f[3], 16), int(f[4], 16), int(f[5], 16)
        if kind not in ("setup", "sim", "full", "item", "get", "turn", "heal"):
            emu.poke(RNG, struct.pack(">3H", ra, rb, rc))
        try:
            if kind == "roll":
                r = emu.call(0x8006D2C8, [int(f[1]), int(f[2])])
                r = r - (1 << 32) if r & 0x80000000 else r
                got = "%d" % r
            elif kind in ("lv", "bexp"):
                emu.poke(DBUF, bytes(8))
                emu.call(0x8006D380 if kind == "lv" else 0x8006D790, [bus[int(f[1])], DBUF])
                d = emu.rd(DBUF, 8)
                got = " ".join("%d" % (x - 256 if x >= 128 else x) for x in d)
            elif kind == "auto":
                bu = bus[int(f[1])]
                n0 = len(emu.log)
                r = emu.call(0x8011F70C, [bu])
                # the unit copy in port form: the port's bytes with each store of the original
                # code applied in port byte order, then the changed bytes as the port lists them
                port0 = bytearray(img.read(bu, 0x4A0))
                cur = bytearray(port0)
                for kd, wa, wn, _ in emu.log[n0:]:
                    if kd == "w" and bu <= wa < bu + 0x4A0:
                        v = bytes(emu.uc.mem_read(wa, wn))
                        cur[wa - bu:wa - bu + wn] = v[::-1] if wn > 1 else v
                # mem_read after the call gives the final value of every stored range
                got = "%d" % r + "".join(" %x:%02x" % (o, cur[o]) for o in range(0x4A0) if cur[o] != port0[o])
            elif kind == "turn":
                ua = utab + (int(f[1]) - 1) * 0x3F0
                emu.call(0x800CFB34, [0x803E7320])
                emu.poke(ua + 0x114, b"\x01")
                emu.call(0x8005449C, [ua])
                got = diff("C", 0x803E7320, 0x1208, place["lbl_803E7320"], n0) + diff("A", ua, 0x3F0, ua, n0)
            elif kind == "heal":   # phase-start heal applied through the battle struct (ttest)
                ua = utab + (int(f[1]) - 1) * 0x3F0
                emu.poke(ua + 0x114, bytes([int(f[2]) & 0xFF]))
                emu.call(0x8002697C, [BATTLE])
                emu.call(0x80026CD8, [BATTLE, ua, 0xFFFFFFFF])
                emu.call(0x8002C170, [BATTLE])
                emu.call(0x8002BE64, [BATTLE, int(f[3])])
                emu.call(0x8002BCC4, [BATTLE])
                got = diff("B", BATTLE, 0x1648, place["lbl_803C8E80"], n0) + diff("A", ua, 0x3F0, ua, n0)
            elif kind == "get":
                name, bits = f[1], int(f[3])
                fn, idx = (name.split(":") + [None])[:2]
                fa = next(x[0] for x in syms if x[2] == fn)
                r = emu.call(fa, [bus[int(f[2])]] + ([int(idx)] if idx is not None else []))
                r &= (1 << bits) - 1
                got = "%d" % (r - (1 << bits) if r & (1 << (bits - 1)) else r)
            elif kind == "item":
                ua = utab + (int(f[1]) - 1) * 0x3F0
                ud = utab + (int(f[2]) - 1) * 0x3F0
                iid, typ = int(f[3]), int(f[4])
                itb = meta["item_buf"]
                emu.poke(ua + 0x114, b"\x01")
                emu.poke(ud + 0x114, b"\x01")
                emu.poke(itb, bytes(0x28))
                emu.call(0x80111B34, [itb])
                emu.call(0x80110BB4, [itb, meta["items"] + (iid - 1) * 0x50])
                emu.poke(RNG, struct.pack(">3H", ra, rb, rc))
                if typ == 11:
                    emu.call(0x80026C44, [BATTLE, ua, ud])
                    emu.call(0x80026E64, [BATTLE, itb])
                    emu.call(0x8002B2AC, [BATTLE, 15, 0])
                else:
                    emu.call(0x80027228, [BATTLE, ua, itb])
                emu.call(0x8002BCC4, [BATTLE])
                if typ == 11:
                    emu.call(0x8006C440, [BATTLE])
                    emu.call(0x8006DE18, [BATTLE])
                got = (diff("B", BATTLE, 0x1648, place["lbl_803C8E80"], n0) + diff("A", ua, 0x3F0, ua, n0)
                       + diff("D", ud, 0x3F0, ud, n0))
            elif kind == "real":
                emu.call(0x8002B2AC, [BATTLE, int(f[1]), int(f[2])])
                got = diff("B", BATTLE, 0x1648, place["lbl_803C8E80"], n0) + diff("R", 0x803C8DA0, 0xD0, place["lbl_803C8DA0"], n0)
            elif kind in ("setup", "sim", "full"):
                ua = utab + (int(f[1]) - 1) * 0x3F0
                ud = utab + (int(f[2]) - 1) * 0x3F0
                emu.poke(ua + 0x102, bytes([int(f[3]) & 0xFF]))
                emu.poke(ua + 0x103, bytes([int(f[4]) & 0xFF]))
                emu.call(0x80026C44, [BATTLE, ua, ud])
                if kind in ("sim", "full"):
                    emu.poke(RNG, struct.pack(">3H", ra, rb, rc))
                    emu.call(0x8002B2AC, [BATTLE, 15, 0])
                if kind == "full":
                    emu.call(0x8002DBA0, [BATTLE, 15])
                    emu.call(0x8006C440, [BATTLE])
                    emu.call(0x8006DE18, [BATTLE])
                got = (diff("B", BATTLE, 0x1648, place["lbl_803C8E80"], n0) + diff("R", 0x803C8DA0, 0xD0, place["lbl_803C8DA0"], n0)
                       + diff("A", ua, 0x3F0, ua, n0) + diff("D", ud, 0x3F0, ud, n0))
            else:
                continue
            rr = struct.unpack(">3H", emu.uc.mem_read(RNG, 6))
            got_rng = "%04x %04x %04x" % rr if kind not in ("setup", "get", "turn", "heal") else "-"
        except Exception as e:   # noqa: BLE001
            if os.environ.get("PPCDIFF_RAISE"): raise
            got, got_rng = "ERROR %s %s" % (e, emu.notes[-1:] if emu.notes else ""), ""
        if got.strip() != res.strip() or got_rng != rng_after.strip():
            bad[kind] = bad.get(kind, 0) + 1
            if bad[kind] <= int(os.environ.get("PPCDIFF_SHOW", "10")):
                print("DIFF %s: port %s | %s, original %s | %s" % (args, res, rng_after, got, got_rng))
                for n in emu.notes[-40:]:
                    print("    " + n)
        emu.undo()
    for k in counts:
        print("%-5s calls %6d, differences %d" % (k, counts[k], bad.get(k, 0)))
    if emu.unplaced:
        print("bss objects without a port address (read as zero):", " ".join(sorted(emu.unplaced)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
