"""Nintendo LZ10 ("LZ77 type 0x10") decompressor used by FE10 *.cms / *.cmp files.

lz10_fast.c does the same in C, along with the mod builder's other slow loops: a package has the
library next to this file, a source checkout builds it into build/mods on first use. Without it
(no compiler, FE10_FAST=0) everything runs in Python, with the same result.

Header: u8 0x10, u24 little-endian decompressed size. Then groups of one flag
byte (MSB first) followed by 8 tokens: bit 0 -> literal byte, bit 1 -> 2-byte
back-reference: length = (b0 >> 4) + 3, distance = ((b0 & 0xF) << 8 | b1) + 1.
If the u24 size is 0, a u32 LE size follows (not seen in FE10, supported anyway).

compress() is a greedy-with-lazy-matching encoder using hash chains. Its output
is valid LZ10 (decompress() round-trips it); it is not byte-identical to the
original tool's output, which is not reproducible from the data alone.

CLI:
  lz10.py IN.cms OUT              decompress (legacy form)
  lz10.py decompress IN OUT
  lz10.py compress IN OUT [--allow-disp1]    (default: no displacement-1 matches, like the disc's files)
"""
import ctypes
import os
import subprocess
import sys

_fast = None


def _find_lib():
    here = os.path.dirname(os.path.abspath(__file__))
    name = "fast.dll" if sys.platform == "win32" else "libfast.dylib" if sys.platform == "darwin" else "libfast.so"
    # a package never compiles: on a Mac without the developer tools `cc` opens an install dialog
    out = os.path.join(here, name)
    if os.path.exists(out):
        return out
    root = os.path.dirname(os.path.dirname(here))
    src = [os.path.join(here, n) for n in ("lz10_fast.c", "mathfast.c")]
    if not all(map(os.path.exists, src)):
        return None
    out = os.path.join(root, "build", "mods", name)
    if not os.path.exists(out) or os.path.getmtime(out) < max(map(os.path.getmtime, src)):
        if sys.platform == "darwin" and subprocess.run(["/usr/bin/xcode-select", "-p"], capture_output=True).returncode:
            return None
        os.makedirs(os.path.dirname(out), exist_ok=True)
        tmp = "%s.%d" % (out, os.getpid())     # several processes may come here at once
        try:
            subprocess.check_call([os.environ.get("CC", "clang" if sys.platform == "win32" else "cc"),
                                   *FLAGS, "-o", tmp, src[0]] + ([] if sys.platform == "win32" else ["-lm"]))
            os.replace(tmp, out)
        finally:
            if os.path.exists(tmp):
                os.remove(tmp)
    return out


FLAGS = ["-O2", "-shared", "-fPIC", "-ffp-contract=off"] if sys.platform != "win32" else ["-O2", "-shared", "-ffp-contract=off"]


def fast_lib():
    """the C library, or False"""
    global _fast
    if _fast is None:
        _fast = False
        try:
            path = _find_lib() if os.environ.get("FE10_FAST") != "0" else None
            if path:
                lib = ctypes.CDLL(path)
                ptr, num, flt, size = ctypes.c_void_p, ctypes.c_long, ctypes.c_float, ctypes.c_size_t
                for f, res, args in (
                        ("lz10", num, [ctypes.c_char_p, size, ptr, size]),
                        ("lz10c", num, [ctypes.c_char_p, size, ptr, ctypes.c_int]),
                        ("fe10_blur", None, [ptr, num, num, ptr, num, ptr, ptr, ptr]),
                        ("fe10_level", flt, [ptr, num, flt, flt]),
                        ("fe10_solve", None, [ptr, ptr, num, num, ptr] + [num] * 5
                         + [ptr, ptr, flt, ptr, num, ptr, ptr, ptr, ptr])):
                    getattr(lib, f).restype, getattr(lib, f).argtypes = res, args
                _fast = lib
        except Exception:  # noqa: BLE001
            pass
    return _fast


def decompress(data: bytes) -> bytes:
    lib = fast_lib()
    if lib and len(data) >= 8 and data[0] == 0x10:
        data = bytes(data)
        size = data[1] | data[2] << 8 | data[3] << 16 or int.from_bytes(data[4:8], "little")
        buf = ctypes.create_string_buffer(max(size, 1))
        if lib.lz10(data, len(data), buf, size) == size:
            return ctypes.string_at(buf, size)
    return _decompress_py(data)     # (and says what is wrong with the data)


def _decompress_py(data: bytes) -> bytes:
    if not data or data[0] != 0x10:
        raise ValueError("not LZ10 data (first byte %r)" % (data[:1],))
    size = data[1] | data[2] << 8 | data[3] << 16
    pos = 4
    if size == 0:
        size = int.from_bytes(data[4:8], "little")
        pos = 8
    out = bytearray()
    while len(out) < size:
        flags = data[pos]
        pos += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if flags & (0x80 >> bit):
                b0, b1 = data[pos], data[pos + 1]
                pos += 2
                length = (b0 >> 4) + 3
                dist = ((b0 & 0xF) << 8 | b1) + 1
                start = len(out) - dist
                if start < 0:
                    raise ValueError("back-reference before start of output")
                for i in range(length):
                    out.append(out[start + i])
            else:
                out.append(data[pos])
                pos += 1
    return bytes(out[:size])


