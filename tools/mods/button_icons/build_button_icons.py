#!/usr/bin/env python3
"""Build the "button-icons" mod: the game's Wii/Classic/GameCube button glyphs redrawn as Xbox,
PlayStation or Nintendo Switch glyphs (Kenney "Input Prompts", CC0), 4x the original size.
One mod with three variants (subfolders Xbox/, PlayStation/, Switch/), switched live by the
mod menu ("Button icons").

    build_button_icons.py --kenney DIR --keys texkeys.tsv --src DIR [--hd DIR] --out MODDIR

--kenney  the unpacked Kenney "Input Prompts" folder (contains "<set>/Vector/*.svg")
--keys    tools/mods/texkeys.py output (source, index, w, h, fmt, key, png)
--src     decoded original textures, named like the "png" column (upscale/work/src/all)
--hd      optional 4x upscales with the same names (upscale/work/pt/all); the button cells are
          pasted into them so the other icons on the shared sheet stay HD. Without it the
          original sheet is enlarged with nearest-neighbour.
--out     mod folder; writes <style>/textures/other/<key>.png and mod.ini, README.md, LICENSE.txt

The button glyphs share window/icon.cms (768x288, 24x24 cells) with the item and weapon icons,
and Aurora replaces whole textures, so the mod ships the whole sheet. icon_wide.cms is the same
layout squeezed to 18x24 cells for the game's 16:9 mode. Mapping: mapping.tsv (Wii button ->
controller position) and styles.tsv (position -> glyph per style) next to this file.

Needs Pillow and cairosvg (cairo from Homebrew: DYLD_FALLBACK_LIBRARY_PATH=/opt/homebrew/lib).
Where cairo is not available (Windows), the resvg_py package (pip, wraps resvg, MPL-2.0) is used instead.
No game data is stored in the repo; everything game-derived is written to --out only.
"""
import argparse
import csv
import functools
import io
import os
import shutil
import sys

try:
    import cairosvg
except (ImportError, OSError):  # no native cairo (e.g. Windows): use resvg
    cairosvg = None
    try:
        import resvg_py
    except ImportError:  # a release package: pre-rendered .png next to each .svg
        resvg_py = None
from PIL import Image, ImageChops, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
SCALE = 4
CELL = 24
OUTLINE = (20, 22, 30)  # dark backing behind letters and around the glyph


def read_mapping():
    rows = []
    with open(os.path.join(HERE, "mapping.tsv"), encoding="utf-8") as f:
        for line in f:
            if not line.strip() or line.startswith("#"):
                continue
            p = line.rstrip("\n").split("\t")
            p += [""] * (7 - len(p))
            rows.append(dict(sheet=p[0], row=int(p[1]), col=int(p[2]), span=int(p[3]), role=p[4],
                             button=p[5], note=p[6]))
    return rows


STYLES = ("Xbox", "PlayStation", "Switch")
KENNEY_SET = {"Xbox": "Xbox Series", "PlayStation": "PlayStation Series", "Switch": "Nintendo Switch"}


def read_styles():
    """role -> {style: glyph}"""
    out = {}
    with open(os.path.join(HERE, "styles.tsv"), encoding="utf-8") as f:
        for line in f:
            if not line.strip() or line.startswith("#"):
                continue
            p = line.rstrip("\n").split("\t")
            out[p[0]] = dict(zip(STYLES, p[1:4]))
    return out


@functools.lru_cache(None)
def open_png(path):
    return Image.open(path).convert("RGBA")


@functools.lru_cache(None)
def render_svg(path, size):
    """(the same picture for every caller: not to be changed)"""
    png_path = path[:-4] + ".png"
    if not cairosvg and not resvg_py and os.path.exists(png_path):
        # a release package: glyphs pre-rendered at 512 px (tools/mods/button_icons/prerender.py),
        # no SVG renderer needed on the player's computer
        return open_png(png_path).resize((size, size), Image.LANCZOS)
    if cairosvg:
        png = cairosvg.svg2png(url=path, output_width=size, output_height=size)
    else:
        png = bytes(resvg_py.svg_to_bytes(svg_path=path, width=size, height=size))
    return Image.open(io.BytesIO(png)).convert("RGBA")


