#!/usr/bin/env python3
"""Generate host C definitions for the game data objects and functions a native build
still needs (port/, milestone M1 and later).

Input: the object files / static libraries of the host build. Everything they leave
undefined is resolved here:

  lbl_* / jumptable_* / other DOL data   -> C definition generated from the dtk asm split
                                            (build/<ver>/asm/**/*.s: contents and
                                            relocations), falling back to symbols.txt
                                            (+ main.dol bytes) for objects not in asm
  fn_*                                   -> abort-on-call stub (prints its name; for SDK
                                            functions the name from lib/map.json)

Output goes to build/ only (game data must not be committed).

Host mode leaves main.dol's bytes out of the templates: copy ops read them from the player's
main.dol at start (docs/port/RELEASE.md; FE10_DATA_EMBED=1 keeps them in, never for a release).

Data objects are emitted by kind:
  bss/sbss           zero array, twice the Wii size (host types may widen pointers)
  no relocations     the original big-endian bytes (code must byte-swap on access)
  only pointer words a table of host pointers (each 4-byte slot widened to 8 bytes)
  vtable             host vtable: slots only, the MWCC 8-byte header (two zero words)
                     dropped, so `obj->vt = lbl_X` gives a host vptr to slot 0
  mixed              not supported yet: bytes are emitted, pointer slots zeroed, and
                     the object is listed as a warning

usage: gen_data.py --out-data F.c --out-stubs G.c [--nm nm] OBJ_OR_LIB...
"""
import argparse, glob, hashlib, json, os, re, shutil, struct, subprocess, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
LIB_START = 0x8028BC54
IS_WIN = (sys.platform == 'win32') or (os.environ.get('FE10_TARGET_OS') == 'windows')
# Linux x86-64 (docs/port/LINUX.md): ELF, SysV ABI, the Windows memory model (window at 0)
IS_LINUX = not IS_WIN and ((sys.platform.startswith('linux') and not os.environ.get('FE10_TARGET_OS'))
                           or os.environ.get('FE10_TARGET_OS') == 'linux')
IS_X86 = IS_WIN or IS_LINUX
SYM_PFX = '' if IS_X86 else '_'


def nm_symbols(nm, files):
    defined, undefined = set(), set()
    for f in files:
        out = subprocess.run([nm, '-g', f], capture_output=True, text=True, check=True).stdout
        for line in out.splitlines():
            parts = line.split()
            if len(parts) == 2 and parts[0] == 'U':
                undefined.add(parts[1])
            elif len(parts) == 3 and (not IS_X86 or parts[1] in ('T', 'D', 'B', 'R', 'W', 'C', 'S', 'A', 'V')):
                defined.add(parts[2])
            elif IS_X86 and len(parts) == 2 and parts[0] in ('T', 'D', 'B', 'R', 'W', 'C', 'S', 'A', 'V'):
                defined.add(parts[1])
    if IS_X86:
        return defined, undefined
    strip = lambda s: s[1:] if s.startswith('_') else s
    return {strip(s) for s in defined}, {strip(s) for s in undefined}


BARE_SECTIONS = ('.text', '.init', '.data', '.rodata', '.bss', '.sbss', '.sdata', '.sdata2', '.sbss2',
                 '.ctors', '.dtors')


def asm_dir(root, version):
    """the dtk asm split. FE10_ASM_DIR, else build/<version>-main/asm when present (a split of the
    current config/<version>/symbols.txt next to an older build/<version> that other worktrees
    share: fe10-port), else build/<version>/asm"""
    if os.environ.get('FE10_ASM_DIR'):
        return os.environ['FE10_ASM_DIR']
    cur = os.path.join(root, 'build', version + '-main', 'asm')
    return cur if os.path.isdir(cur) else os.path.join(root, 'build', version, 'asm')


def parse_asm_objects(asm_dir, typed=False):
    """name -> dict(section, items=[(kind, value)])  kind: bytes / reloc(target, addend)

    typed=False is the M1 behaviour (kept for sigcheck.py and the M1 build). typed=True
    (whole-game host build) also understands bare section directives (`.data`), keeps
    `.float`/`.double` items as kinds 'float'/'double' (value: big-endian bytes) and turns
    `.rel sym, .L_addr` words into ('reloc', (sym, '.L_addr')) (addend resolved by the
    caller from the label address)."""
    objs = {}
    sec = None
    for path in sorted(glob.glob(os.path.join(asm_dir, '**', '*.s'), recursive=True)):
        cur = None
        if typed:
            sec = None
        with open(path, encoding='utf-8', errors='replace') as f:
            for line in f:
                s = line.strip()
                if s.startswith('.section'):
                    sec = s.split()[1].rstrip(',')
                    continue
                if typed and s in BARE_SECTIONS:
                    sec = s
                    continue
                if typed and s.startswith('.rel ') and cur is not None:
                    t, lab = [x.strip() for x in s[5:].split(',')]
                    cur['items'].append(('reloc', (t, lab)))
                    continue
                if s.startswith('.obj '):
                    name = s.split()[1].rstrip(',')
                    cur = None if name in objs else {'section': sec, 'items': [], 'file': path}
                    if cur is not None:
                        objs[name] = cur
                    continue
                if s.startswith('.endobj'):
                    cur = None
                    continue
                if cur is None or not s.startswith('.'):
                    continue
                d, _, arg = s.partition(' ')
                if d not in ('.string', '.ascii', '.asciz'):
                    arg = arg.split('#')[0]
                arg = arg.strip()
                if d == '.4byte':
                    for a in arg.split(','):
                        a = a.strip()
                        if re.match(r'^-?(0x[0-9A-Fa-f]+|\d+)$', a):
                            cur['items'].append(('bytes', struct.pack('>I', int(a, 0) & 0xFFFFFFFF)))
                        else:
                            a = a.replace('"', '')
                            m = re.match(r'^(\S+?)([+-](0x[0-9A-Fa-f]+|\d+))?$', a)
                            add = int(m.group(2).replace(' ', ''), 0) if m.group(2) else 0
                            cur['items'].append(('reloc', (m.group(1), add)))
                elif d == '.2byte':
                    for a in arg.split(','):
                        cur['items'].append(('bytes', struct.pack('>H', int(a.strip(), 0) & 0xFFFF)))
                elif d == '.byte':
                    cur['items'].append(('bytes', bytes(int(a.strip(), 0) & 0xFF for a in arg.split(','))))
                elif d in ('.string', '.asciz'):
                    cur['items'].append(('bytes', parse_cstring(arg) + b'\0'))
                elif d == '.ascii':
                    cur['items'].append(('bytes', parse_cstring(arg)))
                elif d == '.float':
                    cur['items'].append(('float' if typed else 'bytes', struct.pack('>f', float(arg))))
                elif d == '.double':
                    cur['items'].append(('double' if typed else 'bytes', struct.pack('>d', float(arg))))
                elif d == '.skip':
                    cur['items'].append(('bytes', b'\0' * int(arg.split(',')[0], 0)))
                elif d in ('.balign', '.hidden', '.global', '.sym', '.rel', '.string16'):
                    if d == '.string16':
                        cur['bad'] = True
    return objs


def parse_cstring(arg):
    s = arg.strip()
    assert s[0] == '"' and s[-1] == '"', arg
    s = s[1:-1]
    out = bytearray()
    i = 0
    while i < len(s):
        c = s[i]
        if c == '\\':
            n = s[i + 1]
            if n in '01234567':
                j = i + 1
                while j < len(s) and j < i + 4 and s[j] in '01234567':
                    j += 1
                out.append(int(s[i + 1:j], 8))
                i = j
                continue
            if n == 'x':
                j = i + 2
                while j < len(s) and s[j] in '0123456789abcdefABCDEF':
                    j += 1
                out.append(int(s[i + 2:j], 16) & 0xFF)
                i = j
                continue
            out += {'n': b'\n', 't': b'\t', 'r': b'\r', '"': b'"', '\\': b'\\', 'b': b'\b', 'f': b'\f'}.get(n, n.encode())
            i += 2
            continue
        out += c.encode('latin-1')
        i += 1
    return bytes(out)


def load_symbols(path):
    syms = {}
    for line in open(path):
        m = re.match(r'(\S+) = \.(\w+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?', line)
        if m:
            syms[m.group(1)] = (m.group(2), int(m.group(3), 16), m.group(4), int(m.group(5) or '0', 16))
    return syms


def dol_reader(path):
    d = open(path, 'rb').read()
    offs = struct.unpack('>18I', d[0:72]); addrs = struct.unpack('>18I', d[72:144]); sizes = struct.unpack('>18I', d[144:216])

    def rd(a, n):
        for i in range(18):
            if sizes[i] and addrs[i] <= a < addrs[i] + sizes[i]:
                o = offs[i] + a - addrs[i]
                return d[o:o + n]
        return None
    return rd


