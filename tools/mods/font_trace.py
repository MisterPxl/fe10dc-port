#!/usr/bin/env python3
"""Sharp sheets for the Ancient Language script (Fonts/fe_font.cms, fe_font_w.cms), part of the
sharp-font mod. Micaiah, the herons and others speak it; the message code #F01 selects this font.

font_build.py redraws a font from a vector font. This script exists nowhere else, so its shapes
are traced from the game's own glyphs instead. Only sheet textures are written: the font files,
and with them all boxes, offsets and advances, stay the original ones.

The disc has the script twice, as two samplings of the same outlines: fe_font (4:3) and fe_font_w
(16:9, one pixel is 21/16 as wide). For every character one shape is searched on a 16x grid that
gives both small pictures when it is reduced to their pixels: start from the smoothed 4:3 glyph,
then repeat (a) reduce the shape, compare with the original pixels, push the difference back in,
(b) smooth the outline. Differences below the originals' own quantisation (4x4 coverage) are
ignored, so steps of the pixel grid do not end up in the outline.

Output, for every OUTDIR: OUTDIR/textures/fonts/tex1_256x256_<hash>_0.png (one per font)

Usage: font_trace.py FILES/Fonts OUTDIR [OUTDIR ...] [--scale 8]
Needs Pillow and numpy. About 15 s on 8 cores.
"""
import argparse
import ctypes
import os
import sys
from concurrent.futures import ThreadPoolExecutor

import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
sys.path.insert(0, HERE)
from font import Font  # noqa: E402
from font_build import save_sheet  # noqa: E402
from lz10 import fast_lib, load  # noqa: E402
from texkeys import xxh64  # noqa: E402

S = 16         # sub-pixels per pixel of fe_font (both axes) and per row of fe_font_w
SW = 21        # sub-pixels per column of fe_font_w (42 px wide capitals there are 32 px)
PAD = 3        # empty pixels around a glyph while it is traced
DEAD = 0.09    # coverage difference that counts as equal
CRISP = 3.0    # edge contrast of the finished shape
WARN = 0.10    # rms coverage error of a glyph that is worth a warning


def kernel(sigma):
    r = max(1, int(np.ceil(2.6 * sigma)))
    k = np.exp(-np.arange(-r, r + 1) ** 2 / (2.0 * sigma * sigma))
    return r, (k / k.sum()).astype("f4")


def blur(a, sigma):
    r, k = kernel(sigma)
    for ax in (0, 1):
        n = a.shape[ax]
        p = np.pad(a, [(r, r) if i == ax else (0, 0) for i in (0, 1)], mode="edge")
        if ax:
            p = p.T
        o = k[r] * p[r:r + n]
        for i in range(r):
            o += k[i] * (p[i:i + n] + p[2 * r - i:2 * r - i + n])
        a = o.T if ax else o
    return a


