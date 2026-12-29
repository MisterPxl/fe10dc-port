# P2: the whole game links natively (`fe10_host`)

Status: **links** (2026-11-14). `tools/port/host_build.sh` builds `build/port-host/fe10_host`
(macOS arm64, Apple clang 21) from every game function source, generated data for every game
data object and generated stubs: **0 link errors**, 1,312 compiler warnings (table below),
also with `--sanitize` (ASan + UBSan). The binary runs: host init, the game's C++ static
initialisers and `.ctors`, then the game's own `main`, until the first stub (default) or, with
stubs returning 0, until a crash in the 9th call of `main` (pad init, details in "First run").
No file in `src/game` was edited for this step.

> P3 (`docs/port/P3_BOOT.md`) changes the memory model (fixed window, identity Wii addresses,
> data as absolute symbols), adds the OS/MEM/DVD layer and inert stub groups; statements below
> about the window address, data placement and stub behaviour describe the P2 state.

```
tools/port/host_build.sh [--sanitize] [-j N]     # build/port-host (build/port-host-san); ~25 s clean with -j 12
build/port-host/fe10_host [orig/RFEE01/files]   # run from the repo root, or pass the files dir
  FE10_STUB_CONTINUE=1   stubs log once and return 0 instead of aborting
  FE10_SKIP_INIT=1       skip __init_cpp (static initialisers, .ctors), go to main
  FE10_TRACE_INIT=1      print every clang static initialiser before it runs
```

Like M1 it needs the dtk asm split of the MWCC build (`build/RFEE01/asm`). The M1 target is
unchanged: `fe10_host` is behind the CMake option `FE10_HOST` (default OFF), so
`tools/port/m1_check.sh` builds `build/port` exactly as before.

## Method

### Pipeline

```
src/game/**/*.c,*.cpp --host_sources.py--> build/port-host/sources.cmake (+ sources.tsv)   clang -fsyntax-only pre-pass, cached
sources.cmake --CMake (FE10_HOST=ON)--> OBJECT library fe10_game_all (3,376 objects)
objects + port/rvl-extra --host_link.py--> hostgen/objects.txt (linker -filelist; patched copies in hostgen/sel/)
                                          hostgen/host_data.c, host_stubs.c (gen_data.py HostGen)
                                          hostgen/selection.tsv, link_report.txt, data_report.txt
--> fe10_host = port/rvl-extra (os_min, dvd_folder, host_main) + selected game objects + generated data/stubs
```

Files: `tools/port/host_sources.py`, `tools/port/host_link.py`, `tools/port/host_build.sh`,
`tools/port/gen_data.py` (new host mode `HostGen`; the M1 mode is unchanged),
`port/rvl-extra/host_main.cpp`, `port/CMakeLists.txt` (section `FE10_HOST`),
`port/rvl-extra/os_min.cpp` (stub reporting, MWCC runtime array helpers).

### 1. Sources

`src/tu` is not used (MWCC-only generated copy). Every `.c`/`.cpp` under `src/game` (exact
files, `equiv/`, `wip/`) is a candidate. `host_sources.py` runs `clang -fsyntax-only` with the
host game flags of M1 (`-fms-extensions -fms-compatibility -include mwcc_compat.h`, gnu99 /
gnu++17 `-fno-rtti`) and leaves out the files clang rejects. All files are compiled whole, as
in M1: a file contributes every function it defines, and duplicates are resolved at link
preparation (below), not in the sources.

| files | compile | rejected |
|---|---:|---:|
| exact (2,614) | 2,614 | 0 |
| equiv/ (356) | 347 | 9 |
| wip/ (559) | 415 | 144 |

Rejected files are all drafts (first errors: unknown types 112, undeclared identifiers 15,
MWCC `asm` 5, templates in `extern "C"` 5, other 16; list in `build/port-host/sources.tsv`).
Their functions come from another file or become stubs.

One per-file define: the game's `main` (`rA wip/fn_800227D4.cpp`) is compiled with
`-Dmain=fe10_game_main` (`host_sources.py FILE_DEFS`, applied by CMake per source).

