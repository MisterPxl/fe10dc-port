"""Reader for Intelligent Systems' generic relocatable binary container.

Used (after optional LZ10 decompression) by FE10Data.cms, FE10Anim.cms,
FE10Battle.cms, Mess/*.m, zmap/*/dispos_*.bin, Shop/*.bin, gmap/rect/*.bin, ...
See docs/FORMATS.md, section "IS binary container".

All integers are big-endian.

  0x00 u32 file_size
  0x04 u32 data_size          data region is file[0x20 : 0x20 + data_size]
  0x08 u32 pointer_count      pointer (relocation) table entries
  0x0C u32 label_count        symbol table A entries (the named tables)
  0x10 u32 label2_count       symbol table B entries; 0 in all data files,
                              1 in 56 particle .gs files. The model loader
                              fn_80075874 treats A as imports and B as exports
                              (see docs/formats/graphics.md); data tables are
                              looked up by name in A.
  0x14 u8[12] reserved (zero; the runtime writes a magic into 0x18..0x1E)
  0x20 data[data_size]
  ...  u32 pointer_offsets[pointer_count]   offsets (into data) of u32 fields
                                            that hold data-relative pointers
  ...  {u32 data_offset, u32 name_offset}[label_count + label2_count]
  ...  char names[]           NUL-terminated, name_offset relative to here

At load time the game adds the data base address to every pointer field and
looks labels up by name (e.g. "PersonData", "MESS_..." ...).
"""
import struct
import sys

HEADER_SIZE = 0x20


class ISBin:
    def __init__(self, raw: bytes):
        if len(raw) < HEADER_SIZE:
            raise ValueError("too small")
        (self.file_size, self.data_size, self.pointer_count,
         self.label_count, self.label2_count) = struct.unpack_from(">5I", raw, 0)
        if self.file_size != len(raw) or HEADER_SIZE + self.data_size > len(raw):
            raise ValueError("not an IS binary container (size mismatch)")
        self.raw = raw
        self.data = raw[HEADER_SIZE:HEADER_SIZE + self.data_size]
        p = HEADER_SIZE + self.data_size
        self.pointers = list(struct.unpack_from(">%dI" % self.pointer_count, raw, p))
        p += 4 * self.pointer_count
        nlab = self.label_count + self.label2_count
        lab = [struct.unpack_from(">2I", raw, p + 8 * i) for i in range(nlab)]
        strtab = p + 8 * nlab
        self.labels = {}           # name -> data offset
        self.label_list = []       # [(offset, name)] in file order
        self.label_raw = []        # [(offset, name bytes)] in file order, for the writer
        for off, noff in lab:
            name = self._cstr(strtab + noff, raw)
            self.labels[name] = off
            self.label_list.append((off, name))
            self.label_raw.append((off, raw[strtab + noff:raw.index(b"\0", strtab + noff)]))
        self.tail = raw[strtab:]   # string pool as stored (for identity checks)
        self.pointer_set = set(self.pointers)

    @staticmethod
    def _cstr(pos, buf, enc="shift_jis"):
        end = buf.index(b"\0", pos)
        return buf[pos:end].decode(enc, "replace")

    @staticmethod
    def check(raw: bytes) -> bool:
        if len(raw) < HEADER_SIZE:
            return False
        fs, ds, pc, lc, lc2 = struct.unpack_from(">5I", raw, 0)
        return (fs == len(raw) and HEADER_SIZE + ds + 4 * pc + 8 * (lc + lc2) <= fs
                and raw[0x14:0x18] == bytes(4))

    # helpers working on data-relative offsets
    def u8(self, o): return self.data[o]
    def u16(self, o): return struct.unpack_from(">H", self.data, o)[0]
    def s8(self, o): return struct.unpack_from(">b", self.data, o)[0]
    def u32(self, o): return struct.unpack_from(">I", self.data, o)[0]

    def ptr(self, o):
        """Return the target offset of the pointer field at o, or None if null."""
        if o not in self.pointer_set:
            v = self.u32(o)
            if v != 0:
                raise ValueError("field 0x%x is not a relocated pointer" % o)
            return None
        return self.u32(o)

    def cstr(self, o, enc="shift_jis"):
        return self._cstr(o, self.data, enc)

    def str_at_ptr(self, o, enc="shift_jis"):
        t = self.ptr(o)
        return None if t is None else self.cstr(t, enc)


