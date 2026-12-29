#!/usr/bin/env python3
"""Windows x64 ABI shim generator for cross-TU float/int parameter order mismatches.

PowerPC (Wii) and ARM64 (macOS) pass integer/pointer arguments and floating-point
arguments in independent register files (r3..r10 vs f1..f8; x0..x7 vs v0..v7).
Consequently, decompiled game translation units frequently declare the same
`fn_80xxxxxx` function with floats and integers in different relative orders
(e.g. `fn_803128AC(f32, f32, f32, f32*)` vs `C_MTXTrans(Mtx, f32, f32, f32)`).

On Windows x64 (Microsoft x64 ABI), integers and floats share positional slots
(rcx/xmm0, rdx/xmm1, r8/xmm2, r9/xmm3, then stack), so a mismatched order passes
arguments in the wrong registers/slots and crashes.

Without modifying upstream `src/game/` files on disk, this pass:
  1. Collects the canonical I/F/D parameter signature of every mixed float+int
     `fn_80xxxxxx` definition (from `src/game/` and forwarded SDK functions).
  2. For any game source or local header containing an active (`TARGET_PC=1`)
     `extern` declaration whose I/F/D order differs from the canonical signature,
     writes a shadowed copy under `<out_dir>/win64_abi/<relpath>` replacing that
     declaration with a `static inline` zero-overhead reordering wrapper and a
     function-like `#define fn_XXXXXXXX(...) _fe10_w64_<sym>(__VA_ARGS__)`.
  3. Casts the result of a function defined with a narrow return (`u8`, `s16`, ...) to that type
     where a caller declares `int`: Win64 leaves the upper bits of eax undefined, PowerPC code
     returns a full register.
  4. Preserves original file/line info via `#line` directives.
"""
import hashlib
import os
import re
import sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import names  # noqa: E402  (tools/names.py: the sources call functions by name, this tool by address)


# Canonical I/F/D signatures of forwarded SDK functions with mixed float+int args
# (verified against deps/aurora/include and port/rvl-extra).
SDK_CANONICAL = {
    'fn_802A2F5C': 'IFI',        # BasicSound::SetVolume(void*, float, int)
    'fn_802A3000': 'IF',         # BasicSound::SetPitch(void*, float)
    'fn_802A3008': 'IF',         # BasicSound::SetPan(void*, float)
    'fn_802A3010': 'IF',         # BasicSound::SetSurroundPan(void*, float)
    'fn_802A3018': 'IF',         # BasicSound::SetLpfFreq(void*, float)
    'fn_802A3020': 'IF',         # BasicSound::SetMainSend(void*, float)
    'fn_802A305C': 'IIF',        # BasicSound::SetFxSend(void*, int, float)
    'fn_802ACE4C': 'IF',         # Sound3DListener::SetInteriorSize(void*, float)
    'fn_802ACE54': 'IF',         # Sound3DListener::SetMaxVolumeDistance(void*, float)
    'fn_802ACE5C': 'IF',         # Sound3DListener::SetUnitDistance(void*, float)
    'fn_802B1A68': 'IF',         # SoundPlayer::SetVolume(void*, float)
    'fn_803051B0': 'IFFFFFF',    # GXInitLightAttn
    'fn_803051CC': 'IFI',        # GXInitLightSpot
    'fn_80305354': 'IFFI',       # GXInitLightDistAttn
    'fn_80305424': 'IFFF',       # GXInitLightPos
    'fn_80305434': 'IFFF',       # GXInitLightDir
    'fn_80305450': 'IFFF',       # GXInitSpecularDir
    'fn_80305C94': 'IIIFFFIII',  # GXInitTexObjLOD
    'fn_80307298': 'IFFFFI',     # GXSetFog
    'fn_80307BCC': 'FFFIIIIII',  # GXProject
    'fn_80308054': 'FFFFFFI',    # GXSetViewportJitter
    'fn_80312654': 'IIF',        # C_MTXRotRad
    'fn_803126D0': 'IIFF',       # C_MTXRotTrig
    'fn_80312830': 'IIF',        # C_MTXRotAxisRad
    'fn_803128AC': 'IFFF',       # C_MTXTrans
    'fn_803128E0': 'IIFFF',      # C_MTXTransApply
    'fn_8031292C': 'IFFF',       # C_MTXScale
    'fn_80312954': 'IIFFF',      # C_MTXScaleApply
    'fn_80312C34': 'IFFFFFF',    # C_MTXLightPerspective
    'fn_80312D2C': 'IFFFFFFFF',  # C_MTXLightOrtho
    'fn_80312E5C': 'IFFFF',      # C_MTXPerspective
    'fn_80312F48': 'IFFFFFF',    # C_MTXOrtho
    'fn_803134A8': 'IIF',        # C_VECScale
    'fn_80313774': 'IIIF',       # C_QUATSlerp
}

_INT_TYPE_RE = re.compile(
    r'\*|\[|&|\b(?:'
    r'Mtx|Mtx44|MtxPtr|Vec|VecPtr|Quaternion|QuaternionPtr|'
    r'void|char|signed|unsigned|short|int|long|bool|BOOL|'
    r'u8|u16|u32|u64|s8|s16|s32|s64|int8_t|int16_t|int32_t|int64_t|'
    r'uint8_t|uint16_t|uint32_t|uint64_t|size_t|uintptr_t|intptr_t|'
    r'struct|class|union|enum|p32arg|i32arg|ptr32|bptr32|fe10_rgba|'
    r'UNK|M2C_UNK|GX\w+|OS\w+|DVD\w+|VI\w+|SI\w+|SC\w+|WPAD\w+|KPAD\w+|'
    r'PAD\w+|AX\w+|MEM\w+|ARC\w+|NAND\w+|THP\w+|Color|C4|Proc|Unit|Map'
    r')\b'
)
_DBL_RE = re.compile(r'\b(?:f64|double)\b')
_FLT_RE = re.compile(r'\b(?:f32|float)\b')
_W1_RE = re.compile(r'\b(?:u8|s8|uint8_t|int8_t|char|bool)\b')
_W2_RE = re.compile(r'\b(?:u16|s16|uint16_t|int16_t|short)\b')
_W4_RE = re.compile(r'\b(?:u32|s32|uint32_t|int32_t|int|BOOL|long|signed|unsigned|i32arg|fe10_rgba|GXColor|Color|C4)\b')
_W8_RE = re.compile(r'\b(?:u64|s64|uint64_t|int64_t|size_t|uintptr_t|intptr_t|p32arg|Mtx|Mtx44|MtxPtr|Vec|VecPtr|Quaternion|QuaternionPtr)\b')

