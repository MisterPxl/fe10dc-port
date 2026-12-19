"""Reader for NW4R streams (Sound/strm/*.brstm, RSTM 1.0) and the single-file
NW4R sound formats extracted from the archive (.brwav, .brwar, .brwsd,
.brbnk, .brseq). See docs/formats/sound.md.

CLI:
  brstm.py info FILE [FILE...]          # JSON summary per file
  brstm.py wav FILE.brstm OUT.wav       # decode a stream (all channels)
  brstm.py wav FILE.brstm OUTDIR --tracks   # one stereo/mono wav per track
  brstm.py waves FILE.brwar OUTDIR      # every RWAV in a wave archive -> wav
  brstm.py dump FILE.brwsd|.brbnk|.brseq    # structure as JSON
  brstm.py scan DIR                     # summary table of all .brstm in DIR
  brstm.py encode IN.wav OUT.brstm [--loop-start N] [--loop-end N] [--pcm16] [--snr]
      PCM16 WAV (mono or stereo) -> RSTM 1.0, DSP-ADPCM with the layout of the
      disc's files (8 KiB blocks, ADPC seek table), or raw PCM16 with --pcm16.
      --loop-start N  loop from sample N (rounded down to a multiple of 14)
      --loop-end N    keep only the first N samples (the stream loops at its end)
      --snr           decode the result again and print the SNR per channel
"""
import json
import math
import os
import signal
import struct
import sys
import wave

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from nwsnd import Rstm, Rwar, Rwav, Rwsd, Rbnk, Rseq, write_wav  # noqa: E402

if hasattr(signal, "SIGPIPE"):   # not on Windows
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)


def load(path):
    with open(path, "rb") as fh:
        raw = fh.read()
    cls = {b"RSTM": Rstm, b"RWAR": Rwar, b"RWAV": Rwav, b"RWSD": Rwsd,
           b"RBNK": Rbnk, b"RSEQ": Rseq}.get(raw[:4])
    if cls is None:
        raise ValueError("%s: unknown magic %r" % (path, raw[:4]))
    return cls(raw)


# --------------------------------------------------------------------------
# Encoder: PCM16 -> RSTM 1.0. Own implementation of DSP-ADPCM from the public
# format description: 8-byte frames of 14 samples, 8 predictor pairs per
# channel, a predictor index and a 4-bit scale per frame, 4-bit residuals.

BLOCK_BYTES = 0x2000             # per channel, as in every disc stream
BLOCK_SAMPLES = BLOCK_BYTES // 8 * 14
PCM_BLOCK_SAMPLES = 0x1000       # --pcm16 only (no disc sample to copy)


def _align(n, a=0x20):
    return (n + a - 1) // a * a


def _frame_stats(x):
    """Per frame (c00, c01, c11, b0, b1, s00): sums for the order-2 prediction
    x[n] ~ a1*x[n-1] + a2*x[n-2], history taken from the original samples."""
    st = []
    p1 = p2 = 0
    for f in range(0, len(x), 14):
        c00 = c01 = c11 = b0 = b1 = s00 = 0
        for n in range(f, f + 14):
            v = x[n]
            c00 += p1 * p1
            c01 += p1 * p2
            c11 += p2 * p2
            b0 += v * p1
            b1 += v * p2
            s00 += v * v
            p2, p1 = p1, v
        st.append((c00, c01, c11, b0, b1, s00))
    return st


def _solve(c00, c01, c11, b0, b1):
    c00 += 1.0
    c11 += 1.0
    det = c00 * c11 - c01 * c01
    if det <= 1e-9:
        return 0.0, 0.0
    a1 = (b0 * c11 - b1 * c01) / det
    a2 = (b1 * c00 - b0 * c01) / det
    return max(-1.99, min(1.99, a1)), max(-1.99, min(1.99, a2))


def _err(st, a1, a2):
    c00, c01, c11, b0, b1, s00 = st
    return s00 - 2 * (a1 * b0 + a2 * b1) + a1 * a1 * c00 + 2 * a1 * a2 * c01 + a2 * a2 * c11