class ISBuilder:
    """Mutable image of an IS binary: edit data, pointers and labels, then to_bytes().

    ISBuilder(ISBin(raw)).to_bytes() == raw for the 465 container files of the
    disc (see tests/roundtrip.py). Offsets are data-relative like in ISBin.
    Label entries are kept in file order; the two symbol tables (A then B) are
    stored in one list, label2_count of them being table B.
    """

    def __init__(self, src=None):
        self.data = bytearray(src.data) if src else bytearray()
        self.pointers = set(src.pointers) if src else set()
        self.labels = list(src.label_raw) if src else []   # [(offset, name bytes)]
        self.label2_count = src.label2_count if src else 0
        self._strings = {}                                  # bytes -> offset (new strings)

    # -- data ------------------------------------------------------------
    def align(self, n=4):
        while len(self.data) % n:
            self.data.append(0)

    def alloc(self, data=b"", align=4):
        """Append bytes to the data region (aligned); return their offset."""
        self.align(align)
        o = len(self.data)
        self.data += data
        return o

    def put(self, o, b):
        if o < 0 or o + len(b) > len(self.data):
            raise ValueError("write outside data region at 0x%x" % o)
        self.data[o:o + len(b)] = b

    def put_u32(self, o, v): self.put(o, struct.pack(">I", v & 0xFFFFFFFF))
    def put_u16(self, o, v): self.put(o, struct.pack(">H", v & 0xFFFF))
    def put_u8(self, o, v): self.put(o, bytes([v & 0xFF]))

    # -- pointers --------------------------------------------------------
    def set_ptr(self, o, target):
        """Make the u32 field at o a relocated pointer to data offset target
        (None = null pointer, removed from the relocation table)."""
        if target is None:
            self.pointers.discard(o)
            self.put_u32(o, 0)
        else:
            if not 0 <= target <= len(self.data):
                raise ValueError("pointer target 0x%x outside data" % target)
            self.pointers.add(o)
            self.put_u32(o, target)

    def find_string(self, raw: bytes):
        """Offset of an existing NUL-terminated string equal to raw, or None."""
        key = b"\0" + raw + b"\0"
        i = bytes(self.data).find(key)
        if i >= 0:
            return i + 1
        if bytes(self.data[:len(raw) + 1]) == raw + b"\0":
            return 0
        return None

    def add_string(self, s, enc="shift_jis", reuse=True):
        """Return the offset of string s, appending it (unaligned, like the
        game's own string pool) if it is not in the data yet."""
        raw = s if isinstance(s, bytes) else s.encode(enc)
        if reuse:
            if raw in self._strings:
                return self._strings[raw]
            o = self.find_string(raw)
            if o is not None:
                self._strings[raw] = o
                return o
        o = len(self.data)
        self.data += raw + b"\0"
        self._strings[raw] = o
        return o

    # -- labels ----------------------------------------------------------
    def add_label(self, name, offset, table_b=False):
        raw = name if isinstance(name, bytes) else name.encode("shift_jis")
        if table_b:
            self.labels.append((offset, raw))
            self.label2_count += 1
        else:
            nb = len(self.labels) - self.label2_count
            self.labels.insert(nb, (offset, raw))

    def remove_label(self, name):
        raw = name.encode("shift_jis") if isinstance(name, str) else name
        for i, (_, n) in enumerate(self.labels):
            if n == raw:
                if i >= len(self.labels) - self.label2_count:
                    self.label2_count -= 1
                del self.labels[i]
                return
        raise KeyError(name)

    def to_bytes(self) -> bytes:
        self.align(4)
        ptrs = sorted(self.pointers)
        for p in ptrs:
            if p + 4 > len(self.data):
                raise ValueError("pointer field 0x%x outside data" % p)
        pool = bytearray()
        ents = []
        for off, name in self.labels:
            ents.append((off, len(pool)))
            pool += name + b"\0"
        body = bytes(self.data) + struct.pack(">%dI" % len(ptrs), *ptrs)
        body += b"".join(struct.pack(">2I", a, b) for a, b in ents) + bytes(pool)
        nl = len(self.labels)
        hdr = struct.pack(">5I12x", HEADER_SIZE + len(body), len(self.data), len(ptrs),
                          nl - self.label2_count, self.label2_count)
        return hdr + body


def write_file(path, raw, compress=None):
    """Write raw to path; LZ10-compress when compress is True, or (default)
    when the extension is .cms/.cmp."""
    if compress is None:
        compress = path.endswith((".cms", ".cmp"))
    if compress:
        from lz10 import compress as lz
        raw = lz(raw)
    with open(path, "wb") as f:
        f.write(raw)


def open_file(path):
    from lz10 import load
    return ISBin(load(path))


if __name__ == "__main__":
    b = open_file(sys.argv[1])
    print("file_size=0x%x data_size=0x%x pointers=%d labels=%d" %
          (b.file_size, b.data_size, b.pointer_count, b.label_count))
    for off, name in b.label_list:
        print("  %08x  %s" % (off, name))