_KEYWORDS_NOT_NAME = {
    'const', 'volatile', 'restrict', 'signed', 'unsigned', 'short', 'long',
    'int', 'char', 'void', 'float', 'double', 'bool', 'BOOL', 'struct',
    'class', 'union', 'enum', 'f32', 'f64', 'u8', 'u16', 'u32', 'u64',
    's8', 's16', 's32', 's64', 'Mtx', 'Mtx44', 'MtxPtr', 'Vec', 'VecPtr',
    'Quaternion', 'p32arg', 'i32arg', 'UNK', 'M2C_UNK', 'size_t',
    'uintptr_t', 'intptr_t', 'fe10_rgba', 'fe10_vec3',
}


def _strip_comments_preserve_lines(text):
    """Replace // and /* */ comments with spaces (preserving newlines) for regex scanning."""
    out = []
    i = 0
    n = len(text)
    in_str = None
    while i < n:
        c = text[i]
        if in_str:
            out.append(c)
            if c == '\\' and i + 1 < n:
                out.append(text[i + 1])
                i += 2
                continue
            if c == in_str:
                in_str = None
            i += 1
        elif c in ('"', "'"):
            in_str = c
            out.append(c)
            i += 1
        elif c == '/' and i + 1 < n and text[i + 1] == '/':
            j = text.find('\n', i)
            if j == -1:
                out.append(' ' * (n - i))
                break
            out.append(' ' * (j - i))
            i = j
        elif c == '/' and i + 1 < n and text[i + 1] == '*':
            j = text.find('*/', i + 2)
            if j == -1:
                out.append(re.sub(r'[^\n]', ' ', text[i:]))
                break
            out.append(re.sub(r'[^\n]', ' ', text[i:j + 2]))
            i = j + 2
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def _active_lines(text):
    """Return a list of bools (per 0-based line) active under TARGET_PC=1, _WIN32=1."""
    lines = text.splitlines()
    active = []
    # Stack entries: (branch_active, any_branch_taken, is_known)
    stack = []
    for line in lines:
        s = line.strip()
        if s.startswith('#'):
            m = re.match(r'^#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$', s)
            if m:
                kw, expr = m.group(1), m.group(2).strip()
                expr_clean = re.sub(r'/\*.*?\*/|//.*', '', expr).strip()
                parent_on = all(x[0] for x in stack)
                if kw == 'if':
                    val = None
                    if re.fullmatch(r'TARGET_PC|defined\s*\(\s*TARGET_PC\s*\)|1', expr_clean):
                        val = True
                    elif re.fullmatch(r'!\s*TARGET_PC|!\s*defined\s*\(\s*TARGET_PC\s*\)|0', expr_clean):
                        val = False
                    elif re.fullmatch(r'_WIN32|defined\s*\(\s*_WIN32\s*\)', expr_clean):
                        val = True
                    elif re.fullmatch(r'!\s*_WIN32|!\s*defined\s*\(\s*_WIN32\s*\)', expr_clean):
                        val = False
                    if val is None:
                        stack.append((parent_on, True, False))
                    else:
                        stack.append((parent_on and val, val, True))
                elif kw == 'ifdef':
                    if expr_clean in ('TARGET_PC', '_WIN32'):
                        stack.append((parent_on, True, True))
                    else:
                        stack.append((parent_on, True, False))
                elif kw == 'ifndef':
                    if expr_clean in ('TARGET_PC', '_WIN32'):
                        stack.append((False, False, True))
                    else:
                        stack.append((parent_on, True, False))
                elif kw == 'else':
                    if stack:
                        _, taken, known = stack.pop()
                        parent_on = all(x[0] for x in stack)
                        if known:
                            stack.append((parent_on and not taken, True, True))
                        else:
                            stack.append((parent_on, True, False))
                elif kw == 'elif':
                    if stack:
                        _, taken, known = stack.pop()
                        parent_on = all(x[0] for x in stack)
                        if known:
                            val = None
                            if re.fullmatch(r'TARGET_PC|defined\s*\(\s*TARGET_PC\s*\)|_WIN32|defined\s*\(\s*_WIN32\s*\)', expr_clean):
                                val = True
                            elif re.fullmatch(r'!\s*TARGET_PC|!\s*_WIN32|0', expr_clean):
                                val = False
                            if val is None:
                                stack.append((parent_on and not taken, True, False))
                            else:
                                take = (not taken) and val
                                stack.append((parent_on and take, taken or val, True))
                        else:
                            stack.append((parent_on, True, False))
                elif kw == 'endif':
                    if stack:
                        stack.pop()
                active.append(False)
                continue
        active.append(all(x[0] for x in stack))
    return active


