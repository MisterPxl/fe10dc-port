#!/usr/bin/env python3
"""HD movies from the player's own Blu-ray "Fire Emblem HD Movie Collection" (docs/port/HD_MOVIES.md
"From the Blu-ray"): finds the game's ten long movies in the video files of a folder and converts
them to <mods>/hd-movies/videos/<name>.webm (VP9 + Opus), which port/rvl-extra/hdmovie.cpp plays.

    hd_movies.py --files FILES --mods MODSDIR --src FOLDER [--ffmpeg PROGRAM] [--list]

FOLDER is searched with its subfolders (it may also be one file) for
  - a Blu-ray folder (BDMV/STREAM/*.m2ts) or single .m2ts / .mts / .ts files,
  - a Blu-ray image (.iso, .img, .udf; read here, nothing is mounted),
  - .mkv / .mp4 / .m4v / .mov files made from the disc,
  - a .zip with any of the disc formats above.
No positions are assumed: every video is decoded once as 64x36 grey pictures and compared with
pictures of the game's own THP movies (FILES/Movie), so an edited or partly copied disc works too.
A copy-protected disc cannot be read (nothing here decrypts).

Movies already converted are kept; positions found are remembered in hd-movies/source.json, so a
stopped run goes on where it was. ffmpeg: --ffmpeg, $FE10_FFMPEG, ffmpeg/ffmpeg beside tools/ (the
packages), else the system's; it needs libvpx-vp9 and libopus.

stdout: PROGRESS movies <done> <total>, NOTE movies <text>; errors end with exit code 1 and the
message for the player as the last line.
"""
import argparse
import bisect
import io
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import threading
import time
import zipfile
from concurrent.futures import ThreadPoolExecutor

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'formats'))
from fullspeed import full_speed  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
W, H = 64, 36
FPS = 30000 / 1001
# The disc has hard cuts where the game's movies fade, and quieter sound. Per movie: fade-in pictures,
# fade-out (first picture, pictures), gain in dB. In the order in which the game shows them.
MOVIES = {
    'gop_no_g': (0, (5640, 44), 8.0), 's1': (30, None, 7.7), 's3': (30, (4557, 60), 7.6),
    's4': (30, (5762, 60), 7.3), 's6': (30, (3097, 60), 7.9), 's6_2': (30, (2334, 60), 8.4),
    's7': (30, (880, 60), 6.0), 's8': (30, (4599, 60), 8.0), 's9': (30, (3787, 60), 6.0),
    'gop': (0, (6495, 29), 8.0),
}
TS_EXT = ('.m2ts', '.mts', '.m2t', '.ts')
FILE_EXT = ('.mkv', '.mp4', '.m4v', '.mov')
IMAGE_EXT = ('.iso', '.img', '.udf')
MIN_BYTES = 4 << 20       # menu clips and the like
SCAN, ENCODE = 1, 6       # weight of a picture looked at / converted in the progress


class Problem(Exception):
    """a message for the player"""


def say(*a):
    print(*a, flush=True)


# ---------------------------------------------------------------- random access to a disc's files

class View:
    """bytes of a file made of (position, length) pieces of another file"""
    def __init__(self, path, pieces):
        self.path, self.pieces = path, [p for p in pieces if p[1] > 0]
        self.starts, n = [], 0
        for _, k in self.pieces:
            self.starts.append(n)
            n += k
        self.size = n
        self.local = threading.local()

    def read(self, pos, n):
        f = getattr(self.local, 'f', None)
        if f is None:
            f = self.local.f = open(self.path, 'rb', buffering=0)
        out = []
        n = min(n, self.size - pos)
        i = bisect.bisect_right(self.starts, pos) - 1
        while n > 0 and i >= 0:
            p, k = self.pieces[i]
            off = pos - self.starts[i]
            if p is None:                       # a hole
                b = bytes(min(n, k - off))
            else:
                f.seek(p + off)
                b = f.read(min(n, k - off, 1 << 22))
            if not b:
                break
            out.append(b)
            pos += len(b)
            n -= len(b)
            if pos >= self.starts[i] + k:
                i += 1
                if i == len(self.pieces):
                    break
        return b''.join(out)

    def part(self, pos, n):
        """pieces of this view's bytes pos..pos+n"""
        out = []
        for s, (p, k) in zip(self.starts, self.pieces):
            a, b = max(pos, s), min(pos + n, s + k)
            if a < b:
                out.append((None if p is None else p + a - s, b - a))
        return out