Extra compile flags for this target only: `-fno-zero-initialized-in-bss` (see 2) and
`-Wno-#warnings` (`-fms-compatibility` leaves `__GNUC__` undefined, so the SDK's
`sys/cdefs.h`, reached through `<stdint.h>` in `fe10/endian.h`, warns "Unsupported compiler
detected" once per file).

### 2. Definition selection (one definition per game function)

Many functions have several definitions (an exact file and its `wip/` draft, region copies,
`equiv/` + exact): 1,003 of the 9,186 game functions have more than one candidate. Instead of
masking definitions in the sources (`-D` exclusion or wrapper TUs, which would have to follow
every file's macros, inline helpers and C/C++ linkage), selection is done on the objects:

* `host_link.py` reads the Mach-O symbol table of every object (own parser, no `nm` calls).
* For every game function `fn_X` (symbols.txt `type:function` in 0x800068A0..0x8028BC54) the
  candidates are ranked:

  | rank | definition |
  |---:|---|
  | 0 | host object (`port/rvl-extra`: M1's file manager replacements win) |
  | 1 | file in which `check_func` reports `fn_X` OK (`build/tmp/buildtree/survey.json`), region file |
  | 2 | same, `auto/` file |
  | 3 | other non-draft file (non-matching) |
  | 4 | `equiv/` file |
  | 5 | `wip/` draft |

  ties: the file named after the function, then the path. This is the order of
  `docs/signatures/CATALOG.tsv` / gen_tu.py (exact first, then equiv, then wip), with
  check_func's verdict taking precedence over the directory.
* Linked objects: every object that supplies a selected game function, plus (fixpoint) the
  best object for any other symbol a linked object needs that only an unlinked object defines.
  Result: 3,039 of 3,376 objects (2,604 exact, 271 equiv, 164 wip).
* Every other **strong** definition of a symbol that the linked objects define more than once
  is turned into a **weak definition**: `host_link.py` copies the object to `hostgen/sel/` and
  sets `N_WEAK_DEF` on that symbol table entry. ld64 then binds every reference, including
  the references inside the object that holds the weakened copy (clang emits symbol
  relocations, not section-relative ones), to the selected definition. For non-function
  symbols (data, C++ methods with real names, helpers) the best-ranked object wins, for data
  the larger definition among equal ranks. 240 definitions in 112 objects were weakened.
* Gotcha: ld64 ignores `N_WEAK_DEF` on zerofill symbols (C++ zero-initialised globals in
  `__DATA,__common`) and reports a duplicate. The game objects are therefore compiled with
  `-fno-zero-initialized-in-bss` (zero globals in `__data`; C tentative definitions stay
  common symbols, which merge anyway).
* Limits: clang may already have inlined a weakened copy into a caller of the same file
  (that caller then runs the draft's version); same-named file-scope globals of different
  files (e.g. `sPool` in five rK files) are merged into one object, which ASan reports as an
  ODR violation (disabled in `__asan_default_options`, see "First run").

Result per game function (`hostgen/selection.tsv`):

| definition used | functions |
|---|---:|
| exact file, check_func OK | 8,705 |
| equiv/ | 287 |
| wip/ draft (incl. `main`) | 168 |
| host replacement (dvd_folder.cpp: fileTableLoad, fileTableDebugDump, fileListPurge, fileGroupSet) | 4 |
| no C definition, referenced -> stub | 18 |
| no C definition, not referenced (MWCC-named `__nw__FUl`, `__dl__FPv`, `__sys_free`, `__dt__Q34nw4r3snd14Sound3DManagerFv`) | 4 |
| **total** | **9,186** |

The 18 game functions without any compilable definition: gAnimTrackSample, gAnimNodePoseSample,
gSceneCaptureScreen, positionsTransformByBlend, normalsTransformByBlend, gModelBlendBoneMatrices, procBFadeActorEnd, textDrawGlyphRun, cc0TextureRecordDrawMaterial,
particleStep, particleSpawn, trailRebuild, worldMapCurvesDraw, trialResultDrawStats, tutorialMenuInit, forgeCardPanelDrawScaled,
forgeShopParamEditTick, forgeShopAskCoinShow (only in rejected drafts or nowhere).

### 3. Static initialisers

Clang emits C++ static initialisers of game files (objects with constructors such as the
sound mutexes in `rS sndmgr.h`) into `__DATA,__mod_init_func`, which dyld runs before
`main`, before the window and the arena exist. `host_link.py` renames that section in the
game objects to `__DATA,__fe10_initfn` (type `S_REGULAR`), and `host_main.cpp` runs the list
(`section$start/end$__DATA$__fe10_initfn`) at the point of the Wii's `__init_cpp`. 7 objects
have such initialisers (all rS sound files). Then the game-range `.ctors` entries of
main.dol (38 `__sinit` functions, read from the DOL, generated as `fe10_ctors[]`) run in DOL
order; the 17 library `.ctors` entries (NW4R, runtime) are skipped.

### 4. Data (`gen_data.py`, host mode)

`HostGen` parses the dtk asm split with section tracking (bare `.data`/`.sdata2`/... directives,
which the M1 parser did not see), `.float`/`.double` items and `.rel sym, .L_addr` words
(pointers into an object), and generates every named data object of the game data range
(docs/tu_map.tsv) that no linked object defines, plus every other data object the code or the
generated data reference. Host forms:

| kind | host form | game range | all |
|---|---|---:|---:|
| string | relocation-free C strings, bytes | 3,174 | 3,174 |
| float | `.float`-only object: host `float[]` (native byte order) | 2,549 | 2,549 |
| bss | zero array, 2x Wii size | 1,079 | 1,082 |
| vtable | MWCC `{0, 0, fn...}`: host slot array without the 8-byte header (M1) | 421 | 423 |
| mixed | data + pointer words: natural host struct, each pointer word a `void*` member (8-aligned), data runs as big-endian bytes; pointers into it get their addend translated | 391 | 391 |
| bytes | other relocation-free data: original big-endian bytes | 307 | 311 |
| pointers | only pointer words: host pointer array | 264 | 264 |
| double | `.double`-only object: host `double[]` | 263 | 263 |
| ptmf | MWCC pointer to non-virtual member function `{delta, -1, fn}` -> Itanium/arm64 `{fn, 2*delta}` | 13 | 13 |
| **generated** | | **8,461** | **8,470** |

Named game data objects: 8,462; 1 is defined in C (by a linked object), 8,461 generated.
Not generated: 145 jump tables (`jumptable_*`: only asm uses them; the C functions have their
own switches). 16 pointers into the middle of functions (switch tables under `lbl_` names)
become NULL (listed as warnings in `data_report.txt`). The pointer translation for widened
objects: pointer table slot n -> n*8, vtable header dropped, mixed through the member map.

Host-mode choices that differ from M1 (M1 mode is untouched): floats/doubles native (C code
reads them as `f32`/`f64`); mixed objects get host pointers instead of Wii addresses.

### 5. Stubs

Every symbol still undefined after selection and data generation, and not exported by the
macOS system libraries (libSystem / libc++ / libc++abi, read from the SDK `.tbd` files), gets
a generated stub `unsigned long name(void)` that calls `fe10_stub_called("name (SDK name)")`:
abort with a backtrace, or with `FE10_STUB_CONTINUE=1` log once and return 0. Names that are
not C identifiers (mangled C++) get the stub through an asm label. MSL functions the game calls
by address name (`fn_80291188` = strcmp, ...) are forwarded to the host C library with a
one-instruction `b _strcmp` (25 "forwards"). Sanitizer runtime and linker `section$...`
symbols are excluded.

464 stubs (25 of them forwards), by library group (compare Appendix A of PORT_PLAN.md,
which counts library functions called directly from game code):

| group | stubs | of which forwards | Appendix A functions |
|---|---:|---:|---:|
| RVL GX | 106 | | 108 |
| NW4R snd | 92 | | 73 |
| RVL OS | 48 | | 58 |
| RVL MTX | 35 | | 35 |
| MSL | 29 | 25 | 32 |
| game functions without C definition | 18 | | |
| RVL VI | 16 | | 17 |
| RVL NAND | 16 | | 16 |
| C++ symbols (clang-mangled) without definition | 14 | | |
| RVL DVD | 13 | | 12 |
| RVL CARD | 11 | | 11 |
| RVL MEM | 8 | | 15 |
| HBM | 8 | | 8 |
| RVL SC | 6 | | 6 |
| RVL AI | 6 | | 5 |
| RVL ARC | 5 | | 5 |
| RVL KPAD | 5 | | 5 |
| RVL PAD | 5 | | 5 |
| Runtime | 4 | | 16 |
| RVL WPAD | 4 | | 4 |
| RVL THP | 3 | | 3 |
| RVL TPL | 3 | | 3 |
| NW4R ut | 2 | | 2 |
| RVL SI, RVL AX, NW4R db, MSL console `__read_console` | 1 each | | 1 / 1 / 1 / - |
| other names without definition (`dummy_use`, `rS_pool0`, `lbl_803CAAD4`) | 3 | | |
| Debug (MetroTRK), EGG | 0 | | 3 / 1 |
| **total** | **464** | **25** | 446 |

Differences to Appendix A: NW4R snd has more stubs (92 vs 73) because vtables and data
reference methods that are never called directly (constructors, `AssignWorkBuffer`, ...);
Runtime and MEM have fewer because os_min implements the M1 set (`__construct_new_array`,
MEM unit heap, exp heap alloc/free, list walk, mutexes) plus now `__construct_array`,
`__destroy_arr`, `__register_global_object` (also under their names), and clang does not
call `__save_gpr`/`__restore_gpr`/`__ptmf_*`. MSL stubs left: `__close_console`,
`__write_console`, `stricmp`, `itoa`. The 14 clang-mangled names are game C++ classes whose
methods/vtables no compilable file defines (`SndLockable::SndLockable()`,
`SndCmdLock::SndCmdLock()`, `Elem18::Reset()`, `SObj::rd/wr`, `SaveObj::v08/v0C`, `MV::v2C`,
`Sub::v2C`, `LogE::clear`, `HbInfoPanel::v9`, vtables of `HbInfoPanel`/`HbPanel`/`HbHelpBar`;
a vtable stub is a function, so that object would crash if used). Not "timeboxed away": no
area had to be stubbed by hand to make the link work.

### 6. Host main (`port/rvl-extra/host_main.cpp`)

What `__start` (0x80006124) does, mapped to the host:

| Wii boot | host |
|---|---|
| `__init_registers`, `__init_hardware` (`__OSPSInit`, `__OSFPRInit`, `__OSCacheInit`) | nothing |
| `__init_data` (copy .data, clear .bss) | done by the loader (data is generated C) |
| `DBInit`, `OSInit` | `fe10_host_init()` (M1): 4 GB window, OS arena, lock objects; SDK `OSInit` not run |
| `__init_user` -> `__init_cpp` | clang static initialisers (`__fe10_initfn`), then the 38 game `.ctors` |
| `main(argc, argv)` | `fe10_game_main()` = the game's `main` (fn_800227D4, wip draft) |

## Compiler warnings (clean build, all 3,376 objects)

1,312 warnings in 266 files (`build/port-host/build.log`):

| warning | count |
|---|---:|
| `-Wpointer-to-int-cast` | 525 |
| `-Wint-to-pointer-cast` | 263 |
| `-Wvoid-pointer-to-int-cast` | 248 |
| `-Wint-to-void-pointer-cast` | 122 |
| `-Wincompatible-library-redeclaration` | 26 |
| `-Wextern-c-compat` | 22 |
| `-Wpointer-integer-compare` | 17 |
| `-Wnontrivial-memcall` | 17 |
| `-Wreturn-stack-address` | 16 |
| `-Wtautological-pointer-compare` | 10 |
| `-Warray-bounds` | 9 |
| `-Wunused-value` | 8 |
| `-Wliteral-conversion` | 6 |
| `-Wwritable-strings`, `-Wshift-op-parentheses`, `-Wpointer-bool-conversion`, `-Wmicrosoft-goto` | 4 each |
| `-Wtautological-undefined-compare` | 3 |
| `-Wunsequenced` | 2 |
| `-Wtautological-constant-out-of-range-compare`, `-Wdangling-else` | 1 each |

The four pointer/integer cast classes (1,158) are the portability sites M1 predicted (814
with M1 flags then; more now because all files are compiled, drafts included). Other
categories are suppressed by `FE10_GAME_FLAGS` as in M1 (`-Wno-int-conversion`,
`-Wno-incompatible-pointer-types`, `-Wno-return-type`, ...).

## First run

`build/port-host/fe10_host orig/RFEE01/files` (logs in `build/port-host/run_*.log`):

1. **Default (stubs abort):** host init OK (window at 0x300000000), `__init_cpp` starts the 7
   clang static initialisers; the first one (`rS equiv/fn_8024CF54.cpp`, static
   `SndLockable sMutex` from `sndmgr.h`) calls `SndLockable::SndLockable()`, which no file
   defines -> **first stub: `_ZN11SndLockableC1Ev`**, backtrace
   `_ZN11SndLockableC1Ev <- main (host_main.cpp, init loop)`. Boot does not reach `.ctors`.
2. **`FE10_STUB_CONTINUE=1`:** all 7 static initialisers and all 38 game `.ctors` run
   (mapMenuDefinitionsStaticInit ... soundManagerObjectsStaticInit), then the game's `main` runs and calls, in order:
   `OSGetCurrentThread`, `SCCheckStatus` (the wait loop exits because the stub returns 0),
   `LCEnable`, `displayInit` -> `VIInit`, `VIGetTvFormat`, `VISetVSyncTimingTest`,
   `OSGetResetCode`, `VIGetDTVStatus`, `DVDInit`, `CARDInit`, MEM1/MEM2 arena get/set,
   `MEMCreateExpHeapEx`, `OSPanic`, `MEMInitAllocatorForExpHeap`, `MEMAllocFromAllocator`,
   `GXInit` and the GX/VI display set-up (`GXSetViewport` ... `VIWaitForRetrace`,
   `GXSetCopyClear`, `OSGetTime`), `SCGetAspectRatio`, `VIEnableDimming`,
   `VISetTimeToDimming`, then inside `inputSystemInit` `PADInit`, `SISetSamplingRate`,
   `WPADRegisterAllocator`, `KPADInit` (59 distinct stubs in all, list in `run_continue.log`),
   and **crashes (SIGBUS) in the 9th call of main, `inputSystemInit`** (pad set-up,
   `rJ fn_8007A868.cpp:179`, inlined `mkPad`): the read address is the window base plus the
   full host address of the generated vtable `lbl_80380D28` (+0x18), i.e. a host vtable
   pointer that the code assigned by hand (`*(void***)p = lbl_80380D28`) is then used as a
   window offset. The object itself came from the game allocator `heapAllocAligned` while the game
   heap set-up had run over stubs (arena getters and `MEMCreateExpHeapEx` returned 0), so the
   allocation is probably bogus as well. Backtrace: `inputSystemInit <- fe10_game_main <- main`.
   Main calls that ran before the crash: `fn_8031F69C`, `SCCheckStatus`, `fn_80318A80`,
   `displayInit` (video/heap/GX init, all game code over stubs), `gameControllerTimeStampStore`,
   `widescreenFlagSet`, `fn_8033161C`, `fn_80331670`; no DVD read was reached (the P2 exit
   criterion of PORT_PLAN 7, "boot reaches the first DVD reads", is therefore not met yet).
3. **`--sanitize` build, `FE10_STUB_CONTINUE=1`:** the first finding is in `.ctors`
   `battleUnitsStaticInit` (static constructor of the battle context `lbl_803C8E80`, rT
   `wip/fn_8002DDD4.cpp:73`): UBSan "store to misaligned address ... for type `u8 *`" -- the
   draft's `CUnit` with pointer members is laid over Wii offsets/stride (0x4A0) inside the
   generated bss. With `FE10_SKIP_INIT=1` the ASan build stops at the same `inputSystemInit` crash
   as above. ASan options set by `host_main.cpp`: `detect_odr_violation=0` (the merged
   same-named globals of 2) and `symbolize=0` (atos hangs on this binary; symbolize offline
   with `atos -o build/port-host-san/fe10_host <image address>`).
4. Without the ptmf conversion (section 4), `.ctors` battleUnitsStaticInit crashed earlier
   (unitRecordReset called through the MWCC pointer-to-member `lbl_80385D70`, read as an Itanium
   one -> jump to NULL); with it the `.ctors` all run.

## Problems ranked by what blocks P3 (files / OS / memory boot)

1. **OS / memory boot**: `main`'s first calls are OS/SC/VI/DVD/CARD/MEM/GX init; the game
   heap set-up (`displayInit`: MEM1/MEM2 arena + `MEMCreateExpHeapEx` +
   `MEMInitAllocatorForExpHeap`) needs real OS arena and MEM expanded-heap implementations in
   the window (M1 has only a bump allocator for the exp heap, and the arena functions under
   their SDK names are stubs). Without it every allocation fails. Also `OSGetCurrentThread`,
   `OSInitMutex`, `OSGetTime`/`OSGetTick`, `SCCheckStatus`/`SCGet*`, `OSGetResetCode`.
2. **C++ object model** (M1 risk #4, now the first crash): game code assigns data vtables by
   hand (`*(void***)p = lbl_X`) and calls through clang vtables, or reads the vptr as a 32-bit
   slot. Needs the per-class decision (vptr as data member + slot macro, or host layout)
   before any object-heavy init (pads, sound, processes) can run.
3. **Static data outside the window**: generated data and C statics are host globals; any
   `(u32)&lbl_X` or 32-bit slot that receives a static address breaks (`fe10_c32` aborts or,
   as here, a host address is added to the window base). Either generate the data into the
   window (with the code addressing it through the symbols) or a handle table.
4. **Static initialisers**: missing C++ definitions (`SndLockable`, `SndCmdLock` ctors: the
   sound mutex classes) stop the default run at the first initialiser; `.ctors` constructors
   built from drafts lay Wii-stride structs over host layouts (UBSan finding above).
5. **Sound library**: NW4R snd is the second-largest stub group (92) and is reached from the
   static initialisers (`SoundHeap`, `Sound3DManager`, `DvdSoundArchive`, `FxReverbHi`
   constructors) -- P3 needs at least inert host versions or the real NW4R sources.
6. **Files**: `DVDInit`/`DVDOpen`/`ARCOpen`/`NANDOpen` are stubs; M1's `dvd_folder.cpp`
   replaces only the game's loader entry `fileTableLoad` (synchronous), not the async file
   thread (`fn_803208BC`/`OSCreateThread` path in `main`).
7. **Threads**: `main` creates three threads (`OSCreateThread`/`OSResumeThread`, stubs) and
   loops on message queues; a thread model is needed for the first frame.
8. **Data typing**: 391 mixed objects use a guessed natural host struct; 307 byte objects and
   all strings stay big-endian; only `.float`/`.double`-only objects are native. Objects
   that C code reads as integers (`u32` tables) still need the byte-swap/typed headers of P2.
9. **Drafts**: 168 functions come from `wip/` drafts (incl. `main`), 18 functions have no
   compilable definition; 153 draft files do not compile.

## Verification

* `tools/port/host_build.sh` and `--sanitize`: 0 link errors, 1,312 warnings each.
* No `src/game` file was edited in this step: `tools/port/ppcheck.py` reports "0 edited
  files" against HEAD 9af395a; spot check of the two files touched by the run analysis
  (`rA wip/fn_800227D4.cpp`, `rJ fn_8007A868.cpp`): identical.
* `check_func.py`: could not run -- every `wibo`/`mwcceppc` process on the machine (also from
  other checkouts) sits in state `U` (uninterruptible), the same hang as in M1_NOTES; one
  attempt (`rJ fn_8007A868.cpp`) produced no output in 120 s and its wibo process cannot be
  killed. Since no game source changed, MWCC input and output are unchanged.
* `tools/port/m1_check.sh`: PASS persons/jobs/items; `--sanitize`: PASS/PASS/PASS.

## Progress notes

* Design: compile every compilable `src/game` file (exact, equiv, wip) as one CMake OBJECT
  library; a link-prep script selects one definition per game function by priority (survey
  OK > other non-draft > equiv > wip), and turns every other strong definition of the same
  symbol into a weak definition by patching the Mach-O symbol table (N_WEAK_DEF), so the
  linker binds every reference to the selected one. No source edits for selection.
* 2026-11-14: first link OK. Tools: tools/port/host_sources.py (syntax pre-pass),
  tools/port/host_link.py (selection + weakening + gen_data host mode), gen_data.py
  `HostGen` (typed=True asm parse), port/rvl-extra/host_main.cpp, CMake `FE10_HOST`
  option (build/port-host), tools/port/host_build.sh. Gotcha: ld64 ignores N_WEAK_DEF on
  zerofill (`__DATA,__common`) symbols -> game objects compiled with
  -fno-zero-initialized-in-bss.
* 2026-11-14: static initialisers moved out of `__mod_init_func`; ptmf data kind; MWCC
  array runtime helpers in os_min; stubs exclude sanitizer/`section$` symbols; first-run
  trace, statistics and warnings recorded above. Done.
