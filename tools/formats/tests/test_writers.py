"""Synthetic tests of the format writers (no disc needed): python -m unittest, or
python tools/formats/tests/test_writers.py"""
import json
import math
import os
import random
import struct
import sys
import tempfile
import unittest
import wave

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

import brstm  # noqa: E402
import dispos  # noqa: E402
import fe10data  # noqa: E402
import gmodel  # noqa: E402
import gmodel_write  # noqa: E402
import isbin  # noqa: E402
import lz10  # noqa: E402
import mess  # noqa: E402
import pack  # noqa: E402
import tpl  # noqa: E402
from nwsnd import Rstm  # noqa: E402


class GeometryTest(unittest.TestCase):
    """A small .gs with a mesh of each kind: skinned with weights, on a palette, on one node."""

    def geo(self):
        V, rnd = gmodel_write.Vertex, random.Random(5)
        g = gmodel_write.Geo()
        layer = struct.pack(">HBBHBB5f", 1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0)
        g.materials = [("cloth", struct.pack(">IHBB4B4B4B3I", 0, 0, 1, 0, *[204] * 3, 255, *[0] * 8, 0, 0, 0), [layer])]

        def grid(bones, frac, clr=None):
            pts = {(x, y): V((x / 2, y / 4, rnd.randrange(9) / 8), (0.0, 0.0, 1.0), ((x / 16, y / 16),), clr, bones(x, y))
                   for x in range(9) for y in range(7)}
            return [t for x in range(8) for y in range(6) for t in (
                (pts[x, y], pts[x + 1, y], pts[x, y + 1]), (pts[x + 1, y], pts[x + 1, y + 1], pts[x, y + 1]))]
        weights = [gmodel_write.quant_bones(b) for b in (((3, 1),), ((3, .5), (4, .5)), ((1, .2), (2, .3), (3, .4), (4, .05), (5, .05)))]
        self.assertTrue(all(sum(w for _, w in b) == 256 and len(b) <= 4 for b in weights))
        g.meshes = [gmodel_write.Mesh(0, 0x3801, 0, 7, 0x804600, grid(lambda x, y: weights[x % 3], 11)),
                    gmodel_write.Mesh(0, 0x3802, 0, 0, 0x4601, grid(lambda x, y: y % 2 * 3, 10), (4, 5)),
                    gmodel_write.Mesh(1, 0x5800, 0, 6, 0x5600, grid(lambda x, y: None, 10, (1, 2, 3, 4)))]
        return g

    def test_round_trip(self):
        a = self.geo()
        raw = a.to_bytes()
        self.assertTrue(gmodel.GModel.check(raw))
        b = gmodel_write.Geo.from_model(gmodel.GModel(raw))
        a.bbox = b.bbox
        for x, y in zip(a.meshes, b.meshes):
            x.group = y.group
        self.assertIsNone(gmodel_write.same(a, b))
        self.assertEqual(b.to_bytes(), raw)

    def test_keep(self):
        """What did not change stays as in the file, and new vertices come after the old ones."""
        raw = self.geo().to_bytes()
        read = lambda: gmodel_write.Geo.from_model(gmodel.GModel(raw))  # noqa: E731
        old, g = read(), read()
        self.assertEqual(g.to_bytes(keep=True), raw)
        for m in g.meshes[:2]:                                                  # move one vertex of each kind, drop a triangle
            v = m.tris[5][0]
            m.tris = [tuple(w._replace(pos=(9.5, 1.0, 0.5)) if w == v else w for w in t) for t in m.tris]
        g.meshes[2].tris.pop()
        new = g.to_bytes(keep=True)
        again = gmodel_write.Geo.from_model(gmodel.GModel(new))
        for x, y in zip(g.meshes, again.meshes):
            y.group = x.group
        again.bbox = g.bbox
        self.assertIsNone(gmodel_write.same(g, again))
        a, b = gmodel.GModel(raw), gmodel.GModel(new)
        self.assertEqual(b.positions[:a.pos_count], a.positions)
        self.assertEqual({k: b.envelope.vertices[k] for k in a.envelope.vertices}, a.envelope.vertices)
        self.assertTrue(all(x["count_a"] > 1 for x in b.envelope.batches[len(a.envelope.batches):]))
        self.assertEqual(len(old.meshes), 3)

    def test_batches(self):
        """What the skinning of the game relies on (fn_8001CD78)."""
        g = self.geo()
        v = g.meshes[0].tris[0][0]
        many = [v._replace(pos=(i / 256, 0.0, 0.0)) for i in range(900)]     # more than one batch can take
        g.meshes[0].tris += [tuple(many[i:i + 3]) for i in range(0, 900, 3)]
        env, end = gmodel.GModel(g.to_bytes()).envelope, 0
        for b in env.batches:
            self.assertEqual((b["offset"] % 32, b["size"] % 32, (b["offset"] + b["skip"]) % 12), (0, 0, 0))
            self.assertLessEqual(b["size"], 4096)
            self.assertGreaterEqual(b["size"], b["skip"] + 12 * b["count_a"])
            self.assertGreaterEqual(b["first_slot"] // 2, (end + 1) // 2)    # 32 bytes of the result are written at once
            end = b["first_slot"] + b["count_a"]
        self.assertGreaterEqual(env.unk0a, end)


class Lz10Test(unittest.TestCase):
    def rt(self, data, **kw):
        c = lz10.compress(data, **kw)
        self.assertEqual(lz10.decompress(c), data)
        return c

    def test_basic(self):
        rnd = random.Random(1)
        self.rt(b"")
        self.rt(b"a")
        self.rt(b"ab")
        self.rt(bytes(rnd.randrange(256) for _ in range(5000)))
        self.rt(b"\0" * 100000)
        self.rt(b"abcabcabc" * 3000)
        self.rt(bytes(rnd.choice(b"abcd") for _ in range(70000)))

    def test_compresses(self):
        self.assertLess(len(lz10.compress(b"\0" * 100000)), 100000 // 8)

    def test_vram_safe_has_no_disp1(self):
        c = lz10.compress(b"\0" * 5000 + b"xyxyxy" * 100, vram_safe=True)
        pos, size = 4, 5600
        out = 0
        while out < size:
            flags = c[pos]
            pos += 1
            for bit in range(8):
                if out >= size:
                    break
                if flags & (0x80 >> bit):
                    disp = ((c[pos] & 15) << 8 | c[pos + 1]) + 1
                    self.assertGreaterEqual(disp, 2)
                    out += (c[pos] >> 4) + 3
                    pos += 2
                else:
                    out += 1
                    pos += 1

    def test_big_header(self):
        self.assertEqual(lz10.compress(b"abc")[:4], b"\x10\x03\x00\x00")


def make_isbin():
    b = isbin.ISBuilder()
    t = b.alloc(b"\0" * 8)
    b.set_ptr(t, b.add_string("HELLO"))
    b.put_u32(t + 4, 1234)
    b.add_label("Table", t)
    return b.to_bytes()


class IsbinTest(unittest.TestCase):
    def test_identity_after_parse(self):
        raw = make_isbin()
        self.assertEqual(isbin.ISBuilder(isbin.ISBin(raw)).to_bytes(), raw)

    def test_edit(self):
        raw = make_isbin()
        b = isbin.ISBuilder(isbin.ISBin(raw))
        o = b.alloc(b"\0" * 16)
        b.set_ptr(o, b.add_string("HELLO"))             # existing string is reused
        b.set_ptr(o + 4, b.add_string("WORLD"))         # new string
        b.put_u32(o + 8, 7)
        b.add_label("Second", o)
        c = isbin.ISBin(b.to_bytes())
        self.assertEqual(c.str_at_ptr(c.labels["Second"]), "HELLO")
        self.assertEqual(c.str_at_ptr(c.labels["Second"] + 4), "WORLD")
        self.assertEqual(c.u32(c.labels["Second"] + 8), 7)
        self.assertEqual(c.str_at_ptr(c.labels["Table"]), "HELLO")
        self.assertEqual(c.pointer_count, 3)
        self.assertEqual(c.labels["Table"], 0)
        self.assertEqual(c.data_size % 4, 0)

    def test_null_pointer_and_errors(self):
        b = isbin.ISBuilder(isbin.ISBin(make_isbin()))
        b.set_ptr(0, None)
        self.assertNotIn(0, b.pointers)
        with self.assertRaises(ValueError):
            b.put(10 ** 6, b"x")
        with self.assertRaises(ValueError):
            b.set_ptr(0, 10 ** 6)
        b.remove_label("Table")
        self.assertEqual(isbin.ISBin(b.to_bytes()).label_count, 0)


class MessTest(unittest.TestCase):
    CASES = [
        b"Hello\x0a\x11", b"\x05FL|IKE|YUNE||\x04R\x8f\xe3\x89\xba|\x0701\x08" b"1D\x02mc\x02w4text\x10\x09\x0f\x12",
        b"@[A]OK [Proge] \x0b12\x0c01\x0d1D\x0e1D", b"\x01*x\x03abcy", b"\x05FL||\x02WOz", b"\x13",
        "日本語".encode("shift_jis"), b"", b"back\\slash~tilde",
    ]

    def test_escaped_inverse(self):
        for raw in self.CASES:
            with self.subTest(raw=raw):
                self.assertEqual(mess.encode(mess.render(raw, "tags", True), True), raw)

    def test_unescaped_inverse_when_unambiguous(self):
        raw = b"\x07" b"01Hello\x0a\x11\x02w3"
        self.assertEqual(mess.encode(mess.render(raw), False), raw)

    def test_literal_bracket_in_plain_mode(self):
        self.assertEqual(mess.encode("a [ b ] c", False), b"a [ b ] c")      # not a tag: kept as text
        self.assertEqual(mess.encode("a [[A]OK", True), b"a [A]OK")
        with self.assertRaises(ValueError):
            mess.encode("a [x y", True)

    def test_bad_char(self):
        with self.assertRaises(ValueError):
            mess.encode("\U0001F600")

    def make(self):
        b = isbin.ISBuilder()
        names = {b"MS_B": b"two", b"MS_A": b"one\x11", b"MS_C": b"three"}
        b.data = bytearray()
        offs = {}
        for k in names:
            offs[k] = len(b.data)
            b.data += names[k] + b"\0"
        b.labels = sorted((offs[k], k) for k in names)
        b.labels.sort(key=lambda t: t[1])
        return b.to_bytes()

    def test_build(self):
        raw = self.make()
        self.assertEqual(mess.build(raw, {}), raw)
        for compact in (False, True):
            out = mess.build(raw, {"MS_A": "new[A]", "MS_D": "added", "MS_C": None}, compact=compact)
            b = isbin.ISBin(out)
            names = [n for _, n in b.label_list]
            self.assertEqual(names, sorted(names))
            got = {n: b.data[o:b.data.index(b"\0", o)] for o, n in b.label_list}
            self.assertEqual(got, {"MS_A": b"new\x11", "MS_B": b"two", "MS_D": b"added"})
        with self.assertRaises(KeyError):
            mess.build(raw, {"MS_Z": None})

    def test_texts_are_aligned(self):
        src = isbin.ISBuilder()
        src.data = bytearray(b"one\0two\0")
        src.labels = [(0, b"MS_A"), (4, b"MS_B")]
        edits = {"MS_A": "a", "MS_C": "bc", "MS_D": "defgh", "MS_E": "ijklmno"}
        for compact in (False, True):
            with self.subTest(compact=compact):
                b = isbin.ISBin(mess.build(src.to_bytes(), edits, compact=compact))
                self.assertEqual([n for o, n in b.label_list if o % 4], [])
                got = {n: b.data[o:b.data.index(b"\0", o)] for o, n in b.label_list}
                self.assertEqual(got, {"MS_A": b"a", "MS_B": b"two", "MS_C": b"bc",
                                       "MS_D": b"defgh", "MS_E": b"ijklmno"})

    def test_tsv(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, "e.tsv")
            with open(p, "w", encoding="utf-8") as f:
                f.write("# comment\nMS_A\tline1\\nline2\\ttab\\\\ [A]\n")
            self.assertEqual(mess.load_edits(p), {"MS_A": "line1\nline2\ttab\\ [A]"})


def sample_dispos():
    unit = {"serial": 2000, "flags": 0x49, "pid": "PID_A", "jid": "JID_B", "start": [1, 2], "end": [3, 4],
            "level": 5, "army": 1, "laguz_gauge": 0, "team": 2, "stat_mod": {"hp": 3, "str": -2},
            "unk_1c": 0, "dir_start": 1, "dir_end": 2, "affinity": "fire", "items": ["IID_X", "IID_Y"],
            "skills": ["SID_Z"], "ai": {"attack": "SEQ_A", "move": "SEQ_M", "heal": None, "movetype": "MTYPE_N",
                                        "retreat": None}}
    return {"date": "2007/06/05 0:00:00", "date_label": "bmapx_date_n",
            "groups": [{"name": "bmapx_teki_n", "gtype": 1, "param": 9, "units": [unit]},
                       {"name": "bmapx_mikata_n", "gtype": 2, "param": 1, "units": []}]}


class DisposTest(unittest.TestCase):
    def test_round_trip_and_edit(self):
        info = sample_dispos()
        raw = dispos.build(info)
        self.assertEqual(dispos.build(dispos.parse(isbin.ISBin(raw))), raw)
        p = dispos.parse(isbin.ISBin(raw))
        u = p["groups"][1 if p["groups"][0]["name"] == "bmapx_teki_n" else 0]
        teki = [g for g in p["groups"] if g["name"] == "bmapx_teki_n"][0]
        self.assertEqual(teki["units"][0]["items"], ["IID_X", "IID_Y"])
        self.assertEqual(teki["units"][0]["stat_mod"]["str"], -2)
        v = json.loads(json.dumps(teki["units"][0]))
        v.update(serial=2001, level=40, start=[9, 9])
        v["items"] = ["IID_NEW"]
        teki["units"].append(v)
        teki["units"].pop(0)
        q = dispos.parse(isbin.ISBin(dispos.build(p)))
        t2 = [g for g in q["groups"] if g["name"] == "bmapx_teki_n"][0]
        self.assertEqual([(x["serial"], x["level"], x["items"]) for x in t2["units"]], [(2001, 40, ["IID_NEW"])])

    def test_validation(self):
        info = sample_dispos()
        info["groups"][0]["units"][0]["level"] = 300
        with self.assertRaises(ValueError):
            dispos.build(info)
        info = sample_dispos()
        info["groups"][0]["units"][0]["stat_mod"]["hp"] = 200
        with self.assertRaises(ValueError):
            dispos.build(info)
        info = sample_dispos()
        info["groups"].append(dict(info["groups"][0]))
        with self.assertRaises(ValueError):
            dispos.build(info)


class PackTest(unittest.TestCase):
    def test_build(self):
        ents = [("a.g", b"x" * 33), ("b.tpl", b""), (b"\x82\x8cid.g", b"yy")]
        raw = pack.build(ents)
        self.assertEqual(len(raw) % 32, 0)
        p = pack.Pack(raw)
        self.assertEqual([len(d) for _, d in p.items()], [33, 0, 2])
        self.assertEqual(p.name_bytes[2], b"\x82\x8cid.g")
        self.assertTrue(all(o % 32 == 0 for _, o, _ in p.entries))
        self.assertEqual(pack.build([(nb, p.raw[o:o + s]) for nb, (_, o, s) in zip(p.name_bytes, p.entries)]), raw)

    def test_folder(self):
        with tempfile.TemporaryDirectory() as d:
            raw = pack.build([("z.g", b"1"), ("a.g", b"22")])
            src = os.path.join(d, "x.pak")
            with open(src, "wb") as f:
                f.write(raw)
            out = os.path.join(d, "out")
            self.assertEqual(pack.unpack(src, out), ["z.g", "a.g"])
            self.assertEqual(pack.build(pack.pack_dir(out)), raw)


def sine(n, rate=32000, f=440.0, amp=12000):
    return [int(amp * math.sin(2 * math.pi * f * i / rate) + 2000 * math.sin(2 * math.pi * 3 * f * i / rate))
            for i in range(n)]


class BrstmTest(unittest.TestCase):
    def test_mono_adpcm(self):
        x = sine(50000)
        out = brstm.build_rstm([x], 32000)
        r = Rstm(out)
        self.assertEqual((r.nch, r.rate, r.nsamples, r.block_size, r.format, r.loop), (1, 32000, 50000, 0x2000, 2, 0))
        self.assertEqual(r.nblocks, 4)
        self.assertEqual(len(out), r.blocks["DATA"][0] + r.blocks["DATA"][1])
        self.assertEqual(r.last_block_padded % 32, 0)
        d = r.decode()[0]
        self.assertEqual(len(d), 50000)
        self.assertGreater(brstm.snr_db(x, d), 30)

    def test_stereo_loop(self):
        x, y = sine(30000), sine(30000, f=330.0)
        out = brstm.build_rstm([x, y], 22050, loop_start=14 * 500 + 3)
        r = Rstm(out)
        self.assertEqual((r.nch, r.loop, r.loop_start), (2, 1, 14 * 500))
        dec = r.decode()
        for a, b in zip((x, y), dec):
            self.assertGreater(brstm.snr_db(a, b), 30)
        ls = r.loop_start
        for c in range(2):         # loop history equals decoded samples before the loop point
            self.assertEqual((r.adpcm[c]["loop_yn1"], r.adpcm[c]["loop_yn2"]), (dec[c][ls - 1], dec[c][ls - 2]))
        # ADPC seek table = decoder history at each block start
        d = r.raw
        base = r.blocks["ADPC"][0] + 8
        for b in range(r.nblocks):
            for c in range(2):
                yn1, yn2 = struct.unpack_from(">hh", d, base + 4 * (b * 2 + c))
                if b:
                    self.assertEqual((yn1, yn2), (dec[c][b * 14336 - 1], dec[c][b * 14336 - 2]))

    def test_pcm16_exact(self):
        x = sine(9000)
        r = Rstm(brstm.build_rstm([x], 32000, pcm16=True))
        self.assertEqual(r.format, 1)
        self.assertEqual(r.decode(), [x])

    def test_edge_sizes(self):
        for n in (1, 13, 14, 15, 14336, 14337, 28672):
            x = sine(n)
            r = Rstm(brstm.build_rstm([x], 32000))
            self.assertEqual(len(r.decode()[0]), n)

    def test_errors(self):
        with self.assertRaises(ValueError):
            brstm.build_rstm([[0] * 10] * 3, 32000)
        with self.assertRaises(ValueError):
            brstm.build_rstm([[0] * 10], 32000, loop_start=10)

    def test_wav_cli(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, "a.wav")
            w = wave.open(p, "wb")
            w.setnchannels(2)
            w.setsampwidth(2)
            w.setframerate(32000)
            x = sine(20000)
            w.writeframes(struct.pack("<%dh" % 40000, *[v for s in zip(x, x) for v in s]))
            w.close()
            ch, rate = brstm.read_wav(p)
            self.assertEqual((len(ch), rate, ch[0]), (2, 32000, x))
            o = os.path.join(d, "a.brstm")
            brstm._encode_main([p, o, "--loop-start", "1400", "--loop-end", "15000"])
            r = brstm.load(o)
            self.assertEqual((r.nsamples, r.loop_start), (15000, 1400))


class TplTest(unittest.TestCase):
    def img(self, w, h, seed=3):
        rnd = random.Random(seed)
        return bytes(rnd.randrange(256) for _ in range(w * h * 4))

    def test_lossless_formats(self):
        w, h = 13, 7
        px = self.img(w, h)
        d = tpl.encode_image(px, w, h, "RGBA8")
        self.assertEqual(tpl.decode(d, 0, w, h, 6)[: 4 * 4], px[: 4 * 4])
        self.assertEqual(tpl.decode(d, 0, w, h, 6), px)
        for name in ("RGB5A3", "RGB565", "I8", "IA8", "CMPR"):
            fid = tpl.ENCODE_FORMATS[name]
            dec = tpl.decode(tpl.encode_image(px, w, h, name), 0, w, h, fid)
            again = tpl.encode_image(dec, w, h, name)           # quantised data is a fixed point
            if name != "CMPR":
                self.assertEqual(tpl.decode(again, 0, w, h, fid), dec, name)

    def test_cmpr_quality(self):
        w = h = 16
        px = bytearray()
        for y in range(h):
            for x in range(w):
                px += bytes((x * 16, y * 16, 128, 255))
        dec = tpl.decode(tpl.encode_image(bytes(px), w, h, "CMPR"), 0, w, h, 0xE)
        se = sum((a - b) ** 2 for a, b in zip(px, dec))
        self.assertGreater(10 * math.log10(255 * 255 * len(px) / max(se, 1)), 28)

    def test_cmpr_alpha(self):
        px = bytes((255, 0, 0, 0) * 8 + (0, 255, 0, 255) * 8)
        dec = tpl.decode(tpl.encode_image(px, 4, 4, "CMPR"), 0, 4, 4, 0xE)
        self.assertEqual([dec[i + 3] for i in range(0, 64, 4)], [0] * 8 + [255] * 8)

    def test_container_and_png(self):
        with tempfile.TemporaryDirectory() as d:
            w, h = 9, 5
            px = self.img(w, h, 5)
            png = os.path.join(d, "a.png")
            tpl.write_png(png, w, h, px)
            self.assertEqual(tpl.read_png(png), (w, h, px))
            out = os.path.join(d, "a.tpl")
            tpl.encode_png(png, out, "RGB5A3")
            with open(out, "rb") as f:
                t = tpl.TPL(f.read())
            self.assertEqual((t.images[0].width, t.images[0].height, t.images[0].format_name), (w, h, "RGB5A3"))
            self.assertEqual(t.images[0].data_off % 32, 0)
            cms = os.path.join(d, "a.cms")
            tpl.encode_png(png, cms, "RGBA8")
            self.assertEqual(tpl.TPL.from_file(cms).images[0].decode()[2], px)

    def test_png_variants(self):
        import zlib

        def chunk(t, d):
            return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
        with tempfile.TemporaryDirectory() as d:
            # 2x1 grayscale+alpha with a Sub filter, and 2x1 palette image with tRNS
            raw = b"\x01" + bytes((10, 200, 5, 100))
            p = os.path.join(d, "ga.png")
            with open(p, "wb") as f:
                f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", 2, 1, 8, 4, 0, 0, 0)) +
                        chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))
            self.assertEqual(tpl.read_png(p)[2], bytes((10, 10, 10, 200, 15, 15, 15, 44)))
            p2 = os.path.join(d, "pal.png")
            with open(p2, "wb") as f:
                f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", 2, 1, 8, 3, 0, 0, 0)) +
                        chunk(b"PLTE", bytes((1, 2, 3, 4, 5, 6))) + chunk(b"tRNS", bytes((0, 128))) +
                        chunk(b"IDAT", zlib.compress(b"\x00\x00\x01")) + chunk(b"IEND", b""))
            self.assertEqual(tpl.read_png(p2)[2], bytes((1, 2, 3, 0, 4, 5, 6, 128)))
            with self.assertRaises(ValueError):
                tpl.read_png(__file__)


