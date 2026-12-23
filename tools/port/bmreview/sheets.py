#!/usr/bin/env python3
"""Image strips for the battle-model review page from the lineup captures (bmlineup.cpp).

    sheets.py --mod DIR[,DIR...] --org DIR[,DIR...] --versions versions.json OUT [--only v001,v002]
              [--suffix _r2]

Captures are <id>_<pose>_<dir>.ppm (pose 0 standing, 1..3 walk phases; dir 0..7 = front, front
right, right, back right, back, back left, left, front left). Per version one JPEG: rows Mod and
Original (orange / blue label) for standing and each walk phase, eight direction columns. Mod and
Original of a version share one crop (the union of where either model differs from the empty
ground, padded), so sizes compare 1:1. The background (empty ground) is the per-pixel median of
a sample of captures. Writes OUT/img/<id><suffix>.jpg and prints the crops. Pillow needed.
"""
import argparse
import glob
import os
import sys

from PIL import Image, ImageChops, ImageDraw, ImageFont, ImageFilter

# standing and one walk phase (mid-stride), mod above original (review wish 2026-12-18)
ROWS = [("Mod steht", 0, "m"), ("Original steht", 0, "o"), ("Mod läuft", 2, "m"), ("Original läuft", 2, "o")]
DIRS = [0, 7, 6, 5, 4, 3, 2, 1]
DIR_NAMES = ["vorn", "vorn rechts", "rechts", "hinten rechts", "hinten", "hinten links", "links", "vorn links"]
HEAD_H = 34
COL = {"m": (255, 170, 60), "o": (120, 190, 255)}
CELL_H = 250
ASPECT = 0.8       # cell width / height
MIN_H = 420        # crop at least this tall (pixels of the capture)
PAD = 24
LABEL_W = 40


def find(dirs, name):
    for d in dirs:
        p = os.path.join(d, name)
        if os.path.exists(p):
            return p
    return None


def background(dirs, n=60):
    files = sorted(f for d in dirs for f in glob.glob(os.path.join(d, "v*_0_*.ppm")))
    step = max(1, len(files) // n)
    ims = [Image.open(f).convert("L").reduce(4) for f in files[::step]][:n]
    w, h = ims[0].size
    px = [im.load() for im in ims]
    bg = Image.new("L", (w, h))
    out = bg.load()
    k = len(ims) // 2
    for y in range(h):
        for x in range(w):
            out[x, y] = sorted(p[x, y] for p in px)[k]
    return bg


def bbox(paths, bg, size):
    box = None
    for p in paths:
        im = Image.open(p).convert("L").reduce(4)
        d = ImageChops.difference(im, bg).point(lambda v: 255 if v > 28 else 0).filter(ImageFilter.MinFilter(3))
        b = d.getbbox()
        if b:
            b = tuple(v * 4 for v in b)
            box = b if not box else (min(box[0], b[0]), min(box[1], b[1]), max(box[2], b[2]), max(box[3], b[3]))
    W, H = size
    if not box:
        return (0, 0, W, H)
    x0, y0, x1, y1 = box[0] - PAD, box[1] - PAD, box[2] + PAD, box[3] + PAD
    h = max(y1 - y0, MIN_H, int((x1 - x0) / ASPECT))
    w = int(h * ASPECT)
    cx, cy = (x0 + x1) // 2, (y0 + y1) // 2
    x0, y0 = cx - w // 2, cy - h // 2
    x0 = min(max(0, x0), max(0, W - w))
    y0 = min(max(0, y0), max(0, H - h))
    return (x0, y0, min(W, x0 + w), min(H, y0 + h))


def font(sz):
    for f in ("arialbd.ttf", "DejaVuSans-Bold.ttf"):
        try:
            return ImageFont.truetype(f, sz)
        except OSError:
            pass
    return ImageFont.load_default()


def sheet(vid, mod, org, bg, out):
    paths = {}
    for _, pose, src in ROWS:
        for d in range(8):
            paths[(src, pose, d)] = find(mod if src == "m" else org, "%s_%d_%d.ppm" % (vid, pose, d))
    have = [p for p in paths.values() if p]
    if not have:
        return None
    size = Image.open(have[0]).size
    crop = bbox(have, bg, size)
    cw = int(CELL_H * ASPECT)
    img = Image.new("RGB", (LABEL_W + 8 * (cw + 4), HEAD_H + len(ROWS) * (CELL_H + 4)), (20, 22, 28))
    dr = ImageDraw.Draw(img)
    f = font(22)
    for c, name in enumerate(DIR_NAMES):
        dr.text((LABEL_W + c * (cw + 4) + cw // 2, HEAD_H // 2), name, font=f, fill=(220, 220, 220), anchor="mm")
    for r, (label, pose, src) in enumerate(ROWS):
        y = HEAD_H + r * (CELL_H + 4)
        dr.rectangle((0, y, LABEL_W - 4, y + CELL_H), fill=COL[src])
        t = Image.new("RGBA", (CELL_H, LABEL_W - 4), (0, 0, 0, 0))
        ImageDraw.Draw(t).text((CELL_H // 2, (LABEL_W - 4) // 2), label, font=f, fill=(10, 10, 10), anchor="mm")
        t = t.rotate(90, expand=True)
        img.paste(t, (0, y), t)
        for c, d in enumerate(DIRS):
            p = paths[(src, pose, d)]
            if not p:
                continue
            cell = Image.open(p).crop(crop).resize((cw, CELL_H), Image.LANCZOS)
            img.paste(cell, (LABEL_W + c * (cw + 4), y))
    img.save(out, quality=80, optimize=True)
    return crop


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--mod", required=True)
    ap.add_argument("--org", required=True)
    ap.add_argument("--only", default="")
    ap.add_argument("--suffix", default="")
    ap.add_argument("out")
    a = ap.parse_args(argv)
    mod, org = a.mod.split(","), a.org.split(",")
    os.makedirs(os.path.join(a.out, "img"), exist_ok=True)
    bgp = os.path.join(a.out, "background.png")
    if os.path.exists(bgp):
        bg = Image.open(bgp)
    else:
        bg = background(org)
        bg.save(bgp)
    ids = sorted({os.path.basename(f).split("_")[0] for d in mod + org for f in glob.glob(os.path.join(d, "v*_0_0.ppm"))})
    if a.only:
        ids = [i for i in ids if i in a.only.split(",")]
    for vid in ids:
        crop = sheet(vid, mod, org, bg, os.path.join(a.out, "img", vid + a.suffix + ".jpg"))
        print(vid, crop, flush=True)


if __name__ == "__main__":
    main(sys.argv[1:])