def cbytes(b):
    return ', '.join('0x%02X' % x for x in b)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='+')
    ap.add_argument('--nm', default=os.environ.get('FE10_NM') or ('llvm-nm' if IS_X86 else 'nm'))
    ap.add_argument('--version', default='RFEE01')
    ap.add_argument('--out-data', required=True)
    ap.add_argument('--out-stubs', required=True)
    ap.add_argument('--report', help='write a summary of what was generated')
    a = ap.parse_args()

    defined, undefined = nm_symbols(a.nm, a.files)
    need = sorted(undefined - defined)
    asm = parse_asm_objects(asm_dir(ROOT, a.version))
    syms = load_symbols(os.path.join(ROOT, 'config', a.version, 'symbols.txt'))
    rd = dol_reader(os.path.join(ROOT, 'orig', a.version, 'sys', 'main.dol'))
    libname = {}
    for src, v in json.load(open(os.path.join(ROOT, 'lib', 'map.json')))['sources'].items():
        for fn, (addr, _s, _st) in v['functions'].items():
            libname['fn_%08X' % addr] = fn

    byaddr = {}
    for k, v in syms.items():
        byaddr.setdefault(v[1], k)
    alias = {}
    for n in need:
        m = re.match(r'^lbl_([0-9A-F]{8})$', n)
        if m and n not in asm and n not in syms and int(m.group(1), 16) in byaddr:
            alias[n] = byaddr[int(m.group(1), 16)]
            syms[n] = syms[alias[n]]
            if alias[n] in asm:
                asm[n] = asm[alias[n]]

    def is_func(n):
        return n.startswith('fn_') or (n in syms and syms[n][2] == 'function')

    def is_game_data(n):
        return (n in asm or (n in syms and syms[n][2] == 'object')) and not is_func(n)

    data_todo = [n for n in need if is_game_data(n)]
    # only game/SDK functions named by address are stubbed; libc names (strcmp, memset,
    # also present as MSL functions in the DOL) come from the host C library
    def stubbable(n):
        return n.startswith('fn_') or (is_func(n) and (re.match(r'^[A-Z]{2,}[A-Za-z]', n) or '__' in n[1:]))
    funcs = set(n for n in need if stubbable(n))
    others = [n for n in need if n not in funcs and n not in data_todo]

    emitted, decls, body, warns, kinds, ctype = set(), set(), [], [], {}, {}
    while data_todo:
        n = data_todo.pop()
        if n in emitted or n in defined:
            continue
        emitted.add(n)
        o = asm.get(n)
        sec = (o or {}).get('section') or (syms.get(n, ('?',))[0])
        sec = sec.lstrip('.')
        if o is None:
            size = syms[n][3]
            if sec in ('bss', 'sbss', 'sbss2'):
                body.append('/* %s: .%s, Wii size 0x%X (not in asm) */\nFE10_DATA uint8_t %s[0x%X];\n'
                            % (n, sec, size, n, max(2 * size, 16)))
                kinds[n] = 'bss'
            else:
                raw = rd(syms[n][1], size) or b''
                body.append('/* %s: .%s 0x%X bytes from main.dol (no relocation info) */\n'
                            'FE10_DATA uint8_t %s[0x%X] = { %s };\n' % (n, sec, size, n, max(size, 1), cbytes(raw)))
                kinds[n] = 'raw-dol'
                warns.append('%s: taken from main.dol without relocations' % n)
            continue
        if sec in ('bss', 'sbss', 'sbss2'):
            size = sum(len(v) for k, v in o['items'] if k == 'bytes') + 4 * sum(1 for k, _ in o['items'] if k == 'reloc')
            body.append('/* %s: .%s, Wii size 0x%X, host size x2 */\nFE10_DATA uint8_t %s[0x%X];\n'
                        % (n, sec, size, n, max(2 * size, 16)))
            kinds[n] = 'bss'
            continue
        # flatten into 4-byte slots
        blob = bytearray()
        relocs = {}
        for k, v in o['items']:
            if k == 'bytes':
                blob += v
            else:
                relocs[len(blob)] = v
                blob += b'\0\0\0\0'
        for (t, _add) in relocs.values():
            if t not in defined and t not in emitted:
                if is_func(t):
                    if stubbable(t):
                        funcs.add(t)
                else:
                    data_todo.append(t)
            decls.add(t)
        size = len(blob)
        if not relocs:
            body.append('/* %s: .%s, 0x%X bytes, big-endian as on disc */\nFE10_DATA uint8_t %s[0x%X] = { %s };\n'
                        % (n, sec, size, n, max(size, 1), cbytes(blob)))
            kinds[n] = 'bytes'
            continue
        words = [blob[i:i + 4] for i in range(0, size - size % 4, 4)]
        all_ptr = size % 4 == 0 and all((i * 4 in relocs) or w == b'\0\0\0\0' for i, w in enumerate(words))
        if all_ptr:
            slots = []
            for i in range(len(words)):
                r = relocs.get(i * 4)
                if r is None:
                    slots.append('0')
                else:
                    t, add = r
                    slots.append('(void*)((char*)%s + 0x%X)' % (t, add) if add else '(void*)%s' % t)
            vt = (len(words) >= 3 and words[0] == b'\0' * 4 and words[1] == b'\0' * 4 and 0 not in relocs
                  and 4 not in relocs and all(is_func(relocs[i * 4][0]) for i in range(2, len(words)) if i * 4 in relocs))
            if vt:
                body.append('/* %s: .%s MWCC vtable, %d slots; host vptr points at slot 0 */\n'
                            'FE10_DATA void* %s[%d] = { %s };\n' % (n, sec, len(words) - 2, n, len(words) - 2, ', '.join(slots[2:])))
                kinds[n] = 'vtable'
            else:
                body.append('/* %s: .%s pointer table, %d slots widened to host pointers */\n'
                            'FE10_DATA void* %s[%d] = { %s };\n' % (n, sec, len(words), n, len(words), ', '.join(slots)))
                kinds[n] = 'pointers'
            continue
        for off, (t, add) in relocs.items():
            if t in syms:
                blob[off:off + 4] = struct.pack('>I', (syms[t][1] + add) & 0xFFFFFFFF)
        body.append('/* %s: .%s MIXED data and pointers (0x%X bytes): original bytes, the %d pointer word(s) keep '
                    'their Wii address - needs a typed definition if code follows them */\n'
                    'FE10_DATA uint8_t %s[0x%X] = { %s };\n' % (n, sec, size, len(relocs), n, max(size, 16), cbytes(blob)))
        kinds[n] = 'mixed'
        warns.append('%s: mixed data/pointer object, pointer words keep their Wii addresses' % n)

    for b in body:
        m = re.search(r'^FE10_DATA (uint8_t|void\*) (\S+)\[([^\]]+)\]', b, re.M)
        ctype[m.group(2)] = (m.group(1), m.group(3))
    with open(a.out_data, 'w') as f:
        f.write('/* GENERATED by tools/port/gen_data.py from the dtk asm split and main.dol. Do not commit. */\n'
                '#include <stdint.h>\n#define FE10_DATA __attribute__((aligned(16)))\n')
        for t in sorted(decls):
            if t in ctype:
                f.write('extern %s %s[%s];\n' % (ctype[t][0], t, ctype[t][1]))
            elif is_func(t):
                f.write('extern void %s(void);\n' % t)
            else:
                f.write('extern uint8_t %s[];\n' % t)
        f.write('\n')
        f.write('\n'.join(body))
    funcs -= defined
    with open(a.out_stubs, 'w') as f:
        f.write('/* GENERATED by tools/port/gen_data.py: abort-on-call stubs. Do not commit. */\n'
                'void fe10_stub_called(const char* name);\n')
        for n in sorted(funcs):
            ln = libname.get(n)
            label = '%s (%s)' % (n, ln) if ln else n
            f.write('void %s(void) { fe10_stub_called("%s"); }\n' % (n, label))
    summary = {}
    for k in kinds.values():
        summary[k] = summary.get(k, 0) + 1
    rep = ['data objects: %d %s' % (len(kinds), summary), 'stubs: %d' % len(funcs),
           'other undefined (libc/system): %s' % ' '.join(sorted(others))] + ['warning: ' + w for w in warns]
    if a.report:
        with open(a.report, 'w') as f:
            f.write('\n'.join(rep) + '\n')
            for n in sorted(kinds):
                f.write('%s %s\n' % (kinds[n], n))
    for w in warns:
        print('gen_data.py: warning: ' + w, file=sys.stderr)




# ---------------------------------------------------------------------------------------
# Whole-game host build (P2, fe10_host): every game data object, typed host forms.
# Called by tools/port/host_link.py with the symbol sets of the selected objects.
#
# Kinds (host forms):
#   bss       zero array, twice the Wii size (host types may widen pointers)
#   float     object made only of .float items: host float array (native byte order)
#   double    object made only of .double items: host double array
#   string    relocation-free C strings: bytes
#   bytes     other relocation-free data: original big-endian bytes
#   pointers  only relocated words (or zero words): host pointer array, 8 bytes per slot
#   vtable    MWCC vtable {0, 0, fn...}: host slot array without the 8-byte header
#   ptmf      MWCC pointer to non-virtual member function {delta, -1, fn} (12 bytes):
#             host form {fn, 2*delta} (Itanium ABI as used on arm64)
#   vptmf     MWCC pointer to virtual member function {delta, vtable offset, vptr offset}
#             (12 bytes, no relocations): host form {thunk, 2*delta}; the thunk reads the
#             object's 32-bit MWCC vptr (fe10_vt) and jumps to the slot (all arguments kept)
#   mixed     data words and pointer words: natural host struct, every pointer word a
#             `void*` member (8-aligned), data runs as byte arrays (big-endian)
# Pointers into widened objects get their addend translated to the host offset
# (pointer table: slot*8, vtable: header dropped, mixed: through the member map).
# ---------------------------------------------------------------------------------------
GAME_TEXT = (0x800068A0, LIB_START)
DATA_SECS = ('.data', '.rodata', '.sdata', '.sdata2', '.bss', '.sbss', '.sbss2')
BSS_SECS = ('.bss', '.sbss', '.sbss2')
CIDENT = re.compile(r'^[A-Za-z_][A-Za-z0-9_]*$')
# P3 window (port/include/fe10/host.h FE10_WIN_BASE): data objects are absolute symbols
WIN_BASE = int(os.environ.get('FE10_WIN_BASE') or ('0' if IS_X86 else '0x500000000000'), 0)   # CMake option FE10_WIN_BASE
WIDE_BASE, WIDE_END = 0x84000000, 0x88000000
# P3: stubs of these SDK groups (lib/map.json source path) return 0 and log once instead of
# aborting (graphics, input, sound, card, banner, matrices: not needed to boot to the first
# disc read; FE10_STUB_STRICT=1 makes them abort too). OS, DVD, ARC, NAND, MEM, runtime,
# MSL and game functions still abort.
INERT_RE = re.compile(r'(?i)/(gx|card|pad|wpad|kpad|si|ai|ax|axfx|dsp|mtx|tpl|thp|hbm|homebuttonMiniLib|snd|wud|bte|nwc24|vi|sc|db|ut)/')
DATA_EMBED = os.environ.get('FE10_DATA_EMBED', '') not in ('', '0')
SAME_SIZE_KINDS = ('raw-dol', 'string', 'bytes', 'float', 'double', 'u32', 'u16', 'script', 'wii')


