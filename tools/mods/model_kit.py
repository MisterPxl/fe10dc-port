"""Make a battle model of a campaign's character out of one of the disc (docs/port/CHARACTER_MODELS.md).

A small Python file says what to change; the disc's own skeleton stays, so all its motions play as they are.

    from model_kit import Kit, tube
    kit = Kit("orig/RFEE01/files/zu/swoUw")
    kit.drop("band")                               # a mesh, by the name of its node
    kit.tint(0, mask, HAIR)                        # brightness to colour, where the mask says
    kit.add("hair", tube(...))                     # more triangles, drawn like that mesh
    kit.save("OUT")

save() writes OUT/recipe.model, which names the disc's parts and holds only what is new (model_recipe.py): a campaign can
have it. The pack.cmp and the .tpl beside it are the finished model, with the game's data in it: do not share them.

Needs numpy.
"""
import colorsys
import os
import struct
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "formats"))
import gmodel  # noqa: E402
import gmodel_render  # noqa: E402
import model_recipe  # noqa: E402
import pack  # noqa: E402
import tpl  # noqa: E402
from gmodel_write import REUSE, Geo, Mesh, Vertex, quant_bones  # noqa: E402
from lz10 import compress, load  # noqa: E402
from model_recipe import light  # noqa: E402,F401