class Udf:
    """the files of a UDF image (Blu-ray: 2.50 with a metadata partition; 1.02 to 2.60)"""
    SEC = 2048

    def __init__(self, view):
        self.v = view
        a = self.tagged(256, 2)
        if a is None:
            raise ValueError('no UDF file system')
        n, loc = struct.unpack_from('<II', a, 16)
        self.parts, maps, fsd = {}, b'', None
        for s in range(loc, loc + n // self.SEC):
            d = self.sector(s)
            tag = struct.unpack_from('<H', d)[0]
            if tag == 5:
                self.parts[struct.unpack_from('<H', d, 22)[0]] = struct.unpack_from('<I', d, 188)[0]
            elif tag == 6:
                if struct.unpack_from('<I', d, 212)[0] != self.SEC:
                    raise ValueError('unknown sector size')
                fsd = struct.unpack_from('<IIH', d, 248)
                maps = d[440:440 + struct.unpack_from('<I', d, 264)[0]]
            elif tag == 8:
                break
        if fsd is None:
            raise ValueError('no logical volume')
        self.maps, o = [], 0                    # per partition reference: f(block) -> position in the image
        while o + 2 <= len(maps) and maps[o + 1]:
            t, k = maps[o], maps[o + 1]
            m = maps[o:o + k]
            o += k
            if t == 1:
                self.maps.append(('plain', self.parts[struct.unpack_from('<H', m, 4)[0]]))
            elif b'*UDF Metadata Partition' in m[:36]:
                start = self.parts[struct.unpack_from('<H', m, 38)[0]]
                self.maps.append(('meta', start, struct.unpack_from('<II', m, 40)))
            elif b'*UDF Sparable Partition' in m[:36]:
                self.maps.append(('plain', self.parts[struct.unpack_from('<H', m, 38)[0]]))
            else:
                raise ValueError('unknown partition map')
        for i, m in enumerate(self.maps):
            if m[0] != 'meta':
                continue
            pieces = None
            for block in m[2]:                  # the metadata file, else its mirror
                try:
                    pieces = self.extents(self.sector(m[1] + block), ('plain', m[1]))[1]
                    break
                except (ValueError, struct.error):
                    continue
            if not pieces:
                raise ValueError('no metadata file')
            self.maps[i] = ('view', View(view.path, pieces))
        d = self.block(fsd[2], fsd[1])
        if struct.unpack_from('<H', d)[0] != 256:
            raise ValueError('no file set')
        self.root = struct.unpack_from('<IIH', d, 400)

    def sector(self, s):
        return self.v.read(s * self.SEC, self.SEC)

    def tagged(self, s, tag):
        d = self.sector(s)
        return d if len(d) == self.SEC and struct.unpack_from('<H', d)[0] == tag else None

    def pieces(self, m, block, n):
        """n bytes from `block` of a partition: pieces of the image file"""
        if m[0] == 'view':
            return m[1].part(block * self.SEC, n)
        return self.v.part((m[1] + block) * self.SEC, n)

    def block(self, ref, block):
        m = self.maps[ref]
        return m[1].read(block * self.SEC, self.SEC) if m[0] == 'view' else self.sector(m[1] + block)

    def extents(self, d, own):
        """file entry -> (file type, pieces, inline data)"""
        tag = struct.unpack_from('<H', d)[0]
        if tag not in (261, 266):
            raise ValueError('no file entry')
        kind, flags = d[27], struct.unpack_from('<H', d, 34)[0] & 7
        size = struct.unpack_from('<Q', d, 56)[0]
        o = 168 if tag == 261 else 208
        ea, ad = struct.unpack_from('<II', d, o)
        a = d[o + 8 + ea:o + 8 + ea + ad]
        if flags == 3:
            return kind, None, a[:size]
        out, left, step = [], size, 8 if flags == 0 else 16
        for _ in range(100000):
            if len(a) < step or left <= 0:
                break
            n, block = struct.unpack_from('<II', a)
            m = own if flags == 0 else self.maps[struct.unpack_from('<H', a, 8)[0]]
            a = a[step:]
            t, n = n >> 30, n & 0x3fffffff
            if not n:
                break
            if t == 3:                          # more descriptors in another block
                p = View(self.v.path, self.pieces(m, block, self.SEC)).read(0, self.SEC)
                k = struct.unpack_from('<I', p, 20)[0]
                a = p[24:24 + k]
                continue
            n = min(n, left)
            out += self.pieces(m, block, n) if t == 0 else [(None, n)]
            left -= n
        return kind, out, None

    def entry(self, icb):
        m = self.maps[icb[2]]
        kind, pieces, data = self.extents(self.block(icb[2], icb[1]), m)
        return kind, pieces, data

    def walk(self, icb=None, path='', depth=0):
        """(path, View) of every file"""
        _, pieces, data = self.entry(icb or self.root)
        if data is None:
            v = View(self.v.path, pieces)
            data = v.read(0, min(v.size, 1 << 24))
        o = 0
        while o + 38 <= len(data):
            if struct.unpack_from('<H', data, o)[0] != 257:
                break
            flags, ln = data[o + 18], data[o + 19]
            child = struct.unpack_from('<IIH', data, o + 20)
            iu = struct.unpack_from('<H', data, o + 36)[0]
            raw = data[o + 38 + iu:o + 38 + iu + ln]
            o += (38 + iu + ln + 3) & ~3
            if flags & (8 | 4) or not raw:      # the parent folder; deleted
                continue
            name = raw[1:].decode('utf-16-be' if raw[0] == 16 else 'latin-1', 'replace')
            if flags & 2:
                if depth < 8:
                    yield from self.walk(child, path + name + '/', depth + 1)
            else:
                kind, p, _ = self.entry(child)
                if p:
                    yield path + name, View(self.v.path, p)


class Video:
    def __init__(self, name, view=None, path=None):
        self.name, self.view, self.path = name, view, path
        self.size = view.size if view else os.path.getsize(path)


def in_zip(path):
    """(name, View) of the files stored without compression, names of the others"""
    good, packed = [], []
    with zipfile.ZipFile(path) as z, open(path, 'rb') as f:
        for i in z.infolist():
            if i.is_dir():
                continue
            if i.compress_type != zipfile.ZIP_STORED or i.flag_bits & 1:
                packed.append(i)
                continue
            f.seek(i.header_offset + 26)
            a, b = struct.unpack('<HH', f.read(4))
            good.append((i.filename, View(path, [(i.header_offset + 30 + a + b, i.file_size)])))
    return good, packed


def find_videos(src, work):
    """the videos in a folder (or one file), the Blu-ray's own streams first"""
    out, notes = [], []

    def image(name, view):
        try:
            found = [Video(name + ':' + p, view=v) for p, v in Udf(view).walk() if p.lower().endswith(TS_EXT)]
        except (ValueError, KeyError, IndexError, struct.error, OSError) as e:
            sys.stderr.write('%s: %s\n' % (name, e))
            return
        out.extend(v for v in found if v.size >= MIN_BYTES)

    def one(p):
        low = p.lower()
        try:
            size = os.path.getsize(p)
        except OSError:
            return
        if size < MIN_BYTES or os.path.basename(p).startswith('.'):
            return
        if low.endswith(TS_EXT):
            out.append(Video(p, view=View(p, [(0, size)])))
        elif low.endswith(FILE_EXT):
            out.append(Video(p, path=p))
        elif low.endswith(IMAGE_EXT):
            image(p, View(p, [(0, size)]))
        elif low.endswith('.zip'):
            try:
                good, packed = in_zip(p)
            except (zipfile.BadZipFile, OSError, struct.error):
                return
            for n, v in good:
                if v.size >= MIN_BYTES and n.lower().endswith(TS_EXT):
                    out.append(Video(p + ':' + n, view=v))
                elif v.size >= MIN_BYTES and n.lower().endswith(IMAGE_EXT):
                    image(p + ':' + n, v)
            if any(i.file_size >= MIN_BYTES and i.filename.lower().endswith(TS_EXT + IMAGE_EXT) for i in packed):
                notes.append('%s is compressed: unpack it first' % os.path.basename(p))
        elif low.endswith(('.rar', '.7z')):
            notes.append('%s cannot be read: unpack it first' % os.path.basename(p))

    if os.path.isfile(src):
        one(src)
    base = src.rstrip('/\\').count(os.sep)
    for d, dirs, files in os.walk(src, followlinks=True):
        dirs[:] = sorted(x for x in dirs if not x.startswith('.')) if d.count(os.sep) - base < 6 else []
        for f in sorted(files):
            one(os.path.join(d, f))
    out.sort(key=lambda v: (0 if v.view and 'STREAM' in v.name.upper() else 1 if v.view else 2, v.name))
    return out, notes


# ---------------------------------------------------------------- transport streams

def packets(view):
    """(packet size, offset of the sync byte) or a Problem"""
    b = view.read(0, 192 * 64)
    for size, off in ((192, 4), (188, 0)):
        if len(b) >= size * 64 and all(b[off + k * size] == 0x47 for k in range(64)):
            return size, off
    if b[4:5] == b'\x47' or b[:1] == b'\x47':
        raise Problem('This Blu-ray is copy-protected and cannot be read. A copy without the protection is needed.')
    return None


def stamps(view, pk, pos, video):
    """time in seconds of the first picture start at or after pos"""
    size, off = pk
    pos -= pos % size
    b = view.read(pos, size * 40000)
    for o in range(0, len(b) - size + 1, size):
        p = o + off
        if b[p] != 0x47 or not b[p + 1] & 0x40:
            continue
        pid = (b[p + 1] & 0x1f) << 8 | b[p + 2]
        q = p + 4
        if not b[p + 3] & 0x10:
            continue
        if b[p + 3] & 0x20:
            q += 1 + b[q]
        if q + 14 > o + size or b[q:q + 3] != b'\0\0\1' or not b[q + 7] & 0x80:
            continue
        if video[0] is None and (0xE0 <= b[q + 3] <= 0xEF or b[q + 3] == 0xFD and pid == 0x1011):
            video[0] = pid
        if pid != video[0]:
            continue
        t = b[q + 9:q + 14]
        return ((t[0] >> 1 & 7) << 30 | t[1] << 22 | (t[2] >> 1) << 15 | t[3] << 7 | t[4] >> 1) / 90000
    return None


def seek(view, pk, t):
    """position in a stream a little before the time t"""
    video, lo, hi = [None], 0, view.size
    stamps(view, pk, 0, video)
    while hi - lo > 8 << 20:
        mid = (lo + hi) // 2
        s = stamps(view, pk, mid, video)
        if s is not None and s < t:
            lo = mid
        else:
            hi = mid
    return lo - lo % pk[0]


# ---------------------------------------------------------------- ffmpeg

def find_ffmpeg(given):
    exe = 'ffmpeg.exe' if os.name == 'nt' else 'ffmpeg'
    root = os.path.dirname(os.path.dirname(HERE))
    for c in (given, os.environ.get('FE10_FFMPEG'), os.path.join(root, 'ffmpeg', exe), os.path.join(root, 'build', 'ffmpeg', exe),
              shutil.which('ffmpeg'), '/opt/homebrew/bin/ffmpeg', '/usr/local/bin/ffmpeg'):
        if not c or not os.path.isfile(c):
            continue
        try:
            e = subprocess.run([c, '-hide_banner', '-encoders'], stdin=subprocess.DEVNULL, capture_output=True).stdout
        except OSError:
            continue
        if b'libvpx-vp9' in e and b'libopus' in e:
            return c
    raise Problem('The video converter (ffmpeg with libvpx-vp9 and libopus) was not found.')


class Ffmpeg:
    """ffmpeg reading a Video, from the time `start` on (None: all of it); times stay the file's own"""
    def __init__(self, exe, video, args, start=None, fed=None):
        inp, pos = ['-i', 'pipe:0'], 0
        if video.view is None:
            inp = (['-ss', '%.3f' % start] if start and start > 0 else []) + ['-i', video.path]
        elif start is not None:
            pos = seek(video.view, video.packets, start)
        self.p = subprocess.Popen([exe, '-hide_banner', '-nostdin', '-nostats', '-copyts'] + inp + args,
                                  stdin=subprocess.PIPE if video.view else subprocess.DEVNULL,
                                  stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                  creationflags=getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0))
        full_speed(self.p)
        self.err = []
        if video.view:
            threading.Thread(target=self.feed, args=(video.view, pos, fed), daemon=True).start()
        self.reader = threading.Thread(target=self.log, daemon=True)
        self.reader.start()

    def feed(self, view, pos, fed):
        try:
            while True:
                b = view.read(pos, 1 << 20)
                if not b:
                    break
                self.p.stdin.write(b)
                pos += len(b)
                if fed:
                    fed(pos)
        except OSError:            # ffmpeg has what it needs
            pass
        try:
            self.p.stdin.close()
        except OSError:
            pass

    def log(self):
        for line in io.TextIOWrapper(self.p.stderr, encoding='utf-8', errors='replace'):
            self.line(line)

    def line(self, s):
        self.err.append(s)
        del self.err[:-40]

    def end(self):
        rc = self.p.wait()
        self.reader.join()
        return rc


