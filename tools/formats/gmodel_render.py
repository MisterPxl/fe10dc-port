#!/usr/bin/env python3
"""Draw a model of the disc from several sides, to look at it without the game (needs numpy).

    gmodel_render.py PACK.cmp|FOLDER OUT.png [--tpl F.tpl] [--anim ARC.pak:A.ga] [--frame N]
                     [--views front,left,back,right] [--box x0,y0,x1,y1] [--size 420] [--ids]

FOLDER is one of zu/ or ymu/. --box cuts the view in model units (across, up): --box=-2,6,2,10 is a head.
--ids gives each mesh a colour of its own and prints which is which. Pictures of the disc's models are
game data: do not commit or share them.
"""
import argparse
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gmodel  # noqa: E402
import pack  # noqa: E402
import tpl  # noqa: E402
from lz10 import load  # noqa: E402

VIEWS = {"front": 0, "left": 90, "back": 180, "right": 270, "half": 35, "halfback": 215}


def folder_files(path):
    """(PACK.cmp, texture file) of a unit folder or of a pack in one."""
    if not os.path.isdir(path):
        path, pk = os.path.dirname(path), path
    else:
        pk = os.path.join(path, "pack.cmp")
    t = os.path.join(path, os.path.basename(os.path.normpath(path)) + ".tpl")
    if not os.path.exists(t):
        t = next((os.path.join(path, f) for f in sorted(os.listdir(path)) if f.endswith(".tpl")), None)
    return pk, t


def textures(raw):
    out = []
    for im in tpl.TPL(raw).images:
        w, h, rgba = im.decode()
        out.append(np.frombuffer(bytes(rgba), np.uint8).reshape(h, w, 4).astype(np.float32))
    return out


