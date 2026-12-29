# M1 notes: headless FE10Data on the Mac

Status: **done**. `tools/port/m1_check.sh` builds `build/port/fe10data_dump` with Apple
clang (arm64, CMake + Ninja), runs the game's own table start-up `gameDatabaseLoad` natively on
the real `FE10Data.cms` (plus FE10Anim/FE10Effect/FE10Growth, which the same function
loads) and compares PersonData (461), JobData (171) and ItemData (296) with
`tools/formats/fe10data.py`: **PASS / PASS / PASS**, also in the
`-fsanitize=address,undefined` build (`m1_check.sh --sanitize`): no findings.

```
tools/port/m1_check.sh             # normal build (build/port), PASS/FAIL per table
tools/port/m1_check.sh --sanitize  # ASan+UBSan build (build/port-san)
build/port/fe10data_dump orig/RFEE01/files --table persons|jobs|items
```

`m1_check.sh` needs the MWCC build's dtk asm split (`build/RFEE01/asm`), which the data
generator reads.

## What runs natively

* All 50 functions of the closure of `gameDatabaseLoad` (`tools/port/closure.py`), compiled from
  their existing source files (whole files: 34 TUs), including the draft
  `wip/fn_8010A2FC.cpp` (JobData) and the `equiv/` versions.
* Functions the closure reaches only indirectly: the stream class methods behind the data
  vtables `lbl_80380940`/`lbl_803810B0` (`memRegionBegin`, `memRegionEnd`, ... in
  rJ `fn_800799AC.cpp`), the person/job/item constructors passed to
  `__construct_new_array` (`personRecordInit`, `jobRecordInit`, `itemRecordClear`).
* Start-up the host runs before `gameDatabaseLoad`, all game code: heap system init
  `heapSystemInit`, heap creation `heapCreate` (equiv), name-table init `residentSymbolTableInit`.
* LZ10: the game's own `lz77HeaderSize` (size) and `decompressLz77Stream` (decompressor, a `wip/`
  draft). Both drafts give byte-identical results to the Python reader.
* Host side (`port/rvl-extra/`): the file manager entry points reached by tail calls
  (`fileTableLoad` load, `fileTableDebugDump`, `fileListPurge`, `fileGroupSet`, in `dvd_folder.cpp`),
  and from the SDK/runtime: OSLockMutex/OSUnlockMutex (no-ops), MEM unit heap,
  MEMAllocFromExpHeapEx (bump allocator), MEMGetNextListObject, `__construct_new_array`,
  strcmp/strncpy (`os_min.cpp`). The real `fileTableLoad` is an async DVD/ARC/NAND queue
  with its own thread; it is P3 work (Aurora/nod). The game's lookup `fileTableFindByName` runs
  natively but finds no entries because the host loader registers none.
* Closure note: `closure.py` follows `bl` only. With tail calls (`b`) followed, the closure
  is 78 functions / 0x8F14 bytes and pulls in DVD, ARC, NAND, threads and messages.

## Pointer model chosen: compressed 32-bit pointers in a 4 GB window

All game memory (OS arena with the game heaps, loaded files, SDK heaps) is in one
4 GB-aligned window at `fe10_win` (`os_min.cpp`). A 32-bit pointer slot holds the offset
inside the window:

* the game's own `(u32)ptr` truncation already yields that offset, so the IS container
  relocation (`field += (u32)base`) works unchanged apart from byte order;
* u32 -> pointer needs `fe10_p32(v)` (0 stays NULL: the first 64 KB are never handed out);
* Wii-layout structs keep every offset: pointer members become `ptr32<T>` (host) / `T*`
  (MWCC) and most code using them compiles unchanged through implicit conversions.

Pointers to static data (DOL `.data`/`.rodata`, generated here as host globals) and to the
stack are **outside** the window and cannot be stored in a 32-bit slot; `fe10_c32()`
aborts if that is attempted. In M1 this happened once (`lbl_804CA4DC`).

