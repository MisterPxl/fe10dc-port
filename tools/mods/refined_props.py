#!/usr/bin/env python3
"""Refined props (mod "refined-props", Refined Map Props): rebuild faceted map props (barrels, wheels, column shafts) as round bodies.

Barrels (`brrl*.gs` and barrel components inside other models) are clusters of upright 6-sided
prisms with 4 rings and a lid; wheels are 8..12-sided rims (annuli) around a horizontal or
tilted axis; column shafts are 8-sided vertical prisms without lids. Every connected component
of every .gs in zmap/<map>/map.cmp and zbg/<bg>/bf.cmp|pak is tested (kind_of()); matching
ones are regenerated with more segments around:

* same rings (heights / radii); barrels get a Catmull-Rom belly through their rings;
* SEGMENTS columns around, a multiple of the original side count (corners stay on the circle);
* texture coordinates and vertex colours are interpolated inside the original face each new
  vertex lies on, so the texture keeps its layout, mirroring and seam;
* smooth normals of the surface of revolution.

Everything else (materials, groups, pointer table, other components) is kept; the new vertex
arrays and display lists are appended to the .gs data and the header/mesh offsets point at them.
See docs/port/REFINED_PROPS.md.

Usage:
  refined_props.py ORIG_FILES MODDIR [--segments 16] [--rows 2] [--kinds barrel,column,wheel]
                 [--maps bmap0101,...] [--no-bg] [--report TSV] [--dump-gs DIR] [--dump-obj DIR]

ORIG_FILES is the disc's files/ folder. Writes MODDIR/files/zmap/<map>/map.cmp and
MODDIR/files/zbg/<bg>/bf.* for every pack with a rounded prop, plus MODDIR/mod.ini.
The output is game data: keep it out of git.
"""
import concurrent.futures
import gc
import math
import multiprocessing
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "formats"))
from fullspeed import full_speed  # noqa: E402
from gmodel import GModel  # noqa: E402
from lz10 import compress_fast as lz10_compress, decompress, load  # noqa: E402
from mathfast import F as _FAST  # noqa: E402
from pack import Pack  # noqa: E402

_components = _FAST.get("components")
_around = _FAST.get("around") if sum([0.1] * 10) != 1.0 else None   # Python 3.12 adds floats up in another way
sys.path.insert(0, os.path.join(HERE, "..", "formats"))

# map/scene models (terrain, rooms, castles): only barrels are rounded inside them
SCENE_PREFIXES = ("bmap", "emap", "indr", "0105", "tutorial", "always")


# --------------------------------------------------------------------------- helpers
def lz10_literal(data):
    out = bytearray([0x10, len(data) & 0xFF, len(data) >> 8 & 0xFF, len(data) >> 16 & 0xFF])
    for i in range(0, len(data), 8):
        out.append(0)
        out += data[i:i + 8]
    while len(out) % 4:
        out.append(0)
    return bytes(out)


def build_pack(entries):
    """entries: [(name, bytes)] -> pack archive (names after the table, data 32-aligned)."""
    n = len(entries)
    head = 8 + 16 * n
    names = bytearray()
    noffs = []
    for name, _ in entries:
        noffs.append(head + len(names))
        names += (name if isinstance(name, bytes) else name.encode("ascii")) + b"\0"
    off = head + len(names)
    off = (off + 31) & ~31
    table = bytearray()
    blob = bytearray()
    for (name, data), noff in zip(entries, noffs):
        doff = off + len(blob)
        table += struct.pack(">4I", 0, noff, doff, len(data))
        blob += data
        while len(blob) % 32:
            blob.append(0)
    out = bytearray(b"pack" + struct.pack(">HH", n, 0)) + table + names
    while len(out) < off:
        out.append(0)
    return bytes(out + blob)


def norm(v):
    if len(v) == 2:
        x, y = v
        l = math.sqrt(x * x + y * y) or 1.0
        return x / l, y / l
    x, y, z = v
    l = math.sqrt(x * x + y * y + z * z) or 1.0
    return x / l, y / l, z / l


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def sub(a, b):
    return tuple([x - y for x, y in zip(a, b)])


def lerp(a, b, t):
    return tuple([x + (y - x) * t for x, y in zip(a, b)])


def bilerp(c00, c10, c01, c11, t, s):
    return lerp(lerp(c00, c10, t), lerp(c01, c11, t), s)


def catmull(p0, p1, p2, p3, s):
    """Uniform Catmull-Rom (Hermite form) on tuples."""
    s2, s3 = s * s, s * s * s
    h00, h10, h01, h11 = 2 * s3 - 3 * s2 + 1, s3 - 2 * s2 + s, -2 * s3 + 3 * s2, s3 - s2
    m1 = tuple((c - a) * 0.5 for a, c in zip(p0, p2))
    m2 = tuple((d - b) * 0.5 for b, d in zip(p1, p3))
    return tuple(h00 * b + h10 * u + h01 * c + h11 * w for b, u, c, w in zip(p1, m1, p2, m2))