def _split_params(args_str):
    """Split C/C++ parameter list at top-level commas."""
    parts = []
    cur = []
    depth_p = depth_a = depth_b = 0
    for ch in args_str:
        if ch == '(':
            depth_p += 1
        elif ch == ')':
            depth_p -= 1
        elif ch == '<':
            depth_a += 1
        elif ch == '>':
            if depth_a > 0:
                depth_a -= 1
        elif ch == '[':
            depth_b += 1
        elif ch == ']':
            depth_b -= 1
        elif ch == ',' and depth_p == 0 and depth_a == 0 and depth_b == 0:
            parts.append(''.join(cur).strip())
            cur = []
            continue
        cur.append(ch)
    tail = ''.join(cur).strip()
    if tail:
        parts.append(tail)
    return parts


def _classify_param(p):
    """Classify a single C/C++ parameter as 'I', 'F', 'D', or None."""
    p = p.split('=')[0].strip()
    if not p or p == '...':
        return None
    # Function pointer or pointer/array/reference or known non-float type
    if '(' in p or '*' in p or '[' in p or '&' in p:
        return 'I'
    if _DBL_RE.search(p):
        return 'D'
    if _FLT_RE.search(p):
        return 'F'
    if _INT_TYPE_RE.search(p):
        return 'I'
    # Unknown typedef (e.g. a custom enum/struct/typedef like `S32`, `ItemID`):
    # if it has at least one identifier, treat as integer/typedef only if not float-like
    if re.match(r'^[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)?$', p):
        return 'I'
    return None


def _classify_param_list(args_str):
    s = args_str.strip()
    if not s or s == 'void':
        return [], ''
    parts = _split_params(s)
    variadic = False
    if parts and parts[-1] == '...':
        variadic = True
        parts = parts[:-1]
    if len(parts) < 2:
        return [], ''
    kinds = []
    for p in parts:
        k = _classify_param(p)
        if k is None:
            return [], ''
        kinds.append(k)
    sig = ''.join(kinds)
    if 'I' not in sig or ('F' not in sig and 'D' not in sig):
        return [], ''
    if variadic:
        sig += 'V'
    return list(zip(parts, kinds)), sig


def _name_param(param_text, idx):
    """Return (named_param_decl, param_name) for a C/C++ parameter declaration."""
    p = param_text.strip()
    pname = f'_p{idx}'
    # Strip default argument if any
    p = p.split('=')[0].strip()
    # Function pointer parameter: `ret (*name)(args)` or `ret (*)(args)`
    m_fp = re.match(r'^(.*\(\s*\*)\s*([A-Za-z_]\w*)?\s*(\)\s*\(.*\))$', p, re.S)
    if m_fp:
        if m_fp.group(2):
            return p, m_fp.group(2)
        return f'{m_fp.group(1)}{pname}{m_fp.group(3)}', pname
    # Array parameter: `type name[...]` or `type[...]`
    m_arr = re.match(r'^(.*?)(\s*\[.*\])$', p, re.S)
    if m_arr:
        lhs, brackets = m_arr.group(1).strip(), m_arr.group(2)
        m_id = re.search(r'([A-Za-z_]\w*)$', lhs)
        if m_id and m_id.group(1) not in _KEYWORDS_NOT_NAME and lhs[:m_id.start()].strip():
            # Has a type before the trailing identifier
            prev = lhs[:m_id.start()].strip()
            if not prev.endswith(('struct', 'class', 'union', 'enum')):
                return p, m_id.group(1)
        return f'{lhs} {pname}{brackets}', pname
    # Plain parameter: check if trailing identifier is a parameter name or part of the type
    # If ends with `*`, `&`, `>`, it's definitely unnamed
    if p.endswith(('*', '&', '>')):
        return f'{p} {pname}', pname
    m_end = re.search(r'([A-Za-z_]\w*)$', p)
    if not m_end:
        return f'{p} {pname}', pname
    ident = m_end.group(1)
    prefix = p[:m_end.start()].strip()
    if not prefix:
        # Single token like `f32`, `u32`, `Mtx` -> type only, unnamed
        return f'{p} {pname}', pname
    if ident in _KEYWORDS_NOT_NAME:
        return f'{p} {pname}', pname
    # `struct Foo`, `const Foo`, `unsigned int`, `enum Bar` -> ident is the type name!
    # Check if prefix ends with a type-qualifier or keyword that precedes a type name
    prev_tok_m = re.search(r'([A-Za-z_]\w*)$', prefix)
    if prefix.endswith(('*', '&', '>')):
        # e.g. `void* p`, `const struct Foo* obj`, `ptr32<void> p` -> ident IS the param name!
        return p, ident
    if prev_tok_m:
        pt = prev_tok_m.group(1)
        if pt in ('struct', 'class', 'union', 'enum', 'const', 'volatile', 'unsigned', 'signed', 'long', 'short'):
            # Could be `const Mtx` (unnamed) vs `const u32 x` (pt='u32', not in set).
            return f'{p} {pname}', pname
        # e.g. `f32 x`, `u32 count`, `Mtx m`, `s32 idx` -> ident IS the param name!
        return p, ident
    return f'{p} {pname}', pname


def _kind_prio(rel):
    parts = rel.replace('\\', '/').split('/')
    if 'wip' in parts:
        return 2
    if 'equiv' in parts:
        return 1
    return 0


_DEF_RE = re.compile(
    r'(?m)^[ \t]*(?:(?:static|inline|extern(?:\s+"C")?|FE10_PROTO)\s+)*'
    r'(?P<ret>[A-Za-z_][\w\s\*&<>:]*?)\b(?P<sym>fn_80[0-9A-Fa-f]{6})\s*'
    r'\((?P<args>[^;{}]*?)\)\s*\{'
)