class Scan(Ffmpeg):
    """64x36 grey pictures of a whole video, with their times"""
    def __init__(self, exe, video, fed):
        self.pts, self.base, self.audio, self.length, self.lines = [], None, False, None, None
        super().__init__(exe, video, ['-map', '0:v:0', '-fps_mode', 'passthrough',
                                      '-vf', 'scale=%d:%d:flags=area,format=gray,showinfo=checksum=0' % (W, H),
                                      '-f', 'rawvideo', 'pipe:1'], fed=fed)

    def line(self, s):
        m = re.search(r'\bn: *\d+ pts: *(-?\d+)', s)
        if m:
            self.pts.append(int(m.group(1)))
            return
        if self.base is None:
            m = re.search(r'config in time_base: *(\d+)/(\d+)', s)
            if m:
                self.base = int(m.group(1)) / int(m.group(2))
        if self.lines is None:
            m = re.search(r'Video: .*?, (\d{2,5})x(\d{2,5})', s)
            if m:
                self.lines = int(m.group(2))
        m = re.search(r'Duration: (\d+):(\d+):([\d.]+)', s)
        if m:
            self.length = int(m.group(1)) * 3600 + int(m.group(2)) * 60 + float(m.group(3))
        self.audio |= ' Audio: ' in s
        super().line(s)


