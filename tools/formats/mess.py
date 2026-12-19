"""Reader for FE10 message files (Mess/*.m).

A .m file is an uncompressed IS binary container (see isbin.py) with no
pointer table: every label is a message ID (MID_*, MS_*, MESS_*, ...) whose
data offset points at a NUL-terminated Shift-JIS string. English files carry
an "e_" prefix (e_c0314.m), other prefixes are other languages (Japanese has
none). Strings mix text with control codes; see docs/formats/text.md.

CLI:
  mess.py FILE.m                  dump all messages with readable control tags
  mess.py FILE.m --raw            keep raw control bytes (escaped)
  mess.py FILE.m --plain          text only, no control tags
  mess.py FILE.m --json OUT.json  {label: string-with-tags}
  mess.py FILE.m --id MS_0314_OP_01
  mess.py FILE.m --json OUT.json --escape   same, literal '[' written '[[' (exact)
  mess.py build IN.m EDITS.json|EDITS.tsv -o OUT.m [--escaped] [--compact]
      Apply edits ({id: text-with-tags}, null deletes; or "id<TAB>text" lines,
      \\n \\t \\\\ escaped) and write a new .m. Unchanged messages keep their
      data offsets; edited and new ones are appended (--compact repacks).
      Without --escaped a '[' that does not parse as a known tag stays text, so
      text like "@[A]OK" must be written "@[[A]OK" (or use --escaped dumps).
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from isbin import open_file  # noqa: E402

ENC = "shift_jis"


def _is_sjis_lead(b):
    return 0x81 <= b <= 0x9F or 0xE0 <= b <= 0xFC


# ---------------------------------------------------------------------------
# Tokenizer. Argument layout follows the game's own skipper
# (fn_8026FE?? jump table in 8026C000.c) and the conversation interpreter
# fn_80149434:
#   0x01 + 1 char        0x02 + 2 chars       0x03 + 3 chars
#   0x04 + one '|'-terminated field         0x05 + '|' fields until "||"
#   0x07, 0x08, 0x0B, 0x0C, 0x0D, 0x0E + 2 chars
#   0x09, 0x0A('\n'), 0x0F, 0x10, 0x11, 0x12  no arguments
# ---------------------------------------------------------------------------
ARGLEN = {0x01: 1, 0x02: 2, 0x03: 3, 0x07: 2, 0x08: 2, 0x0B: 2, 0x0C: 2,
          0x0D: 2, 0x0E: 2}


def tokenize(raw: bytes):
    """Yield ('text', str) and ('cmd', code:int, args) tokens.

    args is a str for fixed-length commands, a list of str for 0x04/0x05.
    '\\n' (0x0A) is returned as text; '#' inline format codes stay in text.
    """
    i, n = 0, len(raw)
    buf = bytearray()

    def flush():
        if buf:
            t = bytes(buf).decode(ENC, "replace")
            buf.clear()
            return ("text", t)
        return None

    while i < n:
        c = raw[i]
        if c == 0x0A or c >= 0x20:
            if _is_sjis_lead(c) and i + 1 < n:
                buf += raw[i:i + 2]
                i += 2
            else:
                buf.append(c)
                i += 1
            continue
        t = flush()
        if t:
            yield t
        i += 1
        if c in ARGLEN:
            k = ARGLEN[c]
            yield ("cmd", c, raw[i:i + k].decode(ENC, "replace"))
            i += k
        elif c in (0x04, 0x05):
            fields = []
            while i < n:
                j = raw.index(b"|", i)
                fields.append(raw[i:j].decode(ENC, "replace"))
                i = j + 1
                if c == 0x04 or j == i - 1 and fields[-1] == "":
                    break
            if c == 0x05 and fields and fields[-1] == "":
                fields.pop()
            yield ("cmd", c, fields)
        else:
            yield ("cmd", c, "")
    t = flush()
    if t:
        yield t


# Readable names for fixed-argument commands (see docs/formats/text.md).
SIMPLE_NAMES = {
    0x09: "CloseSpeaker",     # remove current speaker's face/window, then wait
    0x0F: "CloseSpeakerNoWait",
    0x10: "NewPage",          # clear the balloon, continue
    0x11: "A",                # wait for button press
    0x12: "Yield",
}


def tag(tok):
    kind = tok[0]
    if kind == "text":
        return tok[1]
    _, c, a = tok
    if c == 0x01:
        return "[F:%s]" % a
    if c == 0x02:
        if a[0] == "w":
            return "[W%s]" % a[1]
        return "[%s]" % a
    if c == 0x03:
        return "[3:%s]" % a
    if c == 0x04:
        return "[%s]" % a[0] if a else "[4]"
    if c == 0x05:
        return "[%s:%s]" % (a[0], ",".join(a[1:])) if a else "[5]"
    if c == 0x07:
        return "[Speaker:%s]" % a
    if c == 0x08:
        return "[Say:%s]" % a
    if c == 0x0E:
        return "[SayNoWait:%s]" % a
    if c == 0x0B:
        return "[B:%s]" % a
    if c == 0x0C:
        return "[Select:%s]" % a
    if c == 0x0D:
        return "[Assign:%s]" % a
    return "[%s]" % SIMPLE_NAMES.get(c, "%02X" % c)


def render(raw: bytes, mode="tags", escape=False):
    if mode == "raw":
        return raw.decode(ENC, "backslashreplace")
    out = []
    for tok in tokenize(raw):
        if tok[0] == "text":
            out.append(tok[1].replace("[", "[[") if escape and mode == "tags" else tok[1])
        elif mode == "tags":
            out.append(tag(tok))
        elif tok[1] in (0x10,):
            out.append("\n")
    return "".join(out)


class MessFile:
    def __init__(self, path):
        self.bin = open_file(path)
        self.messages = {}   # label -> raw bytes
        for off, name in sorted(self.bin.label_list):
            d = self.bin.data
            self.messages[name] = d[off:d.index(b"\0", off)]

    def get(self, label, mode="tags", escape=False):
        return render(self.messages[label], mode, escape)

    def items(self, mode="tags", escape=False):
        for k, v in self.messages.items():
            yield k, render(v, mode, escape)


# ---------------------------------------------------------------------------
# Writer: exact inverse of render(mode="tags").
# ---------------------------------------------------------------------------
_NAMED_ARG = {"Speaker": 0x07, "Say": 0x08, "SayNoWait": 0x0E, "B": 0x0B,
              "Select": 0x0C, "Assign": 0x0D}
_NAMED_SIMPLE = {v: k for k, v in SIMPLE_NAMES.items()}
_UNKNOWN_CODES = {c for c in range(1, 0x20)} - set(ARGLEN) - {0x04, 0x05, 0x09, 0x0A, 0x0F, 0x10, 0x11, 0x12}


def encode_text(s: str) -> bytes:
    """Shift-JIS encode; the codec maps 0x5C and 0x7E to U+00A5 and U+203E, so
    those and plain ASCII go through unchanged."""
    out = bytearray()
    for ch in s:
        o = ord(ch)
        if o < 0x80:
            out.append(o)
        elif ch == "\u00a5":
            out.append(0x5C)
        elif ch == "\u203e":
            out.append(0x7E)
        else:
            try:
                out += ch.encode(ENC)
            except UnicodeEncodeError:
                raise ValueError("character %r not encodable in Shift-JIS" % ch)
    return bytes(out)


def _enc_args(code, s, n, content):
    b = encode_text(s)
    if len(b) != n:
        raise ValueError("tag [%s] needs %d argument byte(s)" % (content, n))
    return bytes([code]) + b


# Command names seen on the disc for 0x04 (field first letters) and 0x05 (names).
_FIELD_LEADS = "RBVFsWNb"
_LIST_NAMES = ("FL", "rc", "FX")


def encode_tag(content: str, any_field=True):
    """Bytes for the tag text between [ and ], or None if it is not a known tag.
    any_field=False (plain, unescaped text) accepts [NAME:a,b] / [field] only
    with the names and leading letters that occur on the disc, so that text
    such as "[Proge]" or "[1]" stays text."""
    if content[:2] == "F:" and len(content) > 2:
        return _enc_args(0x01, content[2:], 1, content)
    if content[:1] == "W" and len(content) == 2 and content[1].isdigit():
        # [W4] = wait args "w4"; a non-digit ("WO", 5 uses) is a plain 2-char arg
        return _enc_args(0x02, "w" + content[1], 2, content)
    if content[:2] == "3:" and len(content) > 2:
        return _enc_args(0x03, content[2:], 3, content)
    head, sep, rest = content.partition(":")
    if sep and head in _NAMED_ARG:
        return _enc_args(_NAMED_ARG[head], rest, 2, content)
    if content in _NAMED_SIMPLE:
        return bytes([_NAMED_SIMPLE[content]])
    if len(content) == 2 and all(c in "0123456789ABCDEF" for c in content) \
            and int(content, 16) in _UNKNOWN_CODES:
        return bytes([int(content, 16)])
    if sep and head and (any_field or head in _LIST_NAMES):
        # 0x05: [NAME:a,b,c] -> NAME|a|b|c||
        fields = [head] + (rest.split(",") if rest else [])
        return b"\x05" + b"".join(encode_text(f) + b"|" for f in fields) + b"|"
    if len(content) == 2:
        return b"\x02" + encode_text(content)
    if content and (any_field or (content[0] in _FIELD_LEADS and len(content) > 2)):
        return b"\x04" + encode_text(content) + b"|"
    return None


def encode(text: str, escaped=False) -> bytes:
    """Inverse of render(raw, "tags", escape=escaped). With escaped=False, a '['
    whose bracketed content is not a known tag is kept as text."""
    out = bytearray()
    i, n = 0, len(text)
    while i < n:
        j = text.find("[", i)
        if j < 0:
            out += encode_text(text[i:])
            break
        out += encode_text(text[i:j])
        if escaped and text[j + 1:j + 2] == "[":
            out += b"["
            i = j + 2
            continue
        k = text.find("]", j + 1)
        tb = None
        if k > j + 1 and "[" not in text[j + 1:k]:
            tb = encode_tag(text[j + 1:k], escaped)
        if tb is None:
            if escaped:
                raise ValueError("unknown or malformed tag at %r" % text[j:j + 20])
            out += b"["
            i = j + 1
        else:
            out += tb
            i = k + 1
    return bytes(out)


def _tsv_unescape(v):
    out, i = [], 0
    while i < len(v):
        c = v[i]
        if c == "\\" and i + 1 < len(v) and v[i + 1] in "nt\\":
            out.append({"n": "\n", "t": "\t", "\\": "\\"}[v[i + 1]])
            i += 2
        else:
            out.append(c)
            i += 1
    return "".join(out)


def load_edits(path):
    """EDITS file -> {id: text or None}. .json: object; otherwise id<TAB>text lines."""
    with open(path, encoding="utf-8") as f:
        if path.lower().endswith(".json"):
            d = json.load(f)
            if not isinstance(d, dict):
                raise ValueError("edits JSON must be an object {id: text}")
            return d
        d = {}
        for ln, line in enumerate(f, 1):
            line = line.rstrip("\r\n")
            if not line or line.startswith("#"):
                continue
            k, sep, v = line.partition("\t")
            if not sep:
                raise ValueError("line %d: expected id<TAB>text" % ln)
            d[k] = _tsv_unescape(v)
        return d


def build(src, edits, escaped=False, compact=False) -> bytes:
    """Return the bytes of src (.m path or bytes) with edits applied.
    edits: {id: text}; None deletes. Unknown ids are added as new messages."""
    from isbin import ISBin, ISBuilder
    raw = src if isinstance(src, bytes) else open(src, "rb").read()
    b = ISBin(raw)
    if b.pointer_count or b.label2_count:
        raise ValueError("not a plain message file")
    msgs = {}
    for off, name in b.label_raw:
        msgs[name] = (off, b.data[off:b.data.index(b"\0", off)])
    new = {}
    for k, v in edits.items():
        kb = k.encode("shift_jis")
        if v is None:
            if kb not in msgs:
                raise KeyError("cannot delete unknown message %s" % k)
            msgs.pop(kb)
            continue
        e = encode(v, escaped)
        if b"\0" in e:
            raise ValueError("message %s contains a NUL" % k)
        if kb in msgs and msgs[kb][1] == e:
            continue
        new[kb] = e
    nb = ISBuilder(b)
    names = sorted(set(msgs) | set(new))
    if compact:
        # dense repack in label order, identical strings shared
        nb.data = bytearray()
        seen = {}
        ents = []
        for name in names:
            data = new[name] if name in new else msgs[name][1]
            if data not in seen:
                nb.align(4)
                seen[data] = len(nb.data)
                nb.data += data + b"\0"
            ents.append((seen[data], name))
        nb.labels = ents
    else:
        ents = []
        for name in names:
            if name in new:
                nb.align(4)     # the game reads texts from 4-byte boundaries (text.md)
                o = len(nb.data)
                nb.data += new[name] + b"\0"
            else:
                o = msgs[name][0]
            ents.append((o, name))
        nb.labels = ents
    return nb.to_bytes()


def _build_main(argv):
    import argparse
    ap = argparse.ArgumentParser(prog="mess.py build")
    ap.add_argument("input")
    ap.add_argument("edits")
    ap.add_argument("-o", "--output", required=True)
    ap.add_argument("--escaped", action="store_true")
    ap.add_argument("--compact", action="store_true")
    a = ap.parse_args(argv)
    out = build(a.input, load_edits(a.edits), a.escaped, a.compact)
    with open(a.output, "wb") as f:
        f.write(out)
    print("%s: %d bytes" % (a.output, len(out)))


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "build":
        _build_main(sys.argv[2:])
        sys.exit(0)
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("file")
    g = ap.add_mutually_exclusive_group()
    g.add_argument("--raw", action="store_true")
    g.add_argument("--plain", action="store_true")
    ap.add_argument("--json")
    ap.add_argument("--escape", action="store_true")
    ap.add_argument("--id")
    a = ap.parse_args()
    mode = "raw" if a.raw else "plain" if a.plain else "tags"
    m = MessFile(a.file)
    if a.json:
        with open(a.json, "w", encoding="utf-8") as f:
            json.dump(dict(m.items(mode, a.escape)), f, ensure_ascii=False, indent=1)
    else:
        for k, v in m.items(mode, a.escape):
            if a.id and k != a.id:
                continue
            print("== %s\n%s\n" % (k, v))
