#!/usr/bin/env python3
"""Bake pixel-art sprites of the map units for the "unit sprites" mod (docs/port/UNIT_SPRITES.md).

    python3 tools/mods/sprite_bake.py OUT_MOD_DIR [--files orig/RFEE01/files] [--models mikaya1,archer1_le]
                                      [--ppt 32] [--colors 28] [--pitch 50] [--jobs N]

Every map model (ymu/<model>/) is posed with its own motions, drawn from 8 sides at the angle of the
map camera, reduced to few pixels and few colours, and outlined. The result is made from the user's own
disc: it is game data and must not be committed or shared.

Output: OUT_MOD_DIR/mod.json and OUT_MOD_DIR/sprites/<model>/sprite.json + <texture>/<motion>.png
(columns = frames, rows = directions). Needs numpy.
"""
import argparse
import json
import math
import os
import struct
import sys
import zlib
from concurrent.futures import ProcessPoolExecutor, as_completed

for _v in ("OPENBLAS_NUM_THREADS", "OMP_NUM_THREADS", "VECLIB_MAXIMUM_THREADS"):
    os.environ.setdefault(_v, "1")      # one process per model already uses the cores
import numpy as np  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "formats"))
import gmodel  # noqa: E402
import pack  # noqa: E402
import tpl  # noqa: E402

DIRECTIONS = 8
UNIT = 0.06             # map scale of a model unit in tiles (rE fn_800F7A98: 0.0001 * 0.06 * 100 * 100)
SS = 4                  # supersampling of the drawing
MAX_FRAMES = 12         # per motion
FRAME_STEP = 5.0        # one sprite frame for about this many frames of the motion
MAX_COLOURS = 254       # indexed PNG, 0 = transparent, 1 = outline


