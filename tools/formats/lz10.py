"""Nintendo LZ10 ("LZ77 type 0x10") decompressor used by FE10 *.cms / *.cmp files.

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
import sys


def decompress(data: bytes) -> bytes:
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
