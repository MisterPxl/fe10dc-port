# P3: boot through memory / OS init to the first disc read

Status (2026-11-14, round 3): **the main loop runs stably without graphics** (3 min test run, ~56 frames/s, no crash; see "Round 3"). Round 2: boot reaches the main loop. Round 1: **boot reaches the disc.** `fe10_host` runs host init, all C++ static
initialisers and the 38 game `.ctors`, then the game's `main` through memory/heap set-up, video
init (stubbed), pad init, thread creation, file manager start, and loads **26 files from the
disc through the game's own file manager** (async DVD reads on its loader thread,
LZ-compressed `.cms` included): `Fonts/system.cms` first, then `Sound/sound_data.cms`, the HOME
button resources, `Scripts/startup.cmb`, `FE10Data.cms`, `FE10Anim.cms`, `FE10Effect.cms`,
`Cp/cp_data.cms`, `Face/facedata.bin`, the game fonts, `window/*`. It then stops (deterministic)
at the next large blocker, the MWCC vptr placement (section 3, "Next blockers").

Items of the brief: 1 memory model **done**; 2 static data in the window **done** (generated
data; game C globals reachable through a data alias, not at their Wii addresses); 3 vtable
scheme **decided**, applied to the families met on the boot path; 4 static initialisers / sound
locks **done**; 5 OS basics **done**; 6 DVD layer **done** (ARC and NAND still stubs).

```
tools/port/host_build.sh [--sanitize] [-j N]
build/port-host/fe10_host orig/RFEE01/files
  FE10_TRACE_DVD=1     log every DVD path lookup and read
  FE10_STUB_STRICT=1   inert stubs (GX, sound, input, ... see 7) abort like the others
  FE10_STUB_CONTINUE=1 / FE10_SKIP_INIT=1 / FE10_TRACE_INIT=1 as in P2
```

Progress notes at the end.

Starting point: P2 (`docs/port/P2_LINK.md`): `fe10_host` links; the default run stops at the
first static initialiser (`SndLockable::SndLockable()` stub), the `FE10_STUB_CONTINUE=1` run
crashes in the 9th call of `main` (`inputSystemInit`, pad set-up) on a bogus heap block.

## 1. Memory model

### Decision: window offset = Wii virtual address (identity), window at a fixed host address

* The game window is 4 GB, 4 GB-aligned, at the **fixed** host address `FE10_WIN_BASE =
  0x500000000000` (`port/include/fe10/host.h`), reserved with an `mmap` hint and checked
  (no `MAP_FIXED`, so nothing that is already mapped can be replaced). A fixed base is needed
  for the static data (section 2); 0x5000'0000'0000 is free both in normal and in ASan
  processes (measured: 0x2'0000'0000 and 0x10'0000'0000 are refused by the kernel, ASan's
  shadow covers 0x10'0000'0000..0x1000'0000'0000).
* **A 32-bit pointer value is the Wii address itself**: host pointer = `FE10_WIN_BASE + wii`.
  Because the window is 4 GB-aligned, the game's own `(u32)ptr` truncation still gives that
  value, and every hard-coded MEM1/MEM2 range test in game code works unchanged:
  `0x80000000 <= a < 0x81800000` (MEM1 cached), `0x90000000 <= a < 0x94000000` (MEM2),
  `OSIsMEM1Region` style masks. This is stronger than the `wii & 0x1FFFFFFF` variant (with
  the mask, `(u32)p` would give the physical address and `>= 0x80000000` tests would fail).
* Wii regions inside the window:

  | Wii address | content (host) |
  |---|---|
  | 0x00000000-0x0000FFFF | never mapped (NULL and small integers stay invalid) |
  | 0x10000000-0x2FFFFFFF | host-only allocations (`fe10_alloc`: thread stacks, M1 file buffers) |
  | 0x60000000-0x7FFFFFFF | alias of the host image's data segments (section 2) |
  | 0x80000000-0x80003FFF | OS low memory globals (memory size, clocks, arena fields, filled natively) |
  | 0x80004000-0x804D1858 | DOL image: game data objects at their Wii addresses (section 2) |
  | 0x804D1858-0x804F0000 | (Wii: stack + debugger stack) unused |
  | 0x804F0000-0x81780000 | **MEM1 arena** (`OSGetMEM1ArenaLo/Hi`) |
  | 0x81780000-0x81800000 | (Wii: FST / boot info) reserved |
  | 0x84000000-0x87FFFFFF | static data that does not fit at its Wii address (widened host form, section 2) |
  | 0x90000000-0x900007FF | (Wii: reserved by OS) |
  | 0x90000800-0x933E0000 | **MEM2 arena** |
  | 0xC0000000-, 0xD0000000- | uncached mirrors: not mapped yet (see open points) |

* Arenas: `OSGet/SetMEM1ArenaLo/Hi`, `OSGet/SetMEM2ArenaLo/Hi`, `OSGetArenaLo/Hi` (= MEM1)
  are real (`port/rvl-extra/os_mem.cpp`), with the values above. The game's own heap set-up
  in `main` (`displayInit`) then runs on them.
