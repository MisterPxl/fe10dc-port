"""Reader for the FE10 "pack" archive (usually stored LZ10-compressed as *.cmp,
uncompressed as *.pak).

All integers big-endian.
  0x00 char[4] "pack"
  0x04 u16 file_count
  0x06 u16 reserved (0)
  0x08 entry[file_count], 16 bytes each:
         u32 reserved (0)  (runtime slot: the game stores a pointer here)
         u32 name_offset   absolute offset of NUL-terminated ASCII name
         u32 data_offset   absolute offset of file data (32-byte aligned)
         u32 size          file size in bytes
  ...  name strings, then file data

Writing: build(entries) -> bytes; CLI `pack.py unpack FILE OUTDIR` and
`pack.py build INDIR -o OUT.cmp|.pak` (order from INDIR/_order.txt when present).
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lz10 import load  # noqa: E402


class Pack:
    def __init__(self, raw: bytes):
        if raw[:4] != b"pack":
            raise ValueError("not a pack archive")
        count, = struct.unpack_from(">H", raw, 4)
        self.raw = raw
        self.entries = []  # (name, offset, size)
        self.name_bytes = []  # raw name of each entry (a few are Shift-JIS)
        for i in range(count):
            _, noff, doff, size = struct.unpack_from(">4I", raw, 8 + 16 * i)
            nb = raw[noff:raw.index(b"\0", noff)]
            self.name_bytes.append(nb)
            name = nb.decode("ascii", "replace")
            self.entries.append((name, doff, size))

    def names(self):
        return [e[0] for e in self.entries]

    def get(self, name) -> bytes:
        for n, off, size in self.entries:
            if n == name:
                return self.raw[off:off + size]
        raise KeyError(name)

    def items(self):
        for n, off, size in self.entries:
            yield n, self.raw[off:off + size]


def build(entries, align=32) -> bytes:
    """entries: iterable of (name, data bytes) -> pack archive bytes.

    Layout as on the disc: header, entry table, name strings, then each file
    padded to `align`, the last one included."""
    entries = [(n, bytes(d)) for n, d in entries]
    if len(entries) > 0xFFFF:
        raise ValueError("too many entries")
    names = [(n if isinstance(n, bytes) else n.encode("shift_jis")) + b"\0" for n, _ in entries]
    pos = 8 + 16 * len(entries)
    noffs = []
    for nb in names:
        noffs.append(pos)
        pos += len(nb)
    out = bytearray(b"pack" + struct.pack(">HH", len(entries), 0))
    table = bytearray()
    pos = -(-pos // align) * align
    doffs = []
    for (n, d) in entries:
        doffs.append(pos)
        pos = -(-(pos + len(d)) // align) * align
    for (n, d), no, do in zip(entries, noffs, doffs):
        table += struct.pack(">4I", 0, no, do, len(d))
    out += table + b"".join(names)
    for (n, d), do in zip(entries, doffs):
        out += b"\0" * (do - len(out)) + d
    out += b"\0" * (-len(out) % align)
    return bytes(out)


def open_file(path):
    return Pack(load(path))


def unpack(path, outdir):
    """Extract every entry to outdir; _order.txt keeps the entry order."""
    p = open_file(path)
    os.makedirs(outdir, exist_ok=True)
    seen, names = set(), []
    for nb, (_, off, size) in zip(p.name_bytes, p.entries):
        n = nb.decode("shift_jis")        # entry names are ASCII or Shift-JIS
        if n != os.path.basename(n) or n in seen or not n or "\\" in n or ":" in n:
            raise ValueError("unsafe or duplicate entry name %r" % n)
        seen.add(n)
        names.append(n)
        with open(os.path.join(outdir, n), "wb") as f:
            f.write(p.raw[off:off + size])
    with open(os.path.join(outdir, "_order.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(names) + "\n")
    return names


def pack_dir(indir):
    """Read a folder written by unpack() (or any folder) into entries."""
    order = os.path.join(indir, "_order.txt")
    if os.path.exists(order):
        with open(order, encoding="utf-8") as f:
            names = [ln.strip() for ln in f if ln.strip()]
        extra = sorted(set(os.listdir(indir)) - set(names) - {"_order.txt"})
        names += extra
    else:
        names = sorted(n for n in os.listdir(indir) if os.path.isfile(os.path.join(indir, n)))
    out = []
    for n in names:
        with open(os.path.join(indir, n), "rb") as f:
            out.append((n, f.read()))
    return out


if __name__ == "__main__":
    args = sys.argv[1:]
    if args and args[0] == "unpack" and len(args) == 3:
        for n in unpack(args[1], args[2]):
            print(n)
    elif args and args[0] == "build" and len(args) == 4 and args[2] == "-o":
        raw = build(pack_dir(args[1]))
        if args[3].endswith(".cmp"):
            from lz10 import compress
            raw = compress(raw)
        with open(args[3], "wb") as f:
            f.write(raw)
        print("%s: %d bytes" % (args[3], len(raw)))
    elif args and args[0] in ("unpack", "build"):
        sys.exit("usage: pack.py unpack FILE OUTDIR | pack.py build INDIR -o OUT.cmp|.pak")
    else:
        if len(args) < 1:
            sys.exit("usage: pack.py FILE.cmp|.pak [OUTDIR]  |  unpack FILE OUTDIR  |  build INDIR -o OUT")
        p = open_file(args[0])
        for n, off, size in p.entries:
            print("%08x %8d  %s" % (off, size, n))
        if len(args) > 1:
            os.makedirs(args[1], exist_ok=True)
            for n, data in p.items():
                with open(os.path.join(args[1], os.path.basename(n)), "wb") as f:
                    f.write(data)