class Kit:
    def __init__(self, folder):
        self.pack_file, self.tpl_file = gmodel_render.folder_files(folder)
        folder = os.path.abspath(folder)
        self.disc, self.name = os.path.dirname(os.path.dirname(folder)), "/".join(folder.split(os.sep)[-2:])
        self.files = list(pack.open_file(self.pack_file).items())
        files = dict(self.files)
        self.scene = gmodel.GScene(files["skeleton.g"])
        self.geo = Geo.from_model(gmodel.GModel(files["body.gs"]))
        self.node = {}
        for i, n in enumerate(self.scene.nodes):
            self.node.setdefault(n.name, i)
        self.tpl_raw = bytearray(load(self.tpl_file))
        self.textures = [t.astype(np.uint8) for t in gmodel_render.textures(bytes(self.tpl_raw))]
        self.first = [t.copy() for t in self.textures]
        for t in self.textures + self.first:
            t.flags.writeable = False       # tint, scale and draw change them, and the recipe remembers it
        self.others = []                    # kits whose parts this one uses
        self.layers = []
        self.moved = {}                     # bytes of a new vertex -> (kit, bytes of the disc's vertex)
        self.added = []
        self.fine = set()       # pictures to write as RGB565: four times the size, but no blocks of two colours

    def mesh(self, name):
        """name: that of the node, or "node:2" for its mesh with material 2."""
        node, _, mat = name.partition(":")
        found = [m for m in self.geo.meshes if self.scene.nodes[m.node].name == node and m not in self.added
                 and (not mat or m.material == int(mat))]
        if len(found) != 1:
            raise ValueError("%d meshes %r; there are %s" % (
                len(found), name, sorted({self.scene.nodes[m.node].name for m in self.geo.meshes})))
        return found[0]

    def drop(self, name):
        self.geo.meshes.remove(self.mesh(name))

    def _record(self, geo, m, v):
        """The bytes of a vertex in the arrays of geo."""
        if m.envelope:
            return struct.pack(">6h", *(round(c * (1 << geo.env_frac)) for c in v.pos + v.nrm))
        return struct.pack(">3h", *(round(c * (1 << geo.pos_frac)) for c in v.pos))

    def move(self, name, change):
        """change(position, normal, bones) -> (position, normal) for each vertex; None drops its triangles."""
        m, done = self.mesh(name), {}

        def at(v):
            if v not in done:
                r = change(np.array(v.pos), np.array(v.nrm), v.bones)
                same = r and np.allclose(r[0], v.pos, atol=1e-6) and np.allclose(r[1], v.nrm, atol=1e-6)
                done[v] = v if same else r and v._replace(pos=tuple(map(float, r[0])), nrm=tuple(map(float, r[1])))
                if done[v] and not same:
                    self.moved.setdefault(self._record(self.geo, m, done[v]), (self, self._record(self.geo, m, v)))
            return done[v]
        m.tris = [t for t in (tuple(at(v) for v in t) for t in m.tris) if all(t)]

    def add(self, like, tris, two_sided=True, material=None):
        """tris: [((pos, nrm, uv, {bone name: weight}), ...)], with the pass and the picture of mesh `like`,
        or that of another material, such as one that a dropped mesh leaves free."""
        m = self.mesh(like)
        if not m.envelope or m.vtx_flags & 0x1000:
            raise ValueError("choose a skinned mesh without vertex colours")
        keep = {}

        def corner(c):
            pos, nrm, uv, bones = c
            key = tuple(sorted(bones.items()))
            if key not in keep:
                keep[key] = quant_bones([(self.node[n], w) for n, w in key])
            return Vertex(tuple(map(float, pos)), tuple(map(float, nrm)), (tuple(map(float, uv)),), None, keep[key])
        flags = (m.flags & ~REUSE) | (0x1800 if two_sided else 0)
        new = Mesh(m.pass_no, flags, m.material if material is None else material, m.node, m.vtx_flags,
                   [tuple(corner(c) for c in t) for t in tris])
        self.added.append(new)
        self.geo.meshes.insert(self.geo.meshes.index(m) + 1, new)
        return new

    def adopt(self, like, other, name, change, chosen=None, **how):
        """Triangles of mesh `name` of another kit, such as its hair, drawn like the own mesh `like`.
        change(vertex) -> (pos, nrm, uv, {bone name: weight}); chosen(triangle): whether to take it; how: as add."""
        old = [t for t in other.mesh(name).tris if not chosen or chosen(t)]
        new = self.add(like, [[change(v) for v in t] for t in old], **how)
        self._uses(other)
        uv = struct.Struct(">2h")
        for v, w in ((v, w) for t, u in zip(old, new.tris) for v, w in zip(t, u)):
            self.moved.setdefault(self._record(self.geo, new, w), (other, self._record(other.geo, other.mesh(name), v)))
            self.moved.setdefault(uv.pack(*(round(c * (1 << self.geo.tex_frac)) for c in w.uvs[0])),
                                  (other, uv.pack(*(round(c * (1 << other.geo.tex_frac)) for c in v.uvs[0]))))

    # -------------------------------------------------------------- pictures
    def _uses(self, other):
        if other is not self and other not in self.others:
            self.others.append(other)

    def _layer(self, picture, kind, mask, what, by=None):
        now = self.textures[picture].copy()
        if mask is None:
            mask = np.ones(now.shape[:2])
        mask = np.round(np.clip(np.asarray(mask, float), 0, 1) * 255).astype(np.uint8)
        layer = (picture, kind, mask, what)
        model_recipe.paint(now, layer, by and {what[0]: by.first})
        now.flags.writeable = False
        self.textures[picture] = now
        self.layers.append((layer, by))

    def tint(self, picture, mask, stops, gain=1, plus=0, least=0, by=None):
        """The disc's brightness * gain + plus, but not under `least`, to a colour. stops: [(value, (r, g, b)), ...] from
        dark to light. mask: where, True or 0..1, None for all of it. by: (kit, picture) whose brightness counts."""
        kit, other = by or (self, picture)
        self._uses(kit)
        stops = [(float(np.float32(v)), tuple(int(c) for c in rgb)) for v, rgb in stops]
        self._layer(picture, model_recipe.TINT, mask, (kit, other, gain, plus, least, stops), kit)

    def scale(self, picture, mask, rgb):
        self._layer(picture, model_recipe.SCALE, mask, tuple(float(np.float32(c)) for c in rgb))

    def draw(self, picture, mask, rgb):
        """One colour, or a drawn picture of the same size. Not for pixels of the disc: they would be in the recipe."""
        rgb = np.clip(np.asarray(rgb, float), 0, 255).astype(np.uint8)
        self._layer(picture, model_recipe.FILL if rgb.ndim == 1 else model_recipe.DRAW, mask, rgb)

    def body(self):
        for m in self.geo.meshes:        # the mesh before may be another one now
            m.flags &= ~REUSE
            if m.group and m.envelope and m.tris:
                pts = np.array([v.pos for t in m.tris for v in t])
                m.group = (m.group[0], tuple(map(float, pts.min(0))), tuple(map(float, pts.max(0))), m.group[3])
        self.geo.meshes = [m for m in self.geo.meshes if m.tris]
        return self.geo.to_bytes(keep=self.geo.base.envelope is not None)

    def picture_file(self):
        """The disc's texture file with the changed pictures in it, in the same format, smaller sizes too."""
        raw = bytearray(self.tpl_raw)
        for i, (im, new, old) in enumerate(zip(tpl.TPL(bytes(raw)).images, self.textures, self.first)):
            if np.array_equal(new, old):
                continue
            w, h, off, fmt, a = im.width, im.height, im.data_off, im.format, new.astype(np.float32)
            if i in self.fine:
                fmt = tpl.ENCODE_FORMATS["RGB565"]
                raw += b"\0" * (-len(raw) % 32)
                off = len(raw)
                head = struct.unpack_from(">I", raw, struct.unpack_from(">I", raw, 8)[0] + 8 * i)[0]
                struct.pack_into(">II", raw, head + 4, fmt, off)
            for _ in range(im.mip_count):
                data = tpl.encode_image(np.clip(a, 0, 255).astype(np.uint8).tobytes(), w, h, fmt)
                if len(data) != tpl.image_size(fmt, w, h):
                    raise ValueError("the picture has another size")
                raw[off:off + len(data)] = data
                off += len(data)
                w, h = w // 2, h // 2
                a = (a[0::2, 0::2] + a[1::2, 0::2] + a[0::2, 1::2] + a[1::2, 1::2]) / 4
        return bytes(raw)

    def recipe(self, body):
        """The changes alone, as a file for a campaign."""
        kits = [self] + self.others
        tpl_name = lambda k: "%s/%s" % (k.name, os.path.basename(k.tpl_file))  # noqa: E731
        paths = [p for k in kits for p in (k.name + "/pack.cmp", tpl_name(k))]
        raw = {k: bytes(dict(k.files)["body.gs"]) for k in kits}
        moved = {}
        for new, (k, old) in self.moved.items():
            at = raw[k].find(old)
            if at >= 0:
                moved[new] = (2 * kits.index(k), at)
        moves = model_recipe.steps(body, [(2 * i, raw[k]) for i, k in enumerate(kits)], moved)
        layers = [((p, kind, mask, (2 * kits.index(what[0]) + 1,) + what[1:] if kind == model_recipe.TINT else what))
                  for (p, kind, mask, what), _ in self.layers]
        out = model_recipe.write(paths, self.disc, body, moves, self.fine, layers)
        again, pictures = model_recipe.apply(out, self.disc)
        if again != body or any(not np.array_equal(a, b) for a, b in zip(pictures, self.textures)):
            raise ValueError("the recipe does not give the model back")
        print("recipe.model: %d bytes; %d of the %d bytes of body.gs are new" % (
            len(out), sum(len(m[1]) for m in moves if m[0] == 1), len(body)))
        return out

    def save(self, folder, views=None):
        """Write recipe.model, and the model it makes: pack.cmp and the .tpl; views: a picture to look at instead of starting the game."""
        os.makedirs(folder, exist_ok=True)
        body, pictures = self.body(), self.picture_file()
        with open(os.path.join(folder, "recipe.model"), "wb") as f:
            f.write(self.recipe(body))
        with open(os.path.join(folder, "pack.cmp"), "wb") as f:
            f.write(compress(pack.build([(n, body if n == "body.gs" else d) for n, d in self.files])))
        with open(os.path.join(folder, os.path.basename(self.tpl_file)), "wb") as f:
            f.write(pictures)
        m = gmodel.GModel(body)
        print("%d triangles, %d bytes (the disc's: %d)" % (
            sum(len(x.tris) for x in self.geo.meshes), len(body), len(dict(self.files)["body.gs"])))
        if views:
            tx = gmodel_render.textures(pictures)
            for path, box, size, sides in views:
                gmodel_render.save(path, gmodel_render.sheet(m, self.scene, tx, sides, box, size))


