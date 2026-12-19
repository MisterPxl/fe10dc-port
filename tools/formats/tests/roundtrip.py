#!/usr/bin/env python3
"""Round trips of the format writers on a real disc extract.

  roundtrip.py DISC_FILES_DIR [--only lz10,isbin,...] [--sample N] [--scratch DIR]

DISC_FILES_DIR is the `files/` folder of the extracted disc (read only). One
summary line per format: N files, identical (byte-for-byte), parse-equal
(re-read gives the same content), failed. Exit status 1 if anything failed.
--sample N tests every Nth file only (lz10, brstm and tpl are slow in pure Python).
"""
import argparse
import glob
import json
import os
import struct
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))

import brstm  # noqa: E402
import dispos  # noqa: E402
import fe10data  # noqa: E402
import isbin  # noqa: E402
import lz10  # noqa: E402
import mess  # noqa: E402
import pack  # noqa: E402
import tpl  # noqa: E402
from nwsnd import Rstm  # noqa: E402

RESULTS = []


def rd(path):
    with open(path, "rb") as f:
        return f.read()


def walk(root, exts, sample=1):
    out = []
    for dp, dns, fns in os.walk(root):
        dns.sort()
        for fn in sorted(fns):
            if fn.lower().endswith(exts):
                out.append(os.path.join(dp, fn))
    return out[::sample]


def report(name, n, ident, peq, failed, extra="", t0=None):
    line = "%-9s %5d files  identical %5d  parse-equal %5d  failed %d%s" % (
        name, n, ident, peq, len(failed), (" " + extra) if extra else "")
    if t0:
        line += "  (%.0fs)" % (time.time() - t0)
    print(line)
    for f in failed[:8]:
        print("    FAIL", f)
    RESULTS.append(len(failed))


def t_lz10(root, a):
    t0 = time.time()
    files = walk(root, (".cms", ".cmp"), a.sample)
    n = peq = tot_in = tot_out = 0
    failed = []
    for p in files:
        raw = rd(p)
        if not lz10.is_lz10(raw):
            continue
        n += 1
        try:
            plain = lz10.decompress(raw)
            c = lz10.compress(plain)
            ok = lz10.decompress(c) == plain
            vs = lz10.compress(plain, vram_safe=False) if len(plain) < 400000 else None
            if vs is not None and lz10.decompress(vs) != plain:
                ok = False
        except Exception as e:
            ok, c = False, b""
            p += " (%s)" % e
        tot_in += len(raw)
        tot_out += len(c)
        if ok:
            peq += 1
        else:
            failed.append(p)
    report("lz10", n, 0, peq, failed, "ours/orig size %.3f" % (tot_out / max(tot_in, 1)), t0)


def iter_isbin(root):
    for p in walk(root, (".bin", ".m", ".cms", ".gs", ".g")):
        raw = rd(p)
        if p.endswith(".cms") and lz10.is_lz10(raw):
            try:
                raw = lz10.decompress(raw)
            except Exception:
                continue
        if isbin.ISBin.check(raw):
            try:
                isbin.ISBin(raw)
            except Exception:
                continue
            yield p, raw


def t_isbin(root, a):
    t0 = time.time()
    n = ident = 0
    failed = []
    for p, raw in iter_isbin(root):
        n += 1
        if isbin.ISBuilder(isbin.ISBin(raw)).to_bytes() == raw:
            ident += 1
        else:
            failed.append(p)
    # edit smoke test on one file: grow data, add string + label, re-read
    p = os.path.join(root, "FE10Data.cms")
    b = isbin.ISBin(lz10.load(p))
    nb = isbin.ISBuilder(b)
    o = nb.alloc(b"\0" * 8)
    nb.set_ptr(o, nb.add_string("PID_ROUNDTRIP_TEST"))
    nb.add_label("RoundTripTest", o)
    c = isbin.ISBin(nb.to_bytes())
    ok = c.str_at_ptr(c.labels["RoundTripTest"]) == "PID_ROUNDTRIP_TEST" and \
        c.labels["PersonData"] == b.labels["PersonData"] and c.pointer_count == b.pointer_count + 1
    if not ok:
        failed.append("edit test on FE10Data.cms")
    report("isbin", n, ident, 0, failed, "(+1 edit test)", t0)