_DECL_RE = re.compile(
    r'(?m)^(?P<indent>[ \t]*)(?P<prefix>(?:(?:FE10_PROTO|extern(?:\s+"C")?)\s+)*)'
    r'(?P<ret>[A-Za-z_][\w\s\*&<>:]*?)\b(?P<sym>fn_80[0-9A-Fa-f]{6})\s*'
    r'\((?P<args>[^;{}]*?)\)\s*;'
)

_BAD_RET_WORDS = {'return', 'if', 'else', 'while', 'for', 'switch', 'case', 'goto', 'sizeof', 'typedef'}


def _valid_ret(ret):
    r = ret.strip()
    if not r:
        return False
    if any(ch in r for ch in ('=', '(', ')', '?', ':', ',', ';', '{', '}')):
        return False
    toks = re.findall(r'[A-Za-z_]\w*', r)
    if not toks or any(t in _BAD_RET_WORDS for t in toks):
        return False
    return True


def _mask_inactive_preserve_offsets(text, active):
    """Replace inactive preprocessor lines with spaces of identical length to preserve byte offsets."""
    lines = text.splitlines(keepends=True)
    out = []
    for i, line in enumerate(lines):
        if i < len(active) and not active[i]:
            nl = '\r\n' if line.endswith('\r\n') else ('\n' if line.endswith('\n') else '')
            out.append(' ' * (len(line) - len(nl)) + nl)
        else:
            out.append(line)
    return ''.join(out)


def _classify_param_width(p):
    """Classify a C/C++ parameter as (kind, byte_width): ('I'|'F'|'D', 1|2|4|8) or (None, 0)."""
    p = p.split('=')[0].strip()
    if not p or p == '...':
        return None, 0
    if '(' in p or '*' in p or '[' in p or '&' in p:
        return 'I', 8
    if _DBL_RE.search(p):
        return 'D', 8
    if _FLT_RE.search(p):
        return 'F', 4
    if re.search(r'\blong\s+long\b', p) or _W8_RE.search(p):
        return 'I', 8
    if _W1_RE.search(p):
        return 'I', 1
    if _W2_RE.search(p):
        return 'I', 2
    if _W4_RE.search(p) or _INT_TYPE_RE.search(p):
        return 'I', 4
    if re.match(r'^[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)?$', p):
        return 'I', 4
    return None, 0


def _classify_param_list_widths(args_str):
    """Return ([(param_text, kind, width), ...], is_variadic) for any non-empty parameter list."""
    s = args_str.strip()
    if not s or s == 'void':
        return [], False
    parts = _split_params(s)
    variadic = False
    if parts and parts[-1] == '...':
        variadic = True
        parts = parts[:-1]
    if not parts:
        return [], False
    out = []
    for p in parts:
        k, w = _classify_param_width(p)
        if k is None:
            return [], False
        out.append((p, k, w))
    return out, variadic


_MACRO_RE = re.compile(
    r'(?m)^[ \t]*#[ \t]*define[ \t]+(?P<name>[A-Za-z_]\w*)\((?P<params>[^)\n]*)\)(?P<body>[^\n]*)'
)


def _expand_def_macros(clean):
    """Text of the function definitions made by macros of this file, such as `WRAP(fn_800CC8AC, 2)`.

    _DEF_RE cannot see them, so callers that declared another float/int order were left alone.
    """
    out = []
    clean = re.sub(r'\\\r?\n', '\x01', clean)   # one line per macro; \x01 stands for the continuation
    for m in _MACRO_RE.finditer(clean):
        body = m.group('body').replace('\x01', '\n')
        if '{' not in body:
            continue
        params = [x.strip() for x in m.group('params').split(',')]
        for c in re.finditer(r'(?m)^[ \t]*' + m.group('name') + r'\((?P<args>[^()\n]*)\)', clean[m.end():]):
            args = [x.strip() for x in c.group('args').split(',')]
            if len(args) != len(params):
                continue
            sub = dict(zip(params, args))
            text = re.sub(r'[A-Za-z_]\w*', lambda t: sub.get(t.group(0), t.group(0)), body)
            # `fn_##addr`: the pasted name may carry the argument glued to ## only after substitution
            text = re.sub(r'[ \t]*##[ \t]*', '', text)
            if 'fn_80' in text:
                out.append(text)
    return '\n'.join(out)


_NARROW_RET = {
    'u8': 'unsigned char', 'unsigned char': 'unsigned char', 'uint8_t': 'unsigned char',
    'bool': 'unsigned char', 's8': 'signed char', 'signed char': 'signed char', 'int8_t': 'signed char',
    'char': 'char', 'u16': 'unsigned short', 'unsigned short': 'unsigned short', 'uint16_t': 'unsigned short',
    's16': 'short', 'signed short': 'short', 'short': 'short', 'int16_t': 'short',
}
_WIDE_RET = {
    'int', 's32', 'u32', 'unsigned int', 'signed int', 'unsigned', 'signed', 'long', 'unsigned long',
    'BOOL', 'M2C_UNK', 'UNK', 'int32_t', 'uint32_t',
}


def _ret_words(ret):
    return ' '.join(w for w in ret.split() if w not in ('static', 'inline', 'extern', 'const', 'FE10_PROTO'))


def _ret_cast(decl_ret, canon_ret):
    """Cast of the call result when the callee returns a narrower integer than the caller declares, or ''."""
    if not canon_ret or _ret_words(decl_ret) not in _WIDE_RET:
        return ''
    return f'({decl_ret.strip()})({canon_ret})'


def _build_ret_shim(sym, cast, orig_decl, next_line, orig_file_esc):
    """The declaration as it is, plus a macro that casts the result of each call to the callee's type."""
    shim_name = f'_fe10_w64r_{sym}'
    return (
        f'#undef {sym}\n'
        f'{orig_decl}\n'
        f'#undef {shim_name}\n'
        f'#define {shim_name}(...) ({cast}{sym}(__VA_ARGS__))\n'
        f'#define {sym}(...) {shim_name}(__VA_ARGS__)\n'
        f'#line {next_line} "{orig_file_esc}"',
        shim_name,
    )