# ------------------------------------------------------------------ shapes
def _faces(grid, close):
    """Triangles of a grid [row][column] of (pos, uv, bones), with smooth normals, wound to the outside."""
    P = np.array([[c[0] for c in r] for r in grid], float)
    du = np.roll(P, -1, 1) - np.roll(P, 1, 1) if close else np.gradient(P, axis=1)
    N = np.cross(np.gradient(P, axis=0), du)
    N /= np.maximum(np.linalg.norm(N, axis=2, keepdims=True), 1e-9)
    rows, cols = P.shape[:2]
    v = [[(P[r, c], N[r, c], grid[r][c][1], grid[r][c][2]) for c in range(cols)] for r in range(rows)]
    out = []
    for r in range(rows - 1):
        for c in range(cols if close else cols - 1):
            d = (c + 1) % cols
            for t in ((v[r][c], v[r][d], v[r + 1][c]), (v[r][d], v[r + 1][d], v[r + 1][c])):
                n = np.cross(t[1][0] - t[0][0], t[2][0] - t[0][0])
                if np.linalg.norm(n) < 1e-9:
                    continue
                out.append(t if n @ (t[0][1] + t[1][1] + t[2][1]) < 0 else (t[0], t[2], t[1]))
    return out


def smooth(points, n):
    """n points along a Catmull-Rom curve through the points."""
    p = np.array(points, float)
    q = np.vstack([2 * p[0] - p[1], p, 2 * p[-1] - p[-2]])
    out = []
    for t in np.linspace(0, len(p) - 1, n):
        i = min(int(t), len(p) - 2)
        f, (a, b, c, d) = t - i, q[i:i + 4]
        out.append(.5 * (2 * b + (c - a) * f + (2 * a - 5 * b + 4 * c - d) * f * f + (3 * b - a - 3 * c + d) * f ** 3))
    return np.array(out)