def t_mess(root, a):
    t0 = time.time()
    files = sorted(glob.glob(os.path.join(root, "Mess", "*.m")))
    ident = n = nmsg = 0
    failed = []
    for p in files:
        n += 1
        raw = rd(p)
        if mess.build(raw, {}) == raw:
            ident += 1
        else:
            failed.append(p)
        m = mess.MessFile(p)
        for k, v in m.messages.items():
            nmsg += 1
            try:
                if mess.encode(mess.render(v, "tags", True), True) != v:
                    failed.append("%s %s: escaped tags" % (os.path.basename(p), k))
            except Exception as e:
                failed.append("%s %s: %s" % (os.path.basename(p), k, e))
    # edit test: change, add, delete; compact repack keeps all other messages
    p = os.path.join(root, "Mess", "e_c0101.m") if os.path.exists(os.path.join(root, "Mess", "e_c0101.m")) else files[0]
    m = mess.MessFile(p)
    k0 = next(iter(m.messages))
    ks = list(m.messages)
    for compact in (False, True):
        out = mess.build(rd(p), {k0: "[Speaker:01]Edited.[A]", "MS_NEW_TEST": "New [[ text", ks[1]: None},
                         escaped=True, compact=compact)
        open(os.path.join(a.scratch, "mess_edit.m"), "wb").write(out)
        m2 = mess.MessFile(os.path.join(a.scratch, "mess_edit.m"))
        good = (m2.get(k0, escape=True) == "[Speaker:01]Edited.[A]" and
                m2.get("MS_NEW_TEST", escape=True) == "New [[ text" and ks[1] not in m2.messages and
                all(m2.messages[k] == m.messages[k] for k in ks[2:]))
        if not good:
            failed.append("edit test (compact=%s)" % compact)
    report("mess", n, ident, 0, failed, "(%d messages encode==decode^-1, +edit tests)" % nmsg, t0)


def t_dispos(root, a):
    t0 = time.time()
    files = walk(os.path.join(root, "zmap"), ("dispos_n.bin", "dispos_h.bin", "dispos_c.bin"))
    n = ident = peq = 0
    failed = []
    for p in files:
        n += 1
        raw = rd(p)
        info = dispos.parse(p)
        out = dispos.build(info)
        if out == raw:
            ident += 1
        elif dispos.parse(isbin.ISBin(out)) == dispos.parse(isbin.ISBin(raw)):
            peq += 1
        else:
            failed.append(p)
    # edit test: add a unit, change level/items, remove a unit
    p = os.path.join(root, "zmap", "bmap0101", "dispos_n.bin")
    info = dispos.parse(p)
    g = next(g for g in info["groups"] if g["units"])
    u0 = json.loads(json.dumps(g["units"][0]))
    u0["serial"] += 900
    u0["level"] = 31
    u0["items"] = ["IID_BRAVESWORD"]
    u0.pop("items_slots", None)
    g["units"].append(u0)
    removed = g["units"].pop(0)
    out = dispos.parse(isbin.ISBin(dispos.build(info)))
    g2 = next(x for x in out["groups"] if x["name"] == g["name"])
    if not (len(g2["units"]) == len(g["units"]) and g2["units"][-1]["level"] == 31 and
            g2["units"][-1]["items"] == ["IID_BRAVESWORD"] and removed["serial"] not in
            [u["serial"] for u in g2["units"]]):
        failed.append("edit test")
    report("dispos", n, ident, peq, failed, "(+edit test)", t0)