def _classify_def(args_str):
    """Signature of a definition, float-only and int-only ones included: a caller that declares an
    extra argument in front of them (`fn_80006D00(void*, f32)` for a `(f32)` function) is off by a slot."""
    _, sig = _classify_param_list(args_str)
    if sig:
        return sig
    parts = [p for p in _split_params(args_str.strip()) if p.strip() and p.strip() != 'void']
    kinds = [_classify_param(p) for p in parts]
    return ''.join(kinds) if kinds and None not in kinds else ''


def collect_canonical(root, rel_files):
    """Collect canonical I/F/D signatures and integer param widths from SDK table and game defs."""
    canonical = dict(SDK_CANONICAL)
    prio = {k: -1 for k in SDK_CANONICAL}
    canonical_w = {}  # sym -> ([(kind, width), ...], is_variadic)
    prio_w = {}
    canonical_r = {}  # sym -> C type of a narrow integer return, '' for any other return type
    prio_r = {}
    defined_in = {}  # sym -> set of rel paths defining it

    for rel in rel_files:
        p = os.path.join(root, rel)
        try:
            text = names.addresses(open(p, encoding='utf-8', errors='ignore').read())
        except OSError:
            continue
        if 'fn_80' not in text:
            continue
        active = _active_lines(text)
        masked = _mask_inactive_preserve_offsets(text, active)
        clean = _strip_comments_preserve_lines(masked)
        for m in list(_DEF_RE.finditer(clean)) + list(_DEF_RE.finditer(_expand_def_macros(clean))):
            sym = m.group('sym')
            ret = m.group('ret')
            if not _valid_ret(ret):
                continue
            defined_in.setdefault(sym, set()).add(rel)
            pr = _kind_prio(rel)
            if sym not in prio_r or pr < prio_r[sym]:
                canonical_r[sym] = _NARROW_RET.get(_ret_words(ret), '')
                prio_r[sym] = pr
            sig = _classify_def(m.group('args'))
            if sig and (sym not in prio or pr < prio[sym]):
                canonical[sym] = sig
                prio[sym] = pr
            pw, pvar = _classify_param_list_widths(m.group('args'))
            if pw and (sym not in prio_w or pr < prio_w[sym]):
                canonical_w[sym] = ([(k, w) for _, k, w in pw], pvar)
                prio_w[sym] = pr
    return canonical, canonical_w, canonical_r, defined_in


def _build_shim(sym, ret, decl_params, canon_sig, is_cpp, orig_text, next_line, orig_file_esc, cast=''):
    """Generate a static inline reordering wrapper + function-like macro."""
    is_variadic = canon_sig.endswith('V')
    canon_fixed = canon_sig[:-1] if is_variadic else canon_sig
    decl_kinds = [k for _, k in decl_params]
    i_indices = [idx for idx, k in enumerate(decl_kinds) if k == 'I']
    f_indices = [idx for idx, k in enumerate(decl_kinds) if k in ('F', 'D')]

    # Map each canonical slot to its source parameter index
    i_pos = 0
    f_pos = 0
    call_order = []
    for ck in canon_fixed:
        if ck == 'I':
            if i_pos < len(i_indices):
                call_order.append((i_indices[i_pos], 'I'))
                i_pos += 1
            else:
                call_order.append((None, 'I'))
        else:
            if f_pos < len(f_indices):
                call_order.append((f_indices[f_pos], ck))
                f_pos += 1
            else:
                call_order.append((None, ck))

    named_decls = []
    param_names = []
    for idx, (ptxt, _) in enumerate(decl_params):
        nd, pn = _name_param(ptxt, idx)
        named_decls.append(nd)
        param_names.append(pn)

    canon_proto_params = []
    for idx, ck in enumerate(canon_fixed):
        if ck == 'I':
            canon_proto_params.append(f'uintptr_t _a{idx}')
        elif ck == 'D':
            canon_proto_params.append(f'double _a{idx}')
        else:
            canon_proto_params.append(f'float _a{idx}')
    if is_variadic:
        canon_proto_params.append('...')

    call_args = []
    for src_idx, ck in call_order:
        if src_idx is None:
            call_args.append('0' if ck == 'I' else '0.0f')
        elif ck == 'I':
            # a reference is an address: fe10_abi_i(x) would pass the content of a small struct
            ref = re.search(r'&\s*(?:[A-Za-z_]\w*)?\s*$', named_decls[src_idx]) is not None
            call_args.append(f'fe10_abi_i({"&" if ref else ""}{param_names[src_idx]})')
        elif ck == 'D':
            call_args.append(f'(double)({param_names[src_idx]})')
        else:
            call_args.append(f'(float)({param_names[src_idx]})')

    ret_clean = ret.strip()
    is_void = (ret_clean == 'void')
    ext_kw = 'extern "C"' if is_cpp else 'extern'
    decl_sig = ''.join(decl_kinds) + ('V' if is_variadic else '')
    guard = f'_FE10_W64ABI_{sym}_{decl_sig}'
    shim_name = f'_fe10_w64_{sym}_{decl_sig}'

    if is_variadic:
        if is_cpp:
            va_call_args = call_args + ['_w64_va...']
            call_expr = f'{cast}({sym})({", ".join(va_call_args)})'
            body = f'{call_expr};' if is_void else f'return {call_expr};'
            macro_params = ', '.join(param_names)
            c_call_args = call_args + ['##__VA_ARGS__']
            c_call_expr = f'({cast}({sym})({", ".join(c_call_args)}))'
            return (
                f'#ifndef {guard}\n'
                f'#define {guard}\n'
                f'{ext_kw} {ret_clean} {sym}({", ".join(canon_proto_params)});\n'
                f'#ifdef __cplusplus\n'
                f'extern "C++" {{\n'
                f'template <typename... _W64Va>\n'
                f'static inline {ret_clean} {shim_name}({", ".join(named_decls)}, _W64Va... _w64_va) {{ {body} }}\n'
                f'}}\n'
                f'#endif\n'
                f'#endif\n'
                f'#undef {sym}\n'
                f'#ifdef __cplusplus\n'
                f'#define {sym}(...) {shim_name}(__VA_ARGS__)\n'
                f'#else\n'
                f'#define {sym}({macro_params}, ...) {c_call_expr}\n'
                f'#endif\n'
                f'#line {next_line} "{orig_file_esc}"'
            )
        macro_params = ', '.join(param_names)
        c_call_args = call_args + ['##__VA_ARGS__']
        c_call_expr = f'({cast}({sym})({", ".join(c_call_args)}))'
        return (
            f'#ifndef {guard}\n'
            f'#define {guard}\n'
            f'{ext_kw} {ret_clean} {sym}({", ".join(canon_proto_params)});\n'
            f'#endif\n'
            f'#undef {sym}\n'
            f'#define {sym}({macro_params}, ...) {c_call_expr}\n'
            f'#line {next_line} "{orig_file_esc}"'
        )

    call_expr = f'{cast}({sym})({", ".join(call_args)})'
    body = f'{call_expr};' if is_void else f'return {call_expr};'

    # Note: calling `(sym)(...)` avoids re-expanding `#define sym(...)` even if defined earlier!
    return (
        f'#ifndef {guard}\n'
        f'#define {guard}\n'
        f'{ext_kw} {ret_clean} {sym}({", ".join(canon_proto_params)});\n'
        f'static inline {ret_clean} {shim_name}({", ".join(named_decls)}) {{ {body} }}\n'
        f'#endif\n'
        f'#undef {sym}\n'
        f'#define {sym}(...) {shim_name}(__VA_ARGS__)\n'
        f'#line {next_line} "{orig_file_esc}"'
    )


