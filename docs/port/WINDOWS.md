# Windows x64 Native Port (`win64`)

Status: **builds, runs, and passes differential gameplay verification on Windows x64** (LLVM-MinGW Clang + LLD, Aurora D3D12, Zydis v4.1.0 VEH, WASAPI 32 kHz).

Verified on `win64`:
- **Build**: 3,425 objects compiled (`2,652/2,652` exact), 9,186 game functions linked, 0 link errors.
- **Automated playthrough**: 8,000-frame offscreen D3D12 + WASAPI 32 kHz run from boot through Title Screen, Main Menu, Tellius intro, and Part 1 Prologue 3D battlefield.
- **Gameplay parity**: `0 / 3,718` differences against Unicorn PPC (`ppcdiff`) after Win64 ABI fixes (`win64_abi.py` + explicit `r3`/`x0` pass-through fixes).

---

## 1. Requirements

- Windows 10/11 x64
- [LLVM-MinGW](https://github.com/mstorsjo/llvm-mingw) (UCRT x86_64 — provides `clang`, `clang++`, `lld`, `llvm-objcopy`, `llvm-nm`, `libc++.dll`, `libunwind.dll`)
- CMake (3.20+), Ninja, Python 3, Git
- `dtk.exe` ([decomp-toolkit](https://github.com/encounter/decomp-toolkit)) — needed to split `main.dol` and optionally extract disc images
- Your own US Rev 1 copy of *Fire Emblem: Radiant Dawn* (`RFEE01`, `main.dol` SHA-1 `d1b8deabfec5a96bf38945665ffe203867612c1c`)

---

## 2. Building

```powershell
.\tools\windows\build.ps1 -Disc C:\path\to\RFEE01 -LlvmBin C:\llvm-mingw\bin
```

`tools/windows/build.ps1` runs each step (skipping already-completed ones):
1. Links/extracts the disc into `orig\RFEE01` and verifies `sys\main.dol` SHA-1.
2. Splits `main.dol` with `dtk` into `build\RFEE01\asm`.
3. Clones Aurora at pinned commit `f77492f7` into `deps\aurora` and applies `port\aurora-patches\*.patch` (including `0007-mingw-compat.patch`).
4. Runs `tools\port\host_sources.py` to generate `build\port-host\sources.cmake` and shadowed Win64 ABI headers/sources (`tools\port\win64_abi.py`).
5. Configures and builds `build\port-gfx\fe10_host.exe` with LLVM-MinGW + Ninja.
6. Copies runtime DLLs (`webgpu_dawn.dll`, `dxcompiler.dll`, `dxil.dll`, `SDL3.dll`, `libpng16.dll`, `libzlib.dll`, `libc++.dll`, `libunwind.dll`) alongside `fe10_host.exe`.

Run directly:
```powershell
.\build\port-gfx\fe10_host.exe orig\RFEE01\files
```

---

## 3. Architecture & Differences vs. macOS ARM64

### 3.1 Toolchain & C++ ABI (LLVM-MinGW)
`fe10dc-port` relies on Clang flags (`-fms-extensions -fms-compatibility -fno-strict-aliasing -fwrapv`) and the **Itanium C++ ABI** (mangling `_Z...`, Itanium vtable layouts, Itanium PTMF `{fn, 2*delta}`). Compiling with **LLVM-MinGW (`x86_64-w64-mingw32`, UCRT)** preserves the exact same C++ ABI as macOS while producing native Windows PE/COFF x64 binaries.

Key cross-platform source adjustments:
- `FE10_ASM_SYM()` replaces hardcoded Mach-O leading-`_` asm labels (Win64 COFF C symbols have no leading underscore).
- LLP64 (`sizeof(long) == 4` on Windows vs. `8` on macOS): `operator new` declarations in `src/game/` use `__SIZE_TYPE__` instead of `unsigned long`.

### 3.2 Memory Model (`FE10_WIN_BASE = 0`, Fixed Image Base `0x40000000`)
Unlike macOS ARM64 (where `__PAGEZERO` occupies the low 4 GB and forces `FE10_WIN_BASE = 0x500000000000`), Windows x64 allows mapping addresses directly below 4 GB:
- **`FE10_WIN_BASE = 0ull`** (`port/include/fe10/host.h`), so every 32-bit Wii address is literally its host virtual address.
- **`fe10_host.exe` is linked at fixed image base `0x40000000`** (inside the unused gap between `HOSTMEM_HI = 0x30000000` and `MEM1_LO = 0x80000000`):
  - Every Wii region sits well within x86-64's ±2 GB `REL32` range from `.text`.
  - PE/COFF `IMAGE_SYM_ABSOLUTE` symbols (`uint32_t` value) hold the exact 32-bit Wii addresses directly with zero linker workarounds.
  - All C globals/statics in the `.exe` are already below 4 GB — no `mach_vm_remap` data alias is required.
- At startup (`port/rvl-extra/os_min.cpp`), regions are mapped via `VirtualAlloc` and `CreateFileMappingA` + `MapViewOfFileEx`:
  - `HOSTMEM` (`0x10000000–0x30000000`)
  - `MEM1` (`0x80000000`) + uncached mirror `MEM1_UC` (`0xC0000000`) backed by the same mapping
  - `WIDE` (`0x84000000–0x88000000`)
  - `MEM2` (`0x90000000`) + uncached mirror `MEM2_UC` (`0xD0000000`) + 64 MB MEM2 cache extension
- `fe10_text_lo` / `fe10_text_hi` are discovered from the PE `.text` section header at init for `fe10_c32()` / `fe10_fn2wii()` code-pointer handle translation.

### 3.3 PE/COFF Link Preparation (`host_link.py` & `gen_data.py`)
- **`tools/port/host_link.py`**:
  - Parses COFF x86-64 object symbol tables directly (no Mach-O dependency).
  - Resolves duplicate strong definitions across `exact`/`equiv`/`wip` objects by weakening non-winning symbols.
  - Renames game C++ static initializer sections (`.CRT$XCU*` / `.ctors*`) into `.fe10init` bracketed by start/end markers so `host_main.cpp` executes them inside `boot()` after `fe10_host_init()`.
- **`tools/port/gen_data.py`**:
  - Emits COFF `IMAGE_SYM_ABSOLUTE` labels for `lbl_*` and SDK MMIO globals.
  - Emits x86-64 `jmp` forwarder thunks and Win64 `vptmf` thunks.
  - Filters MinGW / Win32 / UCRT system symbols so they are not turned into abort stubs.

### 3.4 Win64 ABI Compatibility (`tools/port/win64_abi.py`)
Windows x64 has three ABI differences from PowerPC EABI and ARM64 AAPCS64 that break cross-TU mismatched declarations in decompiled code:

1. **Positional float/int argument slots**:
   - PPC (`r3..r10` / `f1..f8`) and ARM64 (`x0..x7` / `v0..v7`) pass integers and floats in separate register files, so a caller declaring `(f32, f32, f32, f32*)` calling a callee defined as `(Mtx, f32, f32, f32)` works silently on Wii and macOS.
   - Win64 shares 4 positional slots (`rcx/xmm0`, `rdx/xmm1`, `r8/xmm2`, `r9/xmm3`, then stack).
   - `tools/port/win64_abi.py` scans all active `TARGET_PC=1` declarations against canonical definitions (game + forwarded SDK) and emits shadowed copies under `build/port-host/win64_abi/` with zero-overhead `static inline` reordering wrappers and `#line` directives — **without modifying upstream `src/game/` files**.
2. **Narrow-to-wide integer parameter mismatches**:
   - On x86-64, a caller declaring `u8`/`u16` may leave garbage in the upper bits of a 32/64-bit register when the callee expects `int`/`u16`/`u32` (e.g., `fn_8002A780`, `fn_80115DEC`).
   - `win64_abi.py` automatically shims these via `FE10_ASM_SYM` aliases widening arguments to `uintptr_t`, prepended via `FE10_WIN64_ABI_INC`.
   - From the 5th argument on (stack slots) a 4-byte `int` store also leaves the upper half of an 8-byte callee
     slot (pointer, `long long`) as it was. Those slots are widened too, zero-extended (a Wii address in an
     `int` must not become `0xFFFFFFFF8xxxxxxx`). Found when `fn_800FDDE8` called `fn_80102928(..., int)`
     whose 5th parameter is `void* parent`: the parent arrived as `0xC2808F5C00000000` (2026-12-12, 22 files).
   - Calls through a function pointer are not covered by the tool: a callback type must have the width of
     the functions behind it (`fe10_ctordtor`, `os_min.cpp`: `short` flag, `s32` in the destructors).
   - **Not covered yet, the same problem for return values**: a function defined with a narrow return
     (`u8`, `s8`, `u16`) and declared `int` elsewhere. Clang's arm64 macOS callee extends the result, its
     Win64 callee does not. Static count on 2026-12-12: 360 declarations of 124 functions; the machine code
     of 42 of them can leave other bits above the narrow part (a linear scan, not checked one by one).
3. **Return-to-arg0 implicit pass-through (`r3`/`x0` vs. `rax`/`rcx`)**:
   - On PPC (`r3`) and ARM64 (`x0`), the return register is the same register as argument 0; a few decompiled calls omitted arguments expecting the prior return value to still sit in `r3`/`x0`.
   - On x86-64, return is `rax` while arg0 is `rcx`, so those sites pass arguments explicitly under `#if TARGET_PC` (e.g., `fn_80053A80 -> fn_800679EC(u)`, `fn_80062454 -> fn_80138FF8(fn_8013B9A8())`, `fn_8004CF18`/`fn_8004D0AC -> fn_8006A144(a, b, c)`).
4. **Variadic text formatting (`fn_800CB278` / `3A8` / `520`)**:
   - Fixed with explicit Win64 variadic shims so text rendering receives arguments cleanly.

### 3.5 Fault Emulation (`port/rvl-extra/os_min.cpp`, Zydis v4.1.0 VEH)
Replaces the macOS ARM64 `SIGSEGV`/`SIGBUS` decoder with a Windows Vectored Exception Handler (`AddVectoredExceptionHandler`) backed by **Zydis v4.1.0**:
- Sign-extended Wii pointers (`0xFFFFFFFF8xxxxxxx`)
- Null-page reads (`0x4..0xFFFF`, e.g., non-laguz job records, Hammerne `NULL+8`)
- Unported GX write-gather pipe writes (`0xCC008000`) & hardware register reads (`0xCC00xxxx`)
- Misaligned SSE instructions (`movaps`/`movapd`/`movdqa` `#GP` faults on Wii-aligned structs)

### 3.6 Threads, Window Stacks & Preemption (`port/rvl-extra/os_rvl.cpp`)
- Synchronization uses Win32 `SRWLOCK` and `CONDITION_VARIABLE` + `QueryPerformanceCounter`.
- Because `CreateThread` does not accept a custom stack address, each OS thread allocates its stack inside `FE10_HOSTMEM` and pivots onto it via a trampoline that swaps `RSP` and updates the Win32 TEB `StackBase`/`StackLimit` bounds (keeping VEH/SEH/`__chkstk` valid).
- Implements deadlock-free Win32 watchdog preemption alongside cooperative OS/VI polling.

### 3.7 Audio, Graphics & Platform Services
- **Graphics**: Aurora D3D12 (Dawn) + SDL3 (`port/aurora-patches/0007-mingw-compat.patch`).
- **Audio**: Native **WASAPI** 32 kHz float32 output (`port/rvl-extra/snd_output.cpp`, with `waveOut` fallback) and `MapViewOfFile` BRSAR streaming (`snd_archive.cpp`).
- **OS/UX**: Win32 file/dialog APIs, `bcrypt.dll` for SHA-1 (`gamesetup.cpp`) and AES-128-CBC (`savetransfer.cpp`), and Win32 ports across `dvd_rvl.cpp`, `nand_host.cpp`, `settings.cpp`, `cloud.cpp`, `crashreport.cpp`, `mods.cpp`, `mouse.cpp`, `touch.cpp`, and `texpack.cpp`.

---

## 4. Verification & Debugging

### Fast offscreen smoke test
```powershell
$env:FE10_FAST = "1"
$env:FE10_OFFSCREEN = "1"
$env:FE10_RENDER_EVERY = "8"
$env:FE10_QUIT_FRAME = "8000"
.\build\port-gfx\fe10_host.exe orig\RFEE01\files
```

### Differential gameplay checks (`oracle.py` & `ppcdiff.py`)
- Compare state dumps produced by `FE10_BOT` / `FE10_STATEDUMP_AT` against Dolphin RAM dumps with `tools\port\oracle\oracle.py compare`.
- Run battle/level-up differential tests against Unicorn PPC (`tools\port\verify\ppcdiff.py`) to catch any remaining Win64 ABI mismatches.

Example (needs `pip install unicorn`; `tutno 1` declines the tutorials, `ready` plays the
intro and the opening scenes until the map cursor answers):
```powershell
@"
tutno 1
wait 3000
ready 30000
vtest out\p1 200
btest out\p1b 20 20
tabledump out\tables.txt
quit
"@ | Set-Content -Encoding ascii prologue.bot
New-Item -ItemType Directory -Force out | Out-Null
$env:FE10_BOT = "prologue.bot"; $env:FE10_FAST = "1"; $env:FE10_OFFSCREEN = "1"
.\build\port-gfx\fe10_host.exe orig\RFEE01\files
python tools\port\verify\ppcdiff.py out\p1
python tools\port\verify\ppcdiff.py out\p1b
$env:PYTHONIOENCODING = "utf-8"; python tools\port\verify\tables.py orig\RFEE01\files\FE10Data.cms out\tables.txt
```

Results on `win64` after the merge of upstream `0ea8472` (2026-12-11, Part 1 Prologue map, 4
player and 11 enemy units):

| Check | Calls | Differences |
|---|---|---|
| `vtest`: roll / get / lv / bexp / auto | 10,352 / 975 / 3,000 / 3,000 / 3,000 | 0 |
| `btest`: setup / sim / full (40 pairs) | 40 / 400 / 400 | 0 |
| `tabledump` vs. `FE10Data.cms` | 31,701 fields | 0 |

The first run showed 12 table differences: the Japanese names of the laguz classes
(`JID_BEASTTRIBE_*`, `JID_BIRDTRIBE_*`, `JID_DRAGONTRIBE_*`) contain a space, and `str()` in
`port/rvl-extra/verify_tables.cpp` rejected strings with a space (the dump is space-separated).
The dump now writes spaces as `%20` (and `%` as `%25`) and `tables.py` decodes them: 0
differences (Windows, Prologue map, 2026-12-11). A limit of the dump, not of the port.
The harness was checked by changing one level-up
result by hand: `ppcdiff` reported it.

#### Playing forward with the bot (2026-12-11)

`tools/port/bot/chapter.py` after `tutno 1`, with the `FE10_AUTOPRESS` of the example above and the
Dolphin save as `FE10_NAND_TEMPLATE`.

**Which map it is:** these presses choose Start Chapter and file 1, "Prologue [Clear]", in Hard mode
(checked with screenshots). The run is therefore chapter **1-1** (`C0102`, chapter id 2), not a new
game and not the Prologue, here and in the results above; notes of 2026-12-11 that say "Prologue"
mean this map. Hard mode has no Battle Save entry in the map menu.

- `bot.cpp` read its numeric arguments with `strtol` into `long`, 32 bits on Windows (LLP64):
  person addresses such as `0x80908440` became `2147483647`, so `need PERSON` never matched and
  the script skipped every chapter. The command arguments are now `long long` (`strtoll`).
- `chapter.py --need` defaults to `0x80908440` (Micaiah's person record in the macOS runs it was
  written from); this save on Windows has her at `0x808f4b40` (bot `dump`, unit 9 of 1-1). Not checked whether the default came from a different start (chapter save) or the
  address differs between the platforms.
- **Fixed: return address overwritten by a visitor's tile coordinates** (Prologue, turn 1, enemy
  phase, bot frame 18854; deterministic with `FE10_FAST` on and off and preemption on and off).
  `EXCEPTION_ILLEGAL_INSTRUCTION` at `0x40160A0C`, the last byte of `call fn_8007E164` in
  `fn_80074718`. That function was not on the stack and the registers did not fit a return from
  `fn_8007E164`: a function had returned to an address whose two low bytes had been replaced.
  A hardware write watchpoint on the slot (DR0/DR7 set from a temporary VEH hook, armed by a
  `RaiseException` from game code on the crashing thread) showed `fn_8016CF78` storing tile
  coordinates into its low bytes: `fn_8016CB18` builds an `F3` visitor (vtable, unit, filter:
  3 pointers) on its stack and walks the map with it; the visitor callbacks of `lbl_80387790` /
  `lbl_803877C0` (`fn_8016CF78`, `fn_8017293C`) take the object as an `FF`, which has `s8 x, y`
  after the 3 pointers, and write them. On the Wii (12-byte object) the 2 bytes land in stack
  padding; on Win64 (24-byte object) they landed on `fn_8016CB18`'s return address, which then
  returned to `0x4016yyxx` (`yy`,`xx` = the last tile visited). `F3` (`fn_8016D070.cpp`) and `F3b`
  (`fn_8016CDEC.cpp`) now have the two bytes under `TARGET_PC`. Neither the preemption hijack
  (a ring buffer of hijacks showed none near the slot) nor the VEH emulation was involved. Why
  macOS did not crash was not checked (arm64 frame layout: probably padding after the object).
- **Fixed: integer division by zero** (1-1, turn 3, enemy phase, frame 95105, and at the end of 1-1):
  `fn_80009454` (GActor_CreateTrail) sets the trail list's `x2` to 0 and then runs the inlined
  trail-colour update, which divides by `x2`. PPC `divw` by 0 gives 0 for a non-negative dividend
  (no exception; Dolphin does the same), arm64 gives 0 too; x86 `div` raises
  `EXCEPTION_INT_DIVIDE_BY_ZERO`, so only Windows (and a future Linux x64) crashed. The
  three compiled copies of the loop (`equiv/fn_80009454.c`, `equiv/fn_80009A2C.c`,
  `fn_80006CF8.c` `fn_8000987C`) use 0 when `x2` is 0 under `TARGET_PC`. Other divisions with a
  possibly zero divisor were not swept; the same pattern may exist elsewhere.
- Debugging method that worked for a corrupted return address: a hardware write watchpoint set
  through the `CONTEXT` a VEH returns (`ContextFlags |= CONTEXT_DEBUG_REGISTERS`, `Dr0` = the
  slot, `Dr7` = write, 8 bytes), each `EXCEPTION_SINGLE_STEP` logged with `Rip` and the new value.
  Debug registers are per thread: arm them from code that runs on the crashing thread.
  `vehHandler` (`os_min.cpp`) now also gives `div` / `idiv` by 0 in the executable the PPC result
  (quotient 0, or -1 for a negative signed dividend; remainder = dividend) and logs each site once:
  `fe10: integer division by 0 at ...`. Checked by removing the source guard: the run logged the
  site and went on past the former crash.
- **Build trap, fixed:** Windows compiles generated copies of about 670 game sources
  (`build/port-host/win64_abi/`). Only `host_sources.py` refreshes them, so `ninja fe10_host` alone
  silently ignored edits under `src/game`: the three division guards above were never in a binary
  before this was found. `port/CMakeLists.txt` now has a rule for `sources.cmake`, and ninja reruns
  the generator when a game source or the generator changes (about 12 s; nothing when unchanged).
- **Not a bug: "back to turn 1".** `turn 16` then `turn 1` in the phase log is file 1 being loaded
  again after a game over (its header says turn 16). 1-1 is lost when a main character dies or when
  turn 10 ends (`C0102`: `event[turn 10, 10, 1]` sets `gf_gameover`), and won when Micaiah takes
  Escape at 10,5 or 11,5. The bot lost because `pick End` waited through the enemy phase when the
  turn had already ended by itself, and then ended the next player turn too, without healing.
  Fixed in `bot.cpp`; `goto` accepts Arrive / Escape and a chapter id, and the phase log prints the
  chapter id.
- **Fixed: crash in 1-2** (turn 2, enemy phase, frame 89917, read of `0xFF000000` in `fn_800CB69C`,
  called through `fn_800CC8AC` from `fn_801CDD5C`, which draws a text label). Three causes at this call:
  1. two colours declared by value where the definition takes their address (PATTERNS.md no. 6);
  2. integers declared before floats where the definition has the floats first. `win64_abi.py` should
     have handled it, but it only saw definitions written out in the source, not those made by a macro
     (`WRAP(fn_800CC8AC, 2)`). It now expands such macros, and also compares with float-only or
     int-only definitions.
  3. the generated shim passed a `const C4&` argument as the 4 bytes of the colour instead of its
     address. Also fixes `fn_801BE154` (filled rectangle, 5 linked callers), not seen crashing yet.
- The second cause above affected 42 more declarations, all silently wrong on Windows only: sound play and
  fade functions (`fn_80250D64`, `fn_80250E38`, `fn_80251838`, `fn_80253EE4`, `fn_802549C4`; name,
  channel, volume and time in the wrong registers) and `fn_80006D00`. Not checked by ear.
- `sigcheck.py` now runs on Windows (same `-fgnuc-version` flag as `host_sources.py`). Its remaining
  `struct-byval` parameter rows in linked files were read: no other harmful one found.
- `vtest` / `btest` on 1-1 after all this: roll / get / lv / bexp / auto 10,352 / 975 / 3,000 / 3,000 /
  3,000 calls, setup / sim / full 40 / 400 / 400, 0 differences; `ppcheck` identical.
- **Result:** the bot run wins 1-1 (Escape), passes 1-2 (the test shortcut `--winafter 5` sets
  `gf_complete` on turn 5: the bot did not win it by itself) and plays 1-3 (`C0104`, chapter id 4)
  without a crash up to turn 3 (frame 167982). Weakened enemies and healed units: a crash test, not a
  proof of balance or of correct events.
- Command for 1-1 (won on turn 4) and the next maps:
  `chapter.py --chapters 5 --turns 12 --winafter 5 --need 0x808f4b40 --goto "9 10 5 0x808f4b40 0 2"`.

#### Playing forward past 1-3 (2026-12-12)

- **Bot fixes** (`bot.cpp`, `chapter.py`), each found by a run that stalled, not crashed:
  - `need`: an OK that lands as the map becomes playable selects the unit under the cursor; its menu
    hides the unit from `need`, which then pressed OK forever (item lists). A unit menu (`Wait`) in the
    player phase now means the map is playable: the bot backs out and presses no more OK.
  - `tutno` answered No to every Yes/No menu, also "Is it OK to save?" after the base, which the game
    asks again at once. The 4th Yes/No prompt in a row, each within 5000 frames, now gets Yes.
  - `chapter.py --need-later 0`: Micaiah is not deployed in every Part I map; from the 2nd chapter on
    `need` accepts any deployed player unit.
  - Two bot runs at the same time do not play the same game (the start of 1-1 diverged), and even one
    run alone is not frame-exact from one run to the next.
  - `chapter.py --base` does not leave the Ch.4 base (the next-chapter prompt ends in the Items menu);
    starting with `untilmenu 0 300 1 End` and the `SAVE_END` tail (Save, then End) works.
- **Fixed: crash in chapter id 7**, frame 160887, enemy phase: `fn_80081050` stored the parent
  `0xC2808F5C00000000` (see 3.4, stack slots). The low half was 0, so the proc was put on root layer 0
  with a 64-bit garbage parent.
- **Fixed: crash in chapter id 5**, turn 4, enemy phase, frame 51259 (one run in five): `fn_80085F0C`
  (script interpreter) got `rbx` = `0xbff9ddde411772df` (two floats, -1.95 and 9.47). Found with a
  `FE10_STACK_CHECK` build, which stopped in the same place and named the function: the m2c draft
  `fn_801024F4` calls `fn_800F7790(&sp8, ...)`, which returns a `Vec` (12 bytes) by value, with a
  4-byte `sp8`; 8 bytes of its caller's saved registers were overwritten. Not only Windows: on arm64 a
  `Vec` comes back in s0-s2, so that call passed `&sp8` as the unit. The same list of small locals
  showed `fn_800231E4`: a unit list head (12 bytes, `fn_8010DF10`) in an 8-byte local, then its first
  two words read as one host pointer. That one was found by reading, no run had hit it.
- **Fixed: heap corruption after a class change** (chapter id 11, enemy phase of turn 1). In one run the game thread waited for ever for a file
  (`fn_8023BF78`), in the next `fn_80079210` unlinked a heap block with a `next` of `0xB5C00000`.
  `__destroy_arr` (`fn_8028C0D0`, `os_min.cpp`) called the destructors with a `short` flag of -1; the
  destructors take an `s32`, Win64 leaves the upper half of a narrow argument undefined (`movw $0xffff,
  %dx`), so 65535 > 0 and `fn_80111C24` freed the array elements inside the unit. arm64 macOS extends
  narrow arguments in the caller: Windows only. The flag is an `int` now. With the fix the same save plays on
  to chapter id 12. The hang of the first run may have been the open one below instead.
- **Open: intermittent hang while the next map loads.** Twice: end of chapter id 11 (g3, frame 219375)
  and start of chapter id 14 (g5, frame 116249, with the fixes above and the stack check). The game
  thread waits for ever in `waitLoaded` (`fn_8023BF78` <- `fn_8023F1A4` <- `fn_80139A7C`) for a file entry
  that never gets flag 0x200000. The stacks of all threads (g5) show the loader threads waiting for
  messages, four threads suspended in `fn_80237B78` (line 239), and the sound thread running: the
  system is alive and the file request is lost, or one of its steps is. Three more loads of the same
  map from its base save went through. Next step: log the state of that entry (name, flags, queue
  messages) from the watchdog.
- Chapter ids 9 to 14 played by the bot (maps ended by `winafter`); `vtest` / `btest` on ids 9, 10 and
  11: 0 differences. Ids 5 to 8 again on the stack-check build: no overrun.
- `vtest` / `btest` at the first player phase, 0 differences on every line: 1-3 (chapter id 4), chapter
  ids 5 and 6. After the stack-slot widening, 1-1 again 0 differences; `ppcheck` identical.
- **Seen once, not explained: hang at the start of chapter id 7** (opening scene, Jarod "I need a
  volunteer", frame 151244), in the first run after the stack-slot widening: no more frames, the process
  kept using CPU. Later runs (c2, c3, f2, s2) all went through that scene.

### Stack overruns: `-DFE10_STACK_CHECK=ON`
A separate diagnostic build (same arguments as step 5 of `tools/windows/build.ps1`, other `-B` folder,
plus this option): `-fstack-protector-strong` on the game and the port. When a function returns with its
frame overrun, `port/rvl-extra/stackcheck.c` prints the address of that function and goes into the crash
handler. Use it when saved registers or locals hold values of another type (floats in `rbx`).

### Useful diagnostic environment variables
- `FE10_TRACE_RAWPTR=1`: log sign-extended Wii pointer accesses handled by VEH.
- `FE10_TRACE_WGPIPE=1`: count write-gather pipe stores still taking the VEH fault path.
- `FE10_NULLPAGE_BT=1`: print backtraces for null-page emulated reads.
- `FE10_SND_OUT=null` / `FE10_SND_WAV=out.wav`: test or record 32 kHz stereo mixer output.
- `FE10_TRACE_FRAMES=1` / `FE10_TRACE_DVD=1` / `FE10_TRACE_NAND=1`: subsystem tracing.
- `FE10_WATCHDOG=S`: if the game thread presents no frame for `S` seconds, print four unwound
  stacks of it (250 ms apart; a loop repeats the same frames), one stack of every other thread
  (the file loader, for a wait in `fn_8023BF78`), the last process callback and
  script command, then exit with code 124. For hangs in unattended bot runs (no debugger in
  llvm-mingw). Symbolize addresses with `llvm-symbolizer --obj=fe10_host.exe ADDR` when the
  printed name is `?`. Keep `S` above the longest loading pause (30 s is safe with `FE10_FAST`).
- `FE10_PROFILE=S[,F]`: from presented frame `F` on, sample every thread for `S` seconds, then
  print the frames/s of that window and, per thread above 2 % of a core, its CPU time, the most
  frequent top-of-stack functions (`self`) and the first frame inside `fe10_host.exe` (`exe`).
  The exe has no PDB: symbolize `?ADDR` with `llvm-symbolizer --obj=fe10_host.exe 0xADDR`.

### Fast mode speed (2026-12-12)

Bot runs on a Ryzen 7 9800X3D, `FE10_FAST=1 FE10_OFFSCREEN=1280x830 FE10_RENDER_EVERY=8` (the
setting P4_GFX.md recommends for bots), Ch.4 base save, `FE10_PROFILE=25,5000` (chapter id 5:
player phase, btest, enemy phase). The game logic is single-threaded, so more cores do not help.

| Build | frames/s |
|---|---|
| full-size offscreen, every frame drawn (old bot kit) | ~140 |
| 1280x830, 1 frame in 8 drawn | 247 |
| + `getenv` cached on hot paths | 405 |
| + fast-mode idle poke every 1 ms instead of 50 us | 877 |

- `getenv` locks and scans the environment on Windows (`strchr` was 27 % of the game thread):
  `GXBegin`, `flushArrays`, `GXCallDisplayList`, `OSSendMessage` and the timer thread's
  `preemptIfSpinning` called it on every draw / message / loop. Cached in statics now.
- The fast-mode timer pokes the idle thread so it skips to the next alarm. On Win64 a poke is
  `SuspendThread` + `GetThreadContext` (+ `SetThreadContext`), which stalls the idle thread;
  every 50 us the game thread spent ~47 % of its time waiting for the CPU (`waitCpu`). The
  Windows default is now 1 ms (`FE10_FAST_POKE_NS` still overrides it); `fe10_idle_pass` polls
  by itself when the background process tree is empty. After both, the game thread runs at
  ~87 % of a core. The Mac does 1500-2600 frames/s in the scenes of P4_GFX.md (different scenes).

---

## 5. Remaining Work & Release Checklist

- [ ] **End-to-end interactive playtest** across Parts I–IV (menus, battle animations, THP cutscenes, base conversations, shops, convoy, save/load, rewind, mod menu, HD texture packs, mouse + Xbox/PlayStation/Switch controllers).
- [ ] **Broaden `oracle.py` & `ppcdiff.py` sweeps** on Windows across additional chapters (1-2 chests, 1-5 enemy phase, Part II–IV base saves, Endgame) to confirm zero remaining Win64 ABI / `r3->rax` mismatches.
- [~] **Enhancement mod scripts on Windows**: `tools\windows\make_mods.ps1` (options mirror `tools/macos/make_mods.sh`:
  `-Files -Out -Only -Font -Python -VenvOnly`; output default `%APPDATA%\Radiant Dawn\mods`, the folder the host reads)
  generates `sharp-font`, `button-icons`, `refined-props` and `battle-models` from `orig\RFEE01\files` (2026-12-11).
  Loaded in game 2026-12-11 (bot run to the Prologue map, `FE10_MODS_DIR` = the generated folder, all four on by
  default): the host lists the four mods, overlays the `refined-props` `bf.cmp` files (rounder barrels on the
  screenshots) and retargets the battle models (`ymu/sworder1`, `fighter1`, `soldier1`). That run first exited with
  code 3, `heap overflow region VirtualAlloc failed (487)`: `heapover.cpp` put its overflow region at 0x40000000, where
  `fe10_host.exe` is linked. On Windows it now sits at 0x50000000..0x60000000 (also an alignment-fixup range in
  `os_min.cpp`), reserved at start with the 0x94000000 MEM2 cache extension and committed on first use; the same run
  then reaches the map and exits 0. Not checked yet: the fonts and button icons on screen (no text on those shots),
  battle animations with the mod, the mod menu (F1).
  Latin font: Palatino Linotype (`pala.ttf`/`palab.ttf`), else TeX Gyre Pagella downloaded from CTAN; Japanese: Yu Gothic,
  else Meiryo, else MS Gothic. Python needs Pillow, numpy, `xxhash` (replaces the macOS C-compiler helper) and `resvg_py`
  when cairo is absent (the script installs them into the venv named by `FE10_MODS_PYTHON`, else `build\venv`).
  Limits: this checks that the files are *generated* (sizes, `mod.ini`, texture keys), not that they look right or load in
  game; the Palatino Linotype / Yu Gothic rendering is not compared with the macOS output; `button-icons` was rendered with resvg,
  not cairo (anti-aliasing may differ slightly); texture keys are not compared with the macOS table.
- [ ] **Standalone packaging**: verify self-contained `dist\Radiant Dawn\` distribution (clean machine test without LLVM-MinGW installed, first-start `gamesetup.cpp` disc extraction with bundled `dtk.exe`, `crashreport.cpp` dialog, `texpack.cpp` ZIP extraction).
  Packaging: `tools\windows\package.ps1` (options `-BuildDir`, `-OutDir`, `-DtkExe`, `-IncludeMods`) stages
  `dist\Radiant Dawn\` from an existing build: `fe10_host.exe`, every DLL of the build folder, `dtk.exe`, `LICENSE` and a
  `README.txt`. No game data goes in; `-IncludeMods` adds `build\mods-out` as `mods-optional` and is for local use only.
  It also copies the VC++ runtime (`vcruntime140.dll`, `vcruntime140_1.dll`, `msvcp140.dll`,
  `msvcp140_atomic_wait.dll`) from System32, app-local: `dtk.exe`, `SDL3.dll`, `dxcompiler.dll`, `dxil.dll` and
  `webgpu_dawn.dll` import them (`-NoVcRuntime` skips them).
  First start: until 2026-12-11 the Windows `main` never called `fe10_game_setup` (only the macOS app bundle did), so a
  dist could not find or extract the game. `host_main.cpp` `winGameSetup` now calls it when there is no command line and
  either `FE10_DISC` is set or `.\orig\RFEE01\files` is absent (a run from the repository root keeps the old default),
  then makes the user folder the working folder. Checked 2026-12-11 on the development machine: dist staged by the
  script, `PATH` reduced to `C:\Windows\System32;C:\Windows`, fresh `FE10_USER_DIR`, `FE10_DISC` = the Rev 1 ISO:
  the bundled `dtk.exe` extracted the disc (2.81 GB into `<user>\game`), the game ran to `FE10_QUIT_FRAME` 3000,
  exit 0. Not covered: a machine without LLVM-MinGW or the VC++ redistributable, the interactive picker
  (`MessageBox` + file dialog), the crash dialog and texture pack install.
- [ ] **Clean-window shutdown**: check window-close behavior during maps and confirm no dangling WASAPI / D3D12 shutdown crashes.
  Checked 2026-12-11: a real `WM_CLOSE` (D3D12 window, WASAPI on) in a title-screen menu, and `FE10_CLOSE_FRAME`
  (offscreen) on the Prologue map, both print `fe10: window closed` and exit 0 without a crash report. Quitting goes
  through `quitClean()` in `port/rvl-extra/os_rvl.cpp` (take the CPU, stop the sound output, `_exit`), so D3D12 is
  never torn down. Still open: a real close on a map, during a battle animation, and while a save is written.
- [ ] **macOS regression check**: verify `tools/macos/build.sh` and `tools/port/ppcheck.py` remain 100% green before opening an upstream PR to `Cenzo239/fe10dc-port`.
