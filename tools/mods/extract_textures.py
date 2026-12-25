#!/usr/bin/env python3
"""Decode the game's textures to PNG (for your own HD texture pack, README.md "HD textures").

    extract_textures.py [--files DIR] OUT_DIR [prefix ...]

Every TPL image on the disc (loose, LZ10-compressed or inside packs; Fonts/ sheets are left
out) is written as OUT_DIR/<path with "/" and ":" -> "_", extension dropped>_<index>.png
(the extension is kept where two files differ only in it: window_butai.cms_4.png),
the same names as the "png" column of texkeys.py, so build_pack.py can map upscaled copies
back to the game's texture keys. prefix: only sources below these paths (e.g. "Face/" "window/").
--files defaults to orig/RFEE01/files. The PNGs are game data: keep them out of git.
Pure Python (no dependencies); the full disc (~20,000 images) takes a while.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
from tpl import TPL, _iter_tpls, write_png  # noqa: E402
sys.path.insert(0, HERE)
from texkeys import file_filter, png_stems  # noqa: E402


def main(argv):
    files = os.path.join(ROOT, "orig", "RFEE01", "files")
    if argv[:1] == ["--files"]:
        files, argv = argv[1], argv[2:]
    if not argv:
        sys.exit(__doc__)
    out, prefixes = argv[0], tuple(argv[1:])
    files = os.path.realpath(files)
    os.makedirs(out, exist_ok=True)
    n = skipped = 0
    want = file_filter(files, prefixes)
    stems = png_stems([os.path.relpath(label, files).replace(os.sep, "/") for label, _raw in _iter_tpls(files, want)])
    for label, raw in _iter_tpls(files, want):
        rel = os.path.relpath(label, files).replace(os.sep, "/")
        if rel.startswith("Fonts/") or (prefixes and not rel.startswith(prefixes)):
            continue
        try:
            imgs = TPL(raw).images
        except Exception:  # noqa: BLE001
            skipped += 1
            continue
        for i, img in enumerate(imgs):
            name = stems[rel] + "_%d.png" % i
            dst = os.path.join(out, name)
            if os.path.exists(dst):
                continue
            try:
                w, h, rgba = img.decode()
            except Exception:  # noqa: BLE001
                skipped += 1
                continue
            write_png(dst, w, h, rgba)
            n += 1
    print("%d images -> %s (%d skipped)" % (n, out, skipped))


if __name__ == "__main__":
    main(sys.argv[1:])