def search_coefs(stats, npred=8, iters=6):
    """Cluster the frames into npred predictors (LBG: split, then Lloyd steps
    minimising the summed squared open-loop prediction error). Returns 16 s16."""
    live = [s for s in stats if s[5] > 0]
    if len(live) > 6000:
        step = len(live) / 6000.0
        live = [live[int(i * step)] for i in range(6000)]
    cents = [_solve(*[sum(s[i] for s in live) for i in range(5)])] if live else [(0.0, 0.0)]
    while len(cents) < npred:
        cents = [c for a1, a2 in cents for c in ((a1 + 0.01, a2 - 0.005), (a1 - 0.01, a2 + 0.005))]
        cents = cents[:npred]
        for _ in range(iters):
            acc = [[0.0] * 5 for _ in cents]
            for s in live:
                k = min(range(len(cents)), key=lambda j: _err(s, *cents[j]))
                for i in range(5):
                    acc[k][i] += s[i]
            cents = [_solve(*acc[k]) if acc[k][0] > 0 else cents[k] for k in range(len(cents))]
    out = []
    for a1, a2 in cents:
        out += [max(-32768, min(32767, int(round(a1 * 2048)))),
                max(-32768, min(32767, int(round(a2 * 2048))))]
    return out


def encode_dsp(x, coefs):
    """Encode int16 samples with the given 16 coefficients.
    Returns (frame bytes, reconstructed samples as the decoder will produce them)."""
    n = len(x)
    x = list(x) + [0] * (-n % 14)
    q = [(coefs[2 * i] / 2048.0, coefs[2 * i + 1] / 2048.0) for i in range(8)]
    out = bytearray()
    rec = []
    h1 = h2 = 0
    for fi, st in enumerate(_frame_stats(x)):
        base = x[fi * 14:fi * 14 + 14]
        ranked = sorted(range(8), key=lambda j: _err(st, *q[j]))[:3]
        best = None
        for p in ranked:                  # closed-loop trial of the best open-loop predictors
            c1, c2 = coefs[2 * p], coefs[2 * p + 1]
            a1, a2 = q[p]
            e = 0.0                       # open-loop residual range -> first scale to try
            y1, y2 = h1, h2
            for v in base:
                e = max(e, abs(v - a1 * y1 - a2 * y2))
                y2, y1 = y1, v
            sh = 0
            while sh < 15 and e / (1 << sh) > 7.0:
                sh += 1
            while True:
                scale = 1 << sh
                y1, y2 = h1, h2
                nibs, outs, clip, se = [], [], False, 0
                for v in base:
                    pv = c1 * y1 + c2 * y2
                    nb = ((v << 11) - pv + (scale << 10)) // (scale << 11)
                    if nb > 7 or nb < -8:
                        clip = True
                        nb = 7 if nb > 7 else -8
                    s = (((nb * scale) << 11) + 1024 + pv) >> 11
                    s = 32767 if s > 32767 else -32768 if s < -32768 else s
                    nibs.append(nb & 15)
                    outs.append(s)
                    se += (s - v) * (s - v)
                    y2, y1 = y1, s
                if not clip or sh == 15:
                    break
                sh += 1
            if best is None or se < best[0]:
                best = (se, p, sh, nibs, outs, y1, y2)
        _, p, sh, nibs, outs, h1, h2 = best
        out.append(p << 4 | sh)
        for i in range(0, 14, 2):
            out.append(nibs[i] << 4 | nibs[i + 1])
        rec += outs
    return bytes(out), rec[:n]


def _adpcm_info(coefs, ps, loop_ps, lyn1, lyn2):
    return struct.pack(">16hHHhhHhhH", *coefs, 0, ps, 0, 0, loop_ps, lyn1, lyn2, 0)


