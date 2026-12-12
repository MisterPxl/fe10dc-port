# Wii -> Mac bug patterns: systematic sweep

The native port runs MWCC-era game code (PPC32, big-endian, ILP32, EABI) as arm64 code
(little-endian, LP64, AAPCS64). Most crashes of P3/P4 were instances of a handful of
patterns. This page lists the patterns, the tool that finds each one across the whole game,
and the state after the sweep of 2026-11-16 (branch `port-patterns`, merged into `port-plan`
in small chunks: 84961f81, 2aa44c16, dc3004ec, 992a4814 and later).

Everything is fixed under `#if TARGET_PC`; `tools/port/ppcheck.py` proves the MWCC input is
unchanged (identical token streams), so main.dol stays byte-identical.

## Run the sweep

    tools/port/host_build.sh --aurora build/aurora    # compile_commands.json + hostgen/selection.tsv
    tools/port/sweep.sh                               # every scan, dry run, ~2.5 min

All scans only look at files and functions the host link actually selects
(`build/port-gfx/hostgen/selection.tsv`), so dead drafts do not drown the list. Each tool has
`--write`; run one at a time, then `host_build.sh`, `ppcheck.py`, and a test run (below).

## The key fact

`fe10_win` is 4 GB aligned, so the low 32 bits of a window pointer **are** its Wii address
(`(u32)p == fe10_c32(p)` for every game object). Consequences:

* an `s32` that holds a pointer (m2c's typing, a truncated host pointer, a VM argument) is
  recoverable at the use: `fe10_p32(v)` / `fe10_i2p(v)` give the window pointer back;
* do **not** retype such a parameter to a pointer: callers that pass the value as an integer
  then hand over a raw zero-extended Wii address (the port thread's 7a386c41 form, keep `s32`
  and map at the call, is the robust one);
* `fe10_c32` accepts raw (zero- or sign-extended) Wii addresses and small integers, including
  `-1` style sentinels, so stores into slots are forgiving; loads through a raw address are
  not (the host's 4 GB page zero faults on every one).

## Patterns, tools, state

| # | pattern | how it breaks | tool | state |
|---|---|---|---|---|
| 1 | struct with pointer members in host layout while other files (m2c drafts, Wii-layout copies, data files) use Wii offsets | fields read 4/8/12 bytes off | `layoutdiff.py` (clang record layouts, powerpc-eabi without TARGET_PC vs host); `MIXED` = same Wii layout kept elsewhere | 42 -> 3 mixed (C/wip only); rQ AI `Proc` (function-pointer slots were 8 bytes in all 63 AI files), rQ `Unit`, rE event structs (12 C files moved to C++, `cxxfix.py`) |
| 2 | raw slot read `*(T**)(p + off)` | reads 8 bytes: slot + next field | `cptr.py --wide` (also macros and multi-line conditions; `&&` was mistaken for `&`) | 50 fixed, 0 left |
| 3 | Wii address in an int cast to a pointer `(T*)u32field` | raw address -> fault | clang `-Wint-to-pointer-cast` in `build.log`, filtered to selected functions | 45 fixed by hand (battle HP windows `BUnit.xf4`, unit command windows `lbl_803CA870[0]`, process script ops, chapter names) |
| 4 | C files: `s32` value handed to a pointer parameter (implicit, `-Wno-int-conversion` hid it) | sign-extended 0xFFFFFFFF8xxxxxxx -> fault | `argptr.py --values` (compiles with `-Wint-conversion`, wraps the argument in `fe10_i2p`) | 105 fixed; found the battle-end crash in fn_800AE774 before the game reached it |
| 5 | Wii-layout wrapper (`ptr32`, `bptr32`, `be32`) passed through `...` | libc `sprintf` reads an 8-byte pointer: offset + garbage | `varscan.py` (`-DFE10_VARARG_SCAN` gives the wrappers a destructor, clang rejects them in varargs) | 39 fixed (battle model / animation file names: the battle model now shows) |
| 6 | small struct by value vs by address (EABI passes structs by reference; AAPCS64 in registers) | callee reads pointer bits as a colour / dereferences a colour | `byvalfix.py`, `sretfix.py`, sigcheck `struct-byval`; Aurora's GX colour setters take `GXColor` **by value** | GXSetCopyClear/TevColor/TevKColor callers that passed `&c` fixed, `host_decls.h` corrected; text label `fn_801CDD5C` fixed (crash in 1-2) |
| 7 | function declared with different types across files | truncated returns, int vs pointer args | `sigcheck.py` (+ `sigfix.py`) | many `ptr-int` rows are designed adapters (`ptr32` by value lands in `fe10_c32_slow`), low signal; use the targeted scans above first |
| 8 | MWCC vptr layout (vptr after data, or at 0 with 4 bytes) | data members 4 bytes off | `vptr_census.py`, `vconv.py`, layoutdiff kind `poly` | clang-layout (vptr-at-0) families are self-consistent as long as only clang code touches them; 232 `poly` rows left, convert per family when an m2c draft or a Wii-layout copy reads the same object |
| 9 | big-endian file data read natively | values byte-swapped | per format (`be32`/`bptr32` views, `fe10_ld32`) | no generic scan; the chapter record name (`fn_8006074C`) users were fixed |
| 10 | 64-bit field that other code reads as two u32 words (unit flags +0x108, item flags +0x38): native `u64` puts the low word first, the Wii and every `*(u32*)(p + 0x10C)` reader expect high word first | flags set by one file are invisible to the next (units never "done", map unit info window and battle sides wrong, item bits read from the wrong word) | clang `-E` of every selected file + `-fdump-record-layouts`: `u64`/`s64` fields and `*(u64*)` casts, then check for 32-bit views of the same offsets | fields and casts -> `fe10_wii_u64` (C++ only); timers (`OSTime`, GameData +0xA0/+0xA8, sound/THP times) are native everywhere and stay `s64`. Also: game code that byte-swaps little-endian disc data itself (gmap `linedefine%d.bin` doubles) must skip the swap on the host |
| 11 | stack object built as a smaller struct than the callback that receives it reads (visitor `F3`: 3 pointers, callback's `FF`: 3 pointers + `s8 x, y`) | Wii: the tail write lands in frame padding; host: it overwrites the caller's return address (Win64: return into mid-instruction, `EXCEPTION_ILLEGAL_INSTRUCTION`) | none; found with a hardware write watchpoint (WINDOWS.md, "Playing forward with the bot") | `F3`/`F3b` in rQ fixed; other visitor families not swept |
| 12 | integer division by a value that can be 0 | PPC `divw`/`divwu` by 0 give a result (0 for a non-negative dividend), x86 `div` raises `EXCEPTION_INT_DIVIDE_BY_ZERO` (arm64 `sdiv`/`udiv` return 0, so macOS does not see it) | none (candidate: clang `-fsanitize=integer-divide-by-zero` in a debug run) | trail colour loop (`x2`, rA) fixed; on Windows `vehHandler` gives the PPC result and logs the site |
| 13 | float and integer parameters declared in another order than the definition | Wii and arm64 number the two register files separately; Win64 shares the slots, so the arguments land in the wrong places | `win64_abi.py` (shims made at build time, definitions made by macros included) | 672 sources shadowed (with the int-width shims); a caller without any float or without any integer in its declaration is not compared |
| 14 | m2c draft passes a scalar local (`M2C_UNK sp8; f(&sp8, ...)`) where the callee fills a struct or returns one by value | Wii: the frame has room for the real size; host: the caller's saved registers are overwritten, arm64: wrong arguments | `-DFE10_STACK_CHECK=ON` (Windows, run time) | linked `auto/` files read once by hand: 2 fixed (`fn_801024F4`, `fn_800231E4`) |
| 15 | function pointer type with a narrower integer argument than the function behind it | Win64 leaves the upper bits undefined (-1 as `short` reads as 65535); arm64 macOS extends in the caller | none | `fe10_ctordtor` fixed; the other callback types with narrow arguments (5) not checked |

## Testing a sweep chunk

* `tools/port/ppcheck.py` must say identical for every edited unit (and no WARN-CHUNKS: keep
  `{`/`}` outside hunks, put `FE10_PROTO` on new declarations in `.c` files).
* Fast run with the HD pack (own NAND / user dir), e.g. the port thread's `pressC.txt` to frame
  30000 (`FE10_FAST=1 FE10_OFFSCREEN=1`, ~1 min), screenshots every 600 frames compared with a
  build of the unmodified base (a detached worktree of `origin/port-plan`). Frames 8400/9600
  (intro camera) and 4200-7200 (menu emblem) vary between runs of the same binary; everything
  else must match. `gpu_duty.txt` 0 during the run, 1 after.

## Left for later

* layoutdiff: 600 differing layouts, mostly vptr-at-0 families (`poly`, rI windows, rC2 menu
  commands, rM/rQ filters) and file-local structs that never meet a Wii-layout view.
* `-Wint-to-pointer-cast` sites not fixed were reviewed as small integers passed in pointer
  parameters or operand-order casts; re-check new ones after each merge (`sweep.sh`).
* Integers passed for `%s` in C files (format strings live in data, so `-Wformat` cannot see
  them).