def wii_data_names():
    """P3 round 3: initialized objects with pointers that game code reads through Wii-layout
    structs (tools/port/wii_data.txt, one name per line, `#` comments); objects without
    relocations listed there are emitted as their Wii bytes (kind bytes) even when dtk tags
    them data:4byte / data:2byte"""
    p = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'wii_data.txt')
    out = set()
    if os.path.exists(p):
        for l in open(p):
            l = l.split('#', 1)[0].strip()
            if l:
                out.add(l)
    return out


WII_DATA = wii_data_names()


def vptmf_names():
    """MWCC pointers to virtual member functions the game calls through `->*`
    (tools/port/vptmf.txt, one name per line, `#` comments): kind vptmf"""
    p = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'vptmf.txt')
    out = set()
    if os.path.exists(p):
        for l in open(p):
            l = l.split('#', 1)[0].strip()
            if l:
                out.add(l)
    return out


VPTMF = vptmf_names()


def wii_pools():
    """P3 round 3: tools/port/wii_pools.txt `BASE 0xADDR 0xSIZE`: Wii statics that game code
    addresses as one pooled object (e.g. SavePool at lbl_80427810 with lbl_80427820 at +0x10)"""
    p = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'wii_pools.txt')
    out = {}
    if os.path.exists(p):
        for l in open(p):
            f = l.split('#', 1)[0].split()
            if len(f) == 3:
                out[f[0]] = (int(f[1], 0), int(f[2], 0))
    return out


def _win_system_symbols():
    """C/C++/Win32 names exported by LLVM-MinGW's UCRT, libc++, runtime, and system import libs."""
    out = {
        '__ImageBase', '__image_base__', '__chkstk', '___chkstk_ms',
        '_tls_index', '_tls_used', '_CRT_MT', '__dso_handle', '_GLOBAL_OFFSET_TABLE_',
    }
    cc = os.environ.get('FE10_CC') or shutil.which('clang') or 'clang'
    nm = os.environ.get('FE10_NM')
    if not nm:
        cc_dir = os.path.dirname(shutil.which(cc) or cc)
        cand = os.path.join(cc_dir, 'llvm-nm.exe' if sys.platform == 'win32' else 'llvm-nm') if cc_dir else ''
        nm = cand if cand and os.path.exists(cand) else (shutil.which('llvm-nm') or 'llvm-nm')
    lib_dirs = []
    try:
        r = subprocess.run([cc, '-print-search-dirs'], capture_output=True, text=True, check=True)
        for line in r.stdout.splitlines():
            if line.startswith('libraries:'):
                raw = line.split('=', 1)[-1].strip()
                for d in raw.split(os.pathsep):
                    d = d.strip()
                    if d and os.path.isdir(d) and d not in lib_dirs:
                        lib_dirs.append(d)
    except Exception:
        pass
    cc_path = shutil.which(cc) or (cc if os.path.exists(cc) else '')
    if cc_path:
        tc_root = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(cc_path)), '..'))
        for sub in (os.path.join(tc_root, 'x86_64-w64-mingw32', 'lib'), os.path.join(tc_root, 'lib')):
            if os.path.isdir(sub) and sub not in lib_dirs:
                lib_dirs.append(sub)
        for p in glob.glob(os.path.join(tc_root, 'lib', 'clang', '*', 'lib', 'windows')):
            if os.path.isdir(p) and p not in lib_dirs:
                lib_dirs.append(p)
    wanted = (
        'libucrt.a', 'libucrtbase.a', 'libmingwex.a', 'libmingw32.a', 'libmoldname.a', 'libm.a',
        'libc++.a', 'libc++.dll.a', 'libc++abi.a', 'libunwind.a', 'libunwind.dll.a',
        'libwinpthread.a', 'libwinpthread.dll.a', 'libpthread.a',
        'crt2.o', 'crtbegin.o', 'crtend.o',
        'libkernel32.a', 'libuser32.a', 'libgdi32.a', 'libadvapi32.a',
        'libshell32.a', 'libole32.a', 'liboleaut32.a', 'libuuid.a',
        'libwinmm.a', 'libdbghelp.a', 'libshlwapi.a', 'libws2_32.a',
        'libbcrypt.a', 'libversion.a', 'libimm32.a', 'libsetupapi.a',
        'libd3d12.a', 'libd3d11.a', 'libdxgi.a', 'libdxguid.a', 'libd3dcompiler.a',
        'libopengl32.a', 'libxinput.a', 'libxaudio2_8.a', 'libxaudio2_9.a',
        'libdsound.a', 'libcomdlg32.a', 'libpsapi.a', 'libuserenv.a', 'libshcore.a',
        'libdwmapi.a', 'libuxtheme.a', 'libcfgmgr32.a', 'libhid.a', 'libpowrprof.a',
        'libmmdevapi.a', 'libavrt.a', 'libksuser.a', 'libntdll.a',
        'libclang_rt.builtins-x86_64.a',
    )
    paths, seen = [], set()
    for d in lib_dirs:
        for name in wanted:
            p = os.path.join(d, name)
            if os.path.exists(p) and name not in seen:
                seen.add(name)
                paths.append(p)
        for p in glob.glob(os.path.join(d, 'lib', 'windows', 'libclang_rt.builtins-x86_64.a')):
            if os.path.exists(p) and 'libclang_rt.builtins-x86_64.a' not in seen:
                seen.add('libclang_rt.builtins-x86_64.a')
                paths.append(p)
    if not paths:
        return out
    try:
        res = subprocess.run([nm, '--defined-only', '-g', '--no-sort'] + paths,
                             capture_output=True, text=True, errors='replace')
        for line in res.stdout.splitlines():
            parts = line.split()
            if len(parts) == 3 and parts[1] in ('T', 'D', 'B', 'R', 'W', 'C', 'A', 'S', 'V'):
                out.add(parts[2])
            elif len(parts) == 2 and parts[0] in ('T', 'D', 'B', 'R', 'W', 'C', 'A', 'S', 'V'):
                out.add(parts[1])
    except Exception:
        pass
    return out


def _linux_system_symbols():
    """dynamic symbols of the shared libraries the Linux build links (glibc, libstdc++, libgcc,
    SDL3 and the libraries Aurora/Dawn use), so that they are not turned into stubs"""
    nm = os.environ.get('FE10_NM') or shutil.which('llvm-nm') or 'nm'
    cc = os.environ.get('FE10_CC') or 'cc'
    names = ['libc.so.6', 'libm.so.6', 'libstdc++.so.6', 'libgcc_s.so.1', 'libpthread.so.0', 'libdl.so.2',
             'librt.so.1', 'libSDL3.so.0', 'libpng16.so.16', 'libz.so.1']
    paths = []
    for n in names:
        try:
            r = subprocess.run([cc, '-print-file-name=' + n], capture_output=True, text=True)
            p = r.stdout.strip()
        except Exception:
            p = ''
        if not p or not os.path.isabs(p):
            for d in ('/usr/lib', '/usr/lib64', '/lib/x86_64-linux-gnu', '/usr/lib/x86_64-linux-gnu'):
                if os.path.exists(os.path.join(d, n)):
                    p = os.path.join(d, n)
                    break
        if p and os.path.exists(p):
            paths.append(os.path.realpath(p))
    for a in ['/usr/lib/libc_nonshared.a', '/usr/lib64/libc_nonshared.a', '/usr/lib/x86_64-linux-gnu/libc_nonshared.a']:
        if os.path.exists(a):   # atexit, stat64, ... live in the static part of glibc
            paths.append(a)
    for a in glob.glob('/usr/lib/gcc/x86_64-*linux*/*/libgcc.a') + glob.glob('/usr/lib/clang/*/lib/*linux*/libclang_rt.builtins*.a'):
        paths.append(a)
    out = set()
    for p in paths:
        args = [nm, '--defined-only', '-g'] + (['-D'] if '.so' in os.path.basename(p) else []) + [p]
        res = subprocess.run(args, capture_output=True, text=True, errors='replace')
        for line in res.stdout.splitlines():
            parts = line.split()
            if len(parts) >= 3 and parts[1] in ('T', 'D', 'B', 'R', 'W', 'V', 'i', 'u', 'A', 'C', 'S'):
                out.add(parts[2].split('@')[0])
    return out