def build_rstm(chans, rate, loop_start=None, pcm16=False):
    """chans: list of equal-length int16 sample lists -> RSTM 1.0 bytes."""
    nch = len(chans)
    if nch not in (1, 2):
        raise ValueError("only mono and stereo are supported")
    n = len(chans[0])
    if n == 0 or any(len(c) != n for c in chans):
        raise ValueError("empty or unequal channels")
    loop = loop_start is not None
    if loop:
        if not 0 <= loop_start < n:
            raise ValueError("loop start outside the stream")
        if not pcm16:
            loop_start -= loop_start % 14      # loop points sit on frame boundaries
    bs_samples = PCM_BLOCK_SAMPLES if pcm16 else BLOCK_SAMPLES
    bs_bytes = bs_samples * 2 if pcm16 else BLOCK_BYTES
    nb = (n + bs_samples - 1) // bs_samples
    last_samples = n - (nb - 1) * bs_samples
    if pcm16:
        last_size = last_samples * 2
    else:
        full, rem = divmod(last_samples, 14)
        last_size = full * 8 + (1 + (rem + 1) // 2 if rem else 0)
    last_pad = _align(last_size)
    infos, adpc, streams = [], [], []
    for c in chans:
        if pcm16:
            streams.append(struct.pack(">%dh" % n, *c))
            continue
        coefs = search_coefs(_frame_stats(list(c) + [0] * (-n % 14)))
        frames, rec = encode_dsp(c, coefs)
        streams.append(frames)
        ls = loop_start or 0
        infos.append(_adpcm_info(
            coefs, frames[0], frames[ls // 14 * 8],
            rec[ls - 1] if ls >= 1 else 0, rec[ls - 2] if ls >= 2 else 0))
        # decoder history at the start of every block (seek table)
        adpc.append([(rec[b * bs_samples - 1], rec[b * bs_samples - 2]) if b else (0, 0)
                     for b in range(nb)])
    data = bytearray()               # blocks interleaved by channel
    for b in range(nb):
        last = b == nb - 1
        for s in streams:
            if pcm16:
                chunk = s[b * bs_bytes:len(s) if last else (b + 1) * bs_bytes]
            else:
                chunk = s[b * BLOCK_BYTES:b * BLOCK_BYTES + (last_size if last else BLOCK_BYTES)]
            data += chunk + b"\0" * ((last_pad if last else bs_bytes) - len(chunk))
    # HEAD block, absolute offsets; DataRef offsets are relative to 0x48
    P = 0x48
    ch_end = 0xac + 4 + 8 * nch
    head = bytearray(b"HEAD\0\0\0\0")
    head += struct.pack(">BBHI", 1, 0, 0, 0x60 - P)             # stream info
    head += struct.pack(">BBHI", 1, 0, 0, 0x94 - P)             # track table
    head += struct.pack(">BBHI", 1, 0, 0, 0xac - P)             # channel table
    head += struct.pack(">4BHH11I", 1 if pcm16 else 2, 1 if loop else 0, nch, rate >> 16,
                        rate & 0xFFFF, 0, loop_start or 0, n, 0, nb, bs_bytes, bs_samples,
                        last_size, last_samples, last_pad, 0 if pcm16 else bs_samples,
                        0 if pcm16 else 4)
    head += struct.pack(">BBH", 1, 1, 0) + struct.pack(">BBHI", 1, 1, 0, 0xa0 - P)
    head += (struct.pack(">BBHI", 127, 64, 0, 0) + bytes([nch]) + bytes(range(nch))).ljust(12, b"\0")
    head += struct.pack(">BBH", nch, 0, 0)
    for i in range(nch):
        head += struct.pack(">BBHI", 1, 0, 0, ch_end + 0x38 * i - P)
    for i in range(nch):
        head += struct.pack(">BBHI", 1, 0, 0, ch_end + 0x38 * i + 8 - P)
        head += infos[i] if infos else b"\0" * 0x30
    head_size = _align(0x40 + len(head)) - 0x40
    head += b"\0" * (head_size - len(head))
    head[4:8] = struct.pack(">I", head_size)
    adpc_off = 0x40 + head_size
    adpc_blk = b""
    if not pcm16:
        ad = bytearray(b"ADPC\0\0\0\0")
        for b in range(nb):
            for c in range(nch):
                ad += struct.pack(">hh", *adpc[c][b])
        ad += b"\0" * (-len(ad) % 0x20)
        ad[4:8] = struct.pack(">I", len(ad))
        adpc_blk = bytes(ad)
    data_off = adpc_off + len(adpc_blk)
    struct.pack_into(">I", head, 0x70 - 0x40, data_off + 0x20)
    blk = b"DATA" + struct.pack(">II", 0x20 + len(data), 0x18) + b"\0" * 20
    hdr = bytearray(0x40)
    hdr[0:16] = b"RSTM" + struct.pack(">HHIHH", 0xFEFF, 0x0100,
                                       data_off + len(blk) + len(data), 0x40, 2)
    struct.pack_into(">II", hdr, 0x10, 0x40, head_size)
    struct.pack_into(">II", hdr, 0x18, adpc_off if adpc_blk else 0, len(adpc_blk))
    struct.pack_into(">II", hdr, 0x20, data_off, 0x20 + len(data))
    return bytes(hdr) + bytes(head) + adpc_blk + blk + bytes(data)


def read_wav(path):
    w = wave.open(path, "rb")
    try:
        if w.getsampwidth() != 2 or w.getcomptype() != "NONE":
            raise ValueError("%s: only 16-bit PCM WAV is supported" % path)
        nch, rate, n = w.getnchannels(), w.getframerate(), w.getnframes()
        raw = w.readframes(n)
    finally:
        w.close()
    v = struct.unpack("<%dh" % (n * nch), raw)
    return [list(v[c::nch]) for c in range(nch)], rate


def snr_db(ref, dec):
    num = sum(a * a for a in ref)
    den = sum((a - b) ** 2 for a, b in zip(ref, dec))
    if den == 0:
        return float("inf")
    return 10 * math.log10(num / den) if num else 0.0


def _encode_main(argv):
    import argparse
    ap = argparse.ArgumentParser(prog="brstm.py encode")
    ap.add_argument("wav")
    ap.add_argument("out")
    ap.add_argument("--loop-start", type=int)
    ap.add_argument("--loop-end", type=int)
    ap.add_argument("--pcm16", action="store_true")
    ap.add_argument("--snr", action="store_true")
    a = ap.parse_args(argv)
    chans, rate = read_wav(a.wav)
    if a.loop_end is not None:
        if not 0 < a.loop_end <= len(chans[0]):
            sys.exit("--loop-end outside the file (%d samples)" % len(chans[0]))
        chans = [c[:a.loop_end] for c in chans]
    raw = build_rstm(chans, rate, a.loop_start, a.pcm16)
    with open(a.out, "wb") as f:
        f.write(raw)
    print("%s: %d bytes, %d ch, %d Hz, %d samples%s" % (
        a.out, len(raw), len(chans), rate, len(chans[0]),
        ", loop from %d" % a.loop_start if a.loop_start is not None else ""))
    if a.snr:
        dec = load(a.out).decode()
        for i, (r, d) in enumerate(zip(chans, dec)):
            print("channel %d SNR %.2f dB" % (i, snr_db(r, d)))


def main(argv):
    if len(argv) > 1 and argv[1] == "encode":
        _encode_main(argv[2:])
        return 0
    if len(argv) < 3:
        print(__doc__)
        return 1
    cmd = argv[1]
    if cmd == "info":
        for p in argv[2:]:
            f = load(p)
            d = {"file": os.path.basename(p), "magic": f.magic, "version": f.version_str}
            if isinstance(f, Rstm):
                d.update(f.summary())
            elif isinstance(f, Rwav):
                d.update({k: v for k, v in f.info.items() if k != "chan"})
            elif isinstance(f, Rwar):
                d["waves"] = len(f)
            print(json.dumps(d))
    elif cmd == "wav":
        f = load(argv[2])
        chans = f.decode()
        if "--tracks" in argv:
            os.makedirs(argv[3], exist_ok=True)
            base = os.path.splitext(os.path.basename(argv[2]))[0]
            for i, t in enumerate(f.tracks):
                write_wav(os.path.join(argv[3], "%s_track%d.wav" % (base, i)),
                          [chans[c] for c in t["channels"]], f.rate)
        else:
            write_wav(argv[3], chans, f.rate)
    elif cmd == "waves":
        f = load(argv[2])
        os.makedirs(argv[3], exist_ok=True)
        for i in range(len(f)):
            w = f.wave(i)
            write_wav(os.path.join(argv[3], "%03d.wav" % i), w.decode(), w.info["rate"])
        print("wrote %d waves" % len(f))
    elif cmd == "dump":
        f = load(argv[2])
        if isinstance(f, Rwsd):
            out = {"sounds": f.sounds,
                   "waves": [{k: v for k, v in w.items() if k != "chan"} for w in f.waves]}
        elif isinstance(f, Rbnk):
            out = {"programs": f.programs,
                   "waves": [{k: v for k, v in w.items() if k != "chan"} for w in f.waves]}
        elif isinstance(f, Rseq):
            out = {"labels": f.labels, "code_size": len(f.code)}
        else:
            out = {"magic": f.magic}
        print(json.dumps(out, indent=1))
    elif cmd == "scan":
        d = argv[2]
        for name in sorted(os.listdir(d)):
            if not name.endswith(".brstm"):
                continue
            f = load(os.path.join(d, name))
            print("%-48s %-5s ch=%d tr=%d %5d Hz %8.2f s loop=%s" % (
                name, f.version_str, f.nch, len(f.tracks), f.rate,
                f.nsamples / f.rate, f.loop_start if f.loop else "-"))
    else:
        print(__doc__)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
