#!/usr/bin/env python3
"""Which functions of the game name a record of the disc (IID_, JID_, PID_, SID_)? A copy with an ID of its own is unknown there.

usage: tools/port/id_uses.py PREFIX [MAIN_DOL ASM_DIR]
Default: orig/RFEE01/sys/main.dol and the disassembly of its revision, build/RFEE01-rev0/asm or build/RFEE01/asm.

Follows constants through the machine code (lis/addi, r2/r13, mr) within straight code. Prints, for each function, the call that gets the
name, the register and the names; then the functions that use a table of names, and names that nothing was seen to use. Not found:
names from the files of the disc, and code that reads the ID of a record that it holds. docs/formats/items_by_id.md has the result for items."""
import collections
import glob
import hashlib
import os
import re
import struct
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
ASM = {'1accc9a2d2dfaa00ba7aed41b53823876e328eb0': 'build/RFEE01-rev0/asm', 'd1b8deabfec5a96bf38945665ffe203867612c1c': 'build/RFEE01/asm'}


def signed(x):
    return x - 0x10000 if x & 0x8000 else x


class Dol:
    def __init__(self, raw):
        self.raw = raw
        self.sections = []  # offset, address, size, code
        for i in range(18):
            offset, address, size = (struct.unpack_from('>I', raw, base + 4*i)[0] for base in (0, 0x48, 0x90))
            if size:
                self.sections.append((offset, address, size, i < 7))

    def word(self, address):
        for offset, start, size, _ in self.sections:
            if start <= address <= start + size - 4:
                return struct.unpack_from('>I', self.raw, offset + address - start)[0]
        return None

    def names(self, prefix):
        found = {}
        for offset, start, size, code in self.sections:
            if not code:
                for m in re.finditer(rb'(?<![\x21-\x7e])' + prefix.encode() + rb'[\x21-\x7e]*\0', self.raw[offset:offset + size]):
                    found[start + m.start()] = m[0][:-1].decode()
        return found

    def pointers(self, names):
        return {a: names[self.word(a)] for _, start, size, code in self.sections if not code
                for a in range(start, start + size - 3, 4) if self.word(a) in names}


def functions(folder):
    """(name, [(address, word)]); a label is (None, None)."""
    for path in sorted(glob.glob(os.path.join(folder, '**', '*.s'), recursive=True)):
        name = None
        with open(path, errors='ignore') as f:
            for line in f:
                if line.startswith('.fn '):
                    name, code = line.split()[1].rstrip(','), []
                elif line.startswith('.endfn'):
                    if name and code:
                        yield name, code
                    name = None
                elif name and line.startswith('.L_'):
                    code.append((None, None))
                elif name:
                    m = re.match(r'/\* ([0-9A-F]{8}) [0-9A-F]+ +((?:[0-9A-F]{2} ){4})', line)
                    if m:
                        code.append((int(m[1], 16), int(m[2].replace(' ', ''), 16)))


def bases(code):
    r = {}
    for _, w in code:
        if w is not None and w >> 26 == 15 and not w >> 16 & 31:
            r[w >> 21 & 31] = (w & 0xffff) << 16
        elif w is not None and w >> 26 == 24:
            r[w >> 16 & 31] = r.get(w >> 21 & 31, 0) | w & 0xffff
    return {k: r[k] for k in (2, 13)}


def follow(code, dol, names, pointers, fixed, called):
    uses, tables, regs = [], set(), dict(fixed)

    def put(reg, value):
        if value is None:
            regs.pop(reg, None)
        else:
            regs[reg] = value & 0xffffffff

    def forget():
        for k in [0, *range(3, 13)]:
            regs.pop(k, None)

    for address, w in code:
        if w is None:
            forget()
            continue
        op, d, a, imm = w >> 26, w >> 21 & 31, w >> 16 & 31, w & 0xffff
        base = regs.get(a)
        if op in (14, 15):
            add = signed(imm) if op == 14 else imm << 16
            put(d, add if a == 0 else None if base is None else base + add)
        elif op == 24:
            put(a, regs[d] | imm if d in regs else None)
        elif op == 31 and w >> 1 & 0x3ff == 444 and d == w >> 11 & 31:
            put(a, regs.get(d))
        elif op == 18 and w & 1:
            target = (address + (w & 0x3fffffc) - (0x4000000 if w & 0x2000000 else 0)) & 0xffffffff
            uses += [(called.get(target, hex(target)), 'r%d' % k, names[regs[k]]) for k in range(3, 11) if regs.get(k) in names]
            forget()
        elif 32 <= op <= 35 or 40 <= op <= 43:
            at = None if base is None else (base + signed(imm)) & 0xffffffff
            if at in pointers:
                uses.append(('(load)', '', pointers[at]))
            put(d, dol.word(at) if op == 32 and at is not None else None)
        elif op in (36, 37, 38, 39, 44, 45):
            if regs.get(d) in names:
                uses.append(('(store)', '', names[regs[d]]))
        elif op == 31 and w >> 1 & 0x3ff not in (0, 32) or op in (7, 8, 12, 13):
            put(d, None)
        elif op in (20, 21, 23, 28):
            put(a, None)
        for k in (d, a):
            if k not in fixed and k in regs:
                start = regs[k] & ~3
                if any(q in pointers for q in range(start, start + 12, 4)):
                    tables.add(regs[k])
    return uses, tables


def main():
    prefix = sys.argv[1]
    path = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, 'orig/RFEE01/sys/main.dol')
    with open(path, 'rb') as f:
        dol = Dol(f.read())
    folder = sys.argv[3] if len(sys.argv) > 3 else os.path.join(ROOT, ASM[hashlib.sha1(dol.raw).hexdigest()])
    names = dol.names(prefix)
    pointers = dol.pointers(names)
    code = list(functions(folder))
    called = {c[0][0]: name for name, c in code}
    fixed = next(bases(c) for name, c in code if name == '__init_registers')
    seen, tables = set(pointers.values()), {}
    print('%d functions, %d names' % (len(code), len(names)))
    for name, c in sorted(code):
        uses, found = follow(c, dol, names, pointers, fixed, called)
        if found:
            tables[name] = found
        groups = collections.OrderedDict()
        for to, reg, text in uses:
            groups.setdefault((to, reg), []).append(text)
            seen.add(text)
        for (to, reg), l in groups.items():
            print(name, to, reg, ' '.join(dict.fromkeys(l)))
    print('-- tables of names')
    for name, found in tables.items():
        print(name, ' '.join('%08x' % a for a in sorted(found)))
    print('-- not seen in use:', ' '.join(sorted(set(names.values()) - seen)) or 'none')


if __name__ == '__main__':
    main()