def t_fe10data(root, a):
    t0 = time.time()
    cands = [os.path.join(root, "FE10Data.cms"), os.path.join(root, "FE10Growth.cms")] + \
        sorted(glob.glob(os.path.join(root, "Shop", "shopitem_*.bin")))
    n = ident = peq = 0
    failed = []
    for p in cands:
        n += 1
        raw = rd(p)
        b = fe10data.load(p)
        out = fe10data.patch(b, {})
        if out == b.raw:
            ident += 1
        else:
            failed.append(p)
        if p.endswith(".cms"):
            c = lz10.compress(out)
            if lz10.decompress(c) == b.raw:
                peq += 1
            else:
                failed.append(p + " (LZ10)")
    # edit tests
    b = fe10data.load(cands[0])
    pre = fe10data.parse_all(b)
    ed = {"person": {"PID_IKE": {"growth_str": 60, "job": "JID_ROUNDTRIP_NEW", "level": 7,
                                 "weapon_ranks": {"sword": "S"}}},
          "item": {pre["items"][2]["iid"]: {"might": 99, "price_per_use": 1234}},
          "job": {pre["jobs"][0]["jid"]: {"cap_hp": 99, "promo_str": -3}}}
    post = fe10data.parse_all(fe10data.ISBin(fe10data.patch(b, ed)))
    exp = json.loads(json.dumps(pre))
    exp["persons"][0].update(job="JID_ROUNDTRIP_NEW", level=7)
    exp["persons"][0]["growths"]["str"] = 60
    exp["persons"][0]["weapon_ranks_str"] = post["persons"][0]["weapon_ranks_str"]
    exp["persons"][0]["weapon_ranks"] = post["persons"][0]["weapon_ranks"]
    exp["items"][2].update(might=99, price_per_use=1234)
    exp["jobs"][0]["caps"]["hp"] = 99
    exp["jobs"][0]["promo_gains"]["str"] = -3
    strip = lambda d: json.loads(json.dumps(d))  # noqa: E731
    if strip(post) != exp or post["persons"][0]["weapon_ranks"].get("sword") != "S":
        failed.append("FE10Data edit test")
    for bad in ({"person": {"PID_IKE": {"nope": 1}}}, {"person": {"PID_IKE": {"level": 256}}},
                {"person": {"PID_NOBODY": {}}}, {"job": {}}, {"person": {"PID_IKE": {"job": 5}}}):
        try:
            fe10data.patch(b, bad) if bad != {"job": {}} else fe10data.patch(
                fe10data.load(cands[1]), bad)
            failed.append("no error for %r" % bad)
        except fe10data.PatchError:
            pass
    sh = fe10data.load(cands[2])
    out = fe10data.patch(sh, {"shop": {"C0102": {"weapons": ["IID_IRONSWORD", {"iid": "IID_X", "unk_4": 5}]}}})
    r0, r1 = fe10data.parse_shop(sh), fe10data.parse_shop(fe10data.ISBin(out))
    if r1["weapons"]["C0102"] != [{"iid": "IID_IRONSWORD", "unk_4": 0}, {"iid": "IID_X", "unk_4": 5}] or \
            any(r1[k][c] != r0[k][c] for k in ("weapons", "items", "forge", "person")
                for c in r0[k] if c != "C0102" or k != "weapons"):
        failed.append("shop edit test")
    report("fe10data", n, ident, peq, failed, "(FE10Data, FE10Growth, 3 shops; +edit tests)", t0)


def t_pack(root, a):
    t0 = time.time()
    files = walk(root, (".cmp", ".pak"), a.sample)
    n = ident = peq = 0
    failed = []
    for p in files:
        raw = rd(p)
        if p.endswith(".cmp"):
            if not lz10.is_lz10(raw):
                continue
            raw = lz10.decompress(raw)
        if raw[:4] != b"pack":
            continue
        n += 1
        P = pack.Pack(raw)
        out = pack.build([(nb, P.raw[o:o + s]) for nb, (_, o, s) in zip(P.name_bytes, P.entries)])
        if out == raw:
            ident += 1
        elif list(pack.Pack(out).items()) == list(P.items()):
            peq += 1
        else:
            failed.append(p)
    # unpack / build through the folder form on one pack
    p = os.path.join(root, "ymu", "aik_mist", "pack.cmp")
    if os.path.exists(p):
        d = os.path.join(a.scratch, "pack_unpacked")
        pack.unpack(p, d)
        if pack.build(pack.pack_dir(d)) != lz10.decompress(rd(p)):
            failed.append("unpack/build folder form")
    report("pack", n, ident, peq, failed, "(+folder form)", t0)