# ---------------------------------------------------------------- comparing

def unit(a):
    """pictures as unit vectors without their mean; and their contrast"""
    a = a.reshape(len(a), -1).astype(np.float32)
    a = a - a.mean(1, keepdims=True)
    n = np.linalg.norm(a, axis=1, keepdims=True)
    return a / np.maximum(n, 1), n[:, 0] / np.sqrt(W * H)


def thp_pictures(path, count=48):
    """number of pictures of a THP movie, and `count` of them (index, 64x36 grey)"""
    with open(path, 'rb') as f:
        h = f.read(48)
        if h[:4] != b'THP\0':
            raise ValueError('not a THP movie')
        total, size, _, comp, _, pos, end = struct.unpack_from('>7I', h, 20)
        largest = struct.unpack_from('>I', h, 8)[0]
        f.seek(comp)
        c = f.read(20)
        sound = 1 in c[4:4 + struct.unpack_from('>I', c)[0]]
        want = set(np.linspace(total * 0.02, total * 0.98, count).astype(int).tolist())
        out = {}

        def chain(k, pos, size, step):
            """along the pictures, forwards or backwards; ends at a damaged one (some dumps have one)"""
            while 0 <= k < total:
                f.seek(pos)
                head = f.read(16)
                if len(head) < 16:
                    return
                nxt, prev, n = struct.unpack_from('>3I', head)
                if not (16 <= nxt <= largest and 16 <= prev <= largest and n <= largest):
                    return
                if k in want and k not in out:
                    f.seek(pos + (16 if sound else 12))
                    try:
                        out[k] = jpeg(f.read(n))
                    except (OSError, ValueError, SyntaxError):
                        pass
                k += step
                pos, size = (pos + size, nxt) if step > 0 else (pos - prev, 0)
        chain(0, pos, size, 1)
        if len(out) < count * 0.9:
            chain(total - 1, end, 0, -1)
    return total, out


