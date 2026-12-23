#!/usr/bin/env python3
"""Checks a release package for bytes of main.dol (docs/port/RELEASE.md; from fe9-port).

    python3 -I tools/port/check_release.py [--dol orig/RFEE01/sys/main.dol] PATH...

PATH: files or folders (an .app bundle, the AppImage's AppDir, an unpacked zip). Every
32-byte run of main.dol's data sections (as on disc, and in 2-, 4- and 8-byte host order) that
has at least 8 different byte values is looked for at every offset of every file. Runs made
only of text (ASCII or Shift-JIS) are counted apart: the decompiled C has the game's string
literals (file names, debug messages) in its source, as every decompilation does; so are
counting sequences (0, 1, 2, ...), and runs listed in tools/port/release_allow.txt (SHA-1 of
the run: standard tables of the libraries the port links, see LIB_TABLES; regenerate with
--make-allowlist BINARY on a build with symbols; a Windows .exe with --map, its lld-link /MAP
file). Files matched by --third-party (unmodified
libraries from Homebrew / python-build-standalone / PyPI wheels, which hold the same standard
tables, e.g. powers of two or days-per-month, as the GameCube SDK) are reported, not failed.
Exit code 1 when any other run is found.
"""
import argparse, bisect, hashlib, os, re, struct, subprocess, sys

RUN = 32
HERE = os.path.dirname(os.path.abspath(__file__))
ALLOW = os.path.join(HERE, 'release_allow.txt')

# Library tables that equal 32-byte runs of main.dol without being game data: the same
# standard tables in the GameCube SDK / MSL and in the libraries the port links, or SDK
# constants that the decompiled C spells out. --make-allowlist lists every main.dol run inside
# these symbols of a build (C++ names as nm prints them; a regex each).
LIB_TABLES = [
    (r'absl.*ascii_internal.*(kToLower|kToUpper|kPropertyBits)', 'Abseil ASCII case/class tables (= MSL ctype tables)'),
    (r'absl.*CallOnceImpl.*trans', 'Abseil call-once state table'),
    (r'kZigzag|kNaturalOrder', 'JPEG zigzag order (= THP __THPJpegNaturalOrder)'),
    (r'GX2HWFiltConv|GXTex(Mode|Image)[0-9]Ids|GXSetTevOrder.*c2r|xf_texgen.*rowToSrc|STypeForImpl|kDefaultOptions', 'GX register ids / Aurora+Dawn small tables'),
    (r'snd.*(kAttack|kFilterSize|kDbSquare|sinIdx)', 'NW4R sound / AXFX tables that the sound code spells out (lib/ogws, rvl-extra/snd_*.cpp)'),
    (r'_ZL\d+(sPad|sTexMtx|kDef|sX|k2|sProg|sTev|sTexCoord|sTexMap)$', 'small tables that the decompiled C spells out (src/game)'),
    # Windows (clang-cl, MSVC names from the lld-link map): the same tables, and the float /
    # double literals of the compiled code (COMDAT constants __real@<bits>, one per literal; the
    # decompiled functions use the game's constants, so a few lie back to back in the game's
    # order). Game data tables are never such constants: they come from main.dol at start.
    (r'(kAttack|kFilterSize|kDbSquare|sinIdx)@.*snd@@', 'NW4R sound / AXFX tables that the sound code spells out (lib/ogws, rvl-extra/snd_*.cpp)'),
    (r'^\?(sPad|sTexMtx|kDef|sX|k2|sProg|sTev|sTexCoord|sTexMap)@', 'small tables that the decompiled C spells out (src/game)'),
    (r'^__real@([0-9a-f]{8}|[0-9a-f]{16})$', 'float/double literals of the compiled code (MSVC constant pool)'),
]


def sections(dol):
    offs = struct.unpack('>18I', dol[0:72])
    sizes = struct.unpack('>18I', dol[144:216])
    for i in range(7, 18):          # data sections
        if offs[i] and sizes[i]:
            yield dol[offs[i]:offs[i] + sizes[i]]


def swap(b, w):
    return b''.join(bytes(reversed(b[i:i + w])) for i in range(0, len(b), w))


