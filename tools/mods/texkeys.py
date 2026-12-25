#!/usr/bin/env python3
"""Texture replacement keys for every TPL image on the disc.

The port replaces textures through Aurora's texture replacement (deps/aurora
lib/gfx/texture_replacement.cpp). Aurora looks a texture up by a key built from the
GX texture object when the game binds it:

    tex1_{w}x{h}_{texhash:016x}_{fmt}.png               (direct formats)
    tex1_{w}x{h}_{texhash:016x}_{tluthash:016x}_{fmt}.png  (CI4/CI8/CI14X2)

texhash  = XXH64(seed 0) over the base level's GX-encoded bytes (block-padded size)
tluthash = XXH64(seed 0) over the palette entries the base level actually uses
           (entries min..max index, 2 bytes each, big-endian as on disc)

This is the same naming scheme Dolphin uses for its texture packs.

Because the game hands GX the texture bytes exactly as they sit in the TPL file, the
key can be computed offline. This script writes a table

    source<TAB>index<TAB>w<TAB>h<TAB>fmt<TAB>key

source = path below files/ (packs as "path:entry"); the png name that extract_textures.py
writes (path with "/" and ":" -> "_", extension dropped, "_<index>.png") is in column 7.
Files that differ only in their extension (window/butai.cms and window/butai.tpl) keep the
extension ("window_butai.cms_4.png"), or their upscaled images would overwrite each other.

Usage: texkeys.py [--files DIR] OUT.tsv [prefix ...]
Needs the `xxhash` Python package (pip, BSD-2), else a C compiler (builds a tiny XXH64 helper
from Aurora's vendored xxhash.h).
"""
import ctypes
import os
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
from tpl import TPL, FORMATS, image_size, _iter_tpls  # noqa: E402
from lz10 import load  # noqa: E402

CI = {0x8: "CI4", 0x9: "CI8", 0xA: "CI14X2"}


def _xxh_lib():
    # a release package (docs/port/RELEASE.md): the helper is prebuilt next to this script
    for name in ("libxxh64.dylib", "libxxh64.so", "xxh64.dll"):
        if os.path.exists(os.path.join(HERE, name)):
            out = os.path.join(HERE, name)
            lib = ctypes.CDLL(out)
            lib.fe10_xxh64.restype = ctypes.c_ulonglong
            lib.fe10_xxh64.argtypes = [ctypes.c_char_p, ctypes.c_size_t]
            return lib
    out = os.path.join(ROOT, "build", "mods", "libxxh64.dylib")
    if not os.path.exists(out):
        cands = [os.environ.get("FE10_XXHASH_DIR", ""),
                 os.path.join(ROOT, "build", "port-gfx", "_deps", "xxhash-src"),
                 os.path.join(ROOT, "deps", "aurora", "build", "_deps", "xxhash-src")]
        cache = os.path.join(ROOT, "build", "port-gfx", "CMakeCache.txt")
        if os.path.exists(cache):   # where CMake's FetchContent put it (also with source overrides)
            for line in open(cache, errors="replace"):
                if line.lower().startswith("xxhash_source_dir:"):
                    d = line.split("=", 1)[1].strip()
                    cands += [d, os.path.dirname(d)]
        inc = next((c for c in cands if c and os.path.exists(os.path.join(c, "xxhash.h"))), None)
        if inc is None:
            sys.exit("xxhash.h not found (configure the Aurora build first)")
        os.makedirs(os.path.dirname(out), exist_ok=True)
        src = os.path.join(os.path.dirname(out), "xxh64.c")
        with open(src, "w") as f:
            f.write('#define XXH_INLINE_ALL\n#include "xxhash.h"\n'
                    "unsigned long long fe10_xxh64(const void* p, size_t n) { return XXH64(p, n, 0); }\n")
        subprocess.check_call(["cc", "-O2", "-shared", "-I", inc, "-o", out, src])
    lib = ctypes.CDLL(out)
    lib.fe10_xxh64.restype = ctypes.c_ulonglong
    lib.fe10_xxh64.argtypes = [ctypes.c_char_p, ctypes.c_size_t]
    return lib


_lib = None
try:
    import xxhash as _xxhash   # pip install xxhash: same XXH64 (seed 0), no compiler needed (Windows)
except ImportError:
    _xxhash = None


def xxh64(b):
    global _lib
    if _xxhash is not None:
        return _xxhash.xxh64_intdigest(bytes(b))
    if _lib is None:
        _lib = _xxh_lib()
    return _lib.fe10_xxh64(bytes(b), len(b))


def tlut_range(fmt, data):
    if fmt == 0x8:
        idx = set()
        for b in set(data):
            idx.add(b & 15)
            idx.add(b >> 4)
    elif fmt == 0x9:
        idx = set(data)
    else:
        idx = {struct.unpack_from(">H", data, i)[0] & 0x3FFF for i in range(0, len(data) - 1, 2)}
    return min(idx), max(idx)