def tube(path, sizes, uv, bones, rings=14, sides=10, side=(1, 0, 0)):
    """A lock of hair or a cord. path: points; sizes: (half width, half depth) at each; uv: (u0, v0, u1, v1),
    u around and back; bones(point) -> {name: weight}; side: the direction of the width."""
    P, S = smooth(path, rings), np.maximum(smooth([tuple(s) + (0,) for s in sizes], rings)[:, :2], .004)
    grid = []
    for r in range(rings):
        t = P[min(r + 1, rings - 1)] - P[max(r - 1, 0)]
        t /= np.linalg.norm(t)
        x = np.array(side, float) - t * (np.array(side) @ t)
        x /= np.linalg.norm(x)
        z = np.cross(t, x)
        b = bones(P[r])
        row = []
        for c in range(sides):
            a = 2 * np.pi * c / sides
            u = abs(1 - 2 * c / sides)
            row.append((P[r] + x * np.cos(a) * S[r, 0] + z * np.sin(a) * S[r, 1],
                        (uv[0] + (uv[2] - uv[0]) * u, uv[1] + (uv[3] - uv[1]) * r / (rings - 1)), b))
        grid.append(row)
    tris = _faces(grid, True)
    # the normals of _faces point to one side of the surface: turn them away from the middle of the lock
    mid = {tuple(g[0]): P[r] for r, row in enumerate(grid) for g in row}
    if sum(np.dot(c[1], c[0] - mid[tuple(c[0])]) for t in tris for c in t) < 0:
        tris = [tuple((c[0], -c[1], c[2], c[3]) for c in t) for t in tris]
    return tris


def cloth(rows, uv, bones, out=(0, 0, 1)):
    """A piece of cloth. rows: [[point, ...], ...] from top to bottom; uv: (u0, v0, u1, v1), or a function of
    how far to the side and down (0 to 1) that gives u and v; out: its outer side."""
    n, k = len(rows), len(rows[0])
    at = uv if callable(uv) else lambda c, r: (uv[0] + (uv[2] - uv[0]) * c, uv[1] + (uv[3] - uv[1]) * r)
    grid = [[(np.array(p, float), at(c / (k - 1), r / (n - 1)), bones(np.array(p, float)))
             for c, p in enumerate(row)] for r, row in enumerate(rows)]
    tris = _faces(grid, False)
    if sum(np.dot(c[1], out) for t in tris for c in t) < 0:
        tris = [tuple((c[0], -c[1], c[2], c[3]) for c in t) for t in tris]
    return tris


# ------------------------------------------------------------------ colours
def hsv(a):
    return np.array([[colorsys.rgb_to_hsv(*p) for p in row] for row in a[..., :3] / 255.0])


def ramp(value, stops):
    """Brightness -> colour. stops: [(value, (r, g, b)), ...] from dark to light."""
    x = [s[0] for s in stops]
    return np.stack([np.interp(value, x, [s[1][k] for s in stops]) for k in range(3)], -1)


def grow(mask, n=1):
    for _ in range(n):
        m = mask.copy()
        m[1:] |= mask[:-1]
        m[:-1] |= mask[1:]
        m[:, 1:] |= mask[:, :-1]
        m[:, :-1] |= mask[:, 1:]
        mask = m
    return mask