def catmull_d(p0, p1, p2, p3, s):
    s2 = s * s
    d00, d10, d01, d11 = 6 * s2 - 6 * s, 3 * s2 - 4 * s + 1, -6 * s2 + 6 * s, 3 * s2 - 2 * s
    m1 = tuple((c - a) * 0.5 for a, c in zip(p0, p2))
    m2 = tuple((d - b) * 0.5 for b, d in zip(p1, p3))
    return tuple(d00 * b + d10 * u + d01 * c + d11 * w for b, u, c, w in zip(p1, m1, p2, m2))


# --------------------------------------------------------------------------- output arrays
class Arrays:
    """Attribute arrays = original arrays + appended entries (deduplicated after quantising)."""

    def __init__(self, model):
        self.m = model
        d = model.isb.data
        self.pos = [d[model.pos_off + 6 * i:model.pos_off + 6 * i + 6] for i in range(model.pos_count)]
        self.nrm = [d[model.nrm_off + 3 * i:model.nrm_off + 3 * i + 3] for i in range(model.nrm_count)]
        self.tex = [d[model.tex_off + 4 * i:model.tex_off + 4 * i + 4] for i in range(model.tex_count)]
        self.clr = [d[model.clr_off + 4 * i:model.clr_off + 4 * i + 4] for i in range(model.clr_count)] \
            if model.clr_off else []
        self.idx = {k: {} for k in ("pos", "nrm", "tex", "clr")}

    def _add(self, kind, raw):
        tab = self.idx[kind]
        i = tab.get(raw)
        if i is None:
            arr = getattr(self, kind)
            i = tab[raw] = len(arr)
            arr.append(raw)
        return i

    def add_pos(self, p):
        sc = 1 << self.m.pos_frac
        return self._add("pos", struct.pack(">3h", *[max(-32768, min(32767, round(c * sc))) for c in p]))

    def add_nrm(self, n):
        sc = 1 << self.m.nrm_frac
        return self._add("nrm", struct.pack(">3b", *[max(-128, min(127, round(c * sc))) for c in n]))

    def add_tex(self, t):
        sc = 1 << self.m.tex_frac
        return self._add("tex", struct.pack(">2h", *[max(-32768, min(32767, round(c * sc))) for c in t]))

    def add_clr(self, c):
        return self._add("clr", bytes([max(0, min(255, round(x))) for x in c]))


# --------------------------------------------------------------------------- barrel analysis
def components(tris):
    """Group triangles by shared position indices."""
    if _components:
        return _components(tris, "pos")
    parent = {}

    def find(x):
        p = parent.setdefault(x, x)
        while p != x:
            p = parent[x] = parent[p]
            x, p = p, parent[p]
        return x

    for t in tris:
        a = find(t[0]["pos"])
        for v in t[1:]:
            b = find(v["pos"])
            if a != b:
                parent[b] = a
    groups = {}
    for t in tris:
        groups.setdefault(find(t[0]["pos"]), []).append(t)
    return list(groups.values())


