"""Writer for FE10's .gs geometry (docs/formats/graphics.md, section 4).

Reads a model into plain triangles that a tool can change, and builds a new .gs from them:

    geo = Geo.from_model(GModel(raw))
    for mesh in geo.meshes:
        mesh.tris                  # [(Vertex, Vertex, Vertex), ...]
    raw = geo.to_bytes()

A Vertex holds its position and normal in the bind pose, texture coordinates, a colour and its
bones, so meshes of two models can be put together as long as the bone numbers are those of the
skeleton.g in use. Weights are cut to four bones and to 1/256. Strips, the arrays and the
envelope block are made anew: the result draws the same, its bytes are not those of the disc.
to_bytes(keep=True) starts from those of the disc instead: what did not change stays byte for byte
where that is possible, and new vertices go to the end of the arrays (tools/mods/model_recipe.py).

CLI:
    gmodel_write.py check DIR|PACK.cmp ...     rebuild each body.gs and compare it with the disc's
"""
import os
import struct
import sys
from collections import Counter, namedtuple

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gmodel import GModel, VTX_CLR0, VTX_NRM, VTX_PNMTXIDX, VTX_POS, VTX_TEX0  # noqa: E402

# bones: ((node, weight), ...) for an envelope mesh, (palette slot * 3) for a palette mesh, else None
Vertex = namedtuple("Vertex", "pos nrm uvs clr bones")

MAX_DMA = 4096        # one batch goes through half of the locked cache (fn_8001CD78)
REUSE = 0xC           # mesh flags 0x4 and 0x8: keep the material and lighting of the mesh before


def quant_bones(bones, limit=4):
    """Up to four bones, heaviest first, in 1/256 that add up to 256."""
    acc = Counter()
    for node, w in bones:
        acc[node] += w
    top = [(n, w) for n, w in sorted(acc.items(), key=lambda t: (-t[1], t[0]))[:limit] if w > 1 / 512]
    if not top:
        raise ValueError("a vertex without bones")
    total = sum(w for _, w in top)
    q = [[n, max(1, round(256 * w / total))] for n, w in top]
    q[0][1] += 256 - sum(w for _, w in q)
    if len(q) == 1:
        return ((q[0][0], 256),)
    return tuple((n, w) for n, w in q)


def _bones_of(infl):
    """The bones of the disc as they are: a few batches do not add up to 256."""
    return ((infl[0][0], 256),) if len(infl) == 1 else tuple((n, round(w * 256)) for n, w in infl)


class Mesh:
    def __init__(self, pass_no, flags, material, node, vtx_flags, tris, palette=(), group=None):
        self.pass_no, self.flags, self.material, self.node = pass_no, flags, material, node
        self.vtx_flags, self.tris, self.palette = vtx_flags, tris, list(palette)
        self.group = group      # (name, min, max, node) of the disc; None: made from the triangles
        self.source = None      # the GMesh it was read from, and its triangles then
        self.first = None

    @property
    def envelope(self):
        return bool(self.flags & 1)


def strips(tris):
    """Triangles of hashable corners -> triangle strips with the same winding."""
    edge = {}
    for i, t in enumerate(tris):
        for k in range(3):
            edge.setdefault((t[k], t[(k + 1) % 3]), []).append(i)
    used = [False] * len(tris)

    def walk(first, k):
        t = tris[first]
        out, seen = [t[k], t[(k + 1) % 3], t[(k + 2) % 3]], [first]
        taken = {first}
        while len(out) < 0xFFF0:
            # triangle n of a strip is (n, n+1, n+2) when n is even, else (n+1, n, n+2)
            a, b = (out[-1], out[-2]) if len(out) % 2 else (out[-2], out[-1])
            nxt = next((i for i in edge.get((a, b), ()) if not used[i] and i not in taken), None)
            if nxt is None:
                break
            t = tris[nxt]
            k2 = next(j for j in range(3) if t[j] == a and t[(j + 1) % 3] == b)
            out.append(t[(k2 + 2) % 3])
            seen.append(nxt)
            taken.add(nxt)
        return out, seen

    res = []
    for i in range(len(tris)):
        if used[i]:
            continue
        out, seen = max((walk(i, k) for k in range(3)), key=lambda r: len(r[0]))
        for j in seen:
            used[j] = True
        res.append(out)
    return res


