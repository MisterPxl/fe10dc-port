#!/usr/bin/env python3
"""Pre-renders every glyph SVG a release package ships (Kenney Input Prompts, CC0, and our own
glyphs/) to a 512 px PNG next to it, so that build_button_icons.py needs no SVG renderer on the
player's computer (docs/port/RELEASE.md). Run with a Python that has cairosvg or resvg_py.

    prerender.py DIR [DIR ...]
"""
import io
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build_button_icons as b  # noqa: E402


def main():
    n = 0
    for root in sys.argv[1:]:
        for d, _ds, fs in os.walk(root):
            for f in fs:
                if f.endswith('.svg'):
                    p = os.path.join(d, f)
                    b.render_svg(p, 512).save(p[:-4] + '.png', optimize=True)
                    n += 1
    print('pre-rendered %d glyphs' % n)


if __name__ == '__main__':
    main()