Tested and rejected: real pointers below 4 GB. Linking with
`-Wl,-pagezero_size,0x100000` produces a binary that the arm64 macOS kernel kills at exec
(exit 137), as PORT_PLAN 5.3 expected.

Port types (`port/include/fe10/endian.h`, MWCC side reduces to plain types):
`be16`/`be32` (big-endian file fields), `ptr32<T>` (native 32-bit pointer slot),
`bptr32<T>` (big-endian pointer field in file data), `p32arg` (parameter type for
prototypes that declare a pointer as u32: one pointer member, so AAPCS64 passes it like a
pointer and the callee, defined with a real pointer parameter, receives the widened
value), `fe10_ld32/st32`, `fe10_p32/c32`, `FE10_PTRINT(p)`.
Byte-array wrappers need `alignas` (first bug found by the run: `SupItem` became 6 bytes
instead of 8).

## Portability fixes, by kind

59 `#if TARGET_PC ... #else <original> #endif` blocks in 30 files of `src/game` (530
inserted lines, the original code untouched in every `#else`), plus port-side code.
"Sites" below count source places that needed a change.

| Kind | Sites | Examples |
|---|---|---|
| Pointer width: pointer passed/returned as u32/s32 across TUs | 20 prototypes + 8 m2c functions | `void skillTableAddByName(void*, u32 id, ...)` in the loaders vs `skillTableAddByName(Slot*, void* id, ...)` -> `p32arg`; `extern char* bufReadBE32(void*)` vs definition returning `u32` -> `ptr32<char>` return; m2c `s32 personRecordByName(s32)` -> `void* personRecordByName(const char*)` |
| Pointer width: alignment arithmetic through u32 | 6 | `q = (u8*)((u32)nq & ~3)` -> `FE10_PTRINT` |
| Pointer width: static-data pointer into a 32-bit value | 1 | `(u32)lbl_804CA4DC` (points into the DOL data) |
| Pointer width: LP64 `long` | 2 headers | rJ/rD `types.h`: `typedef unsigned long u32` is 64-bit on the host |
| Struct layout: Wii layout kept, pointer members as `ptr32` | 9 | heap `Heap`/`Block` (2 copies; also walked by raw offset in m2c `heapBlockListsWalk`), skill `Slot` (3 copies, 18 slots at fixed offsets in the person/job structs; host size would overflow the 0xFC struct and `memset(sizeof)` in the constructor), job `Pair`, item `ItemN`, person `+0xdc` slot written as `SupData**` |
| Struct layout: allocation sizes tied to `sizeof` | 1 | name-table unit heap created with unit size 0x10 for a 32-byte host `Node` |
| Struct layout: one object, three views | 3 | stream object `MemStream` (rD) / `RdS` (rP) / m2c `streamInitRead` raw offsets, aligned to the host layout of rJ's `Block` (base 0, cur 8, size 0x10, owned 0x18, vt 0x20) |
| C++ object model | 1 + 4 vtables + 3 objects | MWCC puts the vptr after base-class data, clang first: `AT(r)` calls vtable slot 2 directly; data vtables (`lbl_80380940`, `lbl_803810B0`, ...) generated as host slot arrays without the 8-byte MWCC header; lock objects (`lbl_803CD828`, file-manager `sLock`) are constructed by the host because the Wii static initialisers are not run; file-manager statics were `static` in a header (one copy per TU) |
| Endianness: convert on load | 1 + helper | IS container header, pointer table and symbol tables swapped to host order once in `residentDataLink` (`fe10_isbin_meta_to_native`, `port/include/fe10/convert.h`); data stays big-endian |
| Endianness: native loads/stores of big-endian file data | 7 | relocation `+=`; `*(u32*)p` name pointers in `gameDatabaseLoad` (2); file stream pointer read/write in `gameDatabaseNoBattleTableResolve` (`bptr32` through `AT`); RelianceData `SupData`/`SupItem`, KiznaData `PairEnt`, TerrainData name pointer (`databaseTerrainHashAll`) |
| Endianness: overlapping views of runtime memory | 1 | item flags: `u64` at 0x38 in `ItemF`, two `u32` at 0x38/0x3C in `ItemN`; the low word moves from 0x3C (BE) to 0x38 (LE) |
| Data sections | generator | 125 objects generated (62 bss/sbss, 44 plain bytes, 12 pointer tables, 4 vtables, 3 mixed) + 99 abort stubs; 1 SDK object needed a typed host definition (`_current_locale`, `lbl_80393728`: its pointers lead to MSL ctype tables) |
| MWCC dialect | 2 + flags | 5 `asm` functions (`wordFill` word fill etc.) -> C fallbacks; implicit function pointer -> `void*` in C++ (`fn_8031FC48(sThread, fileTableWorkerThread, ...)`); flags `-fms-extensions` (truncating casts are warnings), `-fno-rtti`, `-Wno-register`; `__fabs/__abs` in `mwcc_compat.h`; `char` is signed on both (MWCC emits `extsb`), no flag needed |
| UB | 3 | m2c drafts that drop a tail call's result (`void fileLoadByName(...) { fileTableLoad(...); }`, also `heapAllocAligned`, `skillRecordByName`): works on PPC because r3 survives, garbage on arm64 |
| Bitfields | 0 | the compiled `NSlot` bitfields (fn_8010F64C.cpp) are not executed in M1 |