def reduce_to(u, sx):
    h, w = u.shape
    return u.reshape(h // S, S, w // sx, sx).mean((1, 3))


def enlarge(e, sx):
    return np.repeat(np.repeat(e, S, 0), sx, 1)


def dead(e):
    return np.sign(e) * np.maximum(np.abs(e) - DEAD, 0)


def cut(sheet, g):
    """a glyph's coverage; the faint hatching inside filled shapes counts as filled"""
    o = sheet[g["y"]:g["y"] + g["h"], g["x"]:g["x"] + g["w"]]
    p = np.pad(o, 1)
    m = np.minimum.reduce([o, p[:-2, 1:-1], p[2:, 1:-1], p[1:-1, :-2], p[1:-1, 2:]])
    return np.where(m >= 0.55, 1, o).astype("f4")


def solve(on, ow=None, off=None, steps=80):
    """the shape (0..1 on the sub-pixel grid) for the glyph `on` and, at `off`, `ow`"""
    lib = fast_lib()
    if lib and sys.byteorder == "little":
        return solve_c(lib, on, ow, off, steps)
    f = blur(enlarge(on, S), 0.5 * S) * 2 - 0.6     # level set: the outline is at 0
    for i in range(steps + 1):
        # the edge (width in pixels) gets crisp slowly; step and smoothing follow it, else the
        # outline starts to oscillate
        edge = 3.0 - 2.0 * i / steps
        u = np.clip(0.5 + f * S / edge, 0, 1)
        if i == steps:
            # even out small ripples; the soft ramp becomes the narrow edge of a rendered outline,
            # placed where the shape keeps its area
            b, lo, hi = blur(u, 0.25 * S), 0.0, 1.0
            for _ in range(10):
                mid = (lo + hi) / 2
                r = np.clip(0.5 + (b - mid) * CRISP, 0, 1)
                lo, hi = (mid, hi) if r.mean() > u.mean() else (lo, mid)
            return r
        c = enlarge(dead(on - reduce_to(u, S)), S)
        if ow is not None:
            y, x = off
            h, w = ow.shape[0] * S, ow.shape[1] * SW
            c[y:y + h, x:x + w] += 0.8 * enlarge(dead(ow - reduce_to(u[y:y + h, x:x + w], SW)), SW)
        f = np.clip(f + 0.1 * edge * blur(c, 0.4 * S), -1, 1)
        f = blur(f, 0.07 * edge ** 0.5 * S)


def solve_c(lib, on, ow, off, steps):
    """solve() with lz10_fast.c, where pictures lie column by column"""
    on = np.ascontiguousarray(on, "f4")
    f = np.asfortranarray(blur(enlarge(on, S), 0.5 * S) * 2 - 0.6)
    h, w = f.shape
    oh, owd, y, x = 0, 0, 0, 0
    if ow is not None:
        ow = np.ascontiguousarray(ow, "f4")
        (oh, owd), (y, x) = ow.shape, off
    edges = [3.0 - 2.0 * i / steps for i in range(steps)]
    r1, k1 = kernel(0.4 * S)
    ks = [kernel(0.07 * e ** 0.5 * S) for e in edges]
    r2 = np.array([r for r, _ in ks], "i8")
    at = np.array([0] + [len(k) for _, k in ks[:-1]], "i8").cumsum()
    k2 = np.concatenate([k for _, k in ks])
    tmp = np.empty(h * w + on.size + oh * owd + h * (2 * on.shape[1] + owd + 8 + 2 * int(r2.max()) + 1)
                   + 256, "f4")
    lib.fe10_solve(f.ctypes.data, on.ctypes.data, on.shape[0], on.shape[1],
                   ow.ctypes.data if ow is not None else None, oh, owd, y, x, steps,
                   np.array(edges, "f4").ctypes.data_as(ctypes.c_void_p),
                   np.array([0.1 * e for e in edges], "f4").ctypes.data_as(ctypes.c_void_p),
                   DEAD, k1.ctypes.data, r1, k2.ctypes.data, at.ctypes.data, r2.ctypes.data, tmp.ctypes.data)
    u = np.clip(0.5 + np.ascontiguousarray(f) * S / 1.0, 0, 1)
    b, lo, hi, want = np.ascontiguousarray(blur(u, 0.25 * S)), 0.0, 1.0, u.mean()
    for _ in range(10):
        mid = (lo + hi) / 2
        r = np.float32(lib.fe10_level(b.ctypes.data, b.size, mid, CRISP)) / np.float32(b.size)
        lo, hi = (mid, hi) if r > want else (lo, mid)
    return np.clip(0.5 + (b - mid) * CRISP, 0, 1)


def align(u, ow):
    """where the fe_font_w raster lies on the shape: the offset with the smallest difference"""
    h, w = ow.shape
    c = np.pad(u.astype("f8"), ((1, 0), (1, 0))).cumsum(0).cumsum(1)
    best = None
    for y in range(PAD * S - 24, PAD * S + 25, 2):
        for x in range(PAD * S - 32, PAD * S + 33, 2):
            if y < 0 or x < 0 or y + h * S > u.shape[0] or x + w * SW > u.shape[1]:
                continue
            b = c[y:y + h * S + 1:S, x:x + w * SW + 1:SW]
            d = (b[1:, 1:] - b[:-1, 1:] - b[1:, :-1] + b[:-1, :-1]) / (S * SW)
            r = float(((d - ow) ** 2).mean())
            if best is None or r < best[0]:
                best = (r, y, x)
    return best[1:]


def trace(on, ow):
    """glyph pictures of both fonts -> the shape under each of their boxes, and the rms errors"""
    H = max(on.shape[0], ow.shape[0]) + 2 * PAD
    W = max(on.shape[1], -(-ow.shape[1] * SW // S)) + 2 * PAD + 2
    o = np.zeros((H, W), "f4")
    o[PAD:PAD + on.shape[0], PAD:PAD + on.shape[1]] = on
    y, x = align(solve(o, steps=30), ow)
    u = solve(o, ow, (y, x))
    un = u[PAD * S:(PAD + on.shape[0]) * S, PAD * S:(PAD + on.shape[1]) * S]
    uw = u[y:y + ow.shape[0] * S, x:x + ow.shape[1] * SW]
    rms = lambda a, b: float(((a - b) ** 2).mean()) ** 0.5
    return (un, uw), (rms(reduce_to(un, S), on), rms(reduce_to(uw, SW), ow))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("fonts")
    ap.add_argument("outdir", nargs="+")
    ap.add_argument("--scale", type=int, default=8)
    a = ap.parse_args()
    fonts = [Font(load(os.path.join(a.fonts, n + ".cms"))) for n in ("fe_font", "fe_font_w")]
    sheets = [np.array(f.sheet_pixels(0), "f4") / 255 for f in fonts]
    codes = []
    for c, g in sorted(fonts[0].glyphs.items()):     # unused codes have a 1x1 dummy glyph
        if g["w"] > 1 and g["h"] > 1 and c in fonts[1].glyphs:
            codes.append(c)

    def one(c):
        return trace(*(cut(s, f.glyphs[c]) for s, f in zip(sheets, fonts)))
    # (numpy releases the GIL in the array loops)
    with ThreadPoolExecutor(max(1, min(8, (os.cpu_count() or 2) - 1))) as ex:
        shapes = list(ex.map(one, codes))
    worst = max((max(e), c) for c, (_, e) in zip(codes, shapes))
    for c, (_, e) in zip(codes, shapes):
        if max(e) > WARN:
            print("warning: %r differs from the original (rms %.3f / %.3f)" % (chr(c), e[0], e[1]))

    for i, f in enumerate(fonts):
        im = Image.new("L", (f.sheet_width * a.scale, f.sheet_height * a.scale), 0)
        for c, (u, _) in zip(codes, shapes):
            g = f.glyphs[c]
            cell = Image.fromarray(np.rint(u[i] * 255).astype("u1"))
            cell = cell.resize((g["w"] * a.scale, g["h"] * a.scale), Image.BOX)
            im.paste(cell, (g["x"] * a.scale, g["y"] * a.scale))
        key = "tex1_%dx%d_%016x_0.png" % (f.sheet_width, f.sheet_height,
                                         xxh64(f.raw[f.tex_off:f.tex_off + f.sheet_bytes]))
        for out in a.outdir:
            d = os.path.join(out, "textures", "fonts")
            os.makedirs(d, exist_ok=True)
            save_sheet(im, os.path.join(d, key))
    print("Ancient Language script: %d glyphs traced at %dx, largest rms error %.3f (%r)" % (
        len(codes), a.scale, worst[0], chr(worst[1])))


if __name__ == "__main__":
    main()