def system_symbols():
    """C-level names exported by libSystem / libc++ / libc++abi of the macOS SDK (.tbd),
    or LLVM-MinGW UCRT/libc++/Win32 archives on Windows."""
    if IS_WIN:
        return _win_system_symbols()
    if IS_LINUX:
        return _linux_system_symbols()
    try:   # $SDKROOT (iOS build) is honoured by xcrun
        sdk = subprocess.run(['xcrun', '--show-sdk-path'], capture_output=True, text=True, check=True).stdout.strip()
    except Exception:
        return set()
    paths = glob.glob(os.path.join(sdk, 'usr/lib/system/*.tbd')) + \
        [os.path.join(sdk, 'usr/lib', n) for n in ('libc++.tbd', 'libc++abi.tbd', 'libSystem.B.tbd')] + \
        [os.path.join(sdk, 'System/Library/Frameworks/%s.framework/%s.tbd' % (f, f))
         for f in ('AudioToolbox', 'CoreAudio', 'CoreFoundation', 'AVFAudio', 'CoreGraphics', 'ApplicationServices')]
    out = set()
    for p in paths:
        if os.path.exists(p):
            for m in re.finditer(r"(?<![\w$'])_([A-Za-z_][\w$.]*)", open(p, errors='replace').read()):
                out.add(m.group(1))
    return out


def game_data_ranges(root):
    """[(lo, hi)] data ranges of the game TUs (docs/tu_map.tsv)."""
    rs = []
    for line in open(os.path.join(root, 'docs', 'tu_map.tsv')):
        if line.startswith('#'):
            continue
        f = line.rstrip('\n').split('\t')
        for col in f[5:11]:
            m = re.match(r'^([0-9A-F]{8})-([0-9A-F]{8})$', col)
            if m:
                rs.append((int(m.group(1), 16), int(m.group(2), 16)))
    return rs


def fmt_float(v, suffix):
    if v != v:
        return '__builtin_nan%s("")' % suffix
    if v in (float('inf'), float('-inf')):
        return '%s__builtin_inf%s()' % ('-' if v < 0 else '', suffix)
    return repr(float(v)) + suffix


def is_proc_script(blob, relocs):
    """process-script grammar (rJ_800799AC proc.h): command words, length in bits 12-15
    (words), relocations only in argument words, zero terminator; at least one relocation"""
    if len(blob) % 4 or len(blob) < 8 or not relocs:
        return False
    pos, ncmd = 0, 0
    while pos + 4 <= len(blob):
        if pos in relocs:
            return False
        w = struct.unpack('>I', bytes(blob[pos:pos + 4]))[0]
        if w == 0:
            if all(r < pos for r in relocs):
                return ncmd >= 1
            # a script followed by pointer tables in the same object (lbl_8038E1D0: the shop
            # Sell script, then six 0x44-byte string lists that fn_80204348 hands out): every
            # word after the terminator is a relocation or zero
            if ncmd >= 1 and all((q in relocs) or bytes(blob[q:q + 4]) == b'\0\0\0\0'
                                 for q in range(pos + 4, len(blob) - 3, 4)):
                return True
            # P4: a zero word with commands after it is a placeholder the game patches at run
            # time (lbl_803832E0 +0x43C/+0x490: `0x1E100A` stored by fn_800CDFA4)
            pos += 4
            continue
        n = (w >> 12) & 0xF
        if n == 0 or (w & 0xFF) > 0x40:
            return False
        pos += 4 * n
        ncmd += 1
    return False


def proc_script_prefix(blob, relocs):
    """process script at the start of a mixed object that is_proc_script rejects because the
    words after its terminator are a table with plain values (lbl_8038AB9C: the Hammerne
    target-select script, then the staff entries {check, 0x01000000, select, exec, x10};
    lbl_8038AA38: the IID_CHANGEGEM script, then the item entries). The interpreter reads the
    script through native u32 words, the table is read through Wii-layout structs: [offsets of
    the script's non-relocation words] (emitted native-endian like kind script), else []"""
    if len(blob) % 4 or len(blob) < 8 or not relocs:
        return []
    pos, ncmd, out = 0, 0, []
    while pos + 4 <= len(blob):
        if pos in relocs:
            return []
        w = struct.unpack('>I', bytes(blob[pos:pos + 4]))[0]
        if w == 0:
            if ncmd >= 1 and any(r < pos for r in relocs):
                return out
            return []
        n = (w >> 12) & 0xF
        if n == 0 or (w & 0xFF) > 0x40 or pos + 4 * n > len(blob):
            return []
        out += [q for q in range(pos, pos + 4 * n, 4) if q not in relocs]
        pos += 4 * n
        ncmd += 1
    return []


def is_cstrings(b):
    return len(b) > 0 and b[-1] == 0 and all(c == 0 or 0x20 <= c < 0x7F or c in (9, 10, 13) or c >= 0x80 for c in b)


