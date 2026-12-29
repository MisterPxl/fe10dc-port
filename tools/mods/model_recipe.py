"""A battle model as the changes to the disc's models (docs/port/CHARACTER_MODELS.md).

A recipe holds what is new: colours, drawn pictures, new vertices, and by how much others moved. The rest it only names,
as places in files of the player's disc. port/editor/recipe.cpp makes the model from it when a campaign starts;
apply() does the same here. tools/mods/model_kit.py writes recipes.

Layout, big-endian, the whole file in LZ10 (docs/formats/campaign.md, "Battle models"):
    "FE10MDL1"
    u8 sources, each: u8 length and path, u32 size, u32 crc32
        a pack.cmp stands for the body.gs in it. Sources 0 and 1 are the pack and the .tpl of the model to change
    u32 size of the new body.gs, u32 steps, each:
        0 copy: u8 source, u32 place, u32 length
        1 new:  u32 length, bytes
        2 add:  u8 source, u32 place, u32 length, bytes to add to those of the source
    u32 pictures to write as RGB565, one bit each
    u16 layers, each: u8 picture, u8 kind, mask, then
        0 tint: u8 source, u8 picture, f32 gain, f32 plus, f32 least, u8 stops of f32 brightness and u8 r, g, b
        1 scale: 3 f32 for r, g, b
        2 draw: u8 r, g, b for each pixel
        3 fill: u8 r, g, b
      mask: u32 runs of u16 length - 1 and u8 strength, row by row over the picture
"""
import os
import struct
import sys
import zlib

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
import gmodel_render  # noqa: E402
import pack  # noqa: E402
from lz10 import compress, load  # noqa: E402

MAGIC = b"FE10MDL1"
TINT, SCALE, DRAW, FILL = range(4)
WINDOW = 12


def source(files, path):
    """The bytes that the steps and the checksum of a source are about."""
    path = os.path.join(files, *path.split("/"))
    return bytes(load(path)) if path.endswith(".tpl") else bytes(pack.open_file(path).get("body.gs"))


# ------------------------------------------------------------------ pictures
def light(a):
    """Brightness 0..1 of an RGBA picture."""
    return (a[..., :3].astype(np.float32) @ np.array([.3, .59, .11], np.float32)) / 255


def paint(now, layer, pictures):
    """One layer over the RGBA picture `now`. pictures: {source: the pictures of that file on the disc}."""
    _, kind, mask, what = layer
    if kind == TINT:
        src, picture, gain, plus, least, stops = what
        value = np.maximum(light(pictures[src][picture]) * np.float32(gain) + np.float32(plus), np.float32(least))
        x = [s[0] for s in stops]
        new = np.stack([np.interp(value, x, [s[1][k] for s in stops]) for k in range(3)], -1)
    elif kind == SCALE:
        new = np.minimum(255, now[..., :3] * np.array(what))
    else:
        new = np.broadcast_to(np.array(what, np.float32), now[..., :3].shape)
    a = mask[..., None] / 255.0
    now[..., :3] = np.floor(now[..., :3] * (1 - a) + new * a + .5).astype(np.uint8)


# ------------------------------------------------------------------ geometry
def steps(new, sources, moved):
    """[(kind, ...)] that make `new`. moved: {bytes of a vertex now: (source, its place there)}."""
    seen = {}
    for s, b in sources:
        for i in range(0, len(b) - WINDOW + 1):
            seen.setdefault(b[i:i + WINDOW], (s, i))
    raw = dict(sources)

    def length(s, i, p):
        n, b = 0, raw[s]
        while n < len(b) - i and n < len(new) - p:
            k = min(256, len(b) - i - n, len(new) - p - n)
            if b[i + n:i + n + k] == new[p + n:p + n + k]:
                n += k
                continue
            while b[i + n] == new[p + n]:
                n += 1
            break
        return n
    out, fresh, p, after = [], bytearray(), 0, None

    def flush():
        if fresh:
            out.append((1, bytes(fresh)))
            fresh.clear()
    while p < len(new):
        best = None
        if after:                              # go on where the last copy ended, over what a vertex changed
            s, i = after[0], after[1] + p - after[2]
            if 0 <= i < len(raw[s]) and (n := length(s, i, p)) >= WINDOW:
                best = (n, s, i)
        hit = seen.get(new[p:p + WINDOW])
        if hit and not best:
            best = (length(*hit, p),) + hit
        if best:
            flush()
            n, s, i = best
            out.append((0, s, i, n))
            after = (s, i, p)
            p += n
            continue
        for n in (12, 6, 4):
            old = moved.get(new[p:p + n])
            if old:
                flush()
                s, i = old
                out.append((2, s, i, bytes((a - b) & 255 for a, b in zip(new[p:p + n], raw[s][i:i + n]))))
                p += n
                break
        else:
            fresh.append(new[p])
            p += 1
    flush()
    return out