def jpeg(b):
    """THP pictures are JPEGs whose data has no zero after an FF byte"""
    s = b.index(b'\xff\xda')
    s += 2 + struct.unpack_from('>H', b, s + 2)[0]
    e = b.rindex(b'\xff\xd9')
    im = Image.open(io.BytesIO(b[:s] + b[s:e].replace(b'\xff', b'\xff\0') + b'\xff\xd9')).convert('L')
    return np.asarray(im.resize((W, H), Image.BOX))


def place(pictures, shown):
    """first picture of a movie in the unit pictures `shown`, or None"""
    idx = np.array(sorted(pictures))
    u, contrast = unit(np.stack([pictures[k] for k in idx]))
    idx, u = idx[contrast > 6], u[contrast > 6]
    last = len(shown) - int(idx.max()) if len(idx) else 0
    if len(idx) < 8 or last <= 0:
        return None
    score = np.zeros(last, np.float32)
    for k, a in zip(idx, u):
        score += np.clip(shown[k:k + last] @ a, 0, 1)
    o = int(score.argmax())
    hit = np.array([shown[o + k] @ a for k, a in zip(idx, u)])
    sys.stderr.write('  picture %d: median %.3f, %d of %d alike\n' % (o, np.median(hit), (hit > .9).sum(), len(hit)))
    return o if np.median(hit) > .95 and (hit > .9).mean() > .7 else None


