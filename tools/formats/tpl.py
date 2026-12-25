"""Nintendo TPL texture container reader + GX texture decoder (stdlib only).

FE10 uses plain Revolution-SDK TPL files (magic 00 20 AF 30): loose *.tpl,
inside pack archives (unit / map / weapon packs) and LZ10-compressed as
Face/*.cms. See docs/formats/graphics.md, section "TPL".

All integers big-endian.

  0x00 u32 magic 0x0020AF30
  0x04 u32 image_count
  0x08 u32 image_table_offset (always 0x0C)
  table: image_count x {u32 image_header_off, u32 palette_header_off (0 = none)}
  image header (0x24 bytes):
    0x00 u16 height, 0x02 u16 width, 0x04 u32 format, 0x08 u32 data_off,
    0x0C u32 wrap_s, 0x10 u32 wrap_t, 0x14 u32 min_filter, 0x18 u32 mag_filter,
    0x1C f32 lod_bias, 0x20 u8 edge_lod, 0x21 u8 min_lod, 0x22 u8 max_lod,
    0x23 u8 unpacked
  palette header (0x0C bytes):
    0x00 u16 entry_count, 0x02 u8 unpacked, 0x03 u8 pad,
    0x04 u32 palette_format (0 IA8, 1 RGB565, 2 RGB5A3), 0x08 u32 data_off

Library use:
    tex = TPL.from_file(path)          # .tpl, or LZ10 .cms/.cmp
    for img in tex.images: img.width, img.height, img.format, img.decode()
    -> decode() returns RGBA bytes (row-major, 4 bytes/pixel)
    write_png(path, w, h, rgba)

Writing: encode_image(rgba, w, h, fmt) / build_tpl(images) / read_png(path);
         formats RGBA8, RGB5A3, RGB565, I8, IA8, CMPR; no palettes, one mip level.

CLI:  tpl.py IN.tpl|.cms OUTDIR      -> OUTDIR/<stem>_<i>.png
      tpl.py encode IN.png OUT.tpl|.cms [--format RGBA8|RGB5A3|RGB565|I8|IA8|CMPR]
                                      (.cms output is LZ10-compressed)
      tpl.py --survey DIR             -> format histogram over all TPLs under DIR
                                         (also looks inside pack archives)
"""
import os
import struct
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lz10 import load  # noqa: E402

MAGIC = 0x0020AF30

# format id -> (name, block_w, block_h, bits_per_pixel)
FORMATS = {
    0x0: ("I4", 8, 8, 4),
    0x1: ("I8", 8, 4, 8),
    0x2: ("IA4", 8, 4, 8),
    0x3: ("IA8", 4, 4, 16),
    0x4: ("RGB565", 4, 4, 16),
    0x5: ("RGB5A3", 4, 4, 16),
    0x6: ("RGBA8", 4, 4, 32),
    0x8: ("CI4", 8, 8, 4),
    0x9: ("CI8", 8, 4, 8),
    0xA: ("CI14X2", 4, 4, 16),
    0xE: ("CMPR", 8, 8, 4),
}
PALETTE_FORMATS = {0: "IA8", 1: "RGB565", 2: "RGB5A3"}


def image_size(fmt, w, h):
    _, bw, bh, bpp = FORMATS[fmt]
    bx = (w + bw - 1) // bw
    by = (h + bh - 1) // bh
    return bx * by * bw * bh * bpp // 8


# ---------------------------------------------------------------- pixel helpers
def _rgb565(v):
    r = (v >> 11) & 0x1F
    g = (v >> 5) & 0x3F
    b = v & 0x1F
    return ((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2), 255)


def _rgb5a3(v):
    if v & 0x8000:
        r = (v >> 10) & 0x1F
        g = (v >> 5) & 0x1F
        b = v & 0x1F
        return ((r << 3) | (r >> 2), (g << 3) | (g >> 2), (b << 3) | (b >> 2), 255)
    a = (v >> 12) & 0x7
    r = (v >> 8) & 0xF
    g = (v >> 4) & 0xF
    b = v & 0xF
    return (r * 0x11, g * 0x11, b * 0x11, (a << 5) | (a << 2) | (a >> 1))


def _ia8(v):
    a = v >> 8
    i = v & 0xFF
    return (i, i, i, a)


_PAL_CONV = {0: _ia8, 1: _rgb565, 2: _rgb5a3}