# ------------------------------------------------------------------ file
def _mask(m):
    flat = m.reshape(-1)
    at = np.flatnonzero(np.diff(flat)) + 1
    runs = []
    for a, b in zip(np.r_[0, at], np.r_[at, len(flat)]):
        while a < b:
            n = min(b - a, 65536)
            runs.append(struct.pack(">HB", n - 1, flat[a]))
            a += n
    return struct.pack(">I", len(runs)) + b"".join(runs)


def write(paths, files, body, moves, fine, layers):
    out = bytearray(MAGIC + bytes([len(paths)]))
    for p in paths:
        b = source(files, p)
        out += bytes([len(p)]) + p.encode("ascii") + struct.pack(">II", len(b), zlib.crc32(b))
    out += struct.pack(">II", len(body), len(moves))
    for m in moves:
        if m[0] == 1:
            out += struct.pack(">BI", 1, len(m[1])) + m[1]
        elif m[0] == 0:
            out += struct.pack(">BBII", *m)
        else:
            out += struct.pack(">BBII", 2, m[1], m[2], len(m[3])) + m[3]
    out += struct.pack(">IH", sum(1 << i for i in fine), len(layers))
    for picture, kind, mask, what in layers:
        out += bytes([picture, kind]) + _mask(mask)
        if kind == TINT:
            out += struct.pack(">BB3fB", *what[:5], len(what[5]))
            for value, colour in what[5]:
                out += struct.pack(">f3B", value, *colour)
        elif kind == SCALE:
            out += struct.pack(">3f", *what)
        else:
            out += np.asarray(what, np.uint8).tobytes()
    return compress(bytes(out))


def apply(recipe, files):
    """(body.gs, [RGBA picture]) of a recipe, with the disc's files in `files`."""
    from lz10 import decompress
    d, p = bytes(decompress(recipe)), 9

    def take(form):
        nonlocal p
        v = struct.unpack_from(">" + form, d, p)
        p += struct.calcsize(">" + form)
        return v if len(v) > 1 else v[0]
    if d[:8] != MAGIC:
        raise ValueError("not a recipe")
    raw, pictures = [], {}
    for i in range(d[8]):
        path = take("%ds" % take("B")).decode("ascii")
        raw.append(source(files, path))
        if take("II") != (len(raw[i]), zlib.crc32(raw[i])):
            raise ValueError("another disc: " + path)
        if path.endswith(".tpl"):
            pictures[i] = [t.astype(np.uint8) for t in gmodel_render.textures(raw[i])]
    size, n = take("II")
    body = bytearray()
    for _ in range(n):
        kind = take("B")
        if kind == 1:
            k = take("I")
            body += d[p:p + k]
            p += k
            continue
        s, i, k = take("BII")
        if kind == 0:
            body += raw[s][i:i + k]
        else:
            body += bytes((a + b) & 255 for a, b in zip(raw[s][i:i + k], d[p:p + k]))
            p += k
    if len(body) != size:
        raise ValueError("a recipe of another size")
    now = [t.copy() for t in pictures[1]]
    _, layers = take("IH")
    for _ in range(layers):
        picture, kind = take("BB")
        h, w = now[picture].shape[:2]
        runs = np.array([take("HB") for _ in range(take("I"))]).reshape(-1, 2)
        mask = np.repeat(runs[:, 1], runs[:, 0] + 1).reshape(h, w)
        if kind == TINT:
            what = take("BB3f")
            what += ([(take("f"), take("3B")) for _ in range(take("B"))],)
        elif kind == SCALE:
            what = take("3f")
        else:
            k = h * w * 3 if kind == DRAW else 3
            what = np.frombuffer(d, np.uint8, k, p).reshape((h, w, 3) if kind == DRAW else 3)
            p += k
        paint(now[picture], (picture, kind, mask, what), pictures)
    return bytes(body), now