class HostGen:
    def __init__(self, defined, undefined, root=ROOT, version='RFEE01'):
        self.defined = set(defined)
        self.undefined = set(undefined)
        import rfee01
        dol = os.path.join(root, 'orig', version, 'sys', 'main.dol')
        self.rev0 = version == 'RFEE01' and rfee01.revision(dol) == 0
        directory = os.path.join(root, rfee01.SPLIT, 'asm') if self.rev0 else asm_dir(root, version)
        if not os.path.isdir(directory):
            raise SystemExit(f'Missing DOL split: {directory}. Run the platform build script first.')
        self.asm = parse_asm_objects(directory, typed=True)
        self.syms = load_symbols(os.path.join(root, 'config', version, 'symbols.txt'))
        self.physical = rfee01.physical if self.rev0 else lambda address: address
        self.canonical = rfee01.canonical if self.rev0 else lambda address: address
        read_dol = dol_reader(dol)
        self.rd_physical = read_dol
        self.rd = lambda address, size: read_dol(self.physical(address), size)
        self.tiny = {}   # Wii address -> return value (None: void) of merged tiny functions
        self.libname, self.libsrc = {}, {}
        for src, v in json.load(open(os.path.join(root, 'lib', 'map.json')))['sources'].items():
            for fn, (addr, _s, _st) in v['functions'].items():
                self.libname['fn_%08X' % addr] = fn
                self.libsrc['fn_%08X' % addr] = src
                self.libsrc[fn] = src
        self.sysyms = system_symbols()
        self.byaddr, self.faddr = {}, {}
        for k, v in self.syms.items():
            self.byaddr.setdefault(v[1], k)
            if v[2] == 'function':
                self.faddr.setdefault(v[1], k)
        self.ranges = game_data_ranges(root)
        # dtk access-width hints (symbols.txt `data:4byte` / `data:2byte`)
        self.hint = {}
        for line in open(os.path.join(root, 'config', version, 'symbols.txt')):
            m = re.match(r'(\S+) = .*\bdata:(4byte|2byte)\b', line)
            if m:
                self.hint[m.group(1)] = m.group(2)
        self.objs = {}        # name -> dict(kind, sec, ...)
        self.refs = {}        # name -> 'func' | 'data'
        self.stubs = set()
        self.warns = []
        self.queue = []

    # --- symbol facts
    def script_false_relocs(self, blob, relocs):
        """process script whose command words include relocations into a function's range
        (the splitter reads 0x80xxyyzz command words as code pointers): [(pos, value)] when the
        object parses as a script with those words taken as plain values, else []"""
        if len(blob) % 4 or len(blob) < 8 or not relocs:
            return []
        pos, fixed, ncmd = 0, [], 0
        while pos + 4 <= len(blob):
            if pos in relocs:
                t, add = relocs[pos]
                a = self.addr_of(t)
                if not add or a is None or not self.is_func(t):
                    return []
                # Recover the exact word dtk misidentified as a pointer.
                w = (self.physical(a) + add) & 0xFFFFFFFF
                fixed.append((pos, w))
            else:
                w = struct.unpack('>I', bytes(blob[pos:pos + 4]))[0]
            if w == 0:
                if all(r < pos for r in relocs):
                    return fixed if ncmd >= 1 and fixed and len(relocs) > len(fixed) else []
                pos += 4
                continue
            n = (w >> 12) & 0xF
            if n == 0 or (w & 0xFF) > 0x40:
                return []
            pos += 4 * n
            ncmd += 1
        return []

    def addr_of(self, n):
        if n in self.syms:
            return self.syms[n][1]
        m = re.search(r'([0-9A-F]{8})$', n)
        return int(m.group(1), 16) if m else None

    def is_func(self, n):
        return n.startswith('fn_') or (n in self.syms and self.syms[n][2] == 'function')

    def sec_of(self, n):
        s = (self.asm.get(n) or {}).get('section')
        if n in self.syms and '.' + self.syms[n][0] in DATA_SECS:
            s = '.' + self.syms[n][0]
        return s

    def is_data(self, n):
        return not self.is_func(n) and (n in self.asm or n in self.syms) and self.sec_of(n) in DATA_SECS

    @staticmethod
    def cname(n):
        return n if CIDENT.match(n) else 'fe10_sym_%s' % hashlib.sha1(n.encode()).hexdigest()[:12]

    @staticmethod
    def asm_label(n):
        return '' if CIDENT.match(n) else ' __asm__("%s%s")' % (SYM_PFX, n.replace('"', '\\"'))

    # --- pass 1: classify every object to emit, following relocations
    def want(self, t, add=0):
        """note a relocation target"""
        if self.is_func(t) or (t not in self.defined and not self.is_data(t) and t in self.syms):
            self.refs[t] = 'func'
            if t not in self.defined and t not in self.sysyms:
                self.stubs.add(t)
            return
        if t in self.defined:
            self.refs.setdefault(t, 'data')
            return
        if self.is_data(t):
            self.refs.setdefault(t, 'data')
            if t not in self.objs:
                self.queue.append(t)
            return
        self.warns.append('relocation to unknown symbol %s: NULL on the host' % t)

    def flatten(self, o):
        blob, relocs = bytearray(), {}
        for k, v in o['items']:
            if k == 'reloc':
                t, add = v
                if isinstance(add, str):      # .rel sym, .L_addr
                    ta = self.addr_of(t)
                    add = int(add[3:], 16) - self.physical(ta) if ta is not None else 0
                relocs[len(blob)] = (t, add)
                blob += b'\0\0\0\0'
            else:
                blob += v
        return blob, relocs

    def classify(self, n):
        o = self.asm.get(n)
        sec = self.sec_of(n) or ('.' + self.syms[n][0] if n in self.syms else '?')
        e = {'sec': sec}
        self.objs[n] = e
        if o is None:
            size = self.syms[n][3]
            e['size'] = size
            if sec in BSS_SECS:
                e['kind'] = 'bss'
            else:
                e['kind'] = 'raw-dol'
                e['blob'] = self.rd(self.syms[n][1], size) or b''
                self.warns.append('%s: taken from main.dol without relocations' % n)
            return
        blob, relocs = self.flatten(o)
        # In Rev 0 dtk treats words in two string pools and an RGBA table
        # as pointers into functions. These objects contain only raw data.
        if self.rev0 and n in ('lbl_803674B4', 'lbl_80367AF0', 'lbl_803680E8'):
            blob, relocs = self.rd(self.syms[n][1], len(blob)), {}
        e['size'] = len(blob)
        e['blob'], e['relocs'] = blob, relocs
        if sec in BSS_SECS:
            e['kind'] = 'bss'
            return
        if n in VPTMF and not relocs and (len(blob) == 12 or (len(blob) == 16 and blob[12:16] == b'\0' * 4)) \
                and sec not in BSS_SECS:   # 16: trailing alignment word
            d, off, vpo = struct.unpack('>iII', bytes(blob[0:12]))
            if 0 <= d < 0x1000 and 8 <= off < 0x400 and off % 4 == 0 and vpo < 0x100 and vpo % 4 == 0:
                e['kind'] = 'vptmf'
                e['delta'], e['voff'], e['vpo'] = d, off, vpo
                return
        if not relocs:
            items = [k for k, _ in o['items']]
            if items and all(k == 'float' for k in items):
                e['kind'] = 'float'
            elif items and all(k == 'double' for k in items):
                e['kind'] = 'double'
            elif n in WII_DATA:
                # byte records that dtk tags data:4byte because they are copied with lwz/stw
                # (the 'Spec' battle templates read by fn_800269E4 at +4..+7, +0xC): kept as
                # on disc so that host struct copies see the bytes at their Wii offsets
                e['kind'] = 'bytes'
            elif self.hint.get(n) == '4byte' and len(blob) % 4 == 0 and blob:
                e['kind'] = 'u32'      # P3: words the code reads as integers -> native order
            elif self.hint.get(n) == '2byte' and len(blob) % 2 == 0 and blob:
                e['kind'] = 'u16'
            else:
                e['kind'] = 'string' if is_cstrings(blob) else 'bytes'
            return
        if sec in ('.data', '.rodata'):
            fixed = self.script_false_relocs(blob, relocs)
            if fixed:
                # command words that look like `fn+off` to the splitter (lbl_8037E248 word 54:
                # 0x80201200 = command 0x00, one word, argument 0x8020): plain words again
                blob = bytearray(blob)
                for pos, v in fixed:
                    blob[pos:pos + 4] = struct.pack('>I', v)
                    del relocs[pos]
                e['blob'] = blob
                self.warns.append('%s: %d splitter relocation(s) in script command words dropped' % (n, len(fixed)))
        for t, add in relocs.values():
            self.want(t, add)
        size = len(blob)
        if sec in ('.data', '.rodata') and is_proc_script(blob, relocs):
            # P3 round 2: process script (rJ proc.h interpreter): Wii layout, native-endian
            # words, pointer words = 32-bit window addresses (code: Wii text address)
            e['kind'] = 'script'
            return
        words = [blob[i:i + 4] for i in range(0, size - size % 4, 4)]
        all_ptr = size % 4 == 0 and all((i * 4 in relocs) or w == b'\0\0\0\0' for i, w in enumerate(words))
        ptmf_like = list(relocs) == [8] and (size == 12 or (size == 16 and blob[12:16] == b'\0\0\0\0'))
        if n in WII_DATA or (not all_ptr and not ptmf_like):
            # P3 round 3: Wii layout (struct-like objects: every `mixed` object, and the pointer
            # tables listed in wii_data.txt): Wii offsets, bytes as on disc (big-endian), pointer
            # words = native 32-bit window addresses (code: Wii text address), read through
            # FE10_P32 / ptr32 members
            e['kind'] = 'wii'
            e['relocs'] = relocs
            return
        if size % 4 == 0 and all((i * 4 in relocs) or w == b'\0\0\0\0' for i, w in enumerate(words)):
            vt = (len(words) >= 3 and words[0] == b'\0' * 4 and words[1] == b'\0' * 4 and 0 not in relocs
                  and 4 not in relocs and all(self.is_func(relocs[i * 4][0]) for i in range(2, len(words)) if i * 4 in relocs))
            e['kind'] = 'vtable' if vt else 'pointers'
            e['nwords'] = len(words)
            return
        if (size == 12 or (size == 16 and blob[12:16] == b'\0\0\0\0')) and list(relocs) == [8] \
                and blob[4:8] == b'\xff\xff\xff\xff' and self.is_func(relocs[8][0]) \
                and relocs[8][1] == 0:
            # MWCC pointer to non-virtual member function {this delta, -1, function}:
            # host (Itanium/ARM64) form {function, 2 * delta}. 16 bytes: the same plus a zero
            # pad word (lbl_803900D8, the skill filter of the Skills screen)
            e['kind'] = 'ptmf'
            e['delta'] = struct.unpack('>i', bytes(blob[0:4]))[0]
            return
        members, run, run_start, pos = [], bytearray(), 0, 0
        while pos < size:
            if pos in relocs:
                if run:
                    members.append(('b', bytes(run), run_start))
                    run = bytearray()
                members.append(('p', relocs[pos], pos))
                pos += 4
            else:
                if not run:
                    run_start = pos
                run.append(blob[pos])
                pos += 1
        if run:
            members.append(('b', bytes(run), run_start))
        segs, h = [], 0
        for m in members:
            if m[0] == 'p':
                h = (h + 7) & ~7
                segs.append((m[2], 4, h))
                h += 8
            else:
                segs.append((m[2], len(m[1]), h))
                h += len(m[1])
        e['kind'] = 'mixed'
        e['members'], e['segs'] = members, segs

    # --- pass 2: emit
    def host_off(self, t, add):
        e = self.objs.get(t)
        if not e:
            return add
        if e['kind'] == 'pointers':
            return add // 4 * 8 + add % 4
        if e['kind'] == 'vtable':
            return (add - 8) // 4 * 8 + add % 4 if add >= 8 else add
        if e['kind'] == 'mixed':
            for wo, ln, ho in e['segs']:
                if wo <= add < wo + ln:
                    return ho + (add - wo)
        return add

    def ref(self, t, add):
        r = self.refs.get(t)
        if r == 'func':
            if add:
                self.warns.append('pointer into function %s+0x%X: NULL on the host' % (t, add))
                return '0'
            return '(void*)&%s' % self.cname(t)
        if r == 'data':
            if add:
                return '(void*)((char*)&%s + 0x%X)' % (self.cname(t), self.host_off(t, add))
            return '(void*)&%s' % self.cname(t)
        return '0'

    def win32(self, t, add):
        """32-bit window address of a relocation target (needs self.place)"""
        if self.refs.get(t) == 'func':
            a = self.addr_of(t)
            if a is not None and add:
                # a pointer into a function's range: the splitter merged a tiny function
                # (`blr`, `li r3,N; blr`) into the one before it. The host gets a stand-in
                # with the same effect in the handle table (fe10_tiny_*).
                w = self.rd(a + add, 8)
                i0, i1 = struct.unpack('>II', w) if w and len(w) == 8 else (0, 0)
                if i0 == 0x4E800020:
                    self.tiny[a + add] = None
                    return '0x%08X' % (a + add)
                if (i0 & 0xFFFF0000) == 0x38600000 and i1 == 0x4E800020:
                    self.tiny[a + add] = struct.unpack('>h', struct.pack('>H', i0 & 0xFFFF))[0]
                    return '0x%08X' % (a + add)
            if a is None or add:
                self.warns.append('script: function %s+%d without Wii address: 0' % (t, add))
                return '0'
            return '0x%08X' % a
        if t in self.objs:
            return '0x%08X' % (self.place[t] + self.host_off(t, add))
        self.warns.append('script: data %s is a host global (no window address at build time): 0' % t)
        return '0'

    def decl_type(self, n):
        e = self.objs[n]
        k = e['kind']
        if k == 'script':
            return 'uint32_t', '[%d]' % (e['size'] // 4)
        if k == 'wii':
            return 'uint8_t', '[0x%X]' % max(e['size'], 1)
        if k in ('bss',):
            return 'uint8_t', '[0x%X]' % max(2 * e['size'], 16)
        if k in ('raw-dol', 'string', 'bytes'):
            return 'uint8_t', '[0x%X]' % max(e['size'], 1)
        if k == 'float':
            return 'float', '[%d]' % (e['size'] // 4)
        if k == 'u32':
            return 'uint32_t', '[%d]' % (e['size'] // 4)
        if k == 'u16':
            return 'uint16_t', '[%d]' % (e['size'] // 2)
        if k == 'double':
            return 'double', '[%d]' % (e['size'] // 8)
        if k == 'pointers':
            return 'void*', '[%d]' % e['nwords']
        if k == 'vtable':
            return 'void*', '[%d]' % (e['nwords'] - 2)
        if k in ('ptmf', 'vptmf'):
            return 'struct fe10_ptmf', ''
        return 'struct fe10_t_%s' % self.cname(n), ''

    def body(self, n):
        e = self.objs[n]
        k, sec, size = e['kind'], e['sec'], e['size']
        ty, dim = self.decl_type(n)
        # P3: the object itself is an absolute symbol in the game window; what is emitted
        # here is its initial content (template), copied there by fe10_host_init
        head = 'FE10_DATA %s fe10_img_%s%s' % (ty, self.cname(n), dim)
        if k == 'bss':
            return '/* %s: %s, Wii size 0x%X, host size x2, zero window memory */\n' % (n, sec, size)
        if k == 'raw-dol':
            return '/* %s: %s 0x%X bytes from main.dol (no relocation info) */\n%s = { %s };\n' % (
                n, sec, size, head, cbytes(e['blob']))
        if k in ('string', 'bytes'):
            return '/* %s: %s, 0x%X bytes, big-endian as on disc */\n%s = { %s };\n' % (n, sec, size, head, cbytes(e['blob']))
        if k == 'wii':
            blob = bytearray(e['blob'])
            # leading process script (fn_80081194(obj, parent)): native words, as kind script
            native = proc_script_prefix(blob, e['relocs'])
            for off in native:
                blob[off:off + 4] = blob[off:off + 4][::-1]
            for off, (t, add) in e['relocs'].items():
                if off in e.get('zero_relocs', ()):
                    continue      # read from main.dol at start (from_disc)
                v = int(self.win32(t, add), 0)
                blob[off:off + 4] = struct.pack('<I', v)
            note = ', leading process script: %d word(s) native-endian' % len(native) if native else ''
            return '/* %s: %s, Wii layout, big-endian bytes, %d pointer word(s) as native window addresses%s */\n%s = { %s };\n' % (
                n, sec, len(e['relocs']), note, head, cbytes(bytes(blob)))
        if k == 'script':
            vals = []
            for i in range(0, size, 4):
                if i in e['relocs'] and i in e.get('zero_relocs', ()):
                    vals.append('0')      # read from main.dol at start (from_disc)
                elif i in e['relocs']:
                    vals.append(self.win32(*e['relocs'][i]))
                else:
                    vals.append('0x%X' % struct.unpack('>I', bytes(e['blob'][i:i + 4]))[0])
            return '/* %s: %s process script, Wii layout, native words, pointers as window addresses */\n%s = { %s };\n' % (
                n, sec, head, ', '.join(vals))
        if k in ('u32', 'u16'):
            w, f = (4, '>I') if k == 'u32' else (2, '>H')
            vals = [struct.unpack(f, bytes(e['blob'][i:i + w]))[0] for i in range(0, size, w)]
            return '/* %s: %s, %s words (dtk data:%s), host byte order */\n%s = { %s };\n' % (
                n, sec, k, self.hint.get(n), head, ', '.join('0x%X' % v for v in vals))
        if k == 'float':
            vals = [struct.unpack('>f', e['blob'][i:i + 4])[0] for i in range(0, size, 4)]
            return '/* %s: %s, host byte order */\n%s = { %s };\n' % (n, sec, head, ', '.join(fmt_float(v, 'f') for v in vals))
        if k == 'double':
            vals = [struct.unpack('>d', e['blob'][i:i + 8])[0] for i in range(0, size, 8)]
            return '/* %s: %s, host byte order */\n%s = { %s };\n' % (n, sec, head, ', '.join(fmt_float(v, '') for v in vals))
        if k in ('pointers', 'vtable'):
            rel = e['relocs']
            slots = [self.ref(*rel[i * 4]) if i * 4 in rel else '0' for i in range(e['nwords'])]
            if k == 'vtable':
                return '/* %s: %s MWCC vtable, %d slots; host vptr points at slot 0 */\n%s = { %s };\n' % (
                    n, sec, e['nwords'] - 2, head, ', '.join(slots[2:]))
            return '/* %s: %s pointer table, %d slots widened to host pointers */\n%s = { %s };\n' % (
                n, sec, e['nwords'], head, ', '.join(slots))
        if k == 'vptmf':
            adj = e['delta'] if IS_X86 else 2 * e['delta']
            return ('/* %s: %s MWCC pointer to virtual member function {%d, 0x%X, 0x%X}: host form {thunk, %s} */\n'
                    '%s = { (void*)&%s, %d };\n' % (n, sec, e['delta'], e['voff'], e['vpo'],
                                                    'delta' if IS_X86 else '2*delta', head, self.vthunk(e), adj))
        if k == 'ptmf':
            adj = e['delta'] if IS_X86 else 2 * e['delta']
            return ('/* %s: %s MWCC pointer to member function {%d, -1, %s}: host form {function, %s} */\n'
                    '%s = { %s, %d };\n' % (n, sec, e['delta'], e['relocs'][8][0],
                                            'delta' if IS_X86 else '2*delta', head, self.ref(*e['relocs'][8]), adj))
        inits = [self.ref(*m[1]) if m[0] == 'p' else '{ %s }' % cbytes(m[1]) for m in e['members']]
        return ('/* %s: %s mixed object, Wii size 0x%X, %d pointer word(s) widened (Wii->host offsets: %s) */\n%s = { %s };\n'
                % (n, sec, size, sum(1 for m in e['members'] if m[0] == 'p'),
                   ' '.join('%X->%X' % (wo, ho) for wo, _l, ho in e['segs']), head, ', '.join(inits)))

    def host_size(self, n):
        e = self.objs[n]
        k = e['kind']
        if k == 'bss':
            return max(2 * e['size'], 16)
        if k in ('raw-dol', 'string', 'bytes', 'float', 'double', 'u32', 'u16', 'script', 'wii'):
            return max(e['size'], 1)
        if k == 'pointers':
            return 8 * e['nwords']
        if k == 'vtable':
            return 8 * (e['nwords'] - 2)
        if k in ('ptmf', 'vptmf'):
            return 16
        h = 0
        for m in e['members']:
            if m[0] == 'p':
                h = ((h + 7) & ~7) + 8
            else:
                h += len(m[1])
        return (h + 7) & ~7 if any(m[0] == 'p' for m in e['members']) else h

    def dol_pieces(self, n):
        """pieces of object n's host image that are main.dol bytes: [(host offset, Wii offset,
        length, swap width)] (swap 1: as on disc; 2/4/8: host byte order of that unit)"""
        e = self.objs[n]
        k, size, rel = e['kind'], e['size'], e.get('relocs') or {}
        if k in ('raw-dol', 'string', 'bytes'):
            return [(0, 0, size, 1)]
        if k in ('u32', 'float'):
            return [(0, 0, size, 4)]
        if k == 'u16':
            return [(0, 0, size, 2)]
        if k == 'double':
            return [(0, 0, size, 8)]
        if k == 'script':
            return [(i, i, 4, 4) for i in range(0, size - 3, 4)]
        if k == 'wii':
            native = set(proc_script_prefix(bytearray(e['blob']), rel))
            out, i = [], 0
            while i < size:
                if i in rel or i in native:
                    out.append((i, i, 4, 4))
                    i += 4
                else:
                    j = i
                    while j < size and j not in rel and j not in native:
                        j += 1
                    out.append((i, i, j - i, 1))
                    i = j
            return out
        if k == 'mixed':
            return [(ho, wo, ln, 1) for (wo, ln, ho), m in zip(e['segs'], e['members']) if m[0] == 'b']
        return []

    def from_disc(self, place):
        """data from disc (docs/port/RELEASE.md): every template byte that main.dol holds is
        zeroed here and read from the player's main.dol at start instead. Returns the copy ops
        (window address, Wii address, length, swap width), merged where contiguous; a byte is
        only taken when main.dol at the object's address really holds it (checked per unit)."""
        ops, kept = [], 0
        for n in sorted(self.objs, key=lambda n: place[n]):
            e = self.objs[n]
            a = self.addr_of(n)
            if a is None or e['kind'] == 'bss' or 'blob' not in e:
                continue
            blob = bytearray(e['blob'])
            rel = e.get('relocs') or {}
            zrel = set()
            for ho, wo, ln, w in self.dol_pieces(n):
                d = self.rd(a + wo, ln)
                if not d or len(d) != ln:
                    continue
                u = 0
                while u + w <= ln:
                    cur = blob[wo + u:wo + u + w]
                    if (wo + u) in rel and w == 4:
                        # pointer word emitted as its window address (script / wii kinds): the
                        # same value as on disc for objects at their Wii address and functions
                        cur = struct.pack('>I', int(self.win32(*rel[wo + u]), 0))
                    if cur == d[u:u + w]:
                        if (wo + u) in rel:
                            zrel.add(wo + u)
                        if any(cur):      # zero units stay zero in the template
                            win, wii = place[n] + ho + u, self.physical(a + wo + u)   # the address in this disc's main.dol
                            if ops and ops[-1][3] == w and ops[-1][0] + ops[-1][2] == win and ops[-1][1] + ops[-1][2] == wii:
                                ops[-1][2] += w
                            else:
                                ops.append([win, wii, w, w])
                            blob[wo + u:wo + u + w] = bytes(w)
                    else:
                        kept += w
                    u += w
            e['blob'] = blob
            e['zero_relocs'] = zrel
            if e['kind'] == 'mixed':
                e['members'] = [('b', bytes(blob[m[2]:m[2] + len(m[1])]), m[2]) if m[0] == 'b' else m
                                for m in e['members']]
        h = 0xcbf29ce484222325
        for win, wii, ln, w in ops:
            for c in self.rd_physical(wii, ln):
                h = ((h ^ c) * 0x100000001b3) & 0xFFFFFFFFFFFFFFFF
        self.dol_hash = h
        if kept:
            self.warns.append('data from disc: %d template byte(s) differ from main.dol and stay in the program' % kept)
        return [tuple(o) for o in ops]

    def vthunk(self, e):
        return 'fe10_vptmf_%X_%X' % (e['voff'], e['vpo'])

    def vthunks_asm(self):
        """thunks for the vptmf kind: this (x0 on arm64, rcx on Win64 x86-64, delta already
        applied by the caller); load the 32-bit vptr at this+vpo, slot (voff-8)/4 of the host
        vtable at fe10_win+vt, tail jump with every argument register untouched"""
        out = []
        for key in sorted({(e['voff'], e['vpo']) for e in self.objs.values() if e['kind'] == 'vptmf'}):
            off, vpo = key
            name = 'fe10_vptmf_%X_%X' % key
            slot_off = (off - 8) // 4 * 8
            if IS_X86:
                this_reg = 'rcx' if IS_WIN else 'rdi'   # Win64 / SysV first argument
                out.append(('__asm__(".text\\n.p2align 4\\n.globl %s\\n%s:\\n'
                            'movl %d(%%%%%s), %%%%eax\\n'
                            'addq fe10_win(%%%%rip), %%%%rax\\n'
                            'movq %d(%%%%rax), %%%%rax\\n'
                            'jmpq *%%%%rax\\n");\n'
                            % (name, name, vpo, this_reg, slot_off)).replace('%%', '%'))
            else:
                out.append('__asm__(".text\\n.p2align 2\\n.globl _%s\\n_%s:\\n'
                           'ldr w16, [x0, #%d]\\n'
                           'adrp x17, _fe10_win@GOTPAGE\\nldr x17, [x17, _fe10_win@GOTPAGEOFF]\\nldr x17, [x17]\\n'
                           'add x16, x17, x16\\nldr x16, [x16, #%d]\\nbr x16\\n");\n'
                           % (name, name, vpo, slot_off))
            out.append('extern void %s(void);\n' % name)
        return ''.join(out)

    def struct_def(self, n):
        e = self.objs[n]
        f = ['void* m%d;' % j if m[0] == 'p' else 'uint8_t m%d[%d];' % (j, len(m[1])) for j, m in enumerate(e['members'])]
        return 'struct fe10_t_%s { %s };\n' % (self.cname(n), ' '.join(f))

    def run(self, out_data, out_stubs, report):
        need = self.undefined - self.defined
        universe, skipped = set(), {'jumptable': 0, 'gap/anon': 0}
        for n, o in self.asm.items():
            if self.sec_of(n) not in DATA_SECS or self.is_func(n):
                continue
            a = self.addr_of(n)
            if a is None or not any(lo <= a < hi for lo, hi in self.ranges):
                continue
            if n.startswith('jumptable_'):
                skipped['jumptable'] += 1
                continue
            if n.startswith(('gap_', 'pad_', '@', '"@')) or not CIDENT.match(n):
                skipped['gap/anon'] += 1
                continue
            universe.add(n)
        in_c = sorted(universe & self.defined)
        # aliases: lbl_X unknown to asm/symbols.txt, known under another name at that address
        for n in sorted(need):
            m = re.match(r'^lbl_([0-9A-F]{8})$', n)
            if m and n not in self.asm and n not in self.syms and int(m.group(1), 16) in self.byaddr:
                al = self.byaddr[int(m.group(1), 16)]
                self.syms[n] = self.syms[al]
                if al in self.asm:
                    self.asm[n] = self.asm[al]
        self.queue = sorted(universe - self.defined) + sorted(n for n in need if self.is_data(n))
        for n in need:
            if not self.is_data(n) and n not in self.sysyms and n not in (
                    'fe10_ctors', 'fe10_ctor_names', '__dso_handle',
                    'fe10_stubs_text_begin', 'fe10_stubs_text_end',
                    'fe10_game_text_begin', 'fe10_game_text_end') \
                    and not re.match(r'^(_+(asan|ubsan|sanitizer)|section\$|segment\$|\.refptr\.)', n) \
                    and not (IS_LINUX and re.match(r'^(__start_|__stop_|__executable_start$|etext$|_etext$|__etext$|edata$|_edata$|end$|_end$|__bss_start$|__dso_handle$)', n)):
                # (sanitizer runtime; section$start$... symbols, and on Linux __start_/__stop_ and
                # __executable_start/etext, are made by the linker)
                self.stubs.add(n)
        while self.queue:
            n = self.queue.pop()
            if n in self.objs or n in self.defined:
                continue
            self.classify(n)
        # ctors (__init_cpp): .ctors from main.dol, game-range entries only
        ctors, ctors_lib = [], []
        if '_ctors' in self.syms:
            a = self.syms['_ctors'][1]
            while True:
                w = self.rd(a, 4)
                v = struct.unpack('>I', w)[0] if w else 0
                if v == 0:
                    break
                v = self.canonical(v)
                fn = self.faddr.get(v, 'fn_%08X' % v)
                (ctors if GAME_TEXT[0] <= v < GAME_TEXT[1] else ctors_lib).append(fn)
                a += 4
        for fn in ctors:
            self.want(fn)
        # P3 placement (docs/port/P3_BOOT.md 2): window address of every generated object.
        # Same size on host and Wii -> its Wii address; widened host form -> WIDE region.
        place, wide = {}, WIDE_BASE
        pools = wii_pools()
        pool_of = {}
        for n in self.objs:
            a = self.addr_of(n)
            for b, (ba, bsz) in pools.items():
                if a is not None and ba <= a < ba + bsz and n != b:
                    pool_of[n] = b
        for n in sorted(self.objs, key=lambda n: (self.addr_of(n) or 0, n)):
            e = self.objs[n]
            a = self.addr_of(n)
            if n in pool_of:
                continue
            if n in pools:
                # P3 round 3: pooled Wii-layout statics (wii_pools.txt): one block with the Wii
                # offsets of its members, so views of the whole pool see the members
                wide = (wide + 15) & ~15
                place[n] = wide
                wide += max(pools[n][1], self.host_size(n)) + 16
                continue
            if e['kind'] in SAME_SIZE_KINDS and a is not None and 0x80004000 <= a < 0x81800000:
                place[n] = a
            else:
                ty, dim = self.decl_type(n)
                hsize = self.host_size(n)
                wide = (wide + 15) & ~15
                place[n] = wide
                wide += max(hsize + 8, 16)
        for n, b in pool_of.items():
            if b in place:
                place[n] = place[b] + (self.addr_of(n) - pools[b][0])
            else:
                raise SystemExit('gen_data: pool base %s of %s is not generated' % (b, n))
        if wide > WIDE_END:
            raise SystemExit('gen_data: widened statics overflow the region')
        self.place = place
        # release: the game's bytes are read from the player's main.dol at start
        # (docs/port/RELEASE.md); FE10_DATA_EMBED=1 keeps them in the templates
        self.place = place
        self.dol_hash = 0
        self.dol_ops = [] if DATA_EMBED else self.from_disc(place)
        bodies = [self.body(n) for n in sorted(self.objs)]
        self.place = place
        with open(out_data, 'w') as f:
            f.write('/* GENERATED by tools/port/gen_data.py (host mode) from the dtk asm split and main.dol. '
                    'Do not commit. */\n#include <stdint.h>\n#define FE10_DATA __attribute__((aligned(16)))\n')
            f.write('struct fe10_ptmf { void* fn; intptr_t adj; };\n')
            f.write(self.vthunks_asm())
            for n in sorted(self.objs):
                if self.objs[n]['kind'] == 'mixed':
                    f.write(self.struct_def(n))
            for t in sorted(set(self.refs) | set(self.objs)):
                c = self.cname(t)
                if t in self.objs:
                    ty, dim = self.decl_type(t)
                    f.write('extern %s %s%s%s;\n' % (ty, c, dim, self.asm_label(t)))
                elif self.refs[t] == 'func':
                    f.write('extern void %s(void)%s;\n' % (c, self.asm_label(t)))
                else:
                    f.write('extern uint8_t %s[]%s;\n' % (c, self.asm_label(t)))
            f.write('\n' + '\n'.join(bodies))
            f.write('\n/* window addresses (absolute symbols, FE10_WIN_BASE 0x%X + address) */\n' % WIN_BASE)
            for n in sorted(self.objs):
                f.write('__asm__(".globl \\"%s%s\\"\\n\\"%s%s\\" = 0x%X\\n");\n' % (SYM_PFX, n, SYM_PFX, n, WIN_BASE + place[n]))
            f.write('\n/* templates to copy into the window (fe10_host_init, = __init_data) */\n'
                    'struct fe10_win_image { unsigned addr, size; const void* src; };\n'
                    'const struct fe10_win_image fe10_win_images[] = {\n')
            for n in sorted(self.objs):
                if self.objs[n]['kind'] != 'bss':
                    f.write('  { 0x%08X, sizeof(fe10_img_%s), &fe10_img_%s },\n' % (place[n], self.cname(n), self.cname(n)))
            f.write('  { 0, 0, 0 } };\n')
            # data from disc: copy ops main.dol -> window, applied by fe10_data_from_disc
            # (os_min.cpp) right after the templates; hash = FNV-1a 64 of the bytes they read
            f.write('struct fe10_dol_op { unsigned win, wii, len, swap; };\n'
                    'const struct fe10_dol_op fe10_dol_ops[] = {\n')
            for op in self.dol_ops:
                f.write('  { 0x%08X, 0x%08X, 0x%X, %d },\n' % op)
            f.write('  { 0, 0, 0, 0 } };\nconst unsigned fe10_dol_nops = %d;\n' % len(self.dol_ops))
            f.write('const unsigned long long fe10_dol_ops_hash = 0x%016XULL;\n' % self.dol_hash)
            # P4: Wii data address -> window placement (pooled base+offset accesses that cross
            # into the next object: fe10_pool, port/rvl-extra/os_min.cpp)
            rows = []
            for n in self.objs:
                a = self.addr_of(n)
                if a is not None:
                    rows.append((a, place[n], self.objs[n]['size']))
            rows.sort()
            f.write('struct fe10_data_ent { unsigned wii, win, size; };\n'
                    'const struct fe10_data_ent fe10_data_table[] = {\n')
            for a, w, sz in rows:
                f.write('  { 0x%08X, 0x%08X, 0x%X },\n' % (a, w, sz))
            f.write('};\nconst unsigned fe10_data_count = %d;\n' % len(rows))
            # handle table: Wii function address <-> host function (sorted by Wii address)
            fns = {}
            for nm, v in self.syms.items():
                if v[2] == 'function' and 0x80004000 <= v[1] < 0x80400000 and \
                        (nm in self.defined or nm in self.stubs) and CIDENT.match(nm):
                    fns.setdefault(v[1], nm)
            for nm in self.defined | self.stubs:
                m = re.match(r'^fn_([0-9A-F]{8})$', nm)
                if m and 0x80004000 <= int(m.group(1), 16) < 0x80400000:
                    fns.setdefault(int(m.group(1), 16), nm)
            for a_, v in sorted(self.tiny.items()):
                nm = 'fe10_tiny_%08X' % a_
                f.write('int %s(void) { return %d; }  /* Wii 0x%08X: %s */\n' % (
                    nm, v or 0, a_, 'blr' if v is None else 'li r3,%d; blr' % v))
                fns.setdefault(a_, nm)
            for a_, nm in sorted(fns.items()):
                if nm not in self.refs and nm not in self.objs and not nm.startswith('fe10_tiny_'):
                    f.write('extern void %s(void);\n' % nm)
            f.write('struct fe10_fn_ent { unsigned wii; void* fn; };\n'
                    'const struct fe10_fn_ent fe10_fn_table[] = {\n')
            for a_, nm in sorted(fns.items()):
                f.write('  { 0x%08X, (void*)&%s },\n' % (a_, nm))
            f.write('};\nconst unsigned fe10_fn_count = %d;\n' % len(fns))
            f.write('\n/* .ctors entries of the game range in DOL order (the host main runs them as __init_cpp) */\n')
            f.write('void (*const fe10_ctors[])(void) = { %s };\n' % ', '.join([self.cname(c) for c in ctors] + ['0']))
            f.write('const char* const fe10_ctor_names[] = { %s };\n' % ', '.join(['"%s"' % c for c in ctors] + ['0']))
        self.stubs -= self.defined
        self.stubs -= {'fe10_data_table', 'fe10_data_count', 'fe10_dol_ops', 'fe10_dol_nops',
                       'fe10_dol_ops_hash'}   # emitted into host_data.c above
        # SDK memory-mapped globals (OS low memory, hardware registers; common symbols in the
        # SDK objects compiled for the host): absolute symbols at their window address
        self.mmio = {}
        for path in glob.glob(os.path.join(ROOT, 'lib', 'ogws', 'include', 'revolution', '**', '*.h'), recursive=True):
            txt = open(path, errors='replace').read()
            for m in re.finditer(r'OS_DEF_GLOBAL_(?:VAR|ARR)\(\s*[^,]+,\s*(\w+)\s*,(?:[^,()]*,)?\s*(0x[0-9A-Fa-f]+)\s*\)', txt):
                self.mmio['OS_' + m.group(1)] = int(m.group(2), 16)
            for m in re.finditer(r'DECL_HW_REGS\((\w+)\)\s*DECL_ADDRESS\((0x[0-9A-Fa-f]+)\)', txt):
                self.mmio[m.group(1) + '_HW_REGS'] = int(m.group(2), 16)
        mm = sorted(n for n in self.stubs if n in self.mmio)
        self.stubs -= set(mm)
        with open(out_data, 'a') as f:
            f.write('\n/* SDK memory-mapped globals: absolute window addresses */\n')
            for n in mm:
                f.write('__asm__(".globl \\"%s%s\\"\\n\\"%s%s\\" = 0x%X\\n");\n' % (SYM_PFX, n, SYM_PFX, n, WIN_BASE + self.mmio[n]))
        def fwd_asm(name, target):
            if IS_X86:
                return '__asm__(".text\\n.globl %s\\n.p2align 4\\n%s:\\n\\tjmp %s\\n");  /* %s */\n' % (name, name, target, target)
            return '__asm__(".text\\n.globl _%s\\n.p2align 2\\n_%s:\\n\\tb _%s\\n");  /* %s */\n' % (name, name, target, target)

        self.forwards = {}
        with open(out_stubs, 'w') as f:
            f.write('/* GENERATED by tools/port/gen_data.py (host mode): stubs for unresolved symbols. Do not commit. */\n'
                    'void fe10_stub_called(const char* name);\nvoid fe10_stub_inert(const char* name);\n'
                    'void fe10_stubs_text_begin(void) {}\n')
            self.inert = set()
            self.forwards = {}
            for n in sorted(self.stubs):
                ln = self.libname.get(n)
                if ln and ('fe10_' + ln) in self.defined and CIDENT.match(n) and CIDENT.match(ln):
                    # P4: host shim with the Wii ABI (port/rvl-extra/gx_aurora.cpp: GX objects whose
                    # host size differs, GXSetArray, VIFlush) wins over the SDK-named host function
                    self.forwards[n] = 'fe10_' + ln
                    f.write(fwd_asm(n, 'fe10_' + ln))
                    continue
                if ln and ln.startswith('PS') and ln not in self.defined and ('C_' + ln[2:]) in self.defined \
                        and CIDENT.match(n):
                    # P4: paired-single MTX/VEC/QUAT functions -> Aurora's C versions (same ABI)
                    self.forwards[n] = 'C_' + ln[2:]
                    f.write(fwd_asm(n, 'C_' + ln[2:]))
                    continue
                if ln and ln in self.defined and CIDENT.match(n) and CIDENT.match(ln):
                    # SDK function called by its address name, implemented on the host under
                    # its SDK name (port/rvl-extra, lib/ sources compiled for the host)
                    self.forwards[n] = ln
                    f.write(fwd_asm(n, ln))
                    continue
                if ln and ln in self.sysyms and 'MSL' in self.libsrc.get(n, '') and CIDENT.match(n):
                    # MSL function called by its address name: forward to the host C library
                    self.forwards[n] = ln
                    f.write(fwd_asm(n, ln))
                    continue
                label = ('%s (%s)' % (n, ln) if ln else n).replace('\\', '\\\\').replace('"', '\\"')
                src = self.libsrc.get(n, self.libsrc.get(ln, '')) if ln else self.libsrc.get(n, '')
                inert = INERT_RE.search(src or '') is not None
                if inert:
                    self.inert.add(n)
                if inert:
                    # P4: log once, then return at once (a thread spinning on an inert stub stays
                    # in this object, where the OS layer may preempt it: fe10_stubs_text_*)
                    f.write('unsigned long %s(void)%s;\nunsigned long %s(void) { static int s; if (!s) { s = 1; '
                            'fe10_stub_inert("%s"); } return 0; }\n'
                            % (self.cname(n), self.asm_label(n), self.cname(n), label))
                else:
                    f.write('unsigned long %s(void)%s;\nunsigned long %s(void) { %s("%s"); return 0; }\n'
                            % (self.cname(n), self.asm_label(n), self.cname(n), 'fe10_stub_called', label))
        with open(out_stubs, 'a') as f:
            f.write('void fe10_stubs_text_end(void) {}\n')
        kinds, gkinds = {}, {}
        for n, e in self.objs.items():
            kinds[e['kind']] = kinds.get(e['kind'], 0) + 1
            if n in universe:
                gkinds[e['kind']] = gkinds.get(e['kind'], 0) + 1
        with open(report, 'w') as f:
            f.write('universe (named game data objects): %d; defined in C: %d; skipped: %s\n'
                    % (len(universe), len(in_c), skipped))
            f.write('generated: %d %s\n' % (len(self.objs), sorted(kinds.items())))
            f.write('generated, game range: %d %s\n' % (sum(gkinds.values()), sorted(gkinds.items())))
            f.write('ctors: %d game, %d library skipped (%s)\n' % (len(ctors), len(ctors_lib), ' '.join(ctors_lib)))
            f.write('stubs: %d (of which %d forwards to host implementations, %d inert)\n'
                    % (len(self.stubs), len(self.forwards), len(self.inert)))
            for w in sorted(set(self.warns)):
                f.write('warning: %s\n' % w)
            for n in sorted(self.objs):
                f.write('data %s %s %s\n' % (self.objs[n]['kind'], n, 'game' if n in universe else 'other'))
            for n in in_c:
                f.write('data c %s game\n' % n)
            for n in sorted(self.stubs):
                ln = self.libname.get(n, '-')
                f.write('%s %s %s %s\n' % ('forward' if n in self.forwards else 'inert' if n in self.inert else 'stub', n, ln,
                                          self.libsrc.get(n, self.libsrc.get(ln, '-'))))
        return {'universe': universe, 'in_c': in_c, 'kinds': kinds, 'gkinds': gkinds, 'stubs': self.stubs,
                'forwards': self.forwards,
                'ctors': ctors, 'ctors_lib': ctors_lib, 'warns': self.warns}


if __name__ == '__main__':
    main()