Latent, not fixed (not reached in M1): m2c `fileTableSetFlags` sets the flags of a file entry at
the Wii offset 0x50 (host `FE` has an 8-byte vptr); `SlotAdd` writes through NULL when a
list is full; generated "mixed" objects keep Wii addresses in their pointer words.

### What the compiler told us, and what it did not

Of the ~45 `src/game` sites, clang flagged about 10 (two compile errors, the alignment
casts, the relocation cast, `lbl_804CA4DC`). The other ~35 compiled silently and only
showed up as crashes or wrong data: cross-TU prototype mismatches, struct layouts, raw
offsets, big-endian loads, dropped return values. This is the main lesson for P2: the
work cannot be driven by compiler diagnostics.

### Data generator

`tools/port/gen_data.py` runs after the game/host objects are built: it collects what
`nm` reports as undefined, and for `lbl_*` data emits C from the dtk asm split (contents and
relocations) into `build/port/gen/` (never committed); for `fn_*`/SDK functions it emits
stubs that print their name (with the SDK name from `lib/map.json`) and abort. Rules:
bss doubled in size (host types may widen), relocation-free data as the original
big-endian bytes, all-pointer objects widened to host pointer arrays, MWCC vtables as host
slot arrays; mixed objects are reported. A `lbl_` name that `symbols.txt` knows under
another name (`_current_locale`) is found by address.

### Sanitizers

`-fsanitize=address,undefined` build: no findings in the M1 run. Limits: the window is
`mmap`ed, so ASan only sees the host part of it (file buffers and SDK heaps are poisoned
with red zones by `fe10_alloc`); the game's own heap allocator (`heapAllocBestFit`) carves its
blocks from the OS arena and is not instrumented; `-fwrapv` disables the signed-overflow
check. Before the layout fixes, `memset(p, 0, sizeof(JobA))` with 16-byte host slots would
have overrun the next person record inside the heap without any report.

## Prediction for P2 (whole game native)

Size ratio: game code is 0x2853B4 bytes, M1 0x44E4, about 150x. M1 needed ~45 source
sites (about one per 400 bytes of code). M1 is loader code, denser in file data than
average, so the estimate for the whole game is a few thousand sites (3,000-6,000), most of
them silent.

Whole-game measurements with the M1 flags (`clang -fsyntax-only` over the 2,614 non-draft
files of `src/game`):