def _build_widen_shim(sym, ret, decl_params_w, widen_slots, is_variadic, is_cpp, orig_decl, next_line, orig_file_esc,
                      cast=''):
    """Generate a static inline widening wrapper for narrow-caller -> wide-callee integer mismatches.

    On Windows x64, passing a narrow integer (u8/s8/u16/s16) to a callee expecting a wider
    integer (u16/s16/int/u32/s32/void*) emits a 1- or 2-byte store (especially on stack args 5+),
    leaving uninitialized garbage in the upper bytes. Widening those slots to uintptr_t via a
    FE10_ASM_SYM alias forces a full 64-bit sign/zero-extended write with zero redeclaration risk.
    """
    named_decls = []
    param_names = []
    for idx, (ptxt, _, _) in enumerate(decl_params_w):
        nd, pn = _name_param(ptxt, idx)
        named_decls.append(nd)
        param_names.append(pn)

    raw_proto_params = []
    call_args = []
    for idx, (nd, pn) in enumerate(zip(named_decls, param_names)):
        if idx in widen_slots:
            raw_proto_params.append(f'uintptr_t {pn}')
            # a 4-byte int in an 8-byte slot holds a Wii address (the callee takes a pointer): zero-extend
            # it, so 0x80xxxxxx does not become 0xFFFFFFFF80xxxxxx
            w = decl_params_w[idx][2]
            call_args.append(f'(uintptr_t)(uint32_t)({pn})' if w == 4 else f'(uintptr_t)({pn})')
        else:
            raw_proto_params.append(nd)
            call_args.append(pn)
    if is_variadic:
        raw_proto_params.append('...')

    ret_clean = ret.strip()
    is_void = (ret_clean == 'void')
    sig_key = f'{ret_clean}|{",".join(named_decls)}|{sorted(widen_slots)}|{is_variadic}'
    tag = hashlib.md5(sig_key.encode('utf-8')).hexdigest()[:8]
    guard = f'_FE10_W64W_{sym}_{tag}'
    raw_name = f'_fe10_raw_{sym}_{tag}'
    shim_name = f'_fe10_w64w_{sym}_{tag}'

    if is_variadic:
        if is_cpp:
            va_call_args = call_args + ['_w64_va...']
            call_expr = f'{cast}{raw_name}({", ".join(va_call_args)})'
            body = f'{call_expr};' if is_void else f'return {call_expr};'
            macro_params = ', '.join(param_names)
            c_call_args = call_args + ['##__VA_ARGS__']
            c_call_expr = f'({cast}{raw_name}({", ".join(c_call_args)}))'
            return (
                f'#undef {sym}\n'
                f'{orig_decl}\n'
                f'#ifndef {guard}\n'
                f'#define {guard}\n'
                f'FE10_EXT_C {ret_clean} {raw_name}({", ".join(raw_proto_params)}) FE10_ASM_SYM("{sym}");\n'
                f'#ifdef __cplusplus\n'
                f'extern "C++" {{\n'
                f'template <typename... _W64Va>\n'
                f'static inline {ret_clean} {shim_name}({", ".join(named_decls)}, _W64Va... _w64_va) {{ {body} }}\n'
                f'}}\n'
                f'#endif\n'
                f'#endif\n'
                f'#ifdef __cplusplus\n'
                f'#define {sym}(...) {shim_name}(__VA_ARGS__)\n'
                f'#else\n'
                f'#define {sym}({macro_params}, ...) {c_call_expr}\n'
                f'#endif\n'
                f'#line {next_line} "{orig_file_esc}"',
                shim_name,
            )
        macro_params = ', '.join(param_names)
        c_call_args = call_args + ['##__VA_ARGS__']
        c_call_expr = f'({cast}{raw_name}({", ".join(c_call_args)}))'
        return (
            f'#undef {sym}\n'
            f'{orig_decl}\n'
            f'#ifndef {guard}\n'
            f'#define {guard}\n'
            f'FE10_EXT_C {ret_clean} {raw_name}({", ".join(raw_proto_params)}) FE10_ASM_SYM("{sym}");\n'
            f'#endif\n'
            f'#define {sym}({macro_params}, ...) {c_call_expr}\n'
            f'#line {next_line} "{orig_file_esc}"',
            shim_name,
        )

    call_expr = f'{cast}{raw_name}({", ".join(call_args)})'
    body = f'{call_expr};' if is_void else f'return {call_expr};'
    act = f'_FE10_W64_ACT_{sym}'
    return (
        f'#if !defined({sym}) || defined({act})\n'
        f'#undef {sym}\n'
        f'{orig_decl}\n'
        f'#ifndef {guard}\n'
        f'#define {guard}\n'
        f'FE10_EXT_C {ret_clean} {raw_name}({", ".join(raw_proto_params)}) FE10_ASM_SYM("{sym}");\n'
        f'static inline {ret_clean} {shim_name}({", ".join(named_decls)}) {{ {body} }}\n'
        f'#endif\n'
        f'#define {act} 1\n'
        f'#define {sym}(...) {shim_name}(__VA_ARGS__)\n'
        f'#else\n'
        f'{orig_decl}\n'
        f'#endif\n'
        f'#line {next_line} "{orig_file_esc}"',
        shim_name,
    )