def t_brstm(root, a):
    t0 = time.time()
    files = sorted(glob.glob(os.path.join(root, "Sound", "strm", "*.brstm")))
    files = [f for f in files if os.path.getsize(f) < 400000]
    step = max(1, len(files) // a.brstm_files)
    files = files[::step][:a.brstm_files]
    n = peq = 0
    failed = []
    snrs = []
    for p in files:
        n += 1
        f = brstm.load(p)
        ch = f.decode()
        ls = (f.loop_start // 14 * 14) if f.loop else None
        out = brstm.build_rstm(ch, f.rate, ls)
        g = Rstm(out)
        dec = g.decode()
        s = [brstm.snr_db(x, y) for x, y in zip(ch, dec)]
        snrs += s
        # layout: same size, same block fields, same header words outside the coefficient data
        ok = (len(out) == len(f.raw) and g.nblocks == f.nblocks and g.block_size == f.block_size and
              g.last_block_size == f.last_block_size and g.last_block_padded == f.last_block_padded and
              g.nsamples == f.nsamples and g.rate == f.rate and g.loop == f.loop and
              g.loop_start == f.loop_start and out[:0x40] == f.raw[:0x40] and min(s) > 15)
        pc = brstm.build_rstm(ch, f.rate, ls, pcm16=True)
        if Rstm(pc).decode() != ch:
            ok = False
        if ok:
            peq += 1
        else:
            failed.append(os.path.basename(p))
    fin = [x for x in snrs if x != float("inf")]
    report("brstm", n, 0, peq, failed, "(decode->encode->decode; SNR min %.1f avg %.1f dB over %d/%d non-silent channels; pcm16 exact)" % (
        min(snrs), sum(fin) / len(fin), len(fin), len(snrs)) if fin else "", t0)


def t_tpl(root, a):
    t0 = time.time()
    cnt = {}
    ident = n = 0
    failed = []
    psnrs = []
    for label, raw in tpl._iter_tpls(os.path.join(root, "window")):
        T = tpl.TPL(raw)
        for im in T.images:
            nm = im.format_name
            if nm not in tpl.ENCODE_FORMATS or cnt.get(nm, 0) >= a.tpl_per_format or im.width * im.height > 70000:
                continue
            cnt[nm] = cnt.get(nm, 0) + 1
            n += 1
            w, h, rgba = im.decode()
            data = tpl.encode_image(rgba, w, h, nm)
            if nm == "CMPR":
                t2 = tpl.TPL(tpl.build_tpl([{"width": w, "height": h, "format": im.format, "data": data}]))
                rgba2 = t2.images[0].decode()[2]
                se = sum((x - y) ** 2 for x, y in zip(rgba, rgba2))
                import math
                psnrs.append(10 * math.log10(255 * 255 * len(rgba) / max(se, 1)))
                continue
            if data == raw[im.data_off:im.data_off + len(data)]:
                ident += 1
            else:
                failed.append("%s %s" % (label, nm))
    lossless = n - cnt.get("CMPR", 0)
    report("tpl", n, ident, 0, failed, "(lossless formats %d/%d identical; CMPR %d images re-encoded, PSNR avg %.1f dB)" % (
        ident, lossless, cnt.get("CMPR", 0), sum(psnrs) / len(psnrs) if psnrs else 0), t0)


TESTS = {"lz10": t_lz10, "isbin": t_isbin, "mess": t_mess, "dispos": t_dispos,
         "fe10data": t_fe10data, "pack": t_pack, "brstm": t_brstm, "tpl": t_tpl}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[1])
    ap.add_argument("files_dir")
    ap.add_argument("--only")
    ap.add_argument("--sample", type=int, default=1)
    ap.add_argument("--scratch")
    ap.add_argument("--brstm-files", type=int, default=6, dest="brstm_files")
    ap.add_argument("--tpl-per-format", type=int, default=25, dest="tpl_per_format")
    a = ap.parse_args()
    if not os.path.isdir(a.files_dir):
        sys.exit("not a directory: %s" % a.files_dir)
    a.scratch = a.scratch or tempfile.mkdtemp(prefix="fe10writers_")
    os.makedirs(a.scratch, exist_ok=True)
    names = a.only.split(",") if a.only else list(TESTS)
    for nm in names:
        TESTS[nm](a.files_dir, a)
    bad = sum(RESULTS)
    print("TOTAL FAILED: %d" % bad)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