* 103 files do not compile; 79 of them only because a function is passed where a
  `void*` is declared (130 calls); the rest: MWCC `asm` blocks (14 functions),
  `__builtin_va_info`, `alloca`, templates in `extern "C"`.
* 814 pointer/int cast warnings (`-Wpointer-to-int-cast` 419, `-Wint-to-pointer-cast` 174,
  `-Wvoid-pointer-to-int-cast` 146, `-Wint-to-void-pointer-cast` 75): each is a site.
* 1,096 m2c files with 269 `s32` parameters and 284 pointer-typed `M2C_FIELD` raw-offset
  accesses in 132 files (the `heapBlockListsWalk` pattern).
* 3,652 `virtual` declarations and 312 assignments of data vtables (`x->vt = lbl_...`):
  every class with virtuals and base data has the MWCC-vs-Itanium vptr placement problem
  seen in `AT()`. This is the largest structural risk.
* 404 bitfield declarations (MWCC allocates from the MSB, clang from the LSB; only a
  problem where the same byte is also read as an integer or comes from a file/save).

What P2 needs, based on M1:

1. **Keep the compressed-pointer model** and make it complete: the window must also hold
   the static data (generate `.data/.bss` into the window and access it through the
   generated symbols, or place the image in the window), and 32-bit function-pointer
   slots need a handle table. Without that, every `(u32)&lbl_X` is a crash.
2. **A cross-TU signature checker** before mass porting: compare every `extern`
   declaration of `fn_X` with its definition (the catalog in
   `docs/signatures/CATALOG.tsv` already has the shapes). Prototype mismatches were the
   largest silent category in M1 and a script finds them all.
3. **One header per shared struct**: `Slot`, `Heap/Block`, the stream object were each
   defined 2-3 times in different TUs; every copy needed the same fix.
4. **vtables**: generate all data vtables (done generically by `gen_data.py`) and fix the
   vptr placement per class family (declare the vtable pointer as a data member where
   MWCC has it, call slots through a macro), or give each class a TARGET_PC layout.
5. **m2c drafts**: retype `s32` pointer parameters and raw-offset pointer reads; check
   every `void` function that ends in a call for a dropped return value.
6. **File formats**: convert-on-load where the format is generic (IS containers done
   here), `be*`/`bptr32` structs for data used in place.
7. **Run-time testing per subsystem** with ASan on a host heap: the game heap should get an
   ASan-aware mode (allocate each block with the host allocator in the window, or poison
   free blocks) so overruns inside the game heap are reported.

The draft functions used here (`wip/fn_8010A2FC.cpp`, `wip/fn_8017F4C8.c`) behaved
correctly; this kind of test (native run vs. reader) is also a cheap behavioural check for
other drafts.

## Files

* `port/CMakeLists.txt`, `port/include/mwcc_compat.h`, `port/include/fe10/endian.h`,
  `port/include/fe10/convert.h`, `port/include/fe10/host.h`
* `port/rvl-extra/os_min.cpp`, `port/rvl-extra/dvd_folder.cpp`
* `port/tools/fe10data_dump.cpp`
* `tools/port/gen_data.py`, `tools/port/m1_compare.py`, `tools/port/m1_check.sh`

## MWCC build after the edits

All `src/game` edits are `#if TARGET_PC` blocks (no line of original code removed). Check
done on 2026-11-13: every one of the 2,061 MWCC translation units (`src/tu/**`) was
preprocessed with clang (`-E -P`, TARGET_PC undefined) from the original tree (`git
archive HEAD`) and from the edited tree: the token streams are identical, so the MWCC
input, and therefore the object code, is unchanged. The full `configure.py && ninja`
re-run in this worktree could not finish: every `wibo`/`mwcceppc` process on the machine
(including the main checkout's) sat in state `U` at 0 % CPU for over 20 minutes, so it was
stopped. The last completed build (18:42, before the first edit) passed the SHA-1 check.
Re-run `python3 configure.py && ninja` to confirm once wibo works again.