* MEM library: the decomp's SDK sources `lib/ogws/src/revolution/MEM/{mem_heapCommon,
  mem_frameHeap,mem_list}.c` are compiled for the host unchanged (with a host `types.h` in
  `port/include-sdk/`: the ogws one makes `u32` a 64-bit `long`), entry points under `sdk_*`
  names wrapped by `port/rvl-extra/os_mem.c` for pointer rebasing. Not taken from lib/: the
  ogws expanded heap is an incomplete decomp (empty `AllocUsedBlockFromFreeBlock_`), petari's
  keeps pointers in `u32`, and there is no unit heap/allocator source in ogws; os_mem.c has an
  expanded heap (first fit from head, tail for negative alignment, coalescing free list,
  group IDs), the unit heap and a **Wii-layout MEMAllocator** (16 bytes; kind tag instead of a
  function-table pointer). Heap heads use the host layout (handles are opaque to game code).
  Game code calling them by address name (`fn_8030E294` = `MEMCreateExpHeapEx` ...) reaches
  them through generated forwards (`b _MEMCreateExpHeapEx`). M1 (`fe10data_dump`) keeps its
  MEM shims (bump allocator), moved to `port/rvl-extra/m1_mem.cpp`.
* The game's heap set-up in `main` (displayInit -> displayInitMemory: frame buffers from the MEM1
  arena, the game heap system over the rest of MEM1, an expanded heap over MEM2 with a 7.5 MB
  sub-heap) now runs on these.

## 2. Static data inside the window

### Options

* (a) **Wii image**: put the DOL data sections into the window byte for byte (Wii layout,
  32-bit pointer words holding Wii addresses, big-endian). Most faithful, but every data
  object read by C code with a host pointer type (`void* lbl_X[]`, tables of `char*`, vtables
  read by clang's dispatch, mixed structs) would need fixing first, and floats would have to
  be swapped per object anyway.
* (b) **host-layout objects at window addresses** (chosen): keep the P2 host forms (floats
  native, pointer tables widened, vtables as clang slot arrays, mixed structs) -- so nothing
  that worked in P2 changes meaning -- but give each object a window address: its Wii address
  when the host form has the Wii size (strings, bytes, floats, doubles: identical layout), else
  a slot in the "widened statics" region 0x84000000.. (pointer tables, vtables, mixed, ptmf,
  bss). Every static address is then a 32-bit value; `(u32)&lbl_X` and 32-bit slots that hold
  static addresses work (the P2 crash class: a hand-assigned vptr read back as a 32-bit slot).

### Mechanism

* The data symbols are **absolute symbols** `_lbl_X = FE10_WIN_BASE + addr` (top-level
  `__asm__` in the generated `hostgen/host_data.c`). Game code accesses extern data through the GOT, and ld64 keeps GOT
  entries for absolute symbols unslid (verified with a test program: `adrp/ldr` from the GOT,
  static initialisers referencing the symbol get the absolute value, no rebase). This is why
  the window base must be fixed.
* The initial content is generated as before, but under the template name
  `fe10_img_<name>` in normal host data (`host_data.c`); pointer members of templates refer to
  the absolute symbols of the other objects (window addresses) or to host functions.
  `fe10_host_init` copies every template to its window address (table `fe10_win_images`),
  before any game code runs (this is `__init_data`).
* bss objects get no template (the window is zero-filled). They keep the P2 double size
  (host types may be wider than Wii types) and therefore live in the widened region.
* Code pointers in 32-bit slots: handle table `fe10_fn_table` (generated, sorted by Wii
  address): every game/SDK function with a host definition. `fe10_c32(fnptr)` maps a host
  function pointer to its Wii address, `fe10_p32(v)` maps a Wii text address
  (0x80004000..0x803609A0) back to the host function. Raw `(u32)fnptr` casts in unported
  code still truncate (they are sites to fix).
* Not moved: globals and statics defined in game C files stay host globals of the game
  objects (reachable through the data alias, below). Thread stacks are allocated in the window.
* SDK memory-mapped globals that the lib/ headers declare as common symbols (`OS_BUS_CLOCK_SPEED`,
  `DI_HW_REGS`, ...) become absolute symbols at their window address (parsed from the ogws
  headers by gen_data.py).
* Placement result: 6,297 of 8,470 objects at their Wii address (strings, bytes, floats,
  doubles, u32/u16), the rest (pointer tables, vtables,
  mixed, ptmf, bss) in 0x84000000.. .

### Data alias for host globals (added late, needed by M1)

Globals and statics defined in game C files (and M1's generated data, which stays host
globals) are not at Wii addresses. To give them a 32-bit form anyway, `fe10_host_init` maps the
host image's `__DATA_CONST` + `__DATA` segments a second time into the window at
`FE10_ALIAS_LO` = 0x60000000 (`mach_vm_remap`, same physical pages). `fe10_c32(&global)` returns
the alias address (`fe10_c32_slow`), and `fe10_p32` of it reaches the same memory. Raw
`(u32)&global` truncation in unported code still gives a useless value; such sites need
`fe10_c32` or the object must move into the window. This made M1 pass again after the `FE`
struct became Wii-layout (`e->vt = lbl_80390C58` stores a host static into a 32-bit slot).

### Generated data: integer words native

dtk marks objects it saw accessed as words (`data:4byte` / `data:2byte` in symbols.txt).
Relocation-free objects with such a hint are now generated in native byte order (`u32`: 161,
`u16`: 39 objects) instead of big-endian bytes. First case on the boot path: main's
`fileTableInit(lbl_804CCC90)` read 0x012CCCCC (MEM2 size for the file cache) as 0xCCCC2C01.

### Absolute Wii addresses in game code

Game code reads OS globals by literal address (`*(u32*)0x800000F8`, bus clock: 69 sites).
They are wrapped as `#if TARGET_PC ... FE10_ABS(0x800000F8) ... #else <original> #endif`
(`FE10_ABS(a)` = `fe10_win + a`, fe10/endian.h): 67 lines in 48 files, done by a one-off
script (one site inside a multi-line macro in a `wip/r18i` draft left as is). Low memory is
filled by `fe10_host_init` (0x80000028/F0 memory size, 0xF8 bus clock 243 MHz, 0xFC CPU clock,
0x80003118 MEM2 size) in native order; the disc ID is copied to 0x80000000 by DVDInit.

### Pointer arguments as u32 at the SDK boundary

m2c / draft code keeps addresses in `u32` (`u32 lo = OSGetMEM1ArenaLo(); ...
OSSetMEM1ArenaLo(lo + n)`, `MEMCreateExpHeapEx(a, b - a, 0)` with `u32 a`, DVD buffer addresses
`e->data + e->pos`). Under the identity model the low 32 bits are the Wii address, so every SDK
entry point that takes a pointer rebases it with `fe10_wptr(p)` (host.h: values below 4 GB or
sign-extended from 32 bits get `FE10_WIN_BASE` added; real host pointers pass). Applied in the
arena setters, MEM (all heaps, lists, allocator), OS side tables (mutex/queue/thread keys),
OSReceiveMessage's output pointer and DVD. This fixes a whole class of sites without touching
game code; it cannot fix values that went through a 64-bit sign extension into game structs.