def rewrite_text(text, orig_rel, canonical, canonical_w, canonical_r, defined_syms, is_cpp):
    """Rewrite mismatched mixed-F+I, narrow->wide int and narrow-return declarations in `text`. Returns (new_text, count)."""
    if 'fn_80' not in text:
        return text, 0
    active = _active_lines(text)
    masked = _mask_inactive_preserve_offsets(text, active)
    clean = _strip_comments_preserve_lines(masked)
    orig_esc = orig_rel.replace('\\', '/')

    edits = []
    for m in _DECL_RE.finditer(clean):
        sym = m.group('sym')
        if sym in defined_syms:
            continue
        if sym not in canonical and sym not in canonical_w and not canonical_r.get(sym):
            continue
        ret = m.group('ret')
        if not _valid_ret(ret):
            continue
        start_line = clean.count('\n', 0, m.start())
        end_line = clean.count('\n', 0, m.end())
        # Use active-masked, comment-stripped args so #if TARGET_PC inside param lists is resolved cleanly
        clean_args = clean[m.start('args'):m.end('args')]
        orig_ret = clean[m.start('ret'):m.end('ret')].strip()
        next_line = end_line + 2  # 1-based line number of the line following the declaration

        cast = _ret_cast(orig_ret, canonical_r.get(sym))

        # Case 1: Mixed F+I parameter order mismatch (existing shim already widens all int args to uintptr_t)
        if sym in canonical:
            decl_params, decl_sig = _classify_param_list(clean_args)
            canon_sig = canonical[sym]
            if decl_sig and decl_sig != canon_sig and (decl_sig.endswith('V') == canon_sig.endswith('V')):
                need_fi = True
                if decl_sig.count('I') != canon_sig.count('I') or (
                    decl_sig.count('F') + decl_sig.count('D') != canon_sig.count('F') + canon_sig.count('D')
                ):
                    min_len = min(len(decl_sig), len(canon_sig))
                    if decl_sig[:min_len] == canon_sig[:min_len]:
                        need_fi = False
                if need_fi:
                    shim = _build_shim(sym, orig_ret, decl_params, canon_sig, is_cpp,
                                       text[m.start():m.end()], next_line, orig_esc, cast)
                    shim_name = f'_fe10_w64_{sym}_{decl_sig}'
                    edits.append((m.start(), m.end(), shim, sym, shim_name))
                    continue

        # Case 2: Same F/I order, narrow-caller -> wide-callee integer parameter mismatch
        if sym in canonical_w:
            decl_params_w, d_var = _classify_param_list_widths(clean_args)
            canon_params_w, c_var = canonical_w[sym]
            if decl_params_w and d_var == c_var and len(decl_params_w) == len(canon_params_w):
                if [k for _, k, _ in decl_params_w] == [k for k, _ in canon_params_w]:
                    # from the 5th argument on (stack slots), a 4-byte int store leaves the upper half of an
                    # 8-byte callee slot (pointer, long long) as it was: fn_800FDDE8 declared fn_80102928's
                    # `void* parent` as int and the parent arrived as 0xC2808F5C00000000 (a float left there)
                    widen_slots = {
                        idx for idx, ((_, dk, dw), (ck, cw)) in enumerate(zip(decl_params_w, canon_params_w))
                        if dk == 'I' and ck == 'I' and dw < cw and (dw < 4 or idx >= 4)
                    }
                    if widen_slots:
                        shim, shim_name = _build_widen_shim(
                            sym, orig_ret, decl_params_w, widen_slots, d_var, is_cpp,
                            text[m.start():m.end()], next_line, orig_esc, cast,
                        )
                        edits.append((m.start(), m.end(), shim, sym, shim_name))
                        continue

        # Case 3: the callee returns a narrower integer than this declaration says
        if cast:
            shim, shim_name = _build_ret_shim(sym, cast, text[m.start():m.end()], next_line, orig_esc)
            edits.append((m.start(), m.end(), shim, sym, shim_name))

    if not edits:
        return text, 0

    out = []
    pos = 0
    for s, e, rep, _, _ in edits:
        out.append(text[pos:s])
        out.append(rep)
        pos = e
    out.append(text[pos:])
    merged = ''.join(out)
    # If the original file also defines a self-wrapping `#define fn_80XXXXXX(...) ... fn_80XXXXXX(...)`,
    # redirect its RHS call to the shim and drop our conflicting `#define fn_80XXXXXX(...)`
    for _, _, _, sym, shim_name in edits:
        macro_re = re.compile(
            r'(?m)^([ \t]*#[ \t]*define[ \t]+' + re.escape(sym) + r'\s*\([^)]*\)\s*)(.*)$'
        )
        if any(True for _ in macro_re.finditer(text)):
            def _fix_macro(mm):
                lhs, rhs = mm.group(1), mm.group(2)
                if shim_name in rhs or f'({sym})(' in rhs:
                    return mm.group(0)
                rhs2 = re.sub(r'\b' + re.escape(sym) + r'\s*\(', shim_name + '(', rhs)
                return lhs + rhs2
            merged = macro_re.sub(_fix_macro, merged)
            merged = merged.replace(f'#undef {sym}\n#define {sym}(...) {shim_name}(__VA_ARGS__)\n', '')
            merged = merged.replace(f'#define {sym}(...) {shim_name}(__VA_ARGS__)\n', '')
    # Prepend #line 1 so debug info points to the real source file
    result = f'#line 1 "{orig_esc}"\n' + merged
    return result, len(edits)