class Geo:
    def __init__(self):
        self.unk08 = 0
        self.materials = []      # (name, 0x20 bytes, [0x1C bytes of each layer])
        self.meshes = []
        self.pos_frac, self.nrm_frac, self.tex_frac, self.env_frac = 10, 6, 14, 11
        self.bbox = None
        self.base = None         # the GModel it was read from

    @classmethod
    def from_model(cls, m):
        d, g = m.isb.data, cls()
        if m.isb.symbols:
            raise ValueError("a model with imports or exports")
        g.unk08, g.bbox, g.base = m.unk08, m.bbox_min + m.bbox_max, m
        g.pos_frac, g.nrm_frac, g.tex_frac = m.pos_frac, m.nrm_frac, m.tex_frac
        if m.envelope:
            g.env_frac = m.envelope.frac
        for i, mat in enumerate(m.materials):
            off = m.mat_off + 0x20 * i
            lay = struct.unpack_from(">I", d, off + 0x14)[0]
            g.materials.append((mat.name, bytes(d[off:off + 0x20]),
                                [bytes(d[lay + 0x1C * k:lay + 0x1C * (k + 1)]) for k in range(mat.layer_count)]))
        for p, lst in enumerate(m.mesh_lists):
            for x in lst:
                ntex = [i for i in range(8) if x.vtx_flags & (VTX_TEX0 << i)]

                def corner(v, x=x, ntex=ntex):
                    if x.uses_envelope:
                        s = m.envelope.vertices[v["pos"]]
                        pos, nrm, bones = s["pos"], s["nrm"], _bones_of(s["influences"])
                    else:
                        pos = m.positions[v["pos"]]
                        nrm = m.normals[v["nrm"]] if "nrm" in v else None
                        bones = v.get("pnmtx")
                    return Vertex(pos, nrm, tuple(m.texcoords[v["tex%d" % i]] for i in ntex),
                                  m.colors[v["clr0"]] if "clr0" in v else None, bones)
                gr = x.group
                g.meshes.append(Mesh(p, x.flags, x.material, x.node, x.vtx_flags,
                                     [tuple(corner(v) for v in t) for t in x.triangles()], x.palette,
                                     gr and (gr.name, gr.bbox_min, gr.bbox_max, gr.node)))
                g.meshes[-1].source, g.meshes[-1].first = x, list(g.meshes[-1].tris)
        return g

    # ------------------------------------------------------------------ build
    def _envelope(self, keep=False):
        """Put every envelope vertex into the batch of its bones: (block bytes, {(pos, nrm, bones): slot}).
        keep: after the batches of the disc, with what they do not have."""
        sc = 1 << self.env_frac

        def rec(v):
            q = [round(c * sc) for c in v.pos + v.nrm]
            if any(not -32768 <= c <= 32767 for c in q):
                raise ValueError("a vertex at %r is too far away for %d fraction bits" % (v.pos, self.env_frac))
            return struct.pack(">6h", *q)

        table, data, slot, many = bytearray(), bytearray(), {}, 0
        n = 0
        if keep:
            env, d = self.base.envelope, self.base.isb.data
            at, start, n, _, _, _, many = struct.unpack_from(">IIhHBBH", d, env.offset)
            size = max(b["offset"] + b["size"] for b in env.batches)
            table += d[env.offset + at:env.offset + at + 0x18 * n]
            data += d[env.offset + start:env.offset + start + size]
            for k, v in env.vertices.items():
                slot.setdefault((bytes(data[12 * k:12 * k + 12]), _bones_of(v["influences"])), k)
        batches = {}
        for m in self.meshes:
            if m.envelope:
                for t in m.tris:
                    for v in t:
                        if (rec(v), v.bones) not in slot:
                            batches.setdefault(v.bones, {}).setdefault(rec(v))
        for bones, recs in sorted(batches.items(), key=lambda b: (len(b[1]) > 1, b[0])):
            recs = list(recs)
            if keep and len(recs) == 1:
                recs *= 2                        # batches of one vertex come before all the others
            room = (MAX_DMA - 8) // 12
            for i in range(0, len(recs), room):
                part = recs[i:i + room]
                skip = -len(data) % 12           # the output slot is the record's offset / 12
                first = (len(data) + skip) // 12
                size = -(-(skip + 12 * len(part)) // 32) * 32
                w = [b[1] for b in bones] if len(bones) > 1 else [0]
                table += struct.pack(">4H4BIHBBHH", *([b[0] for b in bones] + [0xFFFF] * (4 - len(bones))),
                                     *(w + [0] * (4 - len(w))), len(data), size, skip, len(bones), len(part), 0)
                data += (b"\0" * skip + b"".join(part)).ljust(size, b"\0")
                for k, r in enumerate(part):
                    slot[r, bones] = first + k
                many += len(part) > 1
                n += 1
        slots = (-(-len(data) // 12) + 3) & ~1
        if slots > 0xFFFF or n > 0x7FFF:
            raise ValueError("too many vertices: %d slots, %d batches" % (slots, n))
        start = -(-(0x10 + len(table)) // 32) * 32
        head = struct.pack(">IIhHBBH", 0x10, start, n, slots, self.env_frac, 0, many)
        return (head + table).ljust(start, b"\0") + data, lambda v: slot[rec(v), v.bones]

    def to_bytes(self, keep=False):
        out, ptrs, names = bytearray(0x64), [], {}

        def align(n):
            out.extend(b"\0" * (-len(out) % n))

        def point(at, to):
            struct.pack_into(">I", out, at, to)
            ptrs.append(at)

        def named(at, s):
            names.setdefault(s, []).append(at)

        tables = {k: {} for k in ("pos", "nrm", "uv", "clr")}

        entries = {k: [] for k in tables}
        if keep:
            b = self.base
            for kind, off, n, size in (("pos", b.pos_off, b.pos_count, 6), ("nrm", b.nrm_off, b.nrm_count, 3),
                                       ("uv", b.tex_off, b.tex_count, 4), ("clr", b.clr_off, b.clr_count, 4)):
                entries[kind] = [bytes(b.isb.data[off + size * i:off + size * (i + 1)]) for i in range(n if off else 0)]
                for i, raw in enumerate(entries[kind]):
                    tables[kind].setdefault(raw, i)

        def index(kind, raw):
            if raw not in tables[kind]:
                tables[kind][raw] = len(entries[kind])
                entries[kind].append(raw)
            return tables[kind][raw]

        env, slot_of = (None, None)
        if any(m.envelope for m in self.meshes):
            env, slot_of = self._envelope(keep and self.base.envelope is not None)
        ps, ns, ts = 1 << self.pos_frac, 1 << self.nrm_frac, 1 << self.tex_frac

        def corner(m, v):
            f, b = m.vtx_flags, b""
            if f & VTX_PNMTXIDX:
                b += bytes([v.bones])
            if m.envelope:
                s = struct.pack(">H", slot_of(v))
                b += s + (s if f & VTX_NRM else b"")
            else:
                b += struct.pack(">H", index("pos", struct.pack(">3h", *(round(c * ps) for c in v.pos))))
                if f & VTX_NRM:
                    n = (max(-128, min(127, round(c * ns))) for c in v.nrm)
                    b += struct.pack(">H", index("nrm", struct.pack(">3b", *n)))
            if f & VTX_CLR0:
                b += struct.pack(">H", index("clr", bytes(v.clr)))
            for uv in v.uvs:
                b += struct.pack(">H", index("uv", struct.pack(">2h", *(round(c * ts) for c in uv))))
            return b

        def same_strips(m):
            """The display list of the disc with other vertices, or None when the triangles are not those of the disc."""
            if m.source is None or len(m.tris) != len(m.first):
                return None
            to = {}                  # the numbers of a corner on the disc -> its bytes now, None for no change
            for numbers, old, new in zip(m.source.triangles(), m.first, m.tris):
                for n, v, w in zip(numbers, old, new):
                    b = None if v == w else corner(m, w)
                    if v[2:4] != w[2:4] or to.setdefault(tuple(n.values()), b) != b:
                        return None
            dl, p = bytearray(m.source.dl), 0
            skip, size = m.vtx_flags & VTX_PNMTXIDX, sum(s for _, s in m.source.vertex_layout())
            moved = slice(skip, skip + (4 if m.vtx_flags & VTX_NRM else 2))
            for _, corners in m.source.primitives:
                while not dl[p]:
                    p += 1
                p += 3
                for n in corners:
                    b = to.get(tuple(n.values()))
                    if b:
                        dl[p + moved.start:p + moved.stop] = b[moved]
                    p += size
            return bytes(dl)

        lists = []
        for m in self.meshes:
            if not m.vtx_flags & VTX_POS or len(m.palette) > 10:
                raise ValueError("a mesh that cannot be drawn")
            dl = keep and same_strips(m)
            if dl:
                lists.append(dl)
                continue
            dl = bytearray()
            for s in strips([tuple(corner(m, v) for v in t) for t in m.tris]):
                dl += struct.pack(">BH", 0x98, len(s)) + b"".join(s)
            lists.append(bytes(dl.ljust(-(-len(dl) // 32) * 32, b"\0")))
        if any(len(t) > 0xFFFF for t in entries.values()):
            raise ValueError("more than 65535 entries in an array")

        named(0, "unknown")
        for at, kind in ((0x24, "pos"), (0x28, "nrm"), (0x2C, "uv"), (0x30, "clr")):
            if entries[kind]:
                align(4)
                point(at, len(out))
                out += b"".join(entries[kind])
        align(4)
        point(0x34, len(out))
        mats = len(out)
        for name, raw, _ in self.materials:
            named(len(out), name)
            out += raw
        for i, (_, raw, layers) in enumerate(self.materials):
            struct.pack_into(">I", out, mats + 0x20 * i + 0x14, 0)
            if layers:
                point(mats + 0x20 * i + 0x14, len(out))
                out += b"".join(layers)
        point(0x38, len(out))
        groups = []                              # one for each different group, as on the disc
        for m in self.meshes:
            g = m.group
            if g is None:
                pts = [v.pos for t in m.tris for v in t]
                g = ("none", tuple(map(min, zip(*pts))), tuple(map(max, zip(*pts))), m.node)
            groups.append(g)
        where = {}
        for g in groups:
            if g not in where:
                where[g] = len(out)
                named(len(out), g[0])
                out += struct.pack(">I6fhHI", 0, *g[1], *g[2], g[3], 0, 0)
        heads = {}
        for p in range(3):
            at = 0x3C + 4 * p
            for i, m in enumerate(self.meshes):
                if m.pass_no == p:
                    point(at, len(out))
                    heads[i] = at = len(out)
                    out += struct.pack(">IIHhhhIIII", 0, 0, m.flags, m.material, m.node, 0, m.vtx_flags, 0,
                                       len(lists[i]), 0)
                    point(heads[i], where[groups[i]])
                    at += 4
        for i, m in enumerate(self.meshes):
            if m.palette:
                point(heads[i] + 0x1C, len(out))
                out += bytes([0x10, len(m.palette)] + m.palette)
        for i, dl in enumerate(lists):
            align(32)
            point(heads[i] + 0x14, len(out))
            out += dl
        if env:
            align(32)
            point(0x48, len(out))
            out += env
        for s, ats in sorted(names.items()):
            for at in ats:
                point(at, len(out))
            out += s.encode("ascii") + b"\0"
        align(4)
        box = self.bbox
        if box is None:
            box = tuple(min(g[1][k] for g in groups) for k in range(3)) + \
                tuple(max(g[2][k] for g in groups) for k in range(3))
        struct.pack_into(">II6f", out, 4, 0x20040723, self.unk08, *box)
        struct.pack_into(">8H4BI", out, 0x4C, len(entries["pos"]), len(entries["nrm"]), len(entries["uv"]),
                         len(entries["clr"]), len(self.materials), len(where), len(self.meshes), 0,
                         self.pos_frac, self.nrm_frac, self.tex_frac, 0, 0)
        tail = b"".join(struct.pack(">I", p) for p in sorted(ptrs))
        return struct.pack(">5I12x", 0x20 + len(out) + len(tail), len(out), len(ptrs), 0, 0) + out + tail


def same(a, b):
    """What differs between two Geo, or None. Triangles may be in another order and start at another corner."""
    def turn(t):
        return min(t, t[1:] + t[:1], t[2:] + t[:2], key=repr)
    for k in ("unk08", "pos_frac", "nrm_frac", "tex_frac", "env_frac", "bbox"):
        if getattr(a, k) != getattr(b, k):
            return k
    if len(a.meshes) != len(b.meshes) or len(a.materials) != len(b.materials):
        return "number of meshes or materials"
    for x, y in zip(a.materials, b.materials):
        if (x[0], x[1][4:0x14], x[1][0x18:], x[2]) != (y[0], y[1][4:0x14], y[1][0x18:], y[2]):
            return "material " + x[0]
    for i, (x, y) in enumerate(zip(a.meshes, b.meshes)):
        for k in ("pass_no", "flags", "material", "node", "vtx_flags", "palette", "group"):
            if getattr(x, k) != getattr(y, k):
                return "mesh %d: %s" % (i, k)
        # a triangle with two equal corners draws nothing and joins strips on the disc
        tx, ty = (Counter(turn(t) for t in m.tris if len(set(t)) == 3) for m in (x, y))
        if tx != ty:
            return "mesh %d: %d triangles, %d after" % (i, sum(tx.values()), sum(ty.values()))
    return None


def check_file(path):
    """(path, what differs or None, size on the disc, size rebuilt)"""
    from lz10 import load
    from pack import Pack
    raw = Pack(load(path)).get("body.gs")
    try:
        a = Geo.from_model(GModel(raw))
        new = a.to_bytes()
        why = same(a, Geo.from_model(GModel(new)))
        kept = same(a, Geo.from_model(GModel(a.to_bytes(keep=True))))
        return path, why or kept and "keep: " + kept, len(raw), len(new)
    except ValueError as e:
        return path, str(e), len(raw), 0


def main(argv):
    if len(argv) < 2 or argv[0] != "check":
        print(__doc__)
        return 2
    from concurrent.futures import ProcessPoolExecutor
    files = []
    for p in argv[1:]:
        files += [os.path.join(p, d, "pack.cmp") for d in sorted(os.listdir(p))] if os.path.isdir(p) else [p]
    files = [f for f in files if os.path.isfile(f)]
    with ProcessPoolExecutor(max(1, (os.cpu_count() or 2) - 2)) as pool:
        res = list(pool.map(check_file, files, chunksize=2))
    for path, why, _, _ in res:
        if why:
            print("FAIL %s: %s" % (path, why))
    good = [r for r in res if not r[1]]
    print("%d the same, %d not; %d bytes on the disc, %d rebuilt" % (
        len(good), len(res) - len(good), sum(r[2] for r in good), sum(r[3] for r in good)))
    return len(good) < len(res)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