# ------------------------------------------------------------------ model -> triangles
class Unit:
    """A map model as flat arrays: per triangle corner the position, normal, node and texture coordinate."""

    def __init__(self, folder):
        p = pack.open_file(os.path.join(folder, "pack.cmp"))
        self.scene = gmodel.GScene(p.get("skeleton.g"))
        self.model = m = gmodel.GModel(p.get("body.gs"))
        self.motions = {}
        files = [(n, d) for n, d in p.items() if n.endswith(".ga")]
        for f in sorted(os.listdir(folder)):
            if f.endswith(".ga"):
                with open(os.path.join(folder, f), "rb") as h:
                    files.append((f, h.read()))
        for n, d in files:
            if gmodel.GAnim.check(d):
                self.motions[os.path.basename(n)[:-3]] = gmodel.GAnim(d)
        self.textures = {}
        for n, d in p.items():
            if n.endswith(".tpl"):
                self.textures[n[:-4]] = tpl.TPL(d)
        for f in sorted(os.listdir(folder)):
            if f.endswith(".tpl"):
                self.textures[f[:-4]] = tpl.TPL.from_file(os.path.join(folder, f))
        pos, nrm, node, uv, tex, wrap, col, env = [], [], [], [], [], [], [], []
        self.envelope = m.envelope
        for mesh in m.meshes:
            if mesh.uses_envelope and m.envelope is None:
                continue
            mat = m.materials[mesh.material] if 0 <= mesh.material < len(m.materials) else None
            layer = mat.layers[0] if mat and mat.layers else None
            for tri in mesh.triangles():
                for v in tri:
                    pos.append(v["pos"] if mesh.uses_envelope else m.positions[v["pos"]])
                    env.append(v["pos"] if mesh.uses_envelope else -1)
                    if mesh.uses_envelope or "nrm" not in v or not m.normals:
                        nrm.append((0.0, 0.0, 0.0))
                    else:
                        nrm.append(m.normals[v["nrm"]])
                    node.append(mesh.palette[v.get("pnmtx", 0) // 3] if mesh.palette else max(mesh.node, 0))
                    uv.append(m.texcoords[v["tex0"]] if "tex0" in v and m.texcoords else (0.0, 0.0))
                tex.append(layer.texture if layer else -1)
                wrap.append((layer.wrap_s, layer.wrap_t) if layer else (0, 0))
                col.append(mat.color0[:3] if mat else (255, 255, 255))
        self.env = np.array(env, np.int32)
        self.pos = np.array([(0, 0, 0) if e >= 0 else p for p, e in zip(pos, env)], np.float64).reshape(-1, 3)
        self.nrm = np.array(nrm, np.float64).reshape(-1, 3)
        self.node = np.array(node, np.int32)
        self.uv = np.array(uv, np.float64).reshape(-1, 3, 2)
        self.tex = np.array(tex, np.int32)
        self.wrap = np.array(wrap, np.int32).reshape(-1, 2)
        self.col = np.array(col, np.float64).reshape(-1, 3)

    def pose(self, anim, frame):
        """(corner positions, corner normals) in model space at a frame of a motion (None: rest pose)."""
        values = anim.sample(frame) if anim else None
        skin = np.array(self.scene.skin_matrices(self.scene.world_matrices(values)))
        pos = self.pos
        nrm = self.nrm
        if self.envelope is not None:
            skinned = self.envelope.skinned(self.scene, values)
            pos, nrm = pos.copy(), nrm.copy()
            for i in np.nonzero(self.env >= 0)[0]:
                pos[i], nrm[i] = skinned[self.env[i]]
        m = skin[self.node]
        out = np.einsum("nij,nj->ni", m[:, :, :3], pos) + m[:, :, 3]
        n = np.einsum("nij,nj->ni", m[:, :, :3], nrm)
        n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-9)
        return out.reshape(-1, 3, 3), n.reshape(-1, 3, 3)


def cameras(pitch):
    """Rotation model space -> view space (x right, y up, z to the camera) for each direction row.
    Row k: the camera stands k * 45 degrees from the front (+z) of the model towards its +x."""
    out = []
    p = math.radians(pitch)
    for k in range(DIRECTIONS):
        a = 2 * math.pi * k / DIRECTIONS
        back = np.array([math.sin(a) * math.cos(p), math.sin(p), math.cos(a) * math.cos(p)])
        right = np.array([math.cos(a), 0.0, -math.sin(a)])
        out.append(np.stack([right, np.cross(back, right), back]))
    return np.array(out)


# ------------------------------------------------------------------ drawing
class Shot:
    """What one drawn frame keeps: for each covered sample its sprite pixel, triangle, texture coordinate
    and light. Only the covered ones: a model has thousands of frames."""

    def __init__(self, h, w):
        self.shape = (h // SS, w // SS)
        self.at = np.zeros(0, np.int32)
        self.tri = np.zeros(0, np.int32)
        self.uv = np.zeros((0, 2), np.float32)
        self.light = np.zeros(0, np.float32)


def draw(unit, xyz, nrm, box, alpha):
    """Rasterise all triangles at once. xyz: (T, 3, 3) in samples (y down, z towards the camera)."""
    x0, y0, w, h = box
    shot = Shot(h, w)
    xy = xyz[:, :, :2] - (x0, y0)
    lo = np.clip(np.ceil(xy.min(1) - 0.5), 0, (w, h)).astype(int)
    hi = np.clip(np.floor(xy.max(1) - 0.5) + 1, 0, (w, h)).astype(int)
    size = np.maximum(hi - lo, 0)
    area = (xy[:, 1, 0] - xy[:, 0, 0]) * (xy[:, 2, 1] - xy[:, 0, 1]) - (xy[:, 2, 0] - xy[:, 0, 0]) * (xy[:, 1, 1] - xy[:, 0, 1])
    count = np.where(np.abs(area) > 1e-9, size[:, 0] * size[:, 1], 0)
    total = int(count.sum())
    if not total:
        return shot
    t = np.repeat(np.arange(len(xy)), count)
    k = np.arange(total) - np.repeat(np.cumsum(count) - count, count)
    px = lo[t, 0] + k % size[t, 0]
    py = lo[t, 1] + k // size[t, 0]
    a, b, c = xy[t, 0], xy[t, 1], xy[t, 2]
    x, y = px + 0.5, py + 0.5
    w1 = ((x - a[:, 0]) * (c[:, 1] - a[:, 1]) - (c[:, 0] - a[:, 0]) * (y - a[:, 1])) / area[t]
    w2 = ((b[:, 0] - a[:, 0]) * (y - a[:, 1]) - (x - a[:, 0]) * (b[:, 1] - a[:, 1])) / area[t]
    w0 = 1.0 - w1 - w2
    keep = (w0 >= -1e-9) & (w1 >= -1e-9) & (w2 >= -1e-9)
    t, px, py = t[keep], px[keep], py[keep]
    bary = np.stack([w0[keep], w1[keep], w2[keep]], 1)
    uv = np.einsum("ni,nij->nj", bary, unit.uv[t])
    seen = alpha.texels[texel_of(unit, alpha.sizes, t, uv), 3] >= 128
    t, px, py, bary, uv = t[seen], px[seen], py[seen], bary[seen], uv[seen]
    z = (bary * xyz[t, :, 2]).sum(1)
    nearest_at = np.full(w * h, -1, np.int32)
    order = np.argsort(z, kind="stable")          # the nearest sample is written last
    nearest_at[(py * w + px)[order]] = order
    hit = np.nonzero(nearest_at >= 0)[0]
    i = nearest_at[hit]
    n = np.einsum("ni,nij->nj", bary[i], nrm[t[i]])
    n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-9)
    sun = np.array([-0.45, 0.72, 0.53])           # from the upper left, in view space
    shot.at = (hit // w // SS * (w // SS) + hit % w // SS).astype(np.int32)
    shot.tri = t[i].astype(np.int32)
    shot.uv = uv[i].astype(np.float32)
    shot.light = (n @ sun).astype(np.float32)
    return shot


class Skin:
    """The pictures of one texture file as one row of texels, followed by the colour of each triangle
    (for the triangles without a picture)."""

    def __init__(self, unit, images):
        self.sizes = tuple((i.shape[1], i.shape[0]) for i in images)
        plain = np.full((len(unit.tex), 4), 255, np.float32)
        plain[:, :3] = unit.col
        self.texels = np.concatenate([i.reshape(-1, 4) for i in images] + [plain]).astype(np.float32)


def texel_of(unit, sizes, t, uv):
    """Which texel of a Skin with pictures of these sizes the samples of triangles t show."""
    wh = np.array(list(sizes) + [(1, 1)], np.int32)
    start = np.concatenate([[0], np.cumsum(wh[:-1, 0] * wh[:-1, 1])]).astype(np.int32)
    tex = np.where((unit.tex >= 0) & (unit.tex < len(sizes)), unit.tex, len(sizes))
    i = tex[t]
    column = []
    for k in range(2):
        size = wh[:, k][i]
        p = np.floor(uv[:, k] * size).astype(np.int32)
        wrap = unit.wrap[:, k][t]
        turn = p % (2 * size)
        column.append(np.where(wrap == 0, np.clip(p, 0, size - 1),
                               np.where(wrap == 1, p % size, np.where(turn >= size, 2 * size - 1 - turn, turn))))
    return np.where(i == len(sizes), start[-1] + t, start[i] + column[1] * wh[:, 0][i] + column[0])


def decode(texture):
    out = []
    for img in texture.images:
        w, h, rgba = img.decode()
        out.append(np.frombuffer(bytes(rgba), np.uint8).reshape(h, w, 4).astype(np.int32))
    return out


class Motion:
    """The shots of one motion (all of one size) joined, so that a texture is applied to all at once."""

    def __init__(self, shots):
        self.shape = (len(shots),) + shots[0].shape
        size = shots[0].shape[0] * shots[0].shape[1]
        self.at = np.concatenate([s.at + i * size for i, s in enumerate(shots)])
        self.tri = np.concatenate([s.tri for s in shots])
        self.uv = np.concatenate([s.uv for s in shots])
        light = np.concatenate([s.light for s in shots])
        # three steps of light, like a drawn sprite; the dark one is a little blue
        self.light = np.where(light > 0.45, 0, np.where(light > -0.15, 1, 2)).astype(np.uint8)
        self.cover = np.bincount(self.at, minlength=len(shots) * size)
        self.solid = self.cover >= SS * SS * 0.45
        self.texel = {}         # sizes of the pictures -> texel of each sample: the armies share it


LIGHT = np.array([[1.12, 1.12, 1.12], [0.94, 0.94, 0.94], [0.66, 0.67, 0.77]], np.float32)


def shrink(unit, motion, skin):
    """Samples -> colours of the solid sprite pixels: the average of the samples each one covers."""
    if skin.sizes not in motion.texel:
        motion.texel[skin.sizes] = texel_of(unit, skin.sizes, motion.tri, motion.uv)
    texel = motion.texel[skin.sizes]
    n = len(motion.cover)
    total = np.stack([np.bincount(motion.at, skin.texels[:, k][texel] * LIGHT[:, k][motion.light], n)[motion.solid]
                      for k in range(3)], 1)
    return np.clip(total / motion.cover[motion.solid][:, None], 0, 255)


# ------------------------------------------------------------------ colours
def palette_of(colours, n):
    """k-means in a space close to what the eye sees; deterministic."""
    pts = colours[:: max(1, len(colours) // 20000)] * (0.9, 1.2, 0.7)
    order = np.argsort(pts.sum(1), kind="stable")
    centres = pts[order[np.linspace(0, len(pts) - 1, n).astype(int)]]
    for _ in range(14):
        near = nearest(pts, centres)
        for k in range(n):
            mine = pts[near == k]
            if len(mine):
                centres[k] = mine.mean(0)
            else:                                  # unused: take the colour that fits worst
                centres[k] = pts[np.argmax(((pts - centres[near]) ** 2).sum(1))]
    return np.clip(centres / (0.9, 1.2, 0.7), 0, 255)


def nearest(pts, centres):
    # |p - c|^2 without the part that is the same for every colour of the palette
    return ((centres ** 2).sum(1)[None] - 2.0 * (pts @ centres.T)).argmin(1)


def outline(index, solid):
    """1-pixel dark line around the figure (4-neighbours), in colour 1. Arrays: picture, row, column."""
    grown = np.zeros_like(solid)
    grown[:, 1:] |= solid[:, :-1]
    grown[:, :-1] |= solid[:, 1:]
    grown[:, :, 1:] |= solid[:, :, :-1]
    grown[:, :, :-1] |= solid[:, :, 1:]
    index[grown & ~solid] = 1


def write_indexed(path, index, palette):
    h, w = index.shape
    raw = b"".join(b"\0" + index[y].astype(np.uint8).tobytes() for y in range(h))

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 3, 0, 0, 0))
                + chunk(b"PLTE", np.clip(np.round(palette), 0, 255).astype(np.uint8).tobytes())
                + chunk(b"tRNS", b"\0") + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


# ------------------------------------------------------------------ one model
def times(anim):
    span = max(anim.end_frame - anim.start_frame, 0)
    n = min(MAX_FRAMES, max(1, int(round(span / FRAME_STEP))))
    # frame i stands for [i, i + 1) / n of the motion: draw its middle
    return [anim.start_frame + span * (i + 0.5) / n for i in range(n)]


def bake(files, name, out, ppt, colours, pitch):
    unit = Unit(os.path.join(files, "ymu", name))
    if not len(unit.tex) or not unit.motions or not unit.textures:
        return name, 0, "no mesh, motion or texture"
    textures = {n: Skin(unit, decode(t)) for n, t in unit.textures.items() if t.images}
    alpha = next(iter(textures.values()))
    scale = UNIT * ppt * SS
    cams = cameras(pitch)
    shots = {}
    info = {}
    for motion, anim in unit.motions.items():
        poses = [unit.pose(anim, t) for t in times(anim)]
        views = []                                 # direction by direction, all frames of each
        lo, hi = np.array([1e9, 1e9]), np.array([-1e9, -1e9])
        for cam in cams:
            for pos, nrm in poses:
                v = pos @ cam.T * scale * (1, -1, 1)
                views.append((v, nrm @ cam.T))
                flat = v[:, :, :2].reshape(-1, 2)
                lo, hi = np.minimum(lo, flat.min(0)), np.maximum(hi, flat.max(0))
        lo = np.maximum(np.floor(lo / SS) - 2, -4 * ppt).astype(int)
        hi = np.minimum(np.ceil(hi / SS) + 2, 4 * ppt).astype(int)
        w, h = (int(c) for c in hi - lo)
        box = (lo[0] * SS, lo[1] * SS, w * SS, h * SS)
        shots[motion] = Motion([draw(unit, v, n, box, alpha) for v, n in views])
        info[motion] = {"frame": [w, h], "origin": [int(-lo[0]), int(-lo[1])]}
    base = os.path.join(out, "sprites", name)
    for tex, skin in textures.items():
        os.makedirs(os.path.join(base, tex), exist_ok=True)
        small = {m: shrink(unit, shot, skin) for m, shot in shots.items()}
        seen = np.concatenate(list(small.values()))
        if not len(seen):
            continue
        pal = palette_of(seen, min(colours, MAX_COLOURS))
        dark = pal[pal.sum(1).argsort()[: max(1, len(pal) // 5)]].mean(0) * 0.45
        table = np.concatenate([np.zeros((1, 3)), dark[None], pal])
        weight = np.array([0.9, 1.2, 0.7])
        for motion, colour in small.items():
            shot = shots[motion]
            count, h, w = shot.shape
            index = np.zeros(count * h * w, np.uint8)
            index[shot.solid] = nearest(colour * weight, pal * weight) + 2
            index = index.reshape(count, h, w)
            outline(index, shot.solid.reshape(count, h, w))
            n = count // DIRECTIONS
            sheet = index.reshape(DIRECTIONS, n, h, w).transpose(0, 2, 1, 3).reshape(DIRECTIONS * h, n * w)
            write_indexed(os.path.join(base, tex, motion + ".png"), sheet, table)
    with open(os.path.join(base, "sprite.json"), "w") as f:
        json.dump({"pixels_per_tile": ppt, "directions": DIRECTIONS, "texture": next(iter(textures)), "motions": info},
                  f, indent=1)
    return name, len(textures), ""


def manifest(out):
    path = os.path.join(out, "mod.json")
    if os.path.exists(path):
        return
    with open(path, "w") as f:
        json.dump({"id": "fe10.unit-sprites", "name": "2.5D sprites", "version": "1.0.0",
                   "description": "Units on the map are pixel-art sprites instead of 3D models. Made from your own "
                                  "disc: do not share this folder.", "default": True}, f, indent=2)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out")
    ap.add_argument("--files", default=os.path.join(HERE, "..", "..", "orig", "RFEE01", "files"))
    ap.add_argument("--models", default="", help="comma-separated ymu/ folders (default: all)")
    ap.add_argument("--ppt", type=int, default=32, help="sprite pixels per map tile")
    ap.add_argument("--colors", type=int, default=28)
    ap.add_argument("--pitch", type=float, default=50.0, help="angle of the map camera above the ground")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 2))
    a = ap.parse_args()
    ymu = os.path.join(a.files, "ymu")
    names = [n for n in a.models.split(",") if n] or sorted(
        d for d in os.listdir(ymu) if os.path.exists(os.path.join(ymu, d, "pack.cmp")))
    os.makedirs(os.path.join(a.out, "sprites"), exist_ok=True)
    manifest(a.out)
    failed = 0
    with ProcessPoolExecutor(a.jobs) as pool:
        jobs = {pool.submit(bake, a.files, n, a.out, a.ppt, a.colors, a.pitch): n for n in names}
        for i, job in enumerate(as_completed(jobs), 1):
            try:
                name, n, why = job.result()
            except Exception as e:  # one broken model must not stop the others
                name, n, why = jobs[job], 0, "%s: %s" % (type(e).__name__, e)
            failed += bool(why)
            print("[%d/%d] %s: %s" % (i, len(names), name, why or "%d textures" % n), flush=True)
    return 1 if failed == len(names) else 0


if __name__ == "__main__":
    sys.exit(main())