# ---------------------------------------------------------------- the work

def convert(exe, video, info, name, out, tick):
    fade_in, fade_out, gain = MOVIES[name]
    n, keep, t0, t1 = info['pictures'], info['keep'], info['start'], info['end']
    half = 0.5 / FPS
    v = ['trim=start=%.4f:end=%.4f' % (t0 - half, t1 - half), 'setpts=PTS-STARTPTS']
    if keep < n:                                # the disc is black already: hold the last picture for the fade
        v.append('tpad=stop_mode=clone:stop=%d' % (n - keep))
    if fade_in:
        v.append('fade=in:0:%d' % fade_in)
    if fade_out:
        v.append('fade=out:%d:%d' % fade_out)
    if info['lines'] >= 720:
        v.append('setparams=color_primaries=bt709:color_trc=bt709:colorspace=bt709:range=tv')
    v += ['scale=trunc(iw/2)*2:trunc(ih/2)*2', 'format=yuv420p']
    graph, maps = '[0:v:0]%s[v]' % ','.join(v), ['-map', '[v]']
    if info['audio']:
        graph += (';[0:a:0]atrim=start=%.5f:end=%.5f,asetpts=PTS-STARTPTS,volume=%gdB,'
                  'alimiter=limit=0.97:level=disabled:attack=2:release=50,aresample=48000[a]') % (t0, t0 + n / FPS, gain)
        maps += ['-map', '[a]', '-c:a', 'libopus', '-ac', '2', '-b:a', '192k']
    args = ['-filter_complex', graph] + maps + [
        '-frames:v', str(n), '-r', '30000/1001', '-c:v', 'libvpx-vp9', '-crf', '24', '-b:v', '0', '-g', '150', '-row-mt', '1',
        '-tile-columns', '2', '-deadline', 'good', '-cpu-used', '4', '-threads', str(min(8, os.cpu_count() or 4)),
        '-progress', 'pipe:1', '-f', 'webm', '-y', out + '.part']
    p = Ffmpeg(exe, video, args, start=t0 - 8)
    made = 0
    for line in p.p.stdout:
        if line.startswith(b'frame='):
            made = int(line[6:])
            tick(name, made)
    if p.end() or made < n - 2:
        sys.stderr.write(''.join(p.err))
        raise Problem('Converting the movie %s failed (%d of %d pictures).' % (name, made, n))
    os.replace(out + '.part', out)