class Fe10DataPatchTest(unittest.TestCase):
    def make_db(self):
        """Tiny FE10Data-like container with one person, one job and one item."""
        b = isbin.ISBuilder()
        S = b.add_string

        def ptrs(o, names):
            for i, n in enumerate(names):
                b.set_ptr(o + 4 * i, S(n) if n else None)
        # PersonData: count, 1 record with 1 skill
        po = b.alloc(b"\0" * (4 + 0x20 + 4 + 4 + 16 + 27 + 8))
        b.put_u32(po, 1)
        r = po + 4
        b.put(r, bytes((1, 0, 5, 0)))
        ptrs(r + 4, ["PID_A", "MPID_A", "MNPID_A", "FID_A", "JID_X", "fire", "-" * 12])
        ptrs(r + 0x20, ["SID_S", None])
        blk = r + 0x20 + 4 + 4 + 16
        b.put(blk + 19, bytes((10, 20, 30, 40, 50, 60, 70, 80)))
        b.add_label("PersonData", po)
        # JobData: count, record without skills
        jo = b.alloc(b"\0" * (4 + 0x2c + 16 + 4 + 32 + 8))
        b.put_u32(jo, 1)
        ptrs(jo + 4, ["JID_X", "MJID_X", "jp", "MH_J_X", None, None, None, None, "AID_X", "-" * 12, "A" * 12])
        b.put(jo + 4 + 0x2c + 9, bytes((6,)))
        b.add_label("JobData", jo)
        # ItemData: count, record with no attributes
        io = b.alloc(b"\0" * (4 + 0x24 + 16 + 4 + 8))
        b.put_u32(io, 1)
        ptrs(io + 4, ["IID_X", "MIID_X", "MH_I_X", "sword", None, "E", None, None, None])
        b.put(io + 4 + 0x24 + 4, bytes((7, 80)))
        b.add_label("ItemData", io)
        return isbin.ISBin(b.to_bytes())

    def test_patch(self):
        db = self.make_db()
        self.assertEqual(fe10data.patch(db, {}), db.raw)
        out = fe10data.patch(db, {"person": {"PID_A": {"growth_str": 61, "job": "JID_NEW", "level": 9,
                                                         "weapon_ranks": {"sword": "C", "staff": "A"}}},
                                  "job": {"JID_X": {"move": 8, "cap_hp": 70, "base_def": -3}},
                                  "item": {"IID_X": {"might": 12, "price_per_use": 300, "type": "axe"}}})
        c = isbin.ISBin(out)
        p = fe10data.parse_persons(c)[0]
        self.assertEqual((p["growths"]["str"], p["job"], p["level"], p["weapon_ranks"]),
                         (61, "JID_NEW", 9, {"sword": "C", "staff": "A"}))
        self.assertEqual(p["growths"]["hp"], 10)
        self.assertEqual(p["skills"], ["SID_S"])
        j = fe10data.parse_jobs(c)[0]
        self.assertEqual((j["move"], j["caps"]["hp"], j["bases"]["def"]), (8, 70, -3))
        i = fe10data.parse_items(c)[0]
        self.assertEqual((i["might"], i["price_per_use"], i["type"], i["hit"]), (12, 300, "axe", 80))
        self.assertEqual(fe10data.parse_persons(isbin.ISBin(out))[0]["pid"], "PID_A")

    def test_append(self):
        db = self.make_db()
        for table, parse, idf, old in (("person", fe10data.parse_persons, "pid", "PID_A"),
                                       ("job", fe10data.parse_jobs, "jid", "JID_X"),
                                       ("item", fe10data.parse_items, "iid", "IID_X")):
            c = isbin.ISBin(fe10data.append(db, table, [("NEW_1", old), ("NEW_2", old)]))
            first, *new = [{k: v for k, v in r.items() if k != "offset"} for r in parse(c)]
            self.assertEqual(first, {k: v for k, v in parse(db)[0].items() if k != "offset"})
            self.assertEqual(new, [dict(first, index=n + 1, **{idf: "NEW_%d" % n}) for n in (1, 2)])
            for bad in ([(old, old)], [("NEW_1", "NONE")], [("NEW_1", old), ("NEW_1", old)]):
                with self.subTest(table=table, bad=bad), self.assertRaises(fe10data.PatchError):
                    fe10data.append(db, table, bad)
        with self.assertRaises(fe10data.PatchError):
            fe10data.append(db, "skill", [])

    def test_errors(self):
        db = self.make_db()
        for bad, msg in (({"person": {"PID_A": {"zzz": 1}}}, "unknown field"),
                         ({"person": {"PID_A": {"level": 256}}}, "out of range"),
                         ({"person": {"PID_A": {"base_hp": 128}}}, "out of range"),
                         ({"person": {"PID_Q": {}}}, "unknown id"),
                         ({"person": {"PID_A": {"job": 3}}}, "string"),
                         ({"person": {"PID_A": {"skill_5": "SID_X"}}}, "unknown field"),
                         ({"person": {"PID_A": {"weapon_ranks": {"sword": "Q"}}}}, "rank"),
                         ({"person": {"PID_A": {"weapon_ranks": {"fist": "A"}}}}, "weapon type"),
                         ({"item": {"IID_X": {"bonus_hp": 1}}}, "unknown field"),
                         ({"nonsense": {}}, "does not apply")):
            with self.subTest(bad=bad), self.assertRaisesRegex(fe10data.PatchError, msg):
                fe10data.patch(db, bad)
        with self.assertRaises(fe10data.PatchError):
            fe10data.patch(db, [])

    def test_shop(self):
        b = isbin.ISBuilder()
        o = b.alloc(b"\0" * 12)
        b.set_ptr(o, b.add_string("IID_A"))
        b.add_label("WSHOP_ITEMS_C0101", o)
        b.add_label("SHOP_PERSON_C0101", b.alloc(bytes((1, 2, 3, 4))))
        sh = isbin.ISBin(b.to_bytes())
        # fe10data._kind needs the C0000 label to call it a shop file
        sh2 = isbin.ISBuilder(sh)
        sh2.add_label("WSHOP_ITEMS_C0000", sh2.alloc(b"\0" * 4))
        sh = isbin.ISBin(sh2.to_bytes())
        out = fe10data.patch(sh, {"shop": {"C0101": {"weapons": ["IID_B", {"iid": "IID_C", "unk_4": 9}],
                                                      "items": ["IID_D"], "person": [6, 6, 6, 0]},
                                           "C0102": {"weapons": []}}})
        r = fe10data.parse_shop(isbin.ISBin(out))
        self.assertEqual(r["weapons"]["C0101"], [{"iid": "IID_B", "unk_4": 0}, {"iid": "IID_C", "unk_4": 9}])
        self.assertEqual(r["items"]["C0101"], [{"iid": "IID_D", "unk_4": 0}])
        self.assertEqual(r["person"]["C0101"], [6, 6, 6, 0])
        self.assertEqual(r["weapons"]["C0102"], [])
        for bad in ({"shop": {"X": {}}}, {"shop": {"C0101": {"swords": []}}},
                    {"shop": {"C0101": {"weapons": [{"iid": 5}]}}}):
            with self.assertRaises(fe10data.PatchError):
                fe10data.patch(sh, bad)


if __name__ == "__main__":
    unittest.main()