class Barrel:
    """One upright barrel: rings, corner angles and the original attributes per face corner."""

    def __init__(self, model, tris):
        self.ok = False
        P, T, C, N = model.positions, model.texcoords, model.colors, model.normals
        self.tris = tris
        self.mtx = tris[0][0].get("pnmtx", 0)
        pidx = sorted({v["pos"] for t in tris for v in t})
        ys = sorted({round(P[i][1], 3) for i in pidx})
        if len(ys) != 4:
            return        # (a barrel has 4 rings, see the end)
        self.ring_y = ys
        cx = sum(P[i][0] for i in pidx) / len(pidx)
        cz = sum(P[i][2] for i in pidx) / len(pidx)
        self.center = (cx, cz)
        radii = {}
        angs = []
        for i in pidx:
            j = ys.index(round(P[i][1], 3))
            r = math.hypot(P[i][0] - cx, P[i][2] - cz)
            radii.setdefault(j, []).append(r)
            angs.append(math.atan2(P[i][2] - cz, P[i][0] - cx))
        for j, rs in radii.items():
            if max(rs) - min(rs) > 0.05 * max(rs):
                return            # not round around a vertical axis
        self.ring_r = [sum(radii[j]) / len(radii[j]) for j in range(len(ys))]
        # distinct corner angles
        corners = []
        for a in sorted(angs):
            if not corners or a - corners[-1] > math.radians(3):
                corners.append(a)
        if len(corners) > 1 and corners[0] + 2 * math.pi - corners[-1] < math.radians(3):
            corners.pop()
        self.M = len(corners)
        if self.M < 5:
            return
        self.corners = corners

        def ai(i):
            a = math.atan2(P[i][2] - cz, P[i][0] - cx)
            return min(range(self.M), key=lambda k: abs(math.remainder(a - corners[k], 2 * math.pi)))

        def ri(i):
            return ys.index(round(P[i][1], 3))

        # corner attributes per side face (column a0 -> a0+1) and per cap vertex
        self.side = {}     # (a0, corner a, ring j) -> (uv, clr)
        self.cap = {}      # (ring j, corner a) -> (uv, clr)
        self.cap_rings = set()
        top, bot = len(ys) - 1, 0
        for t in tris:
            pi = [v["pos"] for v in t]
            if len(set(pi)) < 3:
                continue
            a = [ai(i) for i in pi]
            j = [ri(i) for i in pi]
            uv = [T[v["tex0"]] if "tex0" in v else (0.0, 0.0) for v in t]
            cl = [C[v["clr0"]] if "clr0" in v else (255, 255, 255, 255) for v in t]
            if len(set(j)) == 1 and j[0] in (top, bot):
                for k in range(3):
                    self.cap[(j[k], a[k])] = (uv[k], cl[k])
                self.cap_rings.add(j[0])
                continue
            sa = set(a)
            if len(sa) != 2:
                return       # a triangle spanning more than one face: unknown shape
            x, y = sorted(sa)
            a0 = y if (x == 0 and y == self.M - 1) else x
            for k in range(3):
                self.side[(a0, a[k], j[k])] = (uv[k], cl[k])
        # only the barrel shape: 6 sides, 4 rings, lid on top
        self.ok = self.M == 6 and len(ys) == 4 and self.cap_rings == {top}

    # profile: (y, r) Catmull-Rom through the rings, reflected end points
    def profile(self, p):
        pts = list(zip(self.ring_y, self.ring_r))
        n = len(pts)
        j = min(int(p), n - 2)
        s = p - j

        def P(k):
            if k < 0:
                return tuple(2 * a - b for a, b in zip(pts[0], pts[1]))
            if k >= n:
                return tuple(2 * a - b for a, b in zip(pts[n - 1], pts[n - 2]))
            return pts[k]
        args = (P(j - 1), P(j), P(j + 1), P(j + 2), s)
        return catmull(*args), catmull_d(*args)

    def build(self, arr, segments, rows, out_tris, cap_rings=1):
        M = self.M
        k = max(1, -(-segments // M))
        cx, cz = self.center
        nring = len(self.ring_y)
        top, bot = nring - 1, 0
        step = 2 * math.pi / M
        # ring order around: corners sorted ascending; face a0 spans corners[a0]..corners[a0]+step
        verts = {}

        def side_vertex(a0, t, p):
            (y, r), (dy, dr) = self.profile(p)
            th = self.corners[a0] + step * t
            pos = (cx + r * math.cos(th), y, cz + r * math.sin(th))
            nr, ny = norm((dy, -dr))
            n = (nr * math.cos(th), ny, nr * math.sin(th))
            j = min(int(p), nring - 2)
            s = p - j
            if s > 1 - 1e-9 and j == nring - 2:
                s = 1.0
            # rim blend toward the cap (as the original shares the rim normal with the lid)
            for cr, cd in ((top, 1.0), (bot, -1.0)):
                if cr in self.cap_rings:
                    w = max(0.0, 1.0 - abs(p - cr) * rows) if rows else (1.0 if abs(p - cr) < 1e-6 else 0.0)
                    if w > 0:
                        n = norm(lerp(n, norm((n[0], n[1] + cd * 1.0, n[2])), w))
            a1 = (a0 + 1) % M
            c = [self.side.get((a0, a, jj)) for a, jj in ((a0, j), (a1, j), (a0, j + 1), (a1, j + 1))]
            if None in c:
                return None
            uv = bilerp(c[0][0], c[1][0], c[2][0], c[3][0], t, s)
            cl = bilerp(c[0][1], c[1][1], c[2][1], c[3][1], t, s)
            return (arr.add_pos(pos), arr.add_nrm(n), arr.add_clr(cl), arr.add_tex(uv), self.mtx), pos, n

        nrow = (nring - 1) * rows
        for a0 in range(M):
            grid = {}
            for ci in range(k + 1):
                for ri in range(nrow + 1):
                    v = side_vertex(a0, ci / k, ri / rows)
                    if v is None:
                        break
                    grid[(ci, ri)] = v
            for ci in range(k):
                for ri in range(nrow):
                    q = [grid.get(x) for x in ((ci, ri), (ci + 1, ri), (ci + 1, ri + 1), (ci, ri + 1))]
                    if None in q:
                        continue
                    emit_quad(out_tris, q)
        # caps
        for cr in sorted(self.cap_rings):
            cd = 1.0 if cr == top else -1.0
            (y, r), _ = self.profile(float(cr))
            capc = [self.cap.get((cr, a)) for a in range(M)]
            if None in capc:
                continue
            uvc = tuple(sum(c[0][i] for c in capc) / M for i in range(2))
            clc = tuple(sum(c[1][i] for c in capc) / M for i in range(4))
            rim_n = {}
            nr_rings = cap_rings
            rings = []
            for fi in range(nr_rings + 1):
                f = fi / nr_rings
                ring = []
                for a0 in range(M):
                    a1 = (a0 + 1) % M
                    for ci in range(k):
                        t = ci / k
                        th = self.corners[a0] + step * t
                        pos = (cx + f * r * math.cos(th), y, cz + f * r * math.sin(th))
                        uv = lerp(uvc, lerp(capc[a0][0], capc[a1][0], t), f)
                        cl = lerp(clc, lerp(capc[a0][1], capc[a1][1], t), f)
                        # rim normal = the side's rim normal; centre = straight up/down
                        (_, _), (dy, dr) = self.profile(float(cr))
                        nr, ny = norm((dy, -dr))
                        side_n = (nr * math.cos(th), ny, nr * math.sin(th))
                        rn = norm(lerp(side_n, norm((side_n[0], side_n[1] + cd, side_n[2])), 1.0))
                        n = norm(lerp((0.0, cd, 0.0), rn, f))
                        ring.append(((arr.add_pos(pos), arr.add_nrm(n), arr.add_clr(cl), arr.add_tex(uv), self.mtx),
                                     pos, n))
                rings.append(ring)
            L = len(rings[1])
            for fi in range(nr_rings):
                inner, outer = rings[fi], rings[fi + 1]
                for i in range(L):
                    i2 = (i + 1) % L
                    if fi == 0:
                        emit_tri(out_tris, [inner[0], outer[i], outer[i2]])
                    else:
                        emit_quad(out_tris, [inner[i], inner[i2], outer[i2], outer[i]])


class Prism:
    """A faceted body of revolution without lids: every triangle lies on a quad between two
    neighbouring corners and two rings. Covers column shafts (vertical, rings = heights) and
    wheel rims (horizontal axis, an annulus: rings = (depth, radius) pairs: tyre, inner
    band, front and back face). The new body keeps every ring (no profile change); only the
    corners become SEGMENTS columns on the circle. UV/colour are interpolated inside the
    original face, normals keep their axial/radial parts and turn with the new angle."""

    def __init__(self, model, tris, axes=(1, 0, 2), min_m=6, max_m=12):
        self.ok = False
        self.mtx = tris[0][0].get("pnmtx", 0)
        P, T, C, N = model.positions, model.texcoords, model.colors, model.normals
        pidx = sorted({v["pos"] for t in tris for v in t})
        if len(pidx) < min_m:
            return        # fewer points than corners asked for
        for ax in axes:
            if _around and not _around(P, pidx, 3 if ax == "pca" else ax, min_m, max_m):
                continue
            if self._fit(P, pidx, ax, min_m, max_m) and self._faces(tris, T, C, N):
                self.ok = True
                return

    def _faces(self, tris, T, C, N):
        corner_of, ring_of = self.corner_of, self.ring_of
        M = self.M
        self.face = {}     # (a0, ring pair) -> {(corner, ring): (uv, clr, (nh, nr))}
        for t in tris:
            pi = [v["pos"] for v in t]
            if len(set(pi)) < 3:
                continue
            a = [corner_of[i] for i in pi]
            j = [ring_of[i] for i in pi]
            sa, sj = set(a), set(j)
            if len(sa) != 2 or len(sj) != 2:
                return False
            x, y = sorted(sa)
            if y - x == 1:
                a0 = x
            elif x == 0 and y == M - 1:
                a0 = y
            else:
                return False
            key = (a0, tuple(sorted(sj)))
            fd = self.face.setdefault(key, {})
            for k, v in enumerate(t):
                uv = T[v["tex0"]] if "tex0" in v else (0.0, 0.0)
                cl = C[v["clr0"]] if "clr0" in v else (255, 255, 255, 255)
                n = N[v["nrm"]] if "nrm" in v else (0.0, 1.0, 0.0)
                fd[(a[k], j[k])] = (uv, cl, self._local_n(n, self.corners[a[k]]))
        for key, fd in self.face.items():
            if len(fd) != 4:
                return False
        return True

    def _fit(self, P, pidx, ax, min_m, max_m):
        pts0 = [P[i] for i in pidx]
        if ax == "pca":
            E = pca_axis(pts0)
            if E is None:
                return False
        else:
            o0, o1 = [i for i in (0, 1, 2) if i != ax]
            E = [tuple(1.0 if k == i else 0.0 for k in range(3)) for i in (ax, o0, o1)]
        (a0, a1, a2), (b0, b1, b2), (d0, d1, d2) = E
        pts = [(x * a0 + y * a1 + z * a2, x * b0 + y * b1 + z * b2, x * d0 + y * d1 + z * d2) for x, y, z in pts0]   # (h, x, y)
        ax, o0, o1 = 0, 1, 2
        c0 = sum(p[o0] for p in pts) / len(pts)
        c1 = sum(p[o1] for p in pts) / len(pts)
        hs = [p[ax] for p in pts]
        rs = [math.hypot(p[o0] - c0, p[o1] - c1) for p in pts]
        rmax = max(rs)
        size = max(rmax, max(hs) - min(hs))
        if rmax <= 0 or min(rs) < 0.2 * rmax:
            return False
        tol_h = 0.01 * size
        # rings: cluster by height, then by radius
        levels = []
        for i in sorted(range(len(pts)), key=lambda i: hs[i]):
            if levels and hs[i] - levels[-1][-1][0] <= tol_h:
                levels[-1].append((hs[i], i))
            else:
                levels.append([(hs[i], i)])
        rings = []
        ring_of = {}
        for lev in levels:
            byr = sorted(lev, key=lambda e: rs[e[1]])
            groups = []
            for h, i in byr:
                if groups and rs[i] - rs[groups[-1][-1]] <= 0.05 * rmax:
                    groups[-1].append(i)
                else:
                    groups.append([i])
            for g in groups:
                rr = [rs[i] for i in g]
                if max(rr) - min(rr) > 0.04 * max(rr):
                    return False
                for i in g:
                    ring_of[pidx[i]] = len(rings)
                rings.append((sum(hs[i] for i in g) / len(g), sum(rr) / len(rr)))
        angs = sorted(math.atan2(p[o1] - c1, p[o0] - c0) for p in pts)
        corners = []
        for a in angs:
            if not corners or a - corners[-1] > math.radians(4):
                corners.append(a)
        if len(corners) > 1 and corners[0] + 2 * math.pi - corners[-1] < math.radians(4):
            corners.pop()
        M = len(corners)
        if not (min_m <= M <= max_m):
            return False
        step = 2 * math.pi / M
        for k in range(M):
            gap = (corners[(k + 1) % M] - corners[k]) % (2 * math.pi)
            if abs(gap - step) > 0.2 * step:
                return False
        corner_of = {}
        for i, p in zip(pidx, pts):
            a = math.atan2(p[o1] - c1, p[o0] - c0)
            corner_of[i] = min(range(M), key=lambda k: abs(math.remainder(a - corners[k], 2 * math.pi)))
        self.E, self.c0, self.c1 = E, c0, c1
        self.rings, self.ring_of, self.corners, self.corner_of, self.M = rings, ring_of, corners, corner_of, M
        self.rmax = rmax
        return True

    def _comb(self, a, b, c):
        (x0, x1, x2), (y0, y1, y2), (z0, z1, z2) = self.E
        return a * x0 + b * y0 + c * z0, a * x1 + b * y1 + c * z1, a * x2 + b * y2 + c * z2

    def _vec(self, h, r, th):
        return self._comb(h, self.c0 + r * math.cos(th), self.c1 + r * math.sin(th))

    def _local_n(self, n, th):
        x, y, z = n
        d0, d1, d2 = [0 + x * a + y * b + z * c for a, b, c in self.E]
        return (d0, d1 * math.cos(th) + d2 * math.sin(th))

    def _world_n(self, nh, nr, th):
        return norm(self._comb(nh, nr * math.cos(th), nr * math.sin(th)))

    def build(self, arr, segments, rows, out_tris):
        M = self.M
        k = max(1, -(-segments // M))
        step = 2 * math.pi / M
        for (a0, (j1, j2)), fd in sorted(self.face.items()):
            a1 = (a0 + 1) % M
            col = []
            for ci in range(k + 1):
                t = ci / k
                th = self.corners[a0] + step * t
                pair = []
                for j in (j1, j2):
                    h, r = self.rings[j]
                    c0, c1 = fd[(a0, j)], fd[(a1, j)]
                    uv = lerp(c0[0], c1[0], t)
                    cl = lerp(c0[1], c1[1], t)
                    nh, nr = lerp(c0[2], c1[2], t)
                    pos = self._vec(h, r, th)
                    n = self._world_n(nh, nr, th)
                    pair.append(((arr.add_pos(pos), arr.add_nrm(n), arr.add_clr(cl), arr.add_tex(uv), self.mtx),
                                 pos, n))
                col.append(pair)
            for ci in range(k):
                emit_quad(out_tris, [col[ci][0], col[ci + 1][0], col[ci + 1][1], col[ci][1]])


def pca_axis(pts):
    """Orthonormal frame (axis = direction of least spread, two in-plane vectors) or None."""
    n = len(pts)
    m0, m1, m2 = (sum([p[i] for p in pts]) / n for i in range(3))
    q = [(x - m0, y - m1, z - m2) for x, y, z in pts]
    xx, xy, xz = sum([x * x for x, _, _ in q]) / n, sum([x * y for x, y, _ in q]) / n, sum([x * z for x, _, z in q]) / n
    yy, yz, zz = sum([y * y for _, y, _ in q]) / n, sum([y * z for _, y, z in q]) / n, sum([z * z for _, _, z in q]) / n
    tr = xx + yy + zz
    if tr <= 0:
        return None
    # tr * identity - covariance
    a0, a1, a2, b1, b2, c2 = tr - xx, 0.0 - xy, 0.0 - xz, tr - yy, 0.0 - yz, tr - zz
    x = y = z = 0.577
    for _ in range(200):
        u, v, w = 0.0 + a0 * x + a1 * y + a2 * z, 0.0 + a1 * x + b1 * y + b2 * z, 0.0 + a2 * x + b2 * y + c2 * z
        l = math.sqrt(u * u + v * v + w * w) or 1.0
        u, v, w = u / l, v / l, w / l
        if u == x and v == y and w == z:   # and so it stays
            break
        x, y, z = u, v, w
    v = (x, y, z)
    a = v
    t = (1.0, 0.0, 0.0) if abs(a[0]) < 0.9 else (0.0, 1.0, 0.0)
    e0 = norm(cross(a, t))
    e1 = norm(cross(a, e0))
    return [a, e0, e1]


# --------------------------------------------------------------------------- what to round
def kind_of(model_name, comp, model):
    """Pick a rebuild for one connected component, or None to keep it.

    * barrels (any model): 6 sides, 4 rings, lid on top -> Barrel (belly profile)
    * prop models only (not map/scene models): column shafts (vertical, 8 sides, no lid)
      and wheel rims (8..12-sided annulus around a horizontal axis) -> Prism."""
    b = Barrel(model, comp)
    if b.ok:
        return "barrel", b, max(b.ring_r)
    if model_name.startswith(SCENE_PREFIXES):
        return None
    p = Prism(model, comp, axes=(1,), min_m=8, max_m=8)
    if p.ok and len(p.rings) >= 3 and p.rmax <= 0.8 and all(r[1] > 0.3 * p.rmax for r in p.rings):
        return "column", p, p.rmax
    p = Prism(model, comp, axes=(0, 2, "pca"), min_m=8, max_m=12)
    if p.ok and 3 <= len(p.rings) <= 8 and min(r[1] for r in p.rings) > 0.5 * p.rmax and p.rmax <= 2.0 \
            and abs(p.E[0][1]) < 0.7:   # wheels stand: axis not vertical
        return "wheel", p, p.rmax
    return None


def segments_for(kind, radius, M, base):
    """Segment count: enough that the silhouette is round at map and close-up camera, not more.
    base = 16 (CLI --segments); bigger bodies (r > 1.2 model units = 0.24 tile) get 1.5x."""
    if kind == "column":
        base = min(base, 16)   # slim shafts / balusters: 16 is round enough even close up
    n = base if radius <= 1.2 else int(base * 1.5)
    return M * max(1, -(-n // M))


def emit_tri(out, vs):
    """vs: [(indices, pos, nrm)]; order so GX sees it front-facing: (v1-v0)x(v2-v0) points
    against the outward normal (checked on the original barrel faces)."""
    a, b, c = vs
    if a[0][0] in (b[0][0], c[0][0]) or b[0][0] == c[0][0]:
        return
    (ax, ay, az), (bx, by, bz), (cx, cy, cz) = a[1], b[1], c[1]
    ux, uy, uz, vx, vy, vz = bx - ax, by - ay, bz - az, cx - ax, cy - ay, cz - az
    n, o, p = a[2], b[2], c[2]
    if (uy * vz - uz * vy) * (n[0] + o[0] + p[0]) + (uz * vx - ux * vz) * (n[1] + o[1] + p[1]) \
            + (ux * vy - uy * vx) * (n[2] + o[2] + p[2]) > 0:
        b, c = c, b
    out.append((a[0], b[0], c[0]))


def emit_quad(out, q):
    emit_tri(out, [q[0], q[1], q[2]])
    emit_tri(out, [q[0], q[2], q[3]])


# --------------------------------------------------------------------------- model rebuild
def rebuild_gs(raw, name="", segments=16, rows=2, report=None, kinds=("barrel", "column", "wheel")):
    """Returns the new .gs bytes, or None when nothing in the model is rounded."""
    m = GModel(raw)
    found = []       # per mesh: its layout, [(component, the body to round or None)]
    for me in m.meshes:
        names = [n for n, _ in me.vertex_layout()]
        tris = list(me.triangles())
        if not me.uses_envelope and all(n in ("pnmtx", "pos", "nrm", "clr0", "tex0") for n in names):
            comps = [(c, kind_of(name, c, m)) for c in components(tris)]
        else:
            comps = [(tris, None)]
        found.append((me, names, [(c, k if k and k[0] in kinds else None) for c, k in comps]))
    if not any(k for _, _, comps in found for _, k in comps):   # most models
        if report is not None:
            report.extend((None, 0, 0, len(c), len(c)) for _, _, comps in found for c, _ in comps)
        return None
    arr = Arrays(m)
    d = bytearray(m.isb.data)
    new_dls = []
    stats = []
    for me, names, comps in found:
        out = []
        for comp, k in comps:
            if k:
                kind, body, radius = k
                nb = len(out)
                body.build(arr, segments_for(kind, radius, body.M, segments), rows, out)
                stats.append((kind, body.M, segments_for(kind, radius, body.M, segments), len(comp), len(out) - nb))
            else:
                for t in comp:
                    out.append(tuple([(v["pos"], v.get("nrm", 0), v.get("clr0", 0), v.get("tex0", 0),
                                       v.get("pnmtx", 0)) for v in t]))
                stats.append((None, 0, 0, len(comp), len(comp)))
        new_dls.append((me, names, out))
    if report is not None:
        report.extend(stats)
    for me, names, out in new_dls:
        if len(out) > 21845:      # one GX triangle list (u16 vertex count); keep such models original
            raise ValueError("mesh too large after rounding (%d triangles)" % len(out))
    for kind in ("pos", "nrm", "tex", "clr"):
        if len(getattr(arr, kind)) > 0xFFFF:
            raise ValueError("too many %s entries" % kind)

    def append(blob):
        while len(d) % 32:
            d.append(0)
        off = len(d)
        d.extend(blob)
        return off

    pos_off = append(b"".join(arr.pos))
    nrm_off = append(b"".join(arr.nrm))
    tex_off = append(b"".join(arr.tex))
    clr_off = append(b"".join(arr.clr)) if arr.clr else 0
    struct.pack_into(">4I", d, 0x24, pos_off, nrm_off, tex_off, clr_off)
    struct.pack_into(">4H", d, 0x4C, len(arr.pos), len(arr.nrm), len(arr.tex), len(arr.clr))
    for me, names, out in new_dls:
        dl = bytearray()
        pack = struct.Struct(">" + "".join("B" if nm == "pnmtx" else "H" for nm in names)).pack
        order = [("pos", "nrm", "clr0", "tex0", "pnmtx").index(nm) for nm in names]
        for ti, t in enumerate(out):
            if ti % 21845 == 0:      # GX vertex count is u16: one triangle list per 21845 triangles
                dl += struct.pack(">BH", 0x90, 3 * min(21845, len(out) - ti))
            for v in t:
                dl += pack(*[v[i] for i in order])
        while len(dl) % 32:
            dl.append(0)
        off = append(bytes(dl))
        struct.pack_into(">II", d, me.offset + 0x14, off, len(dl))
    while len(d) % 32:
        d.append(0)
    # bounds (header + groups) from the new positions
    sc = 1.0 / (1 << m.pos_frac)
    pts = [tuple(c * sc for c in struct.unpack(">3h", p)) for p in arr.pos]
    lo = tuple(min(p[i] for p in pts) for i in range(3))
    hi = tuple(max(p[i] for p in pts) for i in range(3))
    old = struct.unpack_from(">6f", d, 0x0C)
    if old[0] != 10000.0 and old != (0.0,) * 6:
        nb = tuple(min(a, b) for a, b in zip(old[0:3], lo)) + tuple(max(a, b) for a, b in zip(old[3:6], hi))
        struct.pack_into(">6f", d, 0x0C, *nb)
    for g in m.groups:
        gb = struct.unpack_from(">6f", d, g.offset + 4)
        if gb == (0.0,) * 6:
            continue
        nb = tuple(min(a, b) for a, b in zip(gb[0:3], lo)) + tuple(max(a, b) for a, b in zip(gb[3:6], hi))
        struct.pack_into(">6f", d, g.offset + 4, *nb)

    isb = m.isb
    head = bytearray(raw[:0x20])
    ptrs = struct.pack(">%dI" % isb.pointer_count, *isb.pointers)
    tail = raw[0x20 + isb.data_size + 4 * isb.pointer_count:]
    body = bytes(d) + ptrs + tail
    struct.pack_into(">II", head, 0, 0x20 + len(body), len(d))
    return bytes(head) + body


def dump_obj(raw, path):
    m = GModel(raw)
    with open(path, "w") as f:
        for p in m.positions:
            f.write("v %f %f %f\n" % p)
        for n in m.normals:
            f.write("vn %f %f %f\n" % n)
        for t in m.texcoords:
            f.write("vt %f %f\n" % (t[0], 1 - t[1]))
        for me in m.meshes:
            for t in me.triangles():
                f.write("f %s\n" % " ".join("%d/%d/%d" % (v["pos"] + 1, v["tex0"] + 1, v["nrm"] + 1)
                                            for v in reversed(t)))


def map_instances(zdir, mp):
    """{model name: placed instance count} from map.bin (mapdata.py); the map model itself = 1."""
    try:
        import mapdata
        md = mapdata.open_file(os.path.join(zdir, mp)).to_dict()
    except Exception:
        return {}
    cnt = {}
    for i in md["mapinst"]:
        cnt[i["model"]] = cnt.get(i["model"], 0) + 1
    for dsc in md["mapdesc"]:
        cnt.setdefault(dsc["model"], 1 if dsc["model"].startswith(mp) else 0)
    return cnt


# --------------------------------------------------------------------------- main
def do_job(job, a, kinds):
    """one pack (a map or a battle background): (log lines, report rows, packs written)"""
    mp, src, rel, compressed, segs, where = job
    gc.disable()   # millions of small tuples and hardly any circles: looking for those takes long
    gc.collect()
    inst = map_instances(*where)
    rep_rows = []
    log = []
    pk = Pack(load(src) if compressed else open(src, "rb").read())
    names = pk.names()
    entries = []
    any_new = False
    tri_old = tri_new = 0
    for i, n in enumerate(names):
        data = pk.get(n)
        noff = struct.unpack_from(">I", pk.raw, 8 + 16 * i + 4)[0]
        rawname = pk.raw[noff:pk.raw.index(b"\0", noff)]   # may be Shift-JIS
        if n.endswith(".gs"):
            rep = []
            try:
                new = rebuild_gs(data, n[:-3], segs, a.rows, rep, kinds)
            except Exception as e:
                log.append("%s/%s: skipped (%s)" % (mp, n, e))
                new = None
                rep = []
            cnt = inst.get(n[:-3], 0)
            told = sum(r[3] for r in rep) if rep else 0
            tnew = sum(r[4] for r in rep) if new else told
            tri_old += told * cnt
            tri_new += tnew * cnt
            if new is not None:
                kc = {}
                for r in rep:
                    if r[0]:
                        kc[r[0]] = kc.get(r[0], 0) + 1
                sg = sorted({r[2] for r in rep if r[0]})
                log.append("%s/%s x%d: %s, segments %s, triangles %d -> %d, %d -> %d bytes" % (
                    mp, n, cnt, kc, sg, told, tnew, len(data), len(new)))
                rep_rows.append((mp, n[:-3], cnt, ",".join("%s=%d" % kv for kv in sorted(kc.items())),
                                 told, tnew))
                if a.dump_obj:
                    os.makedirs(a.dump_obj, exist_ok=True)
                    dump_obj(data, os.path.join(a.dump_obj, "%s_%s_old.obj" % (mp, n[:-3])))
                    dump_obj(new, os.path.join(a.dump_obj, "%s_%s_new.obj" % (mp, n[:-3])))
                if a.dump_gs:
                    os.makedirs(a.dump_gs, exist_ok=True)
                    open(os.path.join(a.dump_gs, "%s_%s_new.gs" % (mp, n[:-3])), "wb").write(new)
                GModel(new)   # parses back
                data = new
                any_new = True
        entries.append((rawname, data))
    if any_new:
        log.append("%s: placed triangles %d -> %d (+%d)" % (mp, tri_old, tri_new, tri_new - tri_old))
        rep_rows.append((mp, "*", 0, "total", tri_old, tri_new))
    if not any_new or not a.moddir:
        return log, rep_rows, 0
    out = os.path.join(a.moddir, "files", rel)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "wb") as f:
        packed = build_pack(entries)
        if compressed:
            comp = lz10_compress(packed)
            assert decompress(comp) == packed
            f.write(comp)
        else:
            f.write(packed)
    return log, rep_rows, 1


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("orig_files")
    ap.add_argument("moddir", nargs="?", default="")
    ap.add_argument("--segments", type=int, default=16,
                    help="segments around for small bodies (r <= 0.24 tile); bigger ones get 1.5x; "
                         "rounded up to a multiple of the original side count")
    ap.add_argument("--rows", type=int, default=2, help="barrel sub-rings per original ring span")
    ap.add_argument("--kinds", default="barrel,column,wheel")
    ap.add_argument("--maps", default="", help="comma list of zmap folders (default: all)")
    ap.add_argument("--no-bg", dest="bg", action="store_false", help="skip the battle backgrounds (zbg)")
    ap.add_argument("--dump-obj", default="")
    ap.add_argument("--dump-gs", default="", help="write original/new .gs files here (for propview.py)")
    ap.add_argument("--report", default="", help="write a TSV: map, model, kind counts, triangles")
    ap.add_argument("--jobs", type=int, default=max(1, min(8, (os.cpu_count() or 2) - 1)),
                    help="processes (default: every core but one, at most 8: each needs up to 400 MB)")
    ap.add_argument("--progress", action="store_true", help="PROGRESS lines for build_all.py")
    a = ap.parse_args(argv)
    kinds = tuple(a.kinds.split(","))
    jobs = []      # (label, src, out relative to files/, compressed, segments, map folder)
    zdir = os.path.join(a.orig_files, "zmap")
    maps = a.maps.split(",") if a.maps else sorted(os.listdir(zdir))
    for mp in maps:
        src = os.path.join(zdir, mp, "map.cmp")
        if os.path.exists(src):
            jobs.append((mp, src, "zmap/%s/map.cmp" % mp, True, a.segments, (zdir, mp)))
    bdir = os.path.join(a.orig_files, "zbg")
    if a.bg and os.path.isdir(bdir) and not a.maps:
        # battle backgrounds: same pack format, props seen close up -> 1.5x segments
        for bg in sorted(os.listdir(bdir)):
            for fn, comp in (("bf.cmp", True), ("bf.pak", False)):
                src = os.path.join(bdir, bg, fn)
                if os.path.exists(src):
                    jobs.append((bg, src, "zbg/%s/%s" % (bg, fn), comp, int(a.segments * 1.5),
                                 (bdir, bg)))
    done = 0
    rep_rows = []
    n = max(1, min(a.jobs, len(jobs) or 1, 60))   # Windows: at most 61
    # the packs do not depend on each other: spread over the cores, biggest first (else the
    # few large maps run alone at the end); output and report keep the order of the list
    results = [None] * len(jobs)
    if n > 1:
        order = sorted(range(len(jobs)), key=lambda i: -os.path.getsize(jobs[i][1]))
        ctx = multiprocessing.get_context("fork" if sys.platform.startswith("linux") else "spawn")
        with concurrent.futures.ProcessPoolExecutor(n, mp_context=ctx, initializer=full_speed) as ex:
            fs = {ex.submit(do_job, jobs[i], a, kinds): i for i in order}
            try:
                for k, f in enumerate(concurrent.futures.as_completed(fs)):
                    results[fs[f]] = f.result()
                    if a.progress:
                        print("PROGRESS props %d %d" % (k + 1, len(jobs)), flush=True)
            except BaseException:
                ex.shutdown(wait=False, cancel_futures=True)
                raise
    else:
        for i, job in enumerate(jobs):
            results[i] = do_job(job, a, kinds)
            if a.progress:
                print("PROGRESS props %d %d" % (i + 1, len(jobs)), flush=True)
    for log, rows, wrote in results:
        for ln in log:
            print(ln)
        rep_rows += rows
        done += wrote
    if a.report:
        with open(a.report, "w") as f:
            f.write("map\tmodel\tplaced\trounded\ttris_old\ttris_new\n")
            for r in rep_rows:
                f.write("\t".join(str(x) for x in r) + "\n")
    if a.moddir:
        with open(os.path.join(a.moddir, "mod.ini"), "w") as f:
            f.write("[mod]\nname = Refined Map Props\n"
                    "description = Smoother map props: round barrels, wagon wheels and columns instead of "
                    "faceted ones (generated from the original data by tools/mods/refined_props.py)\n"
                    "default = on\n")
        print("%d packs written to %s" % (done, a.moddir))


if __name__ == "__main__":
    main(sys.argv[1:])