def printable(b):
    """string literal text: NUL-separated pieces of ASCII or Shift-JIS (the game's Japanese
    debug messages, which the decompiled C holds as literals too)"""
    if all(32 <= x < 127 or x in (0, 9, 10, 13) for x in b):
        return True
    pieces = b.split(b'\0')
    for k, p in enumerate(pieces):
        # a cut multibyte character may begin or end the run
        for cut in ((0, 0), (1, 0), (0, 1), (1, 1)) if k in (0, len(pieces) - 1) else ((0, 0),):
            q = p[cut[0] if k == 0 else 0:len(p) - (cut[1] if k == len(pieces) - 1 else 0)]
            try:
                t = q.decode('cp932')
            except UnicodeDecodeError:
                continue
            if all(c in '\t\n\r' or ord(c) >= 32 for c in t):
                break
        else:
            return False
    return True


def trivial(b):
    """a counting sequence (0, 1, 2, ... or any fixed step) in 1-, 2- or 4-byte units of either
    byte order: index tables that any program has"""
    for w in (1, 2, 4):
        for e in ('>', '<'):
            v = struct.unpack(e + {1: 'B', 2: 'H', 4: 'I'}[w] * (len(b) // w), b)
            d = v[1] - v[0]
            if all(v[i + 1] - v[i] == d for i in range(len(v) - 1)):
                return True
    return False


def load_allow():
    allow = {}
    if os.path.exists(ALLOW):
        for l in open(ALLOW):
            l = l.split('#', 1)[0].split(None, 1)
            if l:
                allow[l[0]] = l[1].strip() if len(l) > 1 else ''
    return allow


def pe_sections(b):
    """(VA, size, file offset) of the sections of a PE file (Windows .exe / .dll)"""
    pe = struct.unpack_from('<I', b, 0x3C)[0]
    if b[pe:pe + 4] != b'PE\0\0':
        raise SystemExit('not a PE file')
    nsec, optsz = struct.unpack_from('<H', b, pe + 6)[0], struct.unpack_from('<H', b, pe + 20)[0]
    opt = pe + 24
    base = struct.unpack_from('<Q', b, opt + 24)[0] if struct.unpack_from('<H', b, opt)[0] == 0x20B \
        else struct.unpack_from('<I', b, opt + 28)[0]
    segs = []
    for k in range(nsec):
        h = opt + optsz + 40 * k
        vsize, rva, rawsize, rawoff = struct.unpack_from('<IIII', b, h + 8)
        segs.append((base + rva, min(vsize, rawsize), rawoff))
    return segs


def map_symbols(path):
    """(VA, name) of a link.exe-style map file (lld-link / link.exe /MAP): the 'Publics by
    Value' and 'Static symbols' lines, '0002:00001234  name  0000000140123234 f  lib:obj'"""
    syms = []
    for l in open(path, errors='replace'):
        m = re.match(r'\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8,16})\b', l)
        if m:
            syms.append((int(m.group(2), 16), m.group(1)))
    return sorted(set(syms))


def make_allowlist(binp, runs, mapfile=None):
    """every main.dol run inside the LIB_TABLES symbols of a build: Mach-O / ELF with symbols
    (nm), or a PE with the linker's map file (--map). A run is listed only when all its 32 bytes
    lie in LIB_TABLES symbols (one, or several back to back, e.g. a constant pool), so a run
    that reaches into any other object is never allowed."""
    b = open(binp, 'rb').read()
    segs = []
    if b[:2] == b'MZ':
        if not mapfile:
            raise SystemExit('a PE file has no symbol table: give its linker map with --map (lld-link /MAP)')
        segs, syms = pe_sections(b), map_symbols(mapfile)
    else:
        if sys.platform == 'darwin':
            out = subprocess.run(['otool', '-l', binp], capture_output=True, text=True).stdout
            for m in re.finditer(r'sectname \S+\n\s+segname \S+\n\s+addr (0x[0-9a-f]+)\n\s+size (0x[0-9a-f]+)\n\s+offset (\d+)', out):
                segs.append((int(m.group(1), 16), int(m.group(2), 16), int(m.group(3))))
        else:
            out = subprocess.run(['readelf', '-SW', binp], capture_output=True, text=True).stdout
            for m in re.finditer(r'\]\s+\S+\s+\S+\s+([0-9a-f]{8,})\s+([0-9a-f]+)\s+([0-9a-f]+)', out):
                segs.append((int(m.group(1), 16), int(m.group(3), 16), int(m.group(2), 16)))
        syms = []
        for l in subprocess.run(['nm', '-n', binp], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) == 3:
                syms.append((int(p[0], 16), p[2]))
    # file ranges of the LIB_TABLES symbols (a symbol ends where the next begins), merged
    spans = []
    for k, (va, name) in enumerate(syms):
        what = next((d for rx, d in LIB_TABLES if re.search(rx, name)), None)
        if not what or k + 1 >= len(syms):
            continue
        end = syms[k + 1][0]
        for sva, ssz, soff in segs:
            if sva <= va < sva + ssz:
                spans.append([soff + va - sva, soff + min(end, sva + ssz) - sva, '%s (%s)' % (what, name)])
    spans.sort()
    merged = []
    for lo, hi, what in spans:
        if merged and lo <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], hi)
            merged[-1][3].append((lo, what))
        else:
            merged.append([lo, hi, what, [(lo, what)]])
    found = {}
    for lo, hi, _w, parts in merged:
        starts = [x for x, _ in parts]
        for i in range(lo, hi - RUN + 1):
            r = b[i:i + RUN]
            if r in runs and not printable(r) and not trivial(r):
                found.setdefault(hashlib.sha1(r).hexdigest(), parts[max(bisect.bisect_right(starts, i) - 1, 0)][1])
    return found