def scan(exe, video, wanted, report):
    """{name: info} of the wanted movies in a video"""
    s = Scan(exe, video, (lambda pos: report(pos / video.size)) if video.view else None)
    pics = []
    while True:
        b = s.p.stdout.read(W * H * 256)
        if not b:
            break
        pics.append(np.frombuffer(b[:len(b) - len(b) % (W * H)], np.uint8).reshape(-1, H, W))
        if not video.view and s.length:
            report(min(1, sum(map(len, pics)) / FPS / s.length))
    s.end()
    if not pics:
        sys.stderr.write(''.join(s.err))
        return {}
    pics = np.concatenate(pics)
    k = min(len(pics), len(s.pts))
    pics, light = pics[:k], pics[:k].reshape(k, -1).mean(1)
    shown = unit(pics)[0]
    out = {}
    for name, (total, own) in wanted.items():
        sys.stderr.write('%s in %s:\n' % (name, os.path.basename(video.name)))
        o = place(own, shown)
        if o is None:
            continue
        n = min(total, k - o)
        keep = n
        if MOVIES[name][1]:
            while keep > 1 and light[o + keep - 1] < 2:
                keep -= 1
        out[name] = dict(pictures=total, keep=keep, start=s.pts[o] * s.base,
                         end=s.pts[o + keep - 1] * s.base + 1 / FPS, audio=s.audio, lines=s.lines or 1080)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--files', required=True)
    ap.add_argument('--mods', required=True)
    ap.add_argument('--src', required=True)
    ap.add_argument('--ffmpeg')
    ap.add_argument('--work', help='unused, for build_all.py')
    ap.add_argument('--list', action='store_true', help='only list the videos found')
    ap.add_argument('--only', help='movies to convert (comma separated)')
    a = ap.parse_args()
    if hasattr(os, 'nice'):                     # the game may run meanwhile (Windows: creationflags below)
        os.nice(10)
    if a.list:
        for v in find_videos(a.src, a.work)[0]:
            print(v.size, v.name)
        return 0
    mod = os.path.join(a.mods, 'hd-movies')
    dst = os.path.join(mod, 'videos')
    names = [n for n in MOVIES if not a.only or n in a.only.split(',')]
    todo = [n for n in names if not os.path.exists(os.path.join(dst, n + '.webm'))]
    if not todo:
        say('NOTE movies All movies are there already.')
        return 0
    exe = find_ffmpeg(a.ffmpeg)
    videos, notes = find_videos(a.src, a.work)
    if not videos:
        raise Problem(('No Blu-ray videos found in the mod folder. ' + '. '.join(notes)).strip())
    say('NOTE movies Reading the game\'s movies')
    game = {}
    for n in todo:
        try:
            game[n] = thp_pictures(os.path.join(a.files, 'Movie', n + '.thp'))
        except (OSError, ValueError, struct.error) as e:
            sys.stderr.write('%s: %s\n' % (n, e))
    work_all = sum(t for t, _ in game.values()) * ENCODE
    os.makedirs(dst, exist_ok=True)
    if not os.path.exists(os.path.join(mod, 'mod.ini')):   # early: the game may start meanwhile
        with open(os.path.join(mod, 'mod.ini'), 'w', encoding='utf-8') as f:
            f.write('[mod]\nname = HD Movies\ndescription = Movies converted from your Blu-ray\ndefault = on\n')
    memo_path = os.path.join(mod, 'source.json')
    try:
        with open(memo_path, encoding='utf-8') as f:
            memo = json.load(f)
    except (OSError, ValueError):
        memo = {}

    # --- where the movies are
    found, locked = {}, None
    share = max(1, work_all // 8)               # the search counts as an eighth of the conversion
    for i, v in enumerate(videos):
        left = {n: g for n, g in game.items() if n not in found}
        if not left:
            break
        if v.view:
            try:
                v.packets = packets(v.view)
            except Problem as e:
                locked = e
                continue
            if v.packets is None:
                continue
        key = '%s|%d' % (os.path.basename(v.name), v.size)
        hits = memo.get(key)
        if hits is None or any(n not in hits.get('searched', []) for n in left):
            say('NOTE movies Looking for the movies in %s' % os.path.basename(v.name.replace(':', '/')))
            hits = {'searched': sorted(left), 'movies': scan(exe, v, left, lambda f: say(
                'PROGRESS movies %d %d' % (share * f, share + work_all)))}
            memo[key] = hits
            with open(memo_path, 'w', encoding='utf-8') as f:
                json.dump(memo, f, indent=1)
        for n, info in hits['movies'].items():
            if n in left:
                found[n] = (v, info)
        if len(hits['movies']) > 7:             # this is the disc's stream (or rip) for Radiant Dawn; the
            break                               # others belong to other games
    if not found:
        if not os.listdir(dst):                 # nothing for the game in the mod: away with it
            shutil.rmtree(mod, ignore_errors=True)
        raise locked or Problem('None of the videos in the mod folder shows the movies of Radiant Dawn.')

    # --- conversion
    need = sum(i['pictures'] for _, i in found.values()) * 30000
    if shutil.disk_usage(dst).free < need:
        raise Problem('Not enough free disk space for the HD movies (%.1f GB needed).' % (need / 1e9))
    total = share + sum(i['pictures'] for _, i in found.values()) * ENCODE
    made, lock, last = {}, threading.Lock(), [0.0]

    def tick(name, k):
        with lock:
            made[name] = k
            now = time.time()
            if now - last[0] > 0.5:
                last[0] = now
                say('PROGRESS movies %d %d' % (share + sum(made.values()) * ENCODE, total))

    order, finished = [n for n in names if n in found], []

    def job(n):
        v, info = found[n]
        t = time.time()
        convert(exe, v, info, n, os.path.join(dst, n + '.webm'), tick)
        finished.append(n)
        say('NOTE movies %d of %d movies ready' % (len(finished), len(order)))
        sys.stderr.write('%s: %.0f s\n' % (n, time.time() - t))
    say('NOTE movies Converting %d movie%s' % (len(order), '' if len(order) == 1 else 's'))
    with ThreadPoolExecutor(max(1, min(4, (os.cpu_count() or 4) // 4))) as pool:
        errors = [str(e) for e in (f.exception() for f in [pool.submit(job, n) for n in order]) if e]
    if errors:
        raise Problem(errors[0])
    return 0


if __name__ == '__main__':
    try:
        sys.exit(main())
    except Problem as e:
        print(e, flush=True)
        sys.exit(1)