def decode_palette(data, off, count, pfmt):
    conv = _PAL_CONV[pfmt]
    return [conv(struct.unpack_from(">H", data, off + 2 * i)[0]) for i in range(count)]


# ---------------------------------------------------------------- decoder
def _decode_raw(data, off, w, h, fmt, palette=None):
    """8/16/32 bpp formats and CMPR."""
    if fmt not in FORMATS:
        raise ValueError("unsupported GX texture format 0x%x" % fmt)
    name, bw, bh, bpp = FORMATS[fmt]
    out = bytearray(w * h * 4)
    bxn = (w + bw - 1) // bw
    byn = (h + bh - 1) // bh
    pos = off

    def put(x, y, px):
        if x < w and y < h:
            i = (y * w + x) * 4
            out[i:i + 4] = bytes(px)

    if name == "CMPR":
        for by in range(byn):
            for bx in range(bxn):
                for sub in range(4):  # 2x2 sub-blocks of 4x4 DXT1
                    sx = bx * 8 + (sub & 1) * 4
                    sy = by * 8 + (sub >> 1) * 4
                    c0, c1, bits = struct.unpack_from(">HHI", data, pos)
                    pos += 8
                    p0 = _rgb565(c0)
                    p1 = _rgb565(c1)
                    if c0 > c1:
                        p2 = tuple((2 * a + b) // 3 for a, b in zip(p0[:3], p1[:3])) + (255,)
                        p3 = tuple((a + 2 * b) // 3 for a, b in zip(p0[:3], p1[:3])) + (255,)
                    else:
                        p2 = tuple((a + b) // 2 for a, b in zip(p0[:3], p1[:3])) + (255,)
                        p3 = (0, 0, 0, 0)
                    pal = (p0, p1, p2, p3)
                    for py in range(4):
                        for px in range(4):
                            idx = (bits >> (30 - 2 * (py * 4 + px))) & 3
                            put(sx + px, sy + py, pal[idx])
        return bytes(out)

    for by in range(byn):
        for bx in range(bxn):
            x0, y0 = bx * bw, by * bh
            if name == "RGBA8":
                # 64 bytes: 16 AR pairs then 16 GB pairs
                for i in range(16):
                    a, r = data[pos + 2 * i], data[pos + 2 * i + 1]
                    g, b = data[pos + 32 + 2 * i], data[pos + 33 + 2 * i]
                    put(x0 + (i & 3), y0 + (i >> 2), (r, g, b, a))
                pos += 64
                continue
            for py in range(bh):
                for px in range(bw):
                    if bpp == 8:
                        v = data[pos]
                        pos += 1
                    else:
                        v = (data[pos] << 8) | data[pos + 1]
                        pos += 2
                    if name == "I8":
                        px_ = (v, v, v, v)
                    elif name == "IA4":
                        i = (v & 0xF) * 0x11
                        px_ = (i, i, i, (v >> 4) * 0x11)
                    elif name == "IA8":
                        px_ = _ia8(v)
                    elif name == "RGB565":
                        px_ = _rgb565(v)
                    elif name == "RGB5A3":
                        px_ = _rgb5a3(v)
                    else:  # CI4 / CI8 / CI14X2
                        if name == "CI14X2":
                            v &= 0x3FFF
                        px_ = palette[v] if palette and v < len(palette) else (255, 0, 255, 255)
                    put(x0 + px, y0 + py, px_)
    return bytes(out)


def decode(data, off, w, h, fmt, palette=None):
    """Decode one GX texture level. Returns RGBA bytes (w*h*4)."""
    if fmt not in FORMATS:
        raise ValueError("unsupported GX texture format 0x%x" % fmt)
    if fmt in FORMATS and FORMATS[fmt][3] == 4 and FORMATS[fmt][0] != "CMPR":
        return _decode_nibbles(data, off, w, h, fmt, palette)
    return _decode_raw(data, off, w, h, fmt, palette)


def _decode_nibbles(data, off, w, h, fmt, palette):
    name, bw, bh, _ = FORMATS[fmt]
    out = bytearray(w * h * 4)
    bxn = (w + bw - 1) // bw
    byn = (h + bh - 1) // bh
    pos = off
    for by in range(byn):
        for bx in range(bxn):
            for py in range(bh):
                y = by * bh + py
                for pxp in range(bw // 2):
                    byte = data[pos]
                    pos += 1
                    for k, v in enumerate((byte >> 4, byte & 0xF)):
                        x = bx * bw + pxp * 2 + k
                        if x >= w or y >= h:
                            continue
                        if name == "I4":
                            i = v * 0x11
                            px_ = (i, i, i, i)
                        else:
                            px_ = palette[v] if palette and v < len(palette) else (255, 0, 255, 255)
                        j = (y * w + x) * 4
                        out[j:j + 4] = bytes(px_)
    return bytes(out)


# ---------------------------------------------------------------- container
class TPLImage:
    def __init__(self, raw, hoff, poff):
        self.raw = raw
        (self.height, self.width, self.format, self.data_off, self.wrap_s,
         self.wrap_t, self.min_filter, self.mag_filter) = struct.unpack_from(">HHIIIIII", raw, hoff)
        (self.lod_bias,) = struct.unpack_from(">f", raw, hoff + 0x1C)
        self.edge_lod, self.min_lod, self.max_lod, self.unpacked = raw[hoff + 0x20:hoff + 0x24]
        self.palette = None
        self.palette_format = None
        if poff:
            cnt, _unp, _pad, pfmt, pdata = struct.unpack_from(">HBBII", raw, poff)
            self.palette_format = pfmt
            self.palette = decode_palette(raw, pdata, cnt, pfmt)

    @property
    def format_name(self):
        return FORMATS.get(self.format, ("0x%x" % self.format,))[0]

    @property
    def mip_count(self):
        return self.max_lod + 1 if self.max_lod >= self.min_lod else 1

    def decode(self, level=0):
        w, h, off = self.width, self.height, self.data_off
        for _ in range(level):
            off += image_size(self.format, w, h)
            w, h = max(1, w // 2), max(1, h // 2)
        return w, h, decode(self.raw, off, w, h, self.format, self.palette)


class TPL:
    def __init__(self, raw: bytes):
        if len(raw) < 12 or struct.unpack_from(">I", raw, 0)[0] != MAGIC:
            raise ValueError("not a TPL file")
        self.raw = raw
        count, table = struct.unpack_from(">II", raw, 4)
        self.images = []
        for i in range(count):
            hoff, poff = struct.unpack_from(">II", raw, table + 8 * i)
            self.images.append(TPLImage(raw, hoff, poff))

    @classmethod
    def from_file(cls, path):
        return cls(load(path))

    @staticmethod
    def check(raw):
        return len(raw) >= 12 and struct.unpack_from(">I", raw, 0)[0] == MAGIC


# ---------------------------------------------------------------- PNG writer
def write_png(path, w, h, rgba):
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
    rows = b"".join(b"\0" + rgba[y * w * 4:(y + 1) * w * 4] for y in range(h))
    png = (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0))
           + chunk(b"IDAT", zlib.compress(rows, 6)) + chunk(b"IEND", b""))
    with open(path, "wb") as f:
        f.write(png)


# ---------------------------------------------------------------- PNG reader
def read_png(path):
    """Minimal PNG reader (stdlib zlib): non-interlaced, bit depth 1..16, colour
    types 0/2/3/4/6. Returns (w, h, rgba bytes)."""
    with open(path, "rb") as f:
        raw = f.read()
    if raw[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("%s: not a PNG file" % path)
    pos, idat, plte, trns = 8, [], None, None
    ihdr = None
    while pos + 8 <= len(raw):
        ln, t = struct.unpack_from(">I4s", raw, pos)
        d = raw[pos + 8:pos + 8 + ln]
        pos += 12 + ln
        if t == b"IHDR":
            ihdr = struct.unpack(">IIBBBBB", d)
        elif t == b"PLTE":
            plte = d
        elif t == b"tRNS":
            trns = d
        elif t == b"IDAT":
            idat.append(d)
        elif t == b"IEND":
            break
    if ihdr is None:
        raise ValueError("PNG without IHDR")
    w, h, depth, ctype, _, _, interlace = ihdr
    if interlace:
        raise ValueError("interlaced PNG is not supported")
    if ctype not in (0, 2, 3, 4, 6) or depth not in (1, 2, 4, 8, 16):
        raise ValueError("unsupported PNG colour type %d / depth %d" % (ctype, depth))
    nch = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[ctype]
    bpp = max(1, nch * depth // 8)               # filter byte distance
    stride = (w * nch * depth + 7) // 8
    data = zlib.decompress(b"".join(idat))
    if len(data) < (stride + 1) * h:
        raise ValueError("truncated PNG data")
    rows, prev = [], bytearray(stride)
    p = 0
    for _ in range(h):
        ft = data[p]
        cur = bytearray(data[p + 1:p + 1 + stride])
        p += 1 + stride
        if ft == 1:
            for i in range(bpp, stride):
                cur[i] = (cur[i] + cur[i - bpp]) & 255
        elif ft == 2:
            for i in range(stride):
                cur[i] = (cur[i] + prev[i]) & 255
        elif ft == 3:
            for i in range(stride):
                a = cur[i - bpp] if i >= bpp else 0
                cur[i] = (cur[i] + ((a + prev[i]) >> 1)) & 255
        elif ft == 4:
            for i in range(stride):
                a = cur[i - bpp] if i >= bpp else 0
                b = prev[i]
                c = prev[i - bpp] if i >= bpp else 0
                pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
                pr = a if pa <= pb and pa <= pc else b if pb <= pc else c
                cur[i] = (cur[i] + pr) & 255
        elif ft != 0:
            raise ValueError("bad PNG filter %d" % ft)
        rows.append(cur)
        prev = cur
    out = bytearray(w * h * 4)
    mx = (1 << depth) - 1
    for y, row in enumerate(rows):
        if depth == 8:
            vals = row
        elif depth == 16:
            vals = row[0::2]                      # high bytes
        else:
            vals = bytearray()
            for byte in row:
                for k in range(8 // depth):
                    vals.append((byte >> (8 - depth * (k + 1))) & mx)
        for x in range(w):
            o = (y * w + x) * 4
            if ctype == 3:
                i = vals[x]
                if plte is None or i * 3 + 2 >= len(plte):
                    raise ValueError("PNG palette index out of range")
                r, g, b = plte[i * 3:i * 3 + 3]
                a = trns[i] if trns and i < len(trns) else 255
            else:
                s = vals[x * nch:(x + 1) * nch]
                sc = (lambda v: v * 255 // mx) if depth < 8 else (lambda v: v)
                if ctype == 0:
                    r = g = b = sc(s[0])
                    a = 255
                    if trns and depth == 8 and s[0] == trns[1]:
                        a = 0
                elif ctype == 2:
                    r, g, b = sc(s[0]), sc(s[1]), sc(s[2])
                    a = 255
                elif ctype == 4:
                    r = g = b = sc(s[0])
                    a = sc(s[1])
                else:
                    r, g, b, a = (sc(v) for v in s)
            out[o:o + 4] = bytes((r, g, b, a))
    return w, h, bytes(out)


# ---------------------------------------------------------------- encoder
def _q5(v):
    return (v * 31 + 127) // 255


def _q6(v):
    return (v * 63 + 127) // 255


def _q4(v):
    return (v * 15 + 127) // 255


def _enc_rgb565(r, g, b):
    return _q5(r) << 11 | _q6(g) << 5 | _q5(b)


def _enc_rgb5a3(r, g, b, a):
    """Pick the 5-5-5 opaque form or the 3-4-4-4 form, whichever reconstructs closer."""
    best = None
    if a >= 224:
        v = 0x8000 | _q5(r) << 10 | _q5(g) << 5 | _q5(b)
        best = (_dist((r, g, b, a), _rgb5a3(v)), v)
    a3 = (a * 7 + 127) // 255
    v = a3 << 12 | _q4(r) << 8 | _q4(g) << 4 | _q4(b)
    if a3 == 7 and best is not None and best[0] == 0:
        return best[1]
    d = _dist((r, g, b, a), _rgb5a3(v))
    if best is None or d < best[0]:
        best = (d, v)
    return best[1]


def _dist(p, q):
    return sum((x - y) ** 2 for x, y in zip(p, q))


def _luma(r, g, b):
    return (r * 299 + g * 587 + b * 114 + 500) // 1000


def _px(rgba, w, h, x, y):
    x = min(x, w - 1)
    y = min(y, h - 1)
    i = (y * w + x) * 4
    return rgba[i], rgba[i + 1], rgba[i + 2], rgba[i + 3]


def _enc_dxt1(px):
    """px: 16 (r, g, b, a). Returns the 8-byte block."""
    opaque = [p for p in px if p[3] >= 128]
    if not opaque:
        return struct.pack(">HHI", 0, 0, 0xFFFFFFFF)       # c0 <= c1, every index 3
    lo = [min(p[i] for p in opaque) for i in range(3)]
    hi = [max(p[i] for p in opaque) for i in range(3)]
    # inset the bounding box a little (usual DXT1 heuristic), endpoints in RGB565
    ins = [(hi[i] - lo[i]) >> 4 for i in range(3)]
    e0 = [hi[i] - ins[i] for i in range(3)]
    e1 = [lo[i] + ins[i] for i in range(3)]
    c0, c1 = _enc_rgb565(*e0), _enc_rgb565(*e1)
    has_alpha = len(opaque) != 16
    if has_alpha:
        if c0 > c1:
            c0, c1 = c1, c0
    elif c0 < c1:
        c0, c1 = c1, c0
    if c0 == c1 and not has_alpha:
        pass
    p0, p1 = _rgb565(c0)[:3], _rgb565(c1)[:3]
    if c0 > c1:
        pal = [p0, p1, tuple((2 * a + b) // 3 for a, b in zip(p0, p1)),
               tuple((a + 2 * b) // 3 for a, b in zip(p0, p1))]
    else:
        pal = [p0, p1, tuple((a + b) // 2 for a, b in zip(p0, p1)), None]
    bits = 0
    for i, p in enumerate(px):
        if p[3] < 128 and pal[3] is None:
            k = 3
        else:
            k = min((j for j in range(4) if pal[j] is not None), key=lambda j: _dist(p[:3], pal[j]))
        bits |= k << (30 - 2 * i)
    return struct.pack(">HHI", c0, c1, bits)


ENCODE_FORMATS = {"RGBA8": 0x6, "RGB5A3": 0x5, "RGB565": 0x4, "I8": 0x1, "IA8": 0x3, "CMPR": 0xE}


def encode_image(rgba, w, h, fmt):
    """RGBA bytes -> GX texture data of format fmt (id or name). Edge blocks
    repeat the last pixel row/column."""
    if isinstance(fmt, str):
        fmt = ENCODE_FORMATS[fmt.upper()]
    if fmt not in ENCODE_FORMATS.values():
        raise ValueError("encoder supports %s" % ", ".join(ENCODE_FORMATS))
    name, bw, bh, bpp = FORMATS[fmt]
    out = bytearray()
    for by in range((h + bh - 1) // bh):
        for bx in range((w + bw - 1) // bw):
            x0, y0 = bx * bw, by * bh
            if name == "CMPR":
                for sub in range(4):
                    sx, sy = x0 + (sub & 1) * 4, y0 + (sub >> 1) * 4
                    out += _enc_dxt1([_px(rgba, w, h, sx + i, sy + j)
                                      for j in range(4) for i in range(4)])
            elif name == "RGBA8":
                blk = [_px(rgba, w, h, x0 + i, y0 + j) for j in range(4) for i in range(4)]
                for r, g, b, a in blk:
                    out += bytes((a, r))
                for r, g, b, a in blk:
                    out += bytes((g, b))
            else:
                for j in range(bh):
                    for i in range(bw):
                        r, g, b, a = _px(rgba, w, h, x0 + i, y0 + j)
                        if name == "I8":
                            out.append(_luma(r, g, b))
                        elif name == "IA8":
                            out += bytes((a, _luma(r, g, b)))
                        elif name == "RGB565":
                            out += struct.pack(">H", _enc_rgb565(r, g, b))
                        else:
                            out += struct.pack(">H", _enc_rgb5a3(r, g, b, a))
    return bytes(out)


def build_tpl(images):
    """images: list of dicts {width, height, format, data, [wrap_s, wrap_t,
    min_filter, mag_filter]} with data from encode_image(). Returns TPL bytes
    (no palettes, one mip level), laid out like the disc's files: header
    table, 0x24-byte image headers, then each image data 0x20-aligned."""
    n = len(images)
    hdr0 = 0xC + 8 * n
    pos = (hdr0 + 0x24 * n + 0x1F) // 0x20 * 0x20
    offs = []
    for im in images:
        offs.append(pos)
        pos = (pos + len(im["data"]) + 0x1F) // 0x20 * 0x20
    out = bytearray(struct.pack(">III", MAGIC, n, 0xC))
    for i in range(n):
        out += struct.pack(">II", hdr0 + 0x24 * i, 0)
    for im, off in zip(images, offs):
        out += struct.pack(">HHIIIIIIf4B", im["height"], im["width"], im["format"], off,
                           im.get("wrap_s", 0), im.get("wrap_t", 0), im.get("min_filter", 1),
                           im.get("mag_filter", 1), 0.0, 0, 0, 0, 0)
    for im, off in zip(images, offs):
        out += b"\0" * (off - len(out)) + im["data"]
    out += b"\0" * (pos - len(out))
    return bytes(out)


def encode_png(png_path, out_path, fmt="RGBA8", wrap=0):
    w, h, rgba = read_png(png_path)
    data = encode_image(rgba, w, h, fmt)
    fid = ENCODE_FORMATS[fmt.upper()] if isinstance(fmt, str) else fmt
    raw = build_tpl([{"width": w, "height": h, "format": fid, "data": data,
                      "wrap_s": wrap, "wrap_t": wrap}])
    if out_path.endswith((".cms", ".cmp")):
        from lz10 import compress
        raw = compress(raw)
    with open(out_path, "wb") as f:
        f.write(raw)
    return w, h, len(raw)


def export(tpl, outdir, stem):
    os.makedirs(outdir, exist_ok=True)
    paths = []
    for i, img in enumerate(tpl.images):
        w, h, rgba = img.decode()
        p = os.path.join(outdir, "%s_%d.png" % (stem, i))
        write_png(p, w, h, rgba)
        paths.append(p)
    return paths


_MEDIA_EXT = (".thp", ".brsar", ".brstm", ".arc", ".bnr", ".dat")


def _load_any(p):
    """Contents of p, LZ10-decompressed when it is compressed, else None if it cannot hold a
    TPL or pack. Detection is by content, not by extension: files/s/ holds ~470 TPLs without
    any extension (talk backgrounds, CGs, the title background), which an extension filter
    missed."""
    from lz10 import decompress, is_lz10
    with open(p, "rb") as f:
        head = f.read(16)
        if len(head) < 12:
            return None
        if struct.unpack_from(">I", head, 0)[0] == MAGIC or head[:4] == b"pack":
            return head + f.read()
        if not is_lz10(head) or p.endswith(_MEDIA_EXT):
            return None
        data = head + f.read()
    try:
        return decompress(data)
    except Exception:
        return None


def _iter_tpls(root, want=None):
    """Yield (label, raw) for every TPL under root (any extension, raw or LZ10), including
    inside packs. want: a function of the file's path; files it refuses are not read."""
    from pack import Pack
    for dp, dns, fns in os.walk(root):
        dns.sort()
        for fn in sorted(fns):
            p = os.path.join(dp, fn)
            if want and not want(p):
                continue
            raw = _load_any(p)
            if raw is None:
                continue
            if TPL.check(raw):
                yield p, raw
            elif raw[:4] == b"pack":
                try:
                    pk = Pack(raw)
                except Exception:
                    continue
                for n, d in pk.items():
                    if TPL.check(d):
                        yield p + ":" + n, d


def survey(root):
    hist = {}
    pal = {}
    nfiles = 0
    for label, raw in _iter_tpls(root):
        nfiles += 1
        try:
            t = TPL(raw)
        except Exception as e:
            print("ERR", label, e)
            continue
        for img in t.images:
            hist[img.format_name] = hist.get(img.format_name, 0) + 1
            if img.palette_format is not None:
                k = PALETTE_FORMATS.get(img.palette_format, str(img.palette_format))
                pal[k] = pal.get(k, 0) + 1
    print("%d TPL files" % nfiles)
    for k, v in sorted(hist.items(), key=lambda kv: -kv[1]):
        print("  %-8s %6d images" % (k, v))
    for k, v in sorted(pal.items()):
        print("  palette %-6s %d" % (k, v))


if __name__ == "__main__":
    if len(sys.argv) >= 4 and sys.argv[1] == "encode":
        fmt = "RGBA8"
        if "--format" in sys.argv:
            fmt = sys.argv[sys.argv.index("--format") + 1]
        w_, h_, n_ = encode_png(sys.argv[2], sys.argv[3], fmt)
        print("%s: %dx%d %s, %d bytes" % (sys.argv[3], w_, h_, fmt, n_))
    elif len(sys.argv) == 3 and sys.argv[1] == "--survey":
        survey(sys.argv[2])
    elif len(sys.argv) == 3:
        src = sys.argv[1]
        t = TPL.from_file(src)
        stem = os.path.splitext(os.path.basename(src))[0]
        for i, (img, p) in enumerate(zip(t.images, export(t, sys.argv[2], stem))):
            print("%2d %-7s %4dx%-4d mips=%d -> %s" % (i, img.format_name, img.width, img.height,
                                                    img.mip_count, p))
    else:
        sys.exit("usage: tpl.py IN.tpl|.cms OUTDIR   |   tpl.py --survey DIR")