def compress(data: bytes, vram_safe: bool = True, max_chain: int = 48) -> bytes:
    """Compress to LZ10. vram_safe (default) forbids displacement-1 matches: the
    GBA BIOS decoder cannot read them back from VRAM, and none of the ~2.7 M
    matches in the first 300 disc files uses one, so the original encoder avoided
    them too. vram_safe=False allows them (slightly smaller for long runs)."""
    n = len(data)
    if n >= 1 << 24:
        hdr = b"\x10\x00\x00\x00" + n.to_bytes(4, "little")
    else:
        hdr = b"\x10" + n.to_bytes(3, "little")
    out = bytearray(hdr)
    head = {}                 # 3-byte key -> most recent position
    prev = [-1] * n           # position -> previous position with same key
    min_disp = 2 if vram_safe else 1

    def insert(i):
        if i + 2 < n:
            k = data[i:i + 3]
            prev[i] = head.get(k, -1)
            head[k] = i

    def find(i):
        if i + 3 > n:
            return 0, 0
        best, bdist = 2, 0
        maxlen = min(18, n - i)
        c = head.get(data[i:i + 3], -1)
        chain = max_chain
        while c >= 0 and chain:
            dist = i - c
            if dist > 4096:
                break
            if dist >= min_disp and best < maxlen and \
                    data[c + best] == data[i + best]:
                L = 3
                while L < maxlen and data[c + L] == data[i + L]:
                    L += 1
                if L > best:
                    best, bdist = L, dist
                    if L == maxlen:
                        break
            c = prev[c]
            chain -= 1
        return (best, bdist) if bdist else (0, 0)

    i = 0
    while i < n:
        flag_pos = len(out)
        out.append(0)
        flags = 0
        for bit in range(8):
            if i >= n:
                break
            L, d = find(i)
            if L >= 3:
                # lazy matching: prefer a literal if the next position matches longer
                insert(i)
                L2, _ = find(i + 1) if i + 1 < n else (0, 0)
                if L2 > L + 1:
                    out.append(data[i])
                    i += 1
                    continue
                flags |= 0x80 >> bit
                out.append(((L - 3) << 4) | ((d - 1) >> 8))
                out.append((d - 1) & 0xFF)
                for j in range(i + 1, i + L):
                    insert(j)
                i += L
            else:
                insert(i)
                out.append(data[i])
                i += 1
        out[flag_pos] = flags
    return bytes(out)


def compress_fast(data: bytes, chain: int = 24) -> bytes:
    """For the mod builder, in C where possible. Greedy LZ10: 3..18 byte matches, distance 1..4096; data below 16 MiB.
    Keeps the packs about as small as the disc's (the literal-only stream is ~2.3x larger)."""
    lib = fast_lib()
    if lib and len(data) >= 3:
        data = bytes(data)
        buf = ctypes.create_string_buffer(len(data) + len(data) // 8 + 16)
        n = lib.lz10c(data, len(data), buf, chain)
        if n > 0:
            return ctypes.string_at(buf, n)
    return _compress_py(data, chain)


def _compress_py(data, chain):
    n = len(data)
    out = bytearray([0x10, n & 0xFF, n >> 8 & 0xFF, n >> 16 & 0xFF])
    heads = {}
    i = 0
    while i < n:
        flag_pos = len(out)
        out.append(0)
        flags = 0
        for bit in range(8):
            if i >= n:
                break
            best_len, best_dist = 0, 0
            if i + 3 <= n:
                key = data[i:i + 3]
                cands = heads.get(key)
                if cands:
                    maxl = min(18, n - i)
                    for j in reversed(cands[-chain:]):
                        dist = i - j
                        if dist > 4096:
                            break
                        l = 3
                        while l < maxl and data[j + l] == data[i + l]:
                            l += 1
                        if l > best_len:
                            best_len, best_dist = l, dist
                            if l == maxl:
                                break
            step = best_len if best_len >= 3 else 1
            for k in range(i, min(i + step, n - 2)):
                heads.setdefault(data[k:k + 3], []).append(k)
            if best_len >= 3:
                flags |= 0x80 >> bit
                v = ((best_len - 3) << 12) | (best_dist - 1)
                out += bytes([v >> 8, v & 0xFF])
                i += best_len
            else:
                out.append(data[i])
                i += 1
        out[flag_pos] = flags
    while len(out) % 4:
        out.append(0)
    return bytes(out)


def is_lz10(data: bytes) -> bool:
    return len(data) >= 4 and data[0] == 0x10


def load(path: str) -> bytes:
    """Read a file, transparently decompressing LZ10 (.cms/.cmp)."""
    with open(path, "rb") as f:
        data = f.read()
    if path.endswith((".cms", ".cmp")) and is_lz10(data):
        return decompress(data)
    return data


if __name__ == "__main__":
    args = sys.argv[1:]
    vs = "--allow-disp1" not in args
    args = [a for a in args if not a.startswith("--")]
    mode = "decompress"
    if args and args[0] in ("compress", "decompress"):
        mode = args.pop(0)
    if len(args) != 2:
        sys.exit("usage: lz10.py [compress|decompress] IN OUT [--allow-disp1]")
    with open(args[0], "rb") as f:
        raw = f.read()
    out = compress(raw, vram_safe=vs) if mode == "compress" else decompress(raw)
    with open(args[1], "wb") as f:
        f.write(out)
    print("%d bytes" % len(out))