def image_key(raw, img, poff_count):
    fmt, w, h = img.format, img.width, img.height
    size = image_size(fmt, w, h)
    data = raw[img.data_off:img.data_off + size]
    th = xxh64(data)
    if fmt in CI:
        cnt, pdata = poff_count
        lo, hi = tlut_range(fmt, data)
        if hi >= cnt:
            hi = cnt - 1
        lh = xxh64(raw[pdata + 2 * lo:pdata + 2 * (hi + 1)])
        return "tex1_%dx%d_%016x_%016x_%d" % (w, h, th, lh, fmt)
    return "tex1_%dx%d_%016x_%d" % (w, h, th, fmt)


def keys_for(raw):
    t = TPL(raw)
    count, table = struct.unpack_from(">II", raw, 4)
    for i, img in enumerate(t.images):
        _, poff = struct.unpack_from(">II", raw, table + 8 * i)
        pc = None
        if poff:
            cnt, _u, _p, _f, pdata = struct.unpack_from(">HBBII", raw, poff)
            pc = (cnt, pdata)
        yield i, img, image_key(raw, img, pc)


def png_stem(rel):
    """upscale/ name of a source without the image index: "/" and ":" -> "_", extension dropped"""
    return rel.replace("/", "_").replace(":", "_").rsplit(".", 1)[0]


def flat(rel):
    return rel.replace("/", "_").replace(":", "_")


def file_filter(files, prefixes):
    """for _iter_tpls: only the files that hold sources below the prefixes, and those whose
    sources can share a png name with one of them (png_stems needs these too). Unpacking the
    whole disc for a few window/ textures took minutes."""
    if not prefixes:
        return None
    ps = [flat(p).split(".", 1)[0] for p in prefixes]

    def want(path):
        f = flat(os.path.relpath(path, files).replace(os.sep, "/"))
        return any(f.startswith(p) or p.startswith(f) for p in ps)
    return want


def png_stems(rels):
    """png name stem per source (images are <stem>_<index>.png): the extension is dropped,
    except for sources that would share a stem (window/butai.cms, window/butai.tpl), which
    keep it ("window_butai.cms"). rels: every source on the disc or all that file_filter lets
    through, so that a prefix filter does not change the names."""
    by = {}
    for rel in rels:
        by.setdefault(png_stem(rel), []).append(rel)
    return {rel: (png_stem(rel) if len(v) == 1 else rel.replace("/", "_").replace(":", "_"))
            for v in by.values() for rel in v}


def main(argv):
    files = os.path.join(ROOT, "orig", "RFEE01", "files")
    if argv[:1] == ["--files"]:
        files, argv = argv[1], argv[2:]
    out, prefixes = argv[0], argv[1:]
    files = os.path.realpath(files)
    n = 0
    tpls = []
    rels = []
    for label, raw in _iter_tpls(files, file_filter(files, prefixes)):
        rel = os.path.relpath(label, files).replace(os.sep, "/")
        rels.append(rel)
        if prefixes and not rel.startswith(tuple(prefixes)):
            continue
        tpls.append((rel, raw))
    stems = png_stems(rels)
    with open(out, "w") as f:
        f.write("source\tindex\tw\th\tfmt\tkey\tpng\n")
        for rel, raw in tpls:
            stem = stems[rel]
            try:
                for i, img, key in keys_for(raw):
                    png = stem + "_%d.png" % i
                    f.write("%s\t%d\t%d\t%d\t%s\t%s\t%s\n" % (rel, i, img.width, img.height,
                                                          FORMATS[img.format][0], key, png))
                    n += 1
            except Exception as e:  # noqa: BLE001
                print("skip", rel, e, file=sys.stderr)
        # bitmap font sheets (Fonts/*.cms, GX I4): bound straight from the file, so they are
        # replaceable too (sharp fonts, docs/port/MODS.md). png column: Fonts_<name>_sheet<i>.png
        fdir = os.path.join(files, "Fonts")
        for fn in sorted(os.listdir(fdir)) if os.path.isdir(fdir) else []:
            rel = "Fonts/" + fn
            if not fn.endswith(".cms") or (prefixes and not rel.startswith(tuple(prefixes))):
                continue
            raw = load(os.path.join(fdir, fn))
            sb = struct.unpack_from(">H", raw, 0x16)[0]
            cnt, w = struct.unpack_from(">II", raw, 0x18)
            h = struct.unpack_from(">H", raw, 0x20)[0]
            to = struct.unpack_from(">I", raw, 0x24)[0]
            for i in range(cnt):
                key = "tex1_%dx%d_%016x_0" % (w, h, xxh64(raw[to + i * sb:to + (i + 1) * sb]))
                png = "Fonts_%s_sheet%d.png" % (fn[:-4], i)
                f.write("%s\t%d\t%d\t%d\tI4\t%s\t%s\n" % (rel, i, w, h, key, png))
                n += 1
    print("%d images -> %s" % (n, out))


if __name__ == "__main__":
    main(sys.argv[1:])