def render_glyph(kenney, glyph, size):
    """glyph = (style, names) at size x size; "a+b" = union (first wins colour);
    "own:NAME" = glyphs/NAME.svg next to this script."""
    style, names = glyph
    vec = os.path.join(kenney, KENNEY_SET[style], "Vector")
    out = None
    for name in names.split("+"):
        if name.startswith("own:"):
            path = os.path.join(HERE, "glyphs", name[4:] + ".svg")
        else:
            path = os.path.join(vec, name + ".svg")
        im = render_svg(path, size)
        if out is None:
            out = im
        else:
            out = Image.alpha_composite(im, out)
    return out


def with_backing(im, ring):
    """Fill the glyph's holes (knocked-out letters) and a ring of `ring` px around it with a
    dark colour, so the glyph reads on any window background like the game's own icons."""
    a = im.getchannel("A").point(lambda v: 255 if v > 40 else 0)
    # inside = everything the outside flood fill does not reach
    w, h = a.size
    pad = Image.new("L", (w + 2, h + 2), 0)
    pad.paste(a, (1, 1))
    ImageDraw.floodfill(pad, (0, 0), 128)
    inside = pad.crop((1, 1, w + 1, h + 1)).point(lambda v: 0 if v == 128 else 255)
    if ring > 0:
        inside = inside.filter(ImageFilter.MaxFilter(2 * ring + 1))
    inside = inside.filter(ImageFilter.GaussianBlur(0.6))
    back = Image.new("RGBA", im.size, OUTLINE + (0,))
    back.putalpha(inside.point(lambda v: v * 235 // 255))
    return Image.alpha_composite(back, im)


@functools.lru_cache(None)   # icon.cms and icon_wide.cms take the same glyphs
def fit_glyph(kenney, glyph, box_w, box_h, ring):
    """Render glyph to fit box_w x box_h (pixels, final size) keeping its aspect. (Not to be changed)"""
    big = render_glyph(kenney, glyph, 1024)
    bbox = big.getchannel("A").getbbox()
    gw, gh = bbox[2] - bbox[0], bbox[3] - bbox[1]
    inner_w, inner_h = box_w - 2 * ring, box_h - 2 * ring
    s = min(inner_w / gw, inner_h / gh)
    size = max(8, round(1024 * s))
    im = render_glyph(kenney, glyph, size)  # re-render from vector at the final scale
    bb = im.getchannel("A").getbbox()
    im = im.crop(bb)
    canvas = Image.new("RGBA", (box_w, box_h), (0, 0, 0, 0))
    canvas.alpha_composite(im, ((box_w - im.width) // 2, (box_h - im.height) // 2))
    return with_backing(canvas, ring)


def load_base(src_dir, hd_dir, png, w, h):
    hd = os.path.join(hd_dir, png) if hd_dir else None
    if hd and os.path.exists(hd):
        im = Image.open(hd).convert("RGBA")
        if im.size == (w * SCALE, h * SCALE):
            return im, "hd"
    im = Image.open(os.path.join(src_dir, png)).convert("RGBA")
    return im.resize((w * SCALE, h * SCALE), Image.NEAREST), "original"


def find(dirpath, png):
    for root, _, files in os.walk(dirpath):
        if png in files:
            return root
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--kenney", required=True)
    ap.add_argument("--keys", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--hd")
    ap.add_argument("--out", required=True)
    ap.add_argument("--style", choices=STYLES, help="only this one (build_all.py runs one process each)")
    ap.add_argument("--preview", help="also write a sheet of the glyph rows (original + each style)")
    args = ap.parse_args()

    keys = {}
    with open(args.keys, encoding="utf-8") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            keys[(r["source"], int(r["index"]))] = r

    mapping = read_mapping()
    styles = read_styles()
    ring = 3  # px at 4x
    previews = []  # (label, image of rows 1-3 of icon.cms at 4x)

    def base_for(source, index):
        r = keys[(source, index)]
        w, h = int(r["w"]), int(r["h"])
        sd = find(args.src, r["png"])
        hd = find(args.hd, r["png"]) if args.hd else None
        if sd is None:
            sys.exit(f"missing decoded texture {r['png']} under {args.src}")
        im, kind = load_base(sd, hd, r["png"], w, h)
        orig = Image.open(os.path.join(sd, r["png"])).convert("RGBA")
        return r, w, h, im, kind, orig

    for style in [args.style] if args.style else STYLES:
        glyph = lambda role: (style, styles[role][style])  # noqa: E731
        tex = os.path.join(args.out, style, "textures", "other")
        if os.path.isdir(tex):
            shutil.rmtree(tex)
        os.makedirs(tex)

        # icon sheets: normal (24 px cells) and wide (18 px cells)
        for source, cw in (("window/icon.cms", 24), ("window/icon_wide.cms", 18)):
            r, w, h, im, kind, orig = base_for(source, 0)
            if source == "window/icon.cms" and not previews:
                ow = orig.width
                previews.append(("Original", orig.crop((0, CELL, ow, 4 * CELL)).resize(
                    (ow * SCALE, 3 * CELL * SCALE), Image.NEAREST)))
            for m in mapping:
                if m["sheet"] != "icon":
                    continue
                x0 = m["col"] * cw * SCALE
                y0 = m["row"] * CELL * SCALE
                bw = m["span"] * cw * SCALE
                bh = CELL * SCALE
                # render at the unsqueezed width, then squeeze like the game's wide sheet
                full_w = m["span"] * CELL * SCALE
                g = fit_glyph(args.kenney, glyph(m["role"]), full_w, bh, ring)
                if bw != full_w:
                    g = g.resize((bw, bh), Image.LANCZOS)
                im.paste(Image.new("RGBA", (bw, bh), (0, 0, 0, 0)), (x0, y0))
                im.alpha_composite(g, (x0, y0))
            im.save(os.path.join(tex, r["key"] + ".png"), optimize=True)
            print(f"{style}: {source}[0] -> {r['key']}.png (base {kind})")
            if source == "window/icon.cms":
                previews.append((style, im.crop((0, CELL * SCALE, im.width, 4 * CELL * SCALE))))

        # ctrlinfo.tpl: GameCube control overlay glyphs (whole small textures)
        for m in mapping:
            if not m["sheet"].startswith("ctrl"):
                continue
            idx = int(m["sheet"][4:])
            r, w, h, im, kind, orig = base_for("window/ctrlinfo.tpl", idx)
            W, H = w * SCALE, h * SCALE
            if idx == 2:
                # big A on its dish: keep the dish, cover the green ball (about 44 of 64 px)
                d = round(44 * SCALE * 0.98)
                g = fit_glyph(args.kenney, glyph(m["role"]), d, d, ring)
                im.alpha_composite(g, ((W - d) // 2, (H - d) // 2))
            else:
                sz = min(W, H)
                wide = m["role"] in ("lb", "rb", "lt", "rt")
                g = fit_glyph(args.kenney, glyph(m["role"]), W if wide else sz, sz, ring)
                im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
                im.alpha_composite(g, ((W - g.width) // 2, (H - g.height) // 2))
            im.save(os.path.join(tex, r["key"] + ".png"), optimize=True)
            print(f"{style}: window/ctrlinfo.tpl[{idx}] -> {r['key']}.png (base {kind})")

    if args.style and args.style != STYLES[0]:   # the mod's own files: once
        return
    with open(os.path.join(args.out, "mod.ini"), "w", encoding="utf-8") as f:
        f.write("[mod]\nname = Button Icons\n"
                "description = Wii button icons shown as Xbox, PlayStation or Switch icons "
                "(Kenney Input Prompts, CC0), 4x\n"
                "priority = 10\ndefault = on\ncategories = ignore\n"
                "variants = " + ", ".join(STYLES) + "\n")
    # copies carry a provenance line (the repo's game-data guard refuses files identical to
    # anything in a mods folder, so the mod copies must differ from the sources)
    for name, mark in (("README.md", "\n<!-- generated by tools/mods/button_icons -->\n"),
                       ("LICENSE.txt", "\n(generated by tools/mods/button_icons)\n"),
                       ("mapping.tsv", "# generated by tools/mods/button_icons\n"),
                       ("styles.tsv", "# generated by tools/mods/button_icons\n")):
        with open(os.path.join(HERE, name), encoding="utf-8") as f:
            text = f.read()
        with open(os.path.join(args.out, name), "w", encoding="utf-8") as f:
            f.write(text + mark)

    if args.preview:
        W = max(im.width for _, im in previews)
        H = sum(im.height + 24 for _, im in previews)
        sheet = Image.new("RGBA", (W, H), (58, 64, 96, 255))
        dr = ImageDraw.Draw(sheet)
        y = 0
        for name, im in previews:
            dr.text((4, y + 2), name, fill=(255, 255, 0, 255))
            sheet.alpha_composite(im, (0, y + 20))
            y += im.height + 24
        sheet.save(args.preview)


if __name__ == "__main__":
    main()