# objects of the data generator: what they hold is (residual) game data, never allowed by --objs
OBJ_EXCLUDE = re.compile(r'(^|[\\/])hostgen[\\/](?!sel[\\/])|host_data|dol_data', re.I)


def coff_rdata(path):
    """the raw bytes of every read-only data section (.rdata, .rdata$<name> except the
    .refptr / .rdata$zzz pointer stubs) of a COFF object (regular or /bigobj), or []"""
    b = open(path, 'rb').read()
    if len(b) < 20:
        return []
    if b[:4] == b'\0\0\xff\xff' and len(b) >= 56:      # ANON_OBJECT_HEADER_BIGOBJ
        nsec, symptr, nsym = struct.unpack_from('<III', b, 44)
        shdr, symsz = 56, 20
    else:
        nsec, _t, symptr, nsym, optsz = struct.unpack_from('<HIIIH', b, 2)
        shdr, symsz = 20 + optsz, 18
    strtab = symptr + nsym * symsz
    out = []
    for k in range(nsec):
        h = shdr + 40 * k
        if h + 40 > len(b):
            return []
        name = b[h:h + 8].rstrip(b'\0')
        if name.startswith(b'/') and name[1:].isdigit():
            o = strtab + int(name[1:])
            name = b[o:b.find(b'\0', o)]
        name = name.decode('latin-1')
        size, ptr = struct.unpack_from('<II', b, h + 16)
        if (name == '.rdata' or name.startswith('.rdata$')) and '.refptr.' not in name and ptr and size:
            out.append(b[ptr:ptr + size])
    return out