def corners(model, scene, pose=None):
    """[(mesh, positions n*3*3, normals, uv n*3*2)] in model space."""
    world = scene.world_matrices(pose)
    env = model.envelope.skinned(scene, pose) if model.envelope else {}
    res = []
    for m in model.meshes:
        P, N, T = [], [], []
        for t in m.triangles():
            for v in t:
                if m.uses_envelope:
                    p, n = env[v["pos"]]
                else:
                    p, n = model.positions[v["pos"]], model.normals[v["nrm"]] if "nrm" in v else (0, 0, 1)
                    node = m.palette[v["pnmtx"] // 3] if m.palette else m.node
                    mat = world[node]
                    if m.palette:
                        mat = gmodel.mat_mul(mat, scene.nodes[node].inv_bind)
                    p, n = gmodel.mat_apply(mat, p), gmodel.mat_apply_dir(mat, n)
                P.append(p)
                N.append(n)
                T.append(model.texcoords[v["tex0"]] if "tex0" in v else (0, 0))
        res.append((m, *(np.array(a, np.float32).reshape(-1, 3, k) for a, k in ((P, 3), (N, 3), (T, 2)))))
    return res


def draw(parts, model, texs, angle, box, size, ids=False):
    a = np.radians(angle)
    right, fwd = np.array([np.cos(a), 0, -np.sin(a)]), np.array([np.sin(a), 0, np.cos(a)])
    sc = size / (box[3] - box[1])
    w, h = int((box[2] - box[0]) * sc), size
    img = np.full((h, w, 3), (70, 78, 92), np.float32)
    zbuf = np.full((h, w), -1e9, np.float32)
    light = fwd * .75 + right * .35 + np.array([0, .55, 0])
    light /= np.linalg.norm(light)
    for k, (m, P, N, T) in enumerate(parts):
        if not len(P) or m.flags & 0x10:
            continue
        mat = model.materials[m.material]
        tx = texs[mat.layers[0].texture] if mat.layers and mat.layers[0].texture < len(texs) else None
        X = (P @ right - box[0]) * sc
        Y = (box[3] - P[..., 1]) * sc
        Z = P @ fwd
        S = np.clip(N @ light, 0, 1) * .5 + .6
        area = (X[:, 1] - X[:, 0]) * (Y[:, 2] - Y[:, 0]) - (X[:, 2] - X[:, 0]) * (Y[:, 1] - Y[:, 0])
        flat = np.random.RandomState(k + 3).uniform(60, 255, 3)
        for i in np.nonzero(np.abs(area) > 1e-4)[0]:
            x, y = X[i], Y[i]
            x0, x1 = max(0, int(x.min())), min(w - 1, int(x.max()) + 1)
            y0, y1 = max(0, int(y.min())), min(h - 1, int(y.max()) + 1)
            if x0 > x1 or y0 > y1:
                continue
            gx, gy = np.meshgrid(np.arange(x0, x1 + 1) + .5, np.arange(y0, y1 + 1) + .5)
            b1 = ((gx - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (gy - y[0])) / area[i]
            b2 = ((x[1] - x[0]) * (gy - y[0]) - (gx - x[0]) * (y[1] - y[0])) / area[i]
            b0 = 1 - b1 - b2
            z = b0 * Z[i, 0] + b1 * Z[i, 1] + b2 * Z[i, 2]
            zb = zbuf[y0:y1 + 1, x0:x1 + 1]
            ok = (b0 >= -1e-4) & (b1 >= -1e-4) & (b2 >= -1e-4) & (z > zb)
            if not ok.any():
                continue
            B = np.stack([b0[ok], b1[ok], b2[ok]], 1)
            if tx is None or ids:
                col = np.tile(flat, (len(B), 1))
            else:
                uv = B @ T[i]
                th, tw = tx.shape[:2]
                c = tx[(uv[:, 1] * th).astype(int) % th, (uv[:, 0] * tw).astype(int) % tw]
                keep = c[:, 3] > 100
                yy, xx = np.nonzero(ok)
                ok = np.zeros_like(ok)
                ok[yy[keep], xx[keep]] = True
                B, col = B[keep], c[keep, :3]
            zb[ok] = z[ok]
            img[y0:y1 + 1, x0:x1 + 1][ok] = np.minimum(255, col * (B @ S[i])[:, None])
    return img.astype(np.uint8)


def sheet(model, scene, texs, views, box=None, size=420, pose=None, ids=False):
    parts = corners(model, scene, pose)
    if box is None:
        pts = np.concatenate([p[1].reshape(-1, 3) for p in parts if len(p[1])])
        r = np.abs(pts[:, [0, 2]]).max() * 1.03
        lo, hi = pts[:, 1].min(), pts[:, 1].max()
        box = (-r, lo - .02 * (hi - lo), r, hi + .02 * (hi - lo))
    return np.concatenate([draw(parts, model, texs, VIEWS[v] if v in VIEWS else float(v), box, size, ids)
                           for v in views], 1)


def save(path, img):
    h, w = img.shape[:2]
    rgba = np.dstack([img, np.full((h, w), 255, np.uint8)])
    tpl.write_png(path, w, h, rgba.tobytes())


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("model")
    ap.add_argument("out")
    ap.add_argument("--tpl")
    ap.add_argument("--anim")
    ap.add_argument("--frame", type=float, default=0)
    ap.add_argument("--views", default="front,left,back,right")
    ap.add_argument("--box")
    ap.add_argument("--size", type=int, default=420)
    ap.add_argument("--ids", action="store_true")
    a = ap.parse_args()
    pk, tx = folder_files(a.model)
    p = pack.open_file(pk)
    scene, model = gmodel.GScene(p.get("skeleton.g")), gmodel.GModel(p.get("body.gs"))
    pose = None
    if a.anim:
        arc, _, name = a.anim.rpartition(":")
        pose = gmodel.GAnim(pack.open_file(arc).get(name) if arc else load(name)).sample(a.frame)
    box = tuple(float(v) for v in a.box.split(",")) if a.box else None
    save(a.out, sheet(model, scene, textures(load(a.tpl or tx)), a.views.split(","), box, a.size, pose, a.ids))
    if a.ids:
        for k, m in enumerate(model.meshes):
            print(k, scene.nodes[m.node].name, model.materials[m.material].name,
                  "rgb", np.random.RandomState(k + 3).uniform(60, 255, 3).astype(int))


if __name__ == "__main__":
    main()