def apply_win64_abi(root, ok_files, out_dir, cxx_c_set):
    """Generate shadowed files under `<out_dir>/win64_abi/` for mismatched F+I and narrow->wide decls.

    Returns:
      shadow_map: dict of rel -> absolute shadowed path (forward slashes) for any .c/.cpp
                  that needs to be compiled from the shadow tree.
      inc_dirs:   dict of rel -> list of extra -I directories (original source dir)
                  for shadowed files so relative #includes of sibling headers still work.
      stats:      (n_hdrs, n_srcs, n_edits)
    """
    canonical, canonical_w, canonical_r, defined_in = collect_canonical(root, ok_files)
    abi_root = os.path.join(out_dir, 'win64_abi')

    # Step 1: Scan and shadow any headers under src/game/ that have mismatched declarations
    shadowed_hdr_dirs = set()
    n_hdrs = 0
    n_edits = 0
    game_dir = os.path.join(root, 'src', 'game')
    for dirpath, _, filenames in os.walk(game_dir):
        for fn in filenames:
            if not fn.endswith(('.h', '.hpp')):
                continue
            full = os.path.join(dirpath, fn)
            rel = os.path.relpath(full, root).replace('\\', '/')
            text = names.addresses(open(full, encoding='utf-8', errors='ignore').read())
            new_text, cnt = rewrite_text(text, rel, canonical, canonical_w, canonical_r, set(), is_cpp=True)
            if cnt > 0:
                dst = os.path.join(abi_root, rel)
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                # Make extern "C" safe for C files too
                new_text = new_text.replace('extern "C" ', 'FE10_EXT_C ')
                old = None
                if os.path.exists(dst):
                    try:
                        old = open(dst, encoding='utf-8').read()
                    except OSError:
                        pass
                if old != new_text:
                    with open(dst, 'w', encoding='utf-8') as f:
                        f.write(new_text)
                shadowed_hdr_dirs.add(os.path.dirname(rel))
                n_hdrs += 1
                n_edits += cnt

    # Step 2: Scan all selected .c/.cpp files
    shadow_map = {}
    inc_dirs = {}
    n_srcs = 0
    for rel in ok_files:
        full = os.path.join(root, rel)
        text = names.addresses(open(full, encoding='utf-8', errors='ignore').read())
        is_cpp = rel.endswith('.cpp') or (rel in cxx_c_set)
        def_syms = {s for s, files in defined_in.items() if rel in files}
        new_text, cnt = rewrite_text(text, rel, canonical, canonical_w, canonical_r, def_syms, is_cpp=is_cpp)
        rel_dir = os.path.dirname(rel)
        need_copy_for_hdr = (rel_dir in shadowed_hdr_dirs)
        if cnt > 0 or need_copy_for_hdr:
            dst = os.path.join(abi_root, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            content = new_text if cnt > 0 else f'#line 1 "{rel}"\n{text}'
            # Only write if changed (preserves Ninja mtime caching!)
            old = None
            if os.path.exists(dst):
                try:
                    old = open(dst, encoding='utf-8').read()
                except OSError:
                    pass
            if old != content:
                with open(dst, 'w', encoding='utf-8') as f:
                    f.write(content)
            shadow_map[rel] = dst.replace('\\', '/')
            inc_dirs[rel] = [os.path.join(root, rel_dir).replace('\\', '/')]
            if cnt > 0:
                n_srcs += 1
                n_edits += cnt

    return shadow_map, inc_dirs, (n_hdrs, n_srcs, n_edits)


if __name__ == '__main__':
    import glob
    root = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
    files = sorted(
        os.path.relpath(p, root).replace('\\', '/')
        for p in glob.glob(os.path.join(root, 'src/game/**/*.c*'), recursive=True)
        if p.endswith(('.c', '.cpp'))
    )
    canon, canon_w, canon_r, def_in = collect_canonical(root, files)
    print(f'Canonical mixed F+I functions: {len(canon)}, total width-tracked: {len(canon_w)}')
    hits = {}
    for rel in files:
        txt = names.addresses(open(os.path.join(root, rel), encoding='utf-8', errors='ignore').read())
        ds = {s for s, fs in def_in.items() if rel in fs}
        _, cnt = rewrite_text(txt, rel, canon, canon_w, canon_r, ds, rel.endswith('.cpp'))
        if cnt:
            hits[rel] = cnt
    print(f'Files needing Win64 ABI shims: {len(hits)}, total decls: {sum(hits.values())}')