def make_allowlist_objs(binp, runs, objdir):
    """Windows (llvm-mingw): the compiler puts each object's literal pool (float / double / int
    constants of the compiled code) into that object's plain .rdata without symbols, so
    LIB_TABLES cannot name it. Here a main.dol run of the binary is listed when it lies, all 32
    bytes, inside the .rdata of a compiled object of the build (src/game, the port's runtime or
    a library) and in no object of the data generator (hostgen host_data: residual game data)."""
    b = open(binp, 'rb').read()
    cand = {}
    for i in range(len(b) - RUN + 1):
        r = b[i:i + RUN]
        if r in runs and not printable(r) and not trivial(r):
            cand.setdefault(r, i)
    where = {}
    secs = []
    for d, _ds, fs in os.walk(objdir):
        for f in fs:
            if not f.endswith(('.obj', '.o')):
                continue
            p = os.path.join(d, f)
            rel = os.path.relpath(p, objdir)
            for sec in coff_rdata(p):
                secs.append((rel, sec))
                for r in cand:
                    if r in sec:
                        where.setdefault(r, []).append(rel)
    # a run across two objects' .rdata laid back to back by the linker: its head is the end of
    # one object's .rdata (then up to 15 zero bytes of alignment), its tail the start of another's
    allowed = load_allow()
    for r in cand:
        if r in where or hashlib.sha1(r).hexdigest() in allowed:
            continue
        for k in range(1, RUN):
            head, tail = r[:k], r[k:]
            t = [o for o, s in secs if s.startswith(tail) and not OBJ_EXCLUDE.search(o)]
            if not t:
                continue
            if head == b'\0' * k and k < 16:
                where[r] = t        # alignment padding, then the start of an object's .rdata
                break
            a = [o for o, s in secs if not OBJ_EXCLUDE.search(o) and
                 any(s.endswith(head[:k - z]) and head[k - z:] == b'\0' * z for z in range(0, min(16, k)))]
            if a:   # name the side that holds most of the run first; a short piece matches many objects
                a, t = (a if len(a) <= 3 else []), (t if len(t) <= 3 else [])
                where[r] = (a + t if k >= RUN - k else t + a) or ['(short pieces of several objects)']
                break
    found = {}
    for r, objs in where.items():
        if any(OBJ_EXCLUDE.search(o) for o in objs):
            continue
        src = list(dict.fromkeys(re.sub(r'^.*?[\\/](src|rvl-extra|lib|_deps|deps|aurora)[\\/]', r'\1/', o).replace('\\', '/') for o in objs))
        found[hashlib.sha1(r).hexdigest()] = 'compiled constants in .rdata (Windows): %s%s' % (
            ', '.join(src[:3]), ' +%d' % (len(src) - 3) if len(src) > 3 else '')
    return found


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--dol', default='orig/RFEE01/sys/main.dol')
    ap.add_argument('--make-allowlist', metavar='BINARY',
                    help='print allowlist lines for the library tables (LIB_TABLES) of a build with symbols')
    ap.add_argument('--map', metavar='MAPFILE',
                    help='with --make-allowlist on a Windows .exe: its linker map (lld-link /MAP)')
    ap.add_argument('--objs', metavar='BUILDDIR',
                    help='with --make-allowlist on a Windows (llvm-mingw) .exe: list the runs that lie in the '
                         '.rdata of a compiled object under BUILDDIR (literal pools have no symbols there)')
    ap.add_argument('--third-party', action='append', default=[], metavar='REGEX',
                    help='files whose path matches are unmodified third-party libraries (Homebrew '
                         'dylibs, the bundled Python and its wheels): their runs are listed, not failed')
    ap.add_argument('paths', nargs='*')
    a = ap.parse_args()
    dol = open(a.dol, 'rb').read()
    runs = set()
    for sec in sections(dol):
        for i in range(0, len(sec) - RUN + 1, 4):
            r = sec[i:i + RUN]
            if len(set(r)) < 8:
                continue
            runs.add(r)
            for w in (2, 4, 8):
                runs.add(swap(r, w))
    print('main.dol: %d distinct 32-byte runs to look for' % len(runs), file=sys.stderr if a.make_allowlist else sys.stdout)
    if a.make_allowlist:
        found = make_allowlist(a.make_allowlist, runs, a.map) if (a.map or not a.objs) else {}
        if a.objs:
            for h, what in make_allowlist_objs(a.make_allowlist, runs, a.objs).items():
                found.setdefault(h, what)
        for h, what in sorted(found.items(), key=lambda x: (x[1], x[0])):
            print('%s  %s' % (h, what))
        return 0
    allow = load_allow()
    files = []
    for p in a.paths:
        if os.path.isdir(p):
            for d, _ds, fs in os.walk(p):
                files += [os.path.join(d, f) for f in fs if not os.path.islink(os.path.join(d, f))]
        else:
            files.append(p)
    bad = third = 0
    for f in sorted(files):
        b = open(f, 'rb').read()
        text, triv, lib, binr, where = 0, 0, 0, 0, []
        i, n = 0, len(b) - RUN + 1
        while i < n:
            r = b[i:i + RUN]
            if r in runs:
                if printable(r):
                    text += 1
                elif trivial(r):
                    triv += 1
                elif hashlib.sha1(r).hexdigest() in allow:
                    lib += 1        # overlapping runs after it are checked one by one
                    i += 1
                    continue
                else:
                    binr += 1
                    if len(where) < 8:
                        where.append('0x%X' % i)
                i += RUN
            else:
                i += 1
        if text or triv or lib or binr:
            print('%s: %d binary run(s)%s, %d text run(s), %d counting-sequence run(s), %d library-table run(s)'
                  % (f, binr, (' at ' + ' '.join(where)) if where else '', text, triv, lib))
        if binr and any(re.search(rx, f) for rx in a.third_party):
            print('  (third-party library, not built from this repository: not failing)')
            third += binr
        else:
            bad += binr
    print('checked %d file(s): %s%s' % (len(files), 'binary data of main.dol found' if bad else 'no binary data of main.dol',
                                       ' (%d run(s) in third-party libraries)' % third if third else ''))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