## 3. C++ vtable / vptr scheme

### The problem, measured

MWCC puts the vptr as one 32-bit word, after the data of a non-polymorphic base (MWCC: "vptr
after base data"); clang puts an 8-byte vptr at offset 0. The game sources mix three kinds of
code over the same objects: clang classes with `virtual` methods (7,169 `virtual` declarations
in 387 exact files), hand-written vtable stores (`x->vt = lbl_X`: 290 in 103 exact files;
`*(void***)p = lbl_X`: 10 in 4 files) and raw-offset code (m2c `M2C_FIELD`, `u8* o` methods
like `*(int*)(o + 4) = v`) that assumes the MWCC layout.

### Decision: per class family

* **(b) clang vtables (default, no change)**: a family whose code only uses the class through
  its C++ declaration (members by name, virtual calls) keeps the clang layout. Generated data
  vtables are clang-compatible slot arrays (MWCC header dropped), so hand stores of `lbl_X`
  work. Example on the boot path: the file manager's lock objects (host vtables, os_min).
* **(a') MWCC layout + explicit 32-bit vptr word** (`port/include/fe10/vcall.h`), for families
  that raw-offset code also touches: the TARGET_PC branch of the class declares `u32 vt` at the
  MWCC offset and each virtual method as an inline dispatcher `fe10_vcall<R, T, A...>(this,
  vptrOff, slot, args...)`, which loads the 32-bit vptr, maps it to the generated (host-format)
  vtable in the window and calls the slot. Hand vtable stores become `FE10_SETVT(p, lbl_X)`
  (4-byte store). No handle-table lookup is needed for the dispatch itself because the
  generated vtables hold host function pointers; the handle table only serves 32-bit function
  values (`fe10_p32` of a text address).
  The full option (a) (Wii-format vtables at their Wii addresses, every call through the
  handle table) was not taken: same source churn per family as (a'), plus a second vtable
  format.
* **Wii-layout data structs**: classes without virtuals whose objects are also reached by
  raw offsets get `FE10_P32(T)` pointer members (32-bit window addresses) instead of `T*`,
  with `static_assert` on the Wii offsets.

Families converted (all inside `#if TARGET_PC` / `#else` original):

| family | files | scheme |
|---|---|---|
| pad objects `Pad` (rJ pad.h; methods controllerReset.. are `u8* o` raw-offset code) | pad.h, inputPadUpdate/fn_8007A528/fn_8007B2F4 (vtable stores), inputIdleTimerUpdate (`PadObj4` view) | (a') |
| glyph-cache red-black tree `Node`/`Tree` (0x10-byte nodes, m2c lookup treeFindLowerBound) | equiv/fn_8008A868, treeInsertNode, treeNodeFreeSubtree, rbTreeInsertFixup, auto treeFindLowerBound | Wii layout, `FE10_P32` links, parent word via `fe10_p32` |
| file entry `FE` (0xA8 unit-heap blocks, DVDFileInfo at +0x6C overlapping `a98`) and its `FI` view | fn_fe.h, fileWorkerThreadInit, fileNodeFlagsTest, fileNodeInitByName, fileNodeInitFromMemory, wip/r16i fileReadChunkCallback | Wii layout, `FE10_P32` vt/parent/a98/user |
| save work `SaveWork` (lbl_80427820, main reads `lang` at +0x1BC8) | wip/r22 saveObjectStaticInit | Wii layout, `FE10_P32` vt words |

### Families still open (the next blocker)

The run stops in `main` -> `startupFilesPreload` -> `((AObj*)lbl_803E7290)->v08()`: the icon font
object `IconFont : IconBase { u8 d[0x44]; }` (rP slot.h) has its vptr at +0x44 (MWCC, after
the base data), its constructor (itemRowDrawEntry) stores it there, and the caller's clang view
reads offset 0 (NULL). This is the "vptr after base data" family type; every such class needs
the (a') treatment with `vptrOff` = the MWCC offset. A census tool that lists, per vtable
label, the offset at which it is stored (from the asm of the constructors: `stw rX, off(rY)`
after `lis/addi lbl_X`) would make this mechanical; not written yet.

## 4. Static initialisers and sound locks

* `SndLockable` / `SndCmdLock` (rS sndmgr.h): the Wii constructor is inlined in `__sinit`
  soundManagerObjectsStaticInit (vtable lbl_80380888 at +0, `OSInitMutex(this + 4)`); the vtable's methods
  mutexObjectLock/310/308 are m2c with an `s32 this`. Host definitions in
  `port/rvl-extra/game_cxx.cpp` (constructor + lock/try-lock/unlock over os_rvl's mutex),
  matching the header's declaration. Also `Elem18::Reset()` (clearRecordMarkEmpty, x8 = -1).
* The 7 clang initialisers and the 38 `.ctors` all run; the NW4R sound constructors they call
  are inert stubs (section 7). `__init_cpp` and `main` now run on the default OS thread.
* Draft `.ctors` that write Wii-sized structs: only met in the sanitizer build (below).

## 5. OS basics (threads, time, interrupts): `port/rvl-extra/os_rvl.cpp`

* Every OS thread is a host thread, but one global "CPU" (`gCpu` + `gCur`) lets only one run
  game code: the Wii scheduler (highest priority ready thread, equal priorities do not
  preempt, run until block or until a higher-priority thread becomes ready). A switch hands
  `gCur` to the next thread and waits on the own condition variable. The interrupt-enable
  state is saved per thread (MSR[EE]).
* Implemented: OSCreateThread/Resume/Suspend/Exit/Cancel/Join/Detach/Yield/Sleep/WakeupThread,
  Get/SetThreadPriority, Is*Thread*, OSGetCurrentThread, OSSetIdleFunction (priority-31
  thread), OSDisable/EnableScheduler, OSSleepTicks, mutexes (recursive), conditions,
  semaphores, message queues (send/jam/receive, blocking or not), alarms (one-shot, periodic,
  user data, cancel), OSGetTime/OSGetTick (60.75 MHz, Wii epoch 2000-01-01), OSDisable/
  Enable/RestoreInterrupts, OSReport/OSPanic/OSFatal, reset/power callbacks, console type,
  cache ops (no-ops; LC block DMA reports), SC getters (OK, English, stereo, 4:3), the system
  font functions (blank glyphs; no IPL font ROM on the host), VI timing (VIInit/Configure/
  Flush/SetNextFrameBuffer/SetBlack no-ops, VIWaitForRetrace, retrace count, pre/post
  callbacks), MWCC runtime 64-bit helpers (`__div2i`, `__mod2i`, `__cvt_*`), `stricmp`,
  `itoa`, console I/O.
* Interrupts: a timer thread keeps all alarms, including the VI retrace interrupt at 59.94 Hz.
  Due handlers run on the CPU at the next poll point of the running thread (any call into the
  OS layer: interrupts restore/enable, time, mutexes, messages, VI) with interrupts enabled,
  or on the timer thread when every thread is blocked. `fe10_irq_post(fn, arg)` queues an
  interrupt handler (used for DVD completions).
* Wii objects (OSThread 0x318, OSMutex, OSMessageQueue, OSAlarm, OSThreadQueue, OSCond,
  OSSemaphore) stay game memory with the Wii size; the state lives in side tables keyed by the
  (rebased) object address. OSThread fields state/suspend/priority are mirrored natively at
  their Wii offsets. Host stacks (16 MB main, 4 MB others) come from the window, so stack
  addresses are 32-bit too; the game's own stack buffers are not used.
* Limits: a thread that spins without calling into the OS never sees interrupts (none on the
  boot path); OSMessage is 8 bytes on the host (a `u32` message variable would be overrun);
  blocking OSReceiveMessage in an interrupt handler (the file manager's DVD callback does it
  when its free-message queue is empty) spins.

## 6. Files: `port/rvl-extra/dvd_rvl.cpp`

* The FST is the disc's own (`sys/fst.bin` next to `files/`), so entry numbers and directory
  order are the Wii's; entry n is read from `files/<path of n>`. Path lookup is case-
  insensitive with `.`/`..` and DVDChangeDir. 12,676 entries.
* DVDInit, DVDOpen/FastOpen/Close, DVDConvertPathToEntrynum, DVDReadPrio, DVDReadAsyncPrio
  (synchronous host read, completion callback through `fe10_irq_post`), DVDGetTransferredSize,
  DVDGetCommandBlockStatus, DVDGetDriveStatus, DVDCancel/CancelAll, DVDCheckDiskAsync,
  DVDSetAutoInvalidation, DVDSetAutoFatalMessaging, DVDGetCurrentDiskID. DVDFileInfo keeps the
  Wii layout; DVDOpen writes only the SDK's fields (startAddr 0x30, length 0x34, state 0x0C,
  callback 0x38) -- the game stores its entry pointer in `cb.userData` (0x2C) before opening.
* Reads past the end of a file (the game rounds sizes up to 32 bytes) transfer the full
  length, the tail zero-filled, as the disc does.
* The game's own file manager (rI region: queue, loader thread fileTableWorkerThread, LZ decompression)
  now runs; M1's replacement of fileTableLoad & co. is compiled only into M1 (`FE10_M1_LOADER`).
  The file statics of that Wii TU were split over several `.cpp` files (`static u8 sQ1[...]` in
  fn_802383F4.cpp vs. the shared copy of fn_fe.h): mapped to the one host copy.
* ARC (5 functions) and NAND (16) are still aborting stubs; not reached yet.

## 7. Stubs left (fe10_host, `hostgen/data_report.txt`)

439 generated stubs: 99 forwards to host implementations (`fn_ADDR` -> SDK name), 282 inert
(log once, return 0: GX 106, NW4R snd 92, MTX 35, CARD 11, HOME button 8, AI 6, PAD 5, KPAD 5,
WPAD 4, THP 3, TPL 3, NW4R ut 2, SI/AX/db 1 each), 58 aborting: game functions without a C
definition 18, NAND 16, clang-mangled C++ without definition 11 (`SObj::rd/wr`,
`SaveObj::v08/v0C`, `MV::v2C`, `Sub::v2C`, `LogE::clear`, `HbInfoPanel::v9`, 3 vtables), ARC 5,
OS 4 (OSRestart, OSReturnToMenu, OSShutdownSystem, `__OSReturnToMenuForError`), other 3
(`dummy_use`, `rS_pool0`, `lbl_803CAAD4`). P2 had 464 stubs, all aborting.

## 8. Verification

* `tools/port/host_build.sh` and `--sanitize`: 0 errors. The plain run is deterministic
  (3 runs: 26 reads, same stop). The ASan/UBSan build stops in `.ctors` battleUnitsStaticInit (rT
  draft, misaligned `u8*` store into the battle context, as in P2).
* `tools/port/ppcheck.py`: 65 edited files, 92 preprocessed units, **identical 92** (TARGET_PC
  undefined). WARN-CHUNKS (gen_tu chunker sees both branches) for fn_8023BF78.cpp and
  fn_8023C9C8.cpp (FE10_ABS lines inside inline functions); not an error.
* `check_func.py`: wibo was healthy (a test compile finished in seconds); all **37 edited
  exact files: MATCH** (run sequentially, per the wibo guard note).
* `tools/port/m1_check.sh`: PASS persons/jobs/items; `--sanitize`: PASS/PASS/PASS. M1 now uses
  the fixed window, the MEM1 arena and the data alias; its MEM shims moved to
  `port/rvl-extra/m1_mem.cpp`, its loader replacement behind `FE10_M1_LOADER`.

## 9. Next blockers (ranked)

1. **vptr placement families** (section 3): first instance IconFont (vptr at +0x44,
   lbl_803E7290). Needs a census of vtable store offsets from the constructors' asm, then
   (a') per family. 290 `vt = lbl_` stores in 103 exact files are the candidates.
2. **u32-as-pointer in game code**: m2c `s32 this` methods (e.g. mutexObjectUnlock), `int` name
   parameters (soundFilePreloadThunk), `M2C_FIELD(p, T**, off)` reading 8 bytes at Wii offsets. The SDK
   boundary is covered by `fe10_wptr`; inside the game every site is a TARGET_PC fix.
   sigcheck's ptr-int class (1,672 rows) lists the prototypes.
3. **Split file statics**: the decomp split Wii TUs into several files with their own
   `static` copies (here: the file manager queues). Either compile the host from the combined
   TUs (`src/tu`, as MWCC does) or map them per TU as done for rI.
4. **Graphics/sound/input**: all inert; the title screen needs GX (Aurora, needs approval),
   NW4R snd, WPAD/KPAD.
5. **ARC and NAND**: first users are near (HOME button `.arc`, save data).
6. **Sanitizer run**: the .ctors draft battleUnitsStaticInit (CUnit Wii stride over host layout).

## Progress notes

* 2026-11-14 start: read PORT_PLAN 4.6/5/7, M1_NOTES, P2_LINK, SIGCHECK. Baseline build OK
  (up to date). Experiments: fixed-address mmap candidates (normal + ASan), absolute symbols
  through the GOT (works).
* 2026-11-14: implemented window at fixed base + identity mapping, arenas, low memory
  (os_min.cpp), generator: absolute symbols + templates + function handle table + SDK
  forwards + memory-mapped SDK globals + inert stub groups (gen_data.py), M1 shims moved to
  m1_mem.cpp (m1_check PASS), ogws MEM sources + os_mem.c (unit heap, Wii-layout allocator),
  os_rvl.cpp (scheduler/threads/irq/time/alarms/mutex/cond/sema/msg/VI/SC/cache),
  game_cxx.cpp (SndLockable/SndCmdLock/Elem18), dvd_rvl.cpp (FST-based DVD), host_main runs
  __init_cpp + main as the default OS thread. Boot: all initialisers run, main reaches
  DVDInit inside displayInit; next crash: strncpy in heapCreate (heap create).
* 2026-11-14 (cont.): heap set-up passes (fe10_wptr at the SDK boundary, own exp heap);
  pad init (Pad family -> fe10_vcall); threads run (thread0, idle, loader); glyph cache
  (rb-tree family Wii layout); OS font functions; runtime 64-bit helpers; dtk word hints ->
  native u32/u16 data; FE10_ABS for literal OS addresses; file manager (FE/FI Wii layout,
  shared file statics, DVDOpen keeps userData, reads past EOF) -> 26 disc reads. Data alias
  for host globals (M1 FE regression fixed). ppcheck identical 92, check_func 37/37 MATCH,
  m1_check PASS (both builds). Stopped at the IconFont vptr-after-base-data crash.

## Round 2 (2026-11-14, resumed after the usage-limit pause)

### vptr census (`tools/port/vptr_census.py`)

Reads the dtk split (`build/RFEE01/asm/**`, incl. the `tu/` units): MWCC vtables = data objects
`{0, 0|-off, fn...}`; constructor/destructor stores `lis/addi VT; stw rX, off(rBase)` with the
base classified as `this` (r3 at entry), a static object (`lis/addi`, `@sda21`) or a fresh
object (r3 after a call); virtual calls `lwz rA, off(rX); lwz rB, slot(rA); mtctr; bctrl`.
Vtables stored by one function into the same base+offset are one family; family vptr offset
= smallest `this` offset (else static/new). Outputs (regenerate, not committed):
`build/port-host/vptr_census.tsv` (per vtable), `.families.tsv` (offset, vtables, files,
polymorphic classes declared in those files), `.calls.tsv` (virtual calls with offset > 0),
`.classes.tsv` (all class/struct declarations with bases / virtual counts in src/game).

| | families | (game) | vtables | src files touched |
|---|---|---|---|---|
| vptr at 0 (clang-compatible) | 252 | 232 | 260 | 209 |
| vptr after base data / members (> 0) | 72 | 64 | 88 | 108 |
| no constructor store seen | 123 | | 123 | |
| total | 447 | | 471 (17 secondary) | |

Virtual call sites: 2,833 through vptr offset 0, 720 through an offset > 0 (266 game
functions). Largest > 0 families: lbl_80381F64 (off 4, 11 vtables, 33 files: menu commands
`Cmd0/Item/MenuCmd/MenuOwner/SlotMenu`), lbl_80380940 (off 0x10, 23 files: the memory-stream
family, host layout kept, see below), lbl_8038C8A8 (off 4, 11 files), lbl_803839D0/80383A24
(off 0x44: IconFont/AObj, the round-1 stop), the LPage family (off 0x58, 9 vtables).

### Class converter (`tools/port/vconv.py`), applied

Rule (MWCC, confirmed by the census and the decomp's own notes, e.g. `VO4 { u32 x0; virtual
...}` = vptr at 4, `Win8 { u32 x0; virtual; Effect* x8; }`): the vptr of the class that
introduces virtuals sits after the data of its non-polymorphic bases and after the members
declared before the first virtual. For every class whose MWCC vptr offset is > 0, vconv
writes a TARGET_PC branch: `uint32_t fe10_vt;` at that position, virtuals as inline
dispatchers `fe10_vcall_vt<R>(this, this->fe10_vt, slot, args...)` (vcall.h; slot = 0x08 + 4
x declaration index, virtual dtor = 1 slot; macros such as `VPAD(n)` expanded; derived classes
of converted ones continue the slots). Skipped: classes inside existing preprocessor
conditionals or with preprocessor lines, inline virtual bodies, invisible / several
polymorphic bases; files of the memory-stream family (lbl_80380928/lbl_80380940, M1's host
layout). `--vt-members`: non-polymorphic structs with a hand-written `vt` member that is not
the first member become Wii layout (all pointer members `FE10_P32`).
Applied to all src/game files with `virtual` or a `vt` member: **214 classes converted in
~190 files, 50 vt structs**, 792 classes kept (vptr at 0), 29 skips
(`build/port-host/vconv_report.tsv`). `mwcc_compat.h` now includes `fe10/vcall.h`.

### Other generators / fixes this round

* `gen_data.py`: kind **script** (369 objects): process scripts (rJ proc.h interpreter grammar:
  command words with the length in bits 12-15, relocations only in argument words, 0
  terminator) are emitted Wii layout, native words, pointer words = 32-bit window addresses
  (code: Wii text address), placed at their Wii address. Bodies are now generated after the
  placement.
* `Proc` (rJ proc.h) Wii layout under TARGET_PC (0xB0, `FE10_P32` slots incl. function
  pointers); `ptr32` got `++/--/+=/-=` and casts through `const void*` (function pointers);
  `fe10_c32` passes values < 0x10000 (NULL, tree slot numbers kept in pointer slots).
* `FE10_SW` (endian.h): script words written in C++ (`static void* s[] = { (void*)0x2003,
  lbl_X, (void*)fn_Y }`, 3 files: rG screenFadeNodesCreate, rE battleEffectTasksDestroyAll, rT mapMainSpawn).
* `tools/port/u32ptr.py`: `(T*)EXPR` -> `(T*)fe10_p32(EXPR)` for 32-bit words that hold
  addresses (script arguments `p->cur[1]`: 21 lines in rJ procFindChildByOwner + 2 equiv).
* `tools/port/m2cptr.py`: m2c pointer fields `M2C_FIELD(e, T**, off)` (Wii 32-bit slots) ->
  `fe10_p32(M2C_FIELD(e, u32 *, off))` / stores via `fe10_c32` (250 lines in 120 auto files;
  vptr stores of vptr-0 families left 8-byte).
* `sigfix.py --linked-drafts`: also equiv/wip files the host link uses (applied to
  rI equiv/fn_802384F0.cpp only so far).
* Uncached mirrors 0xC0000000/0xD0000000 mapped onto MEM1/MEM2 (`os_min.cpp`, mach_vm_remap).
* `LogE::clear` (rS saveSystemDataInit placeholder ptmf name) = Elem18::Reset (game_cxx.cpp).
* rI file manager: queues sQ1/sQ2 are the Wii statics lbl_804254B8/lbl_804254D8 (m2c
  fileDecompressDoneCallback names them; M1 keeps its own copy); loader message `Msg` Wii layout; rA
  discErrorMonitorThread `DBlock` (DVDCommandBlock view) Wii layout.

### More generators / fixes (second half of round 2)

* **Split file statics** (`tools/port/statics_map.py --base lbl_X --first L --last L [--size T=N]
  [--shared PREFIX]`): a block of `static T name[..]; /* +0xOFF */` declarations that stand for
  one pooled Wii object becomes TARGET_PC views `#define name (*(T*)(fe10_base_lbl_X + off))`
  (own asm-label name for the Wii symbol, so other declarations of it may keep their types);
  statics holding host pointers become one shared host global (`--shared`). Applied: rS sound
  manager (`sndmgr.h`, `fn_8025EBF0.cpp`, equiv `fn_8024CF54.cpp`, `fn_8024CCF8.cpp`: all views of
  lbl_8042E798; player pools `fe10_snd_sPool*` in game_cxx.cpp). By hand, same idea: rI loader
  queues (fn_fe.h/fn_802383F4: lbl_804254B8/D8; fileCopyThreadInit worker queues lbl_80423120/40), rJ
  pads (inputPadUpdate statics = lbl_803D7918 through references).
* **vconv `--force CLASS`**: vptr-0 classes whose objects already carry the 32-bit vptr (round 1's
  Pad family): PadV/PadObj/O/V views in rN deadCountFadeInUpdate, homeButtonMenuMainLoop, auto scriptGetButton..AA7C.
* **Preemption** (os_rvl.cpp): the process-tree thread `taskRootIdleFunction` (`for (;;)
  taskRootUpdate(9);`) never calls the OS and starved the main thread. The timer thread now sends
  SIGUSR2 to a running thread that has not polled for 2 ms while interrupts are pending; the
  handler polls (runs handlers, may switch threads) only when the interrupted pc is game code
  (main image, outside this layer's own section `__TEXT,__fe10os`, `#pragma clang section`).
  `FE10_NO_PREEMPT=1` disables it. `FE10_TRACE_MSG=1` logs every OSSendMessage.
* **Wii-layout MEM lists** (os_mem.c): game-facing MEMInit/Append/Prepend/Remove/GetNext/GetPrev
  ListObject and the game's copy sound_ut_list_get_next keep 32-bit links (the rI file entries embed the
  link at +4, the name at +0xC); the heaps keep the ogws host list internally.
* `ptr32<T>` converts from `ptr32<U>`; rJ font (fn_80077360.cpp): font file header/glyphs
  big-endian (`FE10_BE16/32`), `Font` Wii layout; fileLoadByName (m2c, M1 branch) returns
  `fe10_p32` of the loader's 32-bit data address in fe10_host.
* sigfix `--linked-drafts` applied to every equiv/wip file the host link uses (183 files, 882
  declaration edits, 16 left manual; report copied to build/port-host/sigfix_drafts_report.tsv).
* u32ptr / m2cptr hunks keep a leading `}` / trailing `{` outside the `#if` (gen_tu.py's chunker
  counts braces of both branches): WARN-CHUNKS down from 20 to 3.

### Boot progress (round 2, end)

**Boot reaches the game's main loop.** `main` (rA wip fn_800227D4) runs its whole set-up:
icon fonts (IconFont/AObj fixed), save init, process system (procPoolInit), the process-tree
thread, fade processes (scripts run), fonts (Fonts/system.cms decompressed twice through the
decompression thread, glyph tables parsed big-endian), the sound manager init (soundSystemInit,
sound thread, command queue; NW4R itself inert), `soundRequestAddByName` (first sound command),
thread1, pads, and enters `while (1)`: the first iteration runs process trees 1 and 5,
displayFrameBegin, then crashes in the **draw-queue walk** `renderDrawListFlush` (rJ graphics command list):
`renderDrawListSort` / `fn_8007DEE4.cpp` keep the queue in Wii-layout nodes linked by raw
`*(u8**)(n + off)` / `*(u8***)((u8*)g + 8)` accesses, which read 8-byte host pointers
(crash address 0x8089A88C = a 32-bit Wii address). Deterministic (3 runs).

```
fe10: signal 11 at address 0x8089a88c
2 fn_8007F874 + 64        (rJ fn_8007F874.cpp:95, `*(u16*)(*list + 0x10)`)
3 fe10_game_main + 744    (main loop, first frame)
```

31 disc reads: Fonts/system.cms, Sound/sound_data.cms, HOME button (homeBtn_ENG.cms,
home.csv, config.txt, SpeakerSe.arc, homeBtnIcon.tpl, HomeButtonSe.arc), Scripts/startup.cmb,
FE10Data/Anim/Effect.cms, Cp/cp_data.cms, Face/facedata.bin, Fonts fe_font/talk/bigkana/alpha/
ruby.cms, window/icon.cms, route.tpl, tut.tpl, xinfo_en.cms, always_en.cms, RectDesc.bin,
s/rect.bin, dictionaryF.bin, FE10Growth.cms, FE10Conversation.cms, Mess/common.m.
ARC and NAND are still not called (the HOME button .arc files are read as plain files).

Stubs (fe10_host): 439 generated (99 forwards, 283 inert, 56 aborting) -- unchanged in kind
from round 1 except LogE::clear (now defined). 78 inert stubs are hit on the way (GX, VI, PAD,
WPAD/KPAD, NW4R snd, AI, ...).

### Verification (round 2)

* `tools/port/host_build.sh`: 0 errors; no exact/equiv/wip file lost compared to round 1
  (sources.tsv diff empty).
* `tools/port/ppcheck.py`: 535 edited files, 847 preprocessed units, **identical 847**;
  WARN-CHUNKS 3 (two one-line equiv functions in rJ, a declaration in auto fn_8023F1A4.c).
* `check_func.py` (through tools/wibo_guard, at most 3 in parallel): 20 sampled edited exact
  files (IconFont ctor iconSheetsStaticInit, tileSprite24Dtor, rJ scripts procFindChildByOwner, font bufferHolderDtor,
  rS soundManagerObjectsStaticInit/fn_80257154, rI fileCopyThreadInit, pads inputPadUpdate, m2c discErrorRequestComplete, fades
  screenFadeNodesCreate + 10 random): **20/20 MATCH**. No wibo hang.
* `tools/port/m1_check.sh` and `--sanitize`: PASS persons/jobs/items (both).

### Next blockers (ranked, round 2)

1. **Raw-offset pointer slots in hand-written C++** (`*(T**)((u8*)p + off)`, `u8**` lists of
   Wii objects): the draw queue (rJ fn_8007DEE4.cpp, fn_8007F874.cpp) is the current stop. A
   `m2cptr`-style rewrite for `*(T**)(EXPR)` casts in C++ files (reads -> fe10_p32 of a u32,
   stores -> fe10_c32) is the mechanical fix; it must skip objects that keep a host layout.
2. **Big-endian file data read natively**: every format parsed by hand-written code needs
   FE10_BE16/BE32 views (font done; next: window/*.cms, rect.bin, Mess, scripts .cmb, the
   HOME button resources). M1's FE10Data views cover the data tables only.
3. **Split file statics**: statics_map.py exists; the remaining Wii units with per-file copies
   (rI movieAudioDecodeThreadStart, movieVideoThreadStart, ... `static u8 sQ1[...]`) need the same per-TU mapping as they
   come up (or a scan of symbols.json `...bss.0` + `/* +0x */` comments to apply it in bulk).
4. **vptr-0 families mixing 4-byte and 8-byte vptrs** (Pad was the first): when a family's
   objects get a 32-bit vptr anywhere, every clang view needs `vconv --force`.
5. **Graphics / sound / input** (needs Aurora, approval): the main loop draws through GX
   (inert), NW4R snd (inert), KPAD/WPAD (inert). After 1-4 the loop should idle with blank
   frames.
6. **ARC / NAND**: still not reached.
7. **Scheduler**: preemption is signal-based; an early run showed one non-reproduced crash in
   the DVD completion path (watch for races between the timer thread and the CPU owner).

### Progress notes (round 2)

* census + vconv applied; build 0 errors (1 file needed `uint32_t` instead of `u32`).
* An early run crashed in the DVD completion callback (`complete`, garbage callback), not
  reproduced in later builds.
* Stops in order: IconFont (fixed) -> LogE::clear stub -> proc script words (script kind +
  Proc Wii layout + fe10_p32 on arguments) -> static script arrays (FE10_SW) -> m2c pointer
  fields (m2cptr) -> vptr-0 lock family 8-byte store (m2cptr exclusion) -> DBlock user at
  0x2C -> u32-pointer prototypes in drafts (sigfix --linked-drafts, fe10_p32, mirrors) -> split
  queue statics (rI loader, worker pool) -> loader message layout (3 struct copies) -> MEM list
  links in Wii objects (Wii-layout MEM lists) -> fileLoadByName return value -> font file
  big-endian -> spinning process-tree thread (preemption) -> sound command queue (split
  statics of the sound manager) -> Pad clang views (vconv --force) -> pad statics -> main
  loop, first frame: draw queue (current stop).

## Round 3 (2026-11-14): Wii layout for game objects, main loop stable

Goal: main loop stable without graphics. **Reached**: `fe10_host` runs the main loop without
a crash (180 s run: 9,500 retraces at ~56 Hz, 34,000 `VIWaitForRetrace` calls across the
threads, 31 disc reads as in round 2, then the game idles waiting for graphics/input).
`FE10_TRACE_FRAMES=1` prints a progress line every 300 `VIWaitForRetrace` calls.

### Principle

Every game object lives in the 32-bit window and is shared between translation units by Wii
offsets, so game structs keep the **Wii layout**: pointer members are 4-byte slots
(`FE10_P32(T)` = `ptr32<T>`, value = window address, code = Wii text address). Host-sized
pointers remain only in locals, in vptr-at-0 classes (clang layout, vconv.py), in pointer
tables declared as `T* lbl_X[]` (gen_data kind `pointers`) and in bss globals of pointer type.

### New tools (all write `#if TARGET_PC / host / #else / original / #endif` hunks)

* `tools/port/wstruct.py [--write] [--linked] [--report TSV] FILE...`: plain structs with
  pointer members -> Wii layout (`T* a;`, `T** a;`, `T* a[N][M];`, function pointers,
  `T *a, *b;`). Skips structs with virtuals, bases, constructors, bit-fields, nested types,
  preprocessor lines, existing conditionals, and **structs whose first member is a hand-written
  vptr** (`void* vt;` = vptr-at-0 family, clang layout). Applied to all linked sources:
  **3,150 structs** in ~1,300 files (report: `build/port-host/wstruct_report.tsv`).
* `tools/port/cptr.py [--write] [--linked] FILE...`: raw slot casts in hand-written code,
  `*(T**)(E)` reads -> `((T*)fe10_p32(*(uint32_t*)(E)))`, whole-statement writes ->
  `*(uint32_t*)(E) = fe10_c32(v)`; skips compound assignments, address-of, macros, vptr stores
  of vptr-at-0 families. Applied: **~840 lines in 277 files**.
* `tools/port/slotfix.py [--write] FILE...`: compiler-driven follow-up: local `T**` variables
  that walk slots become `ptr32<T>*`; call arguments `fn(&o->slot)` to a `T**` parameter
  become `fn(fe10_slot(&o->slot))`, `fn(o->slot)` to a `T*&` parameter `fn(fe10_ref(o->slot))`.
* `endian.h`: `ptr32` got one `const volatile` conversion (volatile slots; two conversion
  functions made calls through function-pointer slots ambiguous), slot-to-slot assignment,
  explicit integer/bool conversions (`(int)slot` = the window address); `fe10_slot` /
  `fe10_ref` (temporary host copy written back at the end of the full expression).

### Generator (gen_data.py)

* New kind **`wii`**: every formerly `mixed` object (struct-like data with pointers) and the
  pointer tables listed in `tools/port/wii_data.txt` (tables read through converted structs:
  MsgTable, Names1/2, N3, SkillAct, Tb, IEnt) are emitted in the Wii layout at their Wii
  address: bytes as on disc, pointer words = native 32-bit window addresses. (43 objects.)
* **Pools** (`tools/port/wii_pools.txt`: `BASE ADDR SIZE`): Wii statics that code addresses as
  one object are placed as one block with Wii offsets. First user: the rS save pool
  `lbl_80427810` (SaveWork `lbl_80427820` at +0x10, SaveB `lbl_80429400`): the language byte
  at +0x1BC8 was written through the pool view and read through `lbl_80427820` (two separate
  bss placements before).

### Hand fixes

* rA `fn_800068A0.c` (TPL resource loader): host version keeps the TPL file big-endian in
  memory, relocates in place with 32-bit BE window addresses, writes the handle into a 32-bit
  slot; `tplGetTextureObject/B84` read the entries with `fe10_ld32/16`. Callers' `void**` prototypes
  -> `void*`.
* Map mesh collector `sceneryCollectAdjacent` takes `ptr32<Mesh>*`; its callers' local `Mesh* buf[16]` /
  `void* list[16]` became `ptr32` arrays (rK, rL, 14 files).
* rI shop macros (`ATS`, `PICK`, `curVal`): `void**` -> `ptr32<void>*`; swap / move helpers got
  `ptr32` overloads (`swp`, `mvR`, `mvRa`, `mvRj`).
* MSL locale copy in `os_min.cpp` is Wii layout (filled after the data alias exists).
* Ambiguous conditionals `c ? (T*)a : o->slot` -> explicit `(T*)o->slot`.

Compile state: all exact files compile (equiv 12 / wip 154 errors left, were 9 / 145; their
functions come from other copies). Stubs back at 447.

### Verification (round 3)

* `ppcheck.py`: 1,350 edited files, 1,428 preprocessed units, **identical 1,428**.
  WARN-CHUNKS 37 (informational: gen_tu.py on main resolves TARGET_PC as undefined now).
* `check_func.py` through wibo_guard, 3 parallel: 24 edited exact files (TPL loader, draw
  queue, rI shop macros, GCamera, mesh lists, 18 random) **24/24 MATCH**.
* `m1_check.sh`: PASS persons/jobs/items.

### Next (ranked)

1. **Big-endian file data read natively**: TPL and fonts done. The other 29 files read at boot
   (window/*.cms, RectDesc.bin, rect.bin, Mess/common.m, startup.cmb, facedata.bin, cp_data,
   FE10Growth/Conversation, HOME button resources) are loaded but their hand-written parsers
   still read them natively; they are not exercised yet because the loop idles before drawing
   / input. Next round: per format BE views (`FE10_BE16/32`, `bptr32` for relocated pointers),
   driven by the first title-screen work.
2. Pointer tables `T* lbl_X[]` (256 objects, host layout) vs. code that reads them by Wii
   offset: add to wii_data.txt + convert the declarations when a site shows up.
3. Graphics / input / sound (Aurora; needs approval of the download): the loop waits for them.
4. Remaining equiv/wip compile errors (12/154) where a function has no other copy.
