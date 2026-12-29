# Cross-TU signature check (P2)

`tools/port/sigcheck.py` compares every declaration of every `fn_XXXXXXXX` / `lbl_XXXXXXXX`
symbol in `src/game` (exact files, `equiv/`, `wip/`) with its definition, with the types clang
sees in the host build (TARGET_PC=1, LP64). It is the "cross-TU signature checker" asked for in
M1_NOTES ("Prediction for P2", item 2). Output: `build/port/sigcheck.tsv`, one row per
(symbol, declaring file/line, class): declared type, definition type and file, detail per slot,
and a fix category. No source was changed in this step.

## How to run

```
tools/port/sigcheck.py                    # whole game, writes sigcheck.tsv and the summary below
tools/port/sigcheck.py --symbol fn_8010B228 --files 'src/game/rP_*'   # filtered -> build/port/sigcheck/
tools/port/sigcheck.py --orig             # original code (TARGET_PC undefined) -> build/port/sigcheck/
tools/port/sigcheck.py --validate-m1      # M1 check, writes the M1 section below
tools/port/sigcheck.py --cflags=-fms-compatibility   # experiment with extra clang flags
```

Runtime on this Mac (16 cores, `--jobs` default = CPU count, clang under `nice`): 20-30 s cold
for all 3,529 files, 5 s warm. Per-file results are cached in `build/port/sigcheck/{pc,orig}/`
keyed by file content + hash of all headers + script + flags. Python 3.9 stdlib + clang only.

## Method (short)

* clang with the M1 host flags (`-fms-extensions -include mwcc_compat.h -Isrc -Iport/include`,
  `-std=gnu99` / `-std=gnu++17 -fno-rtti`) and `-ast-dump -ast-dump-filter=_8
  -ast-dump-decl-types -fdump-record-layouts-complete`: every `fn_`/`lbl_` declaration with
  its full type tree (typedefs, elaboration, decay resolved to canonical types), the bodies of
  definitions, and the host layout of every complete record. For `.cpp`, a JSON dump with the
  same filter gives the mangled name (C vs C++ linkage).
* Records are compared by name and host layout (size, alignment, direct member offsets and
  pointer-ness). `p32arg` counts as a pointer, `ptr32<T>`/`bptr32<T>`/`be32` as `u32` (M1 types).
* Parameters are compared per register class (integer/pointer and float sequences separately),
  as PPC and AAPCS64 both assign them independently: `(f32, s32)` vs `(s32, f32)` is ok.
* Calls through unprototyped declarations (m2c `M2C_UNK fn_X();`) are judged by the argument
  types at each call; `float` arguments are promoted to `double` there (`float-promo`).
* A return-type mismatch only counts when some call in that file uses the result.
* Definition chosen: exact file, else `equiv/`, else `wip/`. Data defined only in asm: the
  declaration that fits the asm object best (dtk split: pointer words or not, size) is the
  reference; `u32` declarations of objects that hold relocations are `ptr-int`.
* "Definition looks wrong" (`fix=def`): body evidence (an integer parameter is cast to a
  pointer, a pointer is returned as an integer) or a majority vote (at least 2 and half of the
  prototyped declarations have a pointer where the definition has a 32-bit integer, or use a
  return value the definition does not produce). Declarations that say `s32` where the
  definition has a pointer never vote against the definition (m2c callers say `s32` for
  everything).

Limitations: calls made from functions whose name does not contain `_8` (C++ methods with
real names) are not seen, so "result used" is assumed there; a header declaration seen from
several TUs is judged once; record identity is by name, so unrelated structs sharing a short
name (`W`, `Sc`, `Ent`) are compared as if they were the same; files with parse errors keep
their (partly unreliable) declarations in the statistics.

## Summary (generated)

<!-- AUTOGEN SUMMARY-PC BEGIN -->
Mode: pc; files analysed: 3530 (2614 exact, 356 equiv, 559 wip); clang time 2 s with 16 jobs.
Symbols declared: 13322 (9595 fn_, 3727 lbl_); with a C definition: 9211; declarations compared: 66510 (ok 50269, findings 16241).
C++-mangled symbols (some declaration has C++ linkage): 449; linkage mismatches: 485 rows.

### Findings per class

| class | tier | rows | symbols | rows in non-draft files | fix: auto / auto+fwd / header / def / draft-def / conflict / nodef / call |
|---|---|---|---|---|---|
| ptr-int | critical | 1672 | 462 | 147 | 784 / 671 / 25 / 35 / 39 / 46 / 72 / 0 |
| fnptr-int | critical | 17 | 6 | 0 | 5 / 12 / 0 / 0 / 0 / 0 / 0 / 0 |
| arr-ptr | critical | 12 | 5 | 2 | 9 / 0 / 3 / 0 / 0 / 0 / 0 / 0 |
| struct-byval | critical | 242 | 49 | 117 | 24 / 24 / 129 / 0 / 1 / 64 / 0 / 0 |
| ret | critical | 60 | 26 | 16 | 25 / 32 / 0 / 2 / 0 / 0 / 1 / 0 |
| arity | critical | 8 | 7 | 6 | 1 / 3 / 1 / 0 / 1 / 0 / 2 / 0 |
| float-int | critical | 92 | 30 | 35 | 3 / 1 / 0 / 0 / 0 / 85 / 3 / 0 |
| linkage | critical | 485 | 401 | 30 | 394 / 0 / 0 / 0 / 90 / 1 / 0 / 0 |
| struct-size-diff | layout | 3635 | 848 | 2351 | 0 / 3257 / 272 / 36 / 0 / 11 / 59 / 0 |
| struct-layout-diff | layout | 441 | 103 | 267 | 0 / 404 / 22 / 7 / 0 / 1 / 7 / 0 |
| struct-opaque | layout | 42 | 37 | 41 | 0 / 23 / 2 / 17 / 0 / 0 / 0 / 0 |
| struct-raw | layout | 1062 | 85 | 693 | 7 / 0 / 829 / 0 / 0 / 0 / 226 / 0 |
| struct | layout | 815 | 218 | 551 | 0 / 354 / 244 / 0 / 0 / 31 / 186 / 0 |
| int-width | minor | 4460 | 641 | 2551 | 2101 / 2233 / 4 / 0 / 0 / 12 / 110 / 0 |
| float-width | minor | 18 | 7 | 12 | 2 / 4 / 0 / 0 / 0 / 0 / 12 / 0 |
| fnptr-void | minor | 144 | 44 | 104 | 28 / 111 / 0 / 0 / 0 / 0 / 5 / 0 |
| fnptr-sig | minor | 6 | 3 | 6 | 4 / 2 / 0 / 0 / 0 / 0 / 0 / 0 |
| arity-extra | minor | 736 | 170 | 430 | 599 / 129 / 4 / 0 / 0 / 0 / 4 / 0 |
| ret-ignored | minor | 2191 | 508 | 1439 | 1358 / 754 / 0 / 0 / 0 / 5 / 74 / 0 |
| fn-as-data | minor | 54 | 47 | 52 | 38 / 16 / 0 / 0 / 0 / 0 / 0 / 0 |
| noproto | minor | 49 | 27 | 34 | 0 / 0 / 0 / 0 / 0 / 2 / 32 / 15 |

### Per region (rows; critical / layout / minor)

| region | critical | layout | minor | ptr-int | files with findings |
|---|---|---|---|---|---|
| auto | 11 | 136 | 186 | 9 | 252 |
| rA | 73 | 298 | 277 | 41 | 93 |
| rB | 40 | 644 | 333 | 30 | 106 |
| rC | 5 | 56 | 10 | 0 | 7 |
| rC2 | 23 | 255 | 130 | 13 | 62 |
| rD | 98 | 142 | 347 | 76 | 40 |
| rE | 122 | 455 | 445 | 71 | 118 |
| rF | 353 | 627 | 1077 | 235 | 221 |
| rG | 127 | 617 | 280 | 66 | 178 |
| rH | 65 | 293 | 202 | 11 | 128 |
| rI | 312 | 413 | 898 | 252 | 280 |
| rJ | 36 | 20 | 66 | 8 | 37 |
| rK | 249 | 725 | 851 | 182 | 73 |
| rL | 181 | 257 | 238 | 100 | 72 |
| rM | 340 | 179 | 856 | 281 | 86 |
| rN | 144 | 80 | 292 | 76 | 139 |
| rO | 134 | 297 | 287 | 60 | 51 |
| rP | 40 | 66 | 89 | 24 | 40 |
| rQ | 129 | 172 | 310 | 100 | 71 |
| rR | 50 | 48 | 154 | 16 | 42 |
| rS | 14 | 34 | 78 | 9 | 42 |
| rT | 42 | 181 | 252 | 12 | 28 |

### Fixability (critical + layout rows)

* `auto`: 1252 -- declaration can be rewritten from the definition
* `auto+fwd`: 4781 -- same, plus a forward declaration of a record name
* `header`: 1527 -- needs the definition's record type (shared header)
* `def`: 97 -- definition looks wrong (int parameter cast to pointer / pointer returned as int)
* `draft-def`: 131 -- the only C definition is a wip/ draft (its signature may be the wrong side)
* `conflict`: 239 -- several C definitions disagree
* `nodef`: 556 -- no C definition (asm data or majority of declarations)
* `call`: 0 -- call through an unprototyped declaration

### Top 40 symbols by critical/layout declarations

| symbol | bad decls | classes | definition | def type |
|---|---|---|---|---|
| lbl_803CAB38 | 476 | struct-raw 420, struct-size-diff 55, struct-opaque 1 | src/game/rJ_800799AC/fn_8008D91C.cpp | `struct FlagTable` |
| lbl_803EC898 | 268 | struct-raw 146, struct-size-diff 120, arr-ptr 2 | src/game/rJ_800799AC/fn_8008E1B0.cpp | `struct MapInfo` |
| lbl_804CB5B8 | 214 | struct 210, struct-size-diff 3, struct-layout-diff 1 | src/game/rI_801DD7D4/fn_801DE85C.cpp | `struct IN*` |
| lbl_803C8E80 | 205 | struct-raw 167, struct-size-diff 37, struct-opaque 1 | src/game/rG_800A3D88/battle.h | `struct SceneGlobal` |
| gfxSetColourPacked | 144 | struct 91, struct-byval 53 | src/game/rJ_800799AC/fn_8007DEE4.cpp | `void(struct fe10_rgba)` |
| itemSlotAttrsPtr | 100 | struct-layout-diff 65, struct-size-diff 27, struct 8 | src/game/rP_80105B04/fn_801116B8.cpp | `struct Flags2*(struct FSlot*)` |
| lbl_803CA870 | 96 | struct-raw 85, ptr-int 11 | asm:bss | `u8[304]` |
| lbl_803E7290 | 91 | struct-raw 84, struct 5, struct-layout-diff 2 | src/game/rI_801DD7D4/fn_801DE450.cpp | `struct Icons` |
| gfxStateLoadTexture | 84 | ptr-int 73, struct-size-diff 6, struct 4, struct-layout-diff 1 | src/game/rJ_800799AC/fn_8007DEE4.cpp | `void(struct Mat8*, u16)` |
| gameDataSettingsPtr | 83 | struct-size-diff 65, struct-layout-diff 16, ptr-int 2 | src/game/rC2_8005259C/fn_80060728.cpp | `struct Opt44*(struct GameData*)` |
| procCreate | 62 | struct-size-diff 46, ptr-int 16 | src/game/rJ_800799AC/fn_80081050.cpp | `struct Proc*(void*, struct Proc*)` |
| gfxSetStateCallback | 54 | ptr-int 53, fnptr-int 1 | src/game/rJ_800799AC/fn_8007DEE4.cpp | `void(s32, s32)` |
| tplEntryQuadDraw | 49 | struct-byval 32, struct 17 | src/game/rF_8017F400/equiv/fn_801BC88C.cpp | `void(void*, s32, struct GXColor2, s32, u32, f32, f32, f32, f32, f32, f32, f32, f` |
| gfxSetVertexColours | 44 | struct 18, struct-byval 17, struct-layout-diff 9 | src/game/rJ_800799AC/fn_8007DEE4.cpp | `void(struct fe10_rgba, struct fe10_rgba, struct fe10_rgba, struct fe10_rgba)` |
| lbl_804CB810 | 42 | struct-size-diff 35, struct-layout-diff 7 | src/game/rI_801DD7D4/fn_801E7218.cpp | `struct Un*` |
| easeOutCurve | 41 | float-int 41 | src/game/rA_800068A0/wip/fn_8001EBC8.c | `s32(s32, s32, s32, s32, s32)` |
| gActorOwnerClip | 39 | struct-size-diff 34, struct-layout-diff 5 | src/game/rA_800068A0/fn_80006CF8.c | `struct GRes44*(struct GActor*)` |
| recordListAt | 38 | struct-size-diff 38 | src/game/rK_800CF8BC/fn_800CF8BC.cpp | `struct TileEntry*(struct TileList*, s32)` |
| unitEffectiveMaxHp | 37 | struct-size-diff 36, ptr-int 1 | src/game/rH_80112B48/fn_80122460.cpp | `s16(struct Unit*)` |
| unitMapPositionRefresh | 36 | struct-size-diff 36 | src/game/rE_800E5DE4/fn_800F3360.c | `void(struct MapUnit*)` |
| sceneryRootGet | 34 | struct-size-diff 31, struct-layout-diff 3 | src/game/rL_80133EB4/fn_small.cpp | `struct Sc*()` |
| procFindByScript | 32 | struct-size-diff 32 | src/game/rJ_800799AC/fn_80083174.cpp | `struct Proc*(void*)` |
| gActorFindBoneByName | 30 | struct-size-diff 27, ptr-int 3 | src/game/rA_800068A0/fn_80006CF8.c | `s32(struct GActor*, s8*)` |
| moveSessionStartForUnit | 30 | struct-layout-diff 21, struct-size-diff 9 | src/game/rT_80026898/fn_80044284.cpp | `void(struct CmdState*, struct Unit*)` |
| residentSymbolFind | 29 | ptr-int 29 | src/game/rO_80065D64/fn_80075AC0.cpp | `void*(s8*)` |
| spriteCreateActive | 29 | struct-size-diff 24, ptr-int 5 | src/game/rJ_800799AC/fn_80081050.cpp | `struct Proc*(void*, struct Proc*)` |
| fxEntityJointPosition | 29 | struct-size-diff 29 | src/game/rG_800A3D88/fn_800B4000.cpp | `s32(struct ChP*, s32, struct Vec*, s32, s32)` |
| itemSlotClear | 28 | struct-layout-diff 23, struct 5 | src/game/rP_80105B04/fn_80110D38.cpp | `void(struct CSlot*)` |
| skillTableHasName | 27 | ptr-int 27 | src/game/rH_80112B48/fn_8011B32C.cpp | `s32(struct Slot*, void*)` |
| gfxSetChannelMaterialColorCached | 26 | struct 19, struct-byval 7 | src/game/rA_800068A0/fn_80021754.c | `void(s32, struct GXColor8)` |
| unitIndexOfItem | 26 | ptr-int 26 | src/game/auto/80120000/fn_8012C9BC.c | `s32(s8*, u32)` |
| effectSetAngleYOrRandom | 25 | struct-size-diff 24, struct-opaque 1 | src/game/rK_800CF8BC/fn_800E1E00.cpp | `void(struct ModelProc*, f32)` |
| unitFindByPersonName | 25 | ptr-int 21, struct-size-diff 4 | src/game/rH_80112B48/fn_8012BA20.cpp | `struct Unit*(void*)` |
| effectNodeCreateByName | 24 | struct-size-diff 17, ptr-int 6, struct-opaque 1 | src/game/rK_800CF8BC/fn_800E1E00.cpp | `struct ModelProc*(s8*, void*)` |
| effectNodeCreateByNameOnScreen | 24 | struct-size-diff 19, ptr-int 5 | src/game/rK_800CF8BC/fn_800E1E00.cpp | `struct ModelProc*(s8*, void*)` |
| unitSupportIndexOfUnit | 24 | struct-size-diff 23, linkage 1 | src/game/rH_80112B48/fn_8012E944.cpp | `s8(struct SUnit*, struct SUnit*)` |
| battleFighterSlotAddress | 24 | struct-size-diff 24 | src/game/rF_8017F400/fn_801CFA90.cpp | `struct EQ*(struct SK*, s32)` |
| mapCursorSetTilePos | 23 | struct-size-diff 19, ret 3, struct-opaque 1 | src/game/rC2_8005259C/fn_800620A8.cpp | `void(struct GD*, f32, f32)` |
| effectSetPositionFromVec | 23 | struct-size-diff 14, struct-byval 5, struct 4 | src/game/rK_800CF8BC/fn_800E1E00.cpp | `void(struct ModelProc*, struct Vec*)` |
| lbl_803C8DA0 | 23 | struct-raw 10, struct-size-diff 6, struct 6, struct-layout-diff 1 | asm:bss | `struct Roll` |

### Definitions that look wrong (integer parameter used as pointer, pointer returned as int)

* body evidence (integer parameter cast to a pointer, or pointer returned as integer): 329 definitions, 39 of them with findings
* majority vote (at least 2 and half of the prototyped declarations have a pointer where the definition has a 32-bit integer, or use a value the definition does not return): 8 definitions (0 in auto/, 1 in wip/)
* symbols with several C definitions that disagree critically: 45

### Struct copies with diverging host layouts (top 30 names)

589 record names are defined in more than one file with different host layouts (names compared, so unrelated structs that share a name are counted too).

| record | layouts | files | host sizes |
|---|---|---|---|
| Sc | 27 | 75 | 1, 4, 10, 12, 16, 32, 53, 80, 88, 96, 104, 112, 136, 152, 184, 192 |
| W | 22 | 62 | 4, 8, 12, 14, 40, 64, 72, 80, 88, 104, 112, 128, 144, 152, 168 |
| Slot | 20 | 146 | 8, 12, 16, 24, 40, 48, 56, 64, 68 |
| Ent | 19 | 29 | 4, 6, 8, 12, 16, 24, 28, 58, 64, 72, 88, 128, 724 |
| Ctx | 18 | 48 | 19, 24, 32, 40, 44, 48, 52, 56, 64, 72, 80, 184, 216 |
| Cam | 18 | 48 | 10, 12, 20, 36, 80, 97, 108, 120, 124, 224, 248, 336, 2384 |
| Unit | 17 | 530 | 8, 256, 280, 296, 600, 728, 736, 792, 1024, 1096, 1104, 1128, 1240 |
| Item | 17 | 169 | 4, 8, 16, 24, 32, 40, 48, 56, 64 |
| It | 16 | 44 | 8, 16, 24, 32, 33, 34, 38, 40, 226 |
| MV | 14 | 25 | 8, 80, 88, 96, 136, 144, 152, 200, 352 |
| Roll | 14 | 22 | 64, 72, 163, 164, 165, 166, 168, 176, 184, 208, 216 |
| Eff | 13 | 93 | 24, 40, 48, 56, 64, 80, 96, 104, 152, 168, 240 |
| Ev | 13 | 29 | 4, 5, 8, 20, 22, 24, 32, 52, 96, 104, 128 |
| Rec | 13 | 16 | 16, 24, 32, 88, 96, 112, 120, 136, 200, 912 |
| MM | 13 | 16 | 96, 139, 144, 178, 256, 276, 288 |
| Proc | 12 | 184 | 47, 85, 88, 100, 108, 112, 120, 128, 152, 216 |
| Mdl | 12 | 80 | 4, 56, 92, 96, 104, 124, 132, 144, 152, 156, 240 |
| Win | 12 | 27 | 16, 32, 40, 48, 56, 68, 88, 208, 260, 336, 344 |
| Obj | 12 | 26 | 8, 12, 16, 40, 48, 56, 96, 130, 176, 208 |
| UX | 11 | 34 | 220, 248, 280, 904, 1016, 1024 |
| RangeState | 11 | 33 | 8, 304, 312 |
| Bat | 10 | 18 | 10, 96, 104, 168, 176, 184, 224 |
| O | 10 | 17 | 8, 16, 69, 78, 80, 88, 112, 136 |
| LW | 10 | 14 | 8, 48, 64, 96, 120, 128, 152, 168, 176 |
| BU | 9 | 31 | 304, 1184, 1200, 1312, 1360, 1416 |
| Un | 9 | 21 | 24, 240, 248, 256, 264, 1016, 1024 |
| BtlProc | 9 | 19 | 56, 72, 80, 88, 96 |
| GD | 9 | 17 | 48, 88, 104, 159, 2328, 2349, 2364, 2384, 2904 |
| Body | 9 | 15 | 119, 168, 184, 192, 200 |
| MU | 9 | 11 | 216, 260, 272, 280, 301, 312, 1008 |

### Files clang cannot parse

153 files with errors (0 non-draft). First error by kind: other 135, MWCC asm block 6, MWCC absolute-address variable (`x : 0xCC008000`) 5, templates in extern "C" 5, redefinition / conflicting types 2.


Most common `other` first errors: unknown type name 'X' (114); use of undeclared identifier 'X' (15); call to implicitly-deleted default constructor of 'X' (2); invalid digit 'X' in decimal constant (1); 'X' file not found (1); redeclaration of 'X' with a different type: 'X' (aka 'X') vs 'X' (1).

Their declarations are still analysed (clang keeps the AST), but types that failed are
unreliable. Full list with first error: `build/port/sigcheck/errors-pc.tsv`.
<!-- AUTOGEN SUMMARY-PC END -->

## Findings for the shared-header plan: top 10 structural problems

1. **Global data objects viewed as raw bytes in hundreds of files** (`struct-raw`, 1,062 rows,
   85 symbols): `lbl_803CAB38` (`struct FlagTable`, rJ `fn_8008D91C.cpp`; 476 declarations:
   331 `u8[]`, 63 `u8[2440]`, 25 `s8[]`; FlagTable itself has 9 layouts in 83 files, host sizes
   1880/2392/2960), `lbl_803EC898` (`MapInfo`, 268), `lbl_803C8E80` (`SceneGlobal`, rG
   `battle.h`, 205), `lbl_803E7290` (`Icons`, 91), `lbl_803CA870` (asm-only 304-byte bss seen as
   `RangeState`/`MoveState`/`u8*[]`, 96). Raw byte offsets stay right only while the host layout
   equals the Wii layout, so these objects need one shared header each with a Wii-layout struct
   (static_assert'ed offsets) and the byte views replaced.
2. **Unit object family** (struct-mismatch rows naming it: `Unit` 501, `MapUnit` 387, `BUnit`
   122, `SUnit` 58, `UX`/`Un`): `Unit` alone has 17 host layouts in 530 files (sizes 8 ... 1240).
   The single most important shared header.
3. **Other widely copied structs**: `GActor` (rA graphics actor, 233 rows), `Proc` (process,
   147; 12 layouts / 184 files), `FSlot`/`Slot` (skill slots, 165; `Slot` 20 layouts / 146 files,
   the M1 `Slot` problem everywhere), `ModelProc` 118, `MapInfo`/`Map` 214, `CmdState` 97,
   `GameData`/`Opt44` (`gameDataSettingsPtr`, 85), `Item` (16 layouts / 169 files), `TileList` 49.
4. **Input/pad pointer `lbl_804CB5B8`**: one `IN*` global declared as 10+ different struct
   pointer types (`Pad*` 101, `VO0N*` 34, `Pad5B8*` 24, ...): 215 `struct` rows.
5. **m2c definitions that take pointers as `s32`** (or drop a returned pointer): 112 definitions
   in `auto/` by majority vote, e.g. `itemRecordByName void(s32)` (91 decls, the M1 pattern),
   `heapAllocActive s32(s32)` (87), `itemSlotDtor` (71), `itemSlotClearReturnSelf` (53), `heapAllocFileCacheMode` (49),
   `effectTaskFindById` (38), `eventParentGet void()` whose callers use a result (36). Fixing the
   definition removes all rows of the symbol at once.
6. **Hand-written definitions with integer slots for pointers**: e.g. rJ `gfxSetStateCallback(int, int)`
   stores a callback and its data pointer into a struct (102 of 102 declarations pass
   pointers/function pointers), rJ GX helpers `gfxStateLoadTexture`/`gfxStateLoadSheetTexture` (called with `s32`
   from m2c files: 165 + 58 rows), `filePreloadByName` (84), `fileTableReleaseByHandle void(u32)` (43). 266
   definitions in all carry `fix=def` (241 non-draft).
7. **Colour/vector structs passed by value vs pointer** (`struct-byval`, 346 rows, 54 symbols):
   `gfxSetColourPacked void(u8*)` is declared `void(struct C4)`/`void(struct Color)` in 91 files,
   `gfxSetVertexColours`, `colourRgbaLerp(GXColor, GXColor, f32)` vs `(C4*, C4*, f32)`,
   `missIconSpawn(Vec, ...)` vs `(Vec*, ...)`. PPC EABI passes structs by reference, so this works
   on the Wii and breaks on arm64 (and a 4-byte colour in a register is byte-swapped against a
   `u32`). Needs one `GXColor`-style header and a decision per function.
8. **LP64 `long`**: `src/game/rC2_8005259C/base.h` still has `typedef unsigned long u32;
   typedef signed long s32;` (42 files include it): every `u32`/`s32` there is 64-bit on the host
   (rJ/rD `types.h` were fixed in M1 under TARGET_PC, one wip file has its own copy). Few
   signature rows show it (32 `int-width` rows with 64-bit ints) because the damage is inside
   those files' struct layouts. One-line TARGET_PC fix, as in rJ/rD.
9. **Unprototyped m2c calls**: 1,766 declarations `M2C_UNK fn_X();` in 613 files (`fix=call`): 534
   critical rows (pointer passed as `s32`, result of a `void` function used, wrong argument
   count) and 37 `float-promo` rows where an `f32` argument travels as `double`
   (e.g. `mapCursorSetTilePos(GD*, f32, f32)` from `auto/80040000/fn_800432A4.c`): works on PPC
   (FPRs hold doubles), garbage on arm64. Every `auto/` file needs real prototypes.
10. **Asm-only pointer globals declared `u32`**: `lbl_804CA4EC` (22), `lbl_804CA5C0` (19),
    `lbl_804CA5A8` (16); 456 `nodef` ptr-int rows in all: the asm object holds a relocation
    but C reads it as an integer. These must become pointer types (and the generated data
    widened, as gen_data.py already does for all-pointer objects).

Also seen: 483 linkage mismatches (C vs C++ symbol; 453 of them in drafts, which declare
outside `extern "C"`), 43 symbols with several C definitions that disagree critically (mostly
an exact file vs a `wip/` draft, e.g. `easeOutCurve` whose only C definition is an all-`s32`
wip draft while 41 callers pass floats), 54 functions declared as byte arrays to take their
address (`fn-as-data`, harmless on the host but they need the function-pointer handle table
when stored in 32-bit slots).

## Proposal: how to fix each class

Counts are rows in non-draft files (critical: 3,977 rows in 1,274 files / 1,236 symbols;
layout: 3,653 rows; minor: 4,592 rows).

| class | proposal | rough size |
|---|---|---|
| `ptr-int`, `fnptr-int`, `ret`, `arity`, `float-int` with fix `auto`/`auto+fwd` | **automatic rewrite under `#if TARGET_PC`**: replace the local prototype by the definition's (canonical types, plus `struct X;` forward declarations), original kept in `#else`. A generator can emit these from sigcheck.tsv; the MWCC preprocessed-token check of M1 proves the Wii build unchanged. Where the caller keeps passing a 32-bit value, use `p32arg` (as in M1) instead of retyping the callers | ~1,600 rows (649 auto + 962 auto+fwd) |
| any critical with fix `def` | **fix the definition first** (retype the m2c `s32` parameter / return to the pointer type, or return the tail call's result), then re-run: most declarations then become ok | 1,363 rows, 241 definitions |
| fix `call` (unprototyped m2c calls, `float-promo`) | **automatic**: generate prototypes for `auto/` files from the definitions (or a shared `auto/protos.h`); 37 float-promo rows disappear with them | 534 critical + 908 minor rows |
| fix `nodef` (asm-only data and SDK/asm functions) | **shared header** for the data objects (types from the asm split: pointer tables, vtables); SDK functions (`fn_803xxxxx`) get their real SDK prototypes from `lib/` | 299 critical rows |
| `struct-raw`, `struct-size-diff`, `struct-layout-diff` (same-named copies), fix `header` | **shared headers** per struct family (items 1-4 above), Wii layout kept with `ptr32` members where the layout is fixed (M1 pattern) | ~3,600 rows, about 30 struct families cover most of them |
| `struct-byval` | **manual**: decide per function whether it takes the struct by value or a pointer (look at the asm), then one shared colour/vector header | 187 rows, 54 symbols |
| `struct`, `struct-opaque` (different names, same size) | **mostly automatic** with `auto+fwd` (point the declaration at the definition's struct name) once the shared headers exist; otherwise harmless for the ABI | 484 rows |
| `conflict`, `draft-def` | **manual**: pick the right definition (asm decides), delete/repair the draft's signature | 139 rows |
| `linkage` | **automatic**: wrap the drafts' declarations in `extern "C"` | 30 non-draft rows |
| `int-width`, `float-width`, `arity-extra`, `ret-ignored`, `fnptr-void` | **automatic, low priority**: same generator as the first line; only `int-width` with 64-bit `long` (rC2 `base.h`) is urgent | 4,592 rows |

## Files clang cannot parse, and the compat fix

The run reproduces M1's number: 103 of 2,614 non-draft files fail (326 of 3,529 with drafts).
78 non-draft files fail only because a function is passed or assigned where `void*` is declared
(C++ forbids the implicit conversion; MWCC allows it). **`-fms-compatibility` accepts it**:
with that flag only 23 non-draft files fail, and for every file that parses in both modes the
declarations and record layouts are identical (checked over all 3,529 files; `_MSC_VER` is not
defined by it). Proposal: add `-fms-compatibility` to `FE10_GAME_FLAGS` in `port/CMakeLists.txt`
(and to `COMMON` in sigcheck.py) -- not applied here. The remaining 23: MWCC `asm` blocks (7),
absolute-address variables `x : 0xCC008000` (2, WGPIPE), templates inside `extern "C"` (5),
`__builtin_va_info` (3), `__alloca` (2), `operator new(u32)` (2: needs `size_t`), a C++
`case` jumping over an initialisation (1), an unnamed struct defined in a return type (1).
Each is a small `#if TARGET_PC` edit or a compat-header macro (`__alloca` -> `__builtin_alloca`,
`__builtin_va_info` -> `va_start`, `size_t` for operator new).



## M1 validation

`--validate-m1` analyses the 27 source files with `#if TARGET_PC` blocks twice: as they are and
with TARGET_PC undefined (a copy of `mwcc_compat.h` without the define first on the include
path). The symbols whose declarations differ between the two runs are the ones M1 retyped.
In the original code 24 of them are flagged (the M1 prototype fixes: `skillTableAddByName`,
`bufReadBE32`, `personRecordByName`, `fileLoadByName`, `heapAllocAligned`, ...); with TARGET_PC=1, 18 of
those are ok. The 6 still flagged are real leftovers outside the M1 path, not tool errors:
`fileTableLoad` returns `u32` in the game's definition (M1 replaced it host-side), `fn_8030E344`/
`fn_8030E3F4`/`fn_80320548` are SDK functions without a C definition (M1 implements them in
`port/rvl-extra`, the game's declarations still disagree with each other), and
`residentDataFindByName`/`fileTableFindByName` are declared `(u32)` in M1 files (`rD fn_80089AA8.cpp:243`,
`rI fn_802383F4.cpp:176`) for functions that take a `char*` -- code M1 does not execute.

<!-- AUTOGEN M1 BEGIN -->
M1 validation: 27 files with TARGET_PC blocks, 47 symbols whose declarations differ between TARGET_PC=1 and the original code.
* original code (TARGET_PC undefined): 24 of them flagged (43 critical/layout rows in M1 files)
* TARGET_PC=1: 6 of them still flagged (9 rows)

| symbol | original: classes | TARGET_PC=1: classes |
|---|---|---|
| mainThreadGet | ok | ok |
| residentSymbolAdd | ptr-int 4 | ok |
| residentSymbolFind | ptr-int 2 | ok |
| residentDataFindByName | ok | ptr-int 1 |
| heapArenaFreeSize | ok | ok |
| heapCreate | ok | ok |
| fn_80079150 | ok | ok |
| heapAllocMain | ok | ok |
| heapAllocAligned | ret 3 | ok |
| heapAllocAlignedTail | ok | ok |
| randomSeedFromTick | ok | ok |
| randStir | ok | ok |
| streamInitRead | ptr-int 1 | ok |
| streamInitFile | ok | ok |
| streamWriteU32Be | ok | ok |
| heapReleaseHookNop | ok | ok |
| bufReadBE32 | ptr-int 1 | ok |
| personRecordByName | ptr-int 2 | ok |
| skillRecordByName | ptr-int 3 | ok |
| terrainRecordById | ptr-int 2 | ok |
| weaponTypeFromName | ptr-int 2 | ok |
| itemUseKindFromId | ptr-int 1 | ok |
| itemFlagKeywordParse | ptr-int 1 | ok |
| classTagsAddByName | ok | ok |
| classTagBitFromName | ptr-int 1 | ok |
| weaponRankFromName | ptr-int 1 | ok |
| itemWeaponRankArrayFromName | ptr-int 3 | ok |
| affinityIndexFromName | ptr-int 1 | ok |
| skillTableAddByName | ptr-int 3 | ok |
| fileTableLoad | ptr-int 1 | ptr-int 1 |
| fileTableFindByName | ptr-int 2 | ptr-int 1 |
| fileLoadByName | ptr-int 2 | ok |
| fileTableSetFlags | ptr-int 2 | ok |
| fn_8030E344 | ptr-int 1 | ptr-int 3 |
| fn_8030E3F4 | ptr-int 2 | ptr-int 2 |
| fn_8031C044 | ok | ok |
| fn_8031E5B8 | ok | ok |
| fn_8031F69C | ok | ok |
| fn_80320548 | ok | ptr-int 1 |
| fn_80322F58 | ok | ok |
| lbl_803810B0 | ok | ok |
| lbl_804CB5D8 | ok | ok |
| lbl_804CB5E0 | ok | ok |
| lbl_804CB5F4 | ok | ok |
| lbl_804CB700 | ok | ok |
| lbl_804CB7B0 | ptr-int 1 | ok |
| lbl_804CBF40 | ptr-int 1 | ok |
<!-- AUTOGEN M1 END -->

## Progress notes
- 2026-11-13: tool written and run over the whole tree (20-30 s cold); M1 validation done;
  `-fms-compatibility` experiment done; summary and proposal written. Nothing in `src/game`
  changed.

## P2 step 2: mechanical fixes

Status: **done** (2026-11-14). The summary above (AUTOGEN) is the state after step 2; the
before state is commit d22904dd (`build/port/sigfix/before.tsv`).

Scope agreed with the build thread: `#if TARGET_PC` / `#else <original> #endif` edits in
`src/game/**` only, no shared headers yet; MWCC input proven unchanged with
`tools/port/ppcheck.py`; a sample of exact files re-checked with `tools/check_func.py`.

### Tools

* `tools/port/sigfix.py`: sigcheck rows -> declaration edits. Selected: non-draft rows with
  fix `auto`/`auto+fwd` of class ptr-int, fnptr-int, ret, arity, float-int (functions only),
  and all fix=`call` rows (unprototyped m2c declarations). Per slot: integer declared /
  pointer defined -> C++ `p32arg`, C the definition's type; pointer declared / integer defined
  -> C++ `ptr32<const void>` (passes the window offset the definition reads), C the integer;
  pointer return declared / integer returned -> C++ `ptr32<T>`, C the integer; otherwise the
  definition's type (builtin C types, `struct X*` where usable, else `void*`; in C a record
  name is used only if the tag is already visible, so no forward declarations were needed).
  Unprototyped declarations get the definition's prototype; if the m2c caller passes extra
  arguments, `(params, ...)` (named arguments travel as usual on arm64, the definition never
  reads the rest). Every candidate is compiled (`clang -fsyntax-only`, sigcheck flags): kept
  only if it adds no error to the file, or to any includer for a header; otherwise the next
  variant (e.g. keep the declared return type), else `manual`. Report:
  `build/port/sigfix/report.tsv`. Re-runnable: rewritten declarations carry `FE10_PROTO`
  and are rewritten in place; hand-written TARGET_PC code (M1) is never touched. A re-run on
  the final tree changes nothing (idempotent).
* `tools/port/ppcheck.py`: HEAD (`git archive HEAD src` -> `build/port/orig_tree`) vs work
  tree, `clang -E -P -undef` with the MWCC include paths/defines and TARGET_PC undefined,
  token streams compared; headers also through every direct includer. Also a
  `tools/build/gen_tu.py` chunk check (warning only, see below).
* `FE10_PROTO` (empty, `port/include/mwcc_compat.h`) starts every generated declaration:
  marks generated code, and keeps its text distinct for gen_tu.py, which de-duplicates
  identical declaration texts across the files of a C unit (a host prototype must never
  stand in for an active original).
* sigcheck.py: a declaration that is variadic where the definition is not is now `arity-extra`
  (minor) instead of `arity`: the named arguments are passed as usual, the extras are never read.

Port-side changes (host only): `p32arg` got exact-match constructors for `int`/`long`/
`unsigned long` (a literal `0` was ambiguous between `uint32_t` and `const void*`) and for
function pointers (callbacks passed where `u32` was declared); new `port/include/fe10/gekko.h`
(GQR0-7 model, `fe10_psq_l/st`, `fe10_fastcast_init`; `fe10_gqr[8]` defined in
`port/rvl-extra/os_min.cpp`); `mwcc_compat.h`: `__alloca` -> `__builtin_alloca`, includes
gekko.h, defines `FE10_PROTO`.

### Results

* Files edited in `src/game`: 1,090 (1,076 .c/.cpp, 14 headers), 7,961 inserted lines, no
  line removed, 1,668 `#if TARGET_PC` blocks. 2,797 declarations rewritten by sigfix.py
  (1,421 prototypes for unprototyped m2c declarations, 48 of them with `...` for extra m2c
  arguments; 1,376 slot fixes; 1,035 declarations use `p32arg`/`ptr32`), plus the hand edits
  below.
* ppcheck: all 1,090 files (1,529 preprocessed units incl. header includers) give the
  identical token stream with TARGET_PC undefined.
* check_func: 26 edited exact files (7 auto/ C, the 13 parse-fix files, 6 others) all MATCH.
* M1: `tools/port/m1_check.sh` PASS persons/jobs/items, also with `--sanitize`.
* Host compile of all 2,614 non-draft files with the M1 flags (`-fsyntax-only`): 0 failures
  (before: 22 with the current compat header, 23 in sigcheck's count).

Rows in non-draft files, before -> after (all fixes):

| class | non-draft rows before | after | of them fix auto/auto+fwd/call: before | after |
|---|---|---|---|---|
| ptr-int | 3455 | 1642 | 1887 | 80 |
| fnptr-int | 31 | 5 | 26 | 0 |
| arr-ptr | 12 | 12 | 0 | 0 |
| struct-byval | 187 | 187 | 140 | 140 |
| ret | 170 | 164 | 40 | 24 |
| arity | 20 | 14 | 17 | 11 |
| float-promo | 37 | 2 | 35 | 0 |
| float-int | 35 | 35 | 0 | 0 |
| linkage | 30 | 31 | 0 | 1 |
| struct-size-diff | 2224 | 2308 | 1990 | 2075 |
| struct-layout-diff | 252 | 259 | 236 | 243 |
| struct-opaque | 40 | 40 | 21 | 21 |
| struct-raw | 693 | 693 | 5 | 5 |
| struct | 444 | 447 | 215 | 218 |
| int-width | 2172 | 2384 | 2086 | 2296 |
| float-width | 12 | 12 | 2 | 2 |
| fnptr-void | 68 | 98 | 63 | 93 |
| fnptr-sig | 5 | 6 | 5 | 6 |
| arity-extra | 292 | 336 | 282 | 328 |
| ret-ignored | 1490 | 1207 | 1424 | 1141 |
| fn-as-data | 52 | 52 | 52 | 52 |
| noproto | 501 | 42 | 472 | 13 |
| **all** | 12222 | 9976 | 8998 | 6749 |

Critical non-draft rows: 3,977 -> 2,092. Layout and minor rows grow slightly because calls
through former unprototyped declarations are now compared slot by slot (struct pointer
names, integer widths); `noproto` drops from 501 to 42.

Parse failures fixed (all small TARGET_PC edits): 7 asm files (GQR setup/fast-cast helpers ->
gekko.h, `wordsChecksum28` word sum and GQR setters as C; the three paired-single skinning
routines `positionsTransformByBlend`/`normalsTransformByBlend`/`gModelBlendBoneMatrices` are left undefined on the host, so the
generated stub aborts if they are reached), 2 WGPIPE files (`x : 0xCC008000` -> a static
dummy: GX FIFO writes are dropped until P3), 5 template-in-extern-"C" files (`extern "C++"`),
3 `__builtin_va_info` files (host `va_list`; `fn_80290C84` gets its address, so the host
vsprintf must take a `va_list*`), 2 `operator new(u32)` (size_t), 1 case jump over an
initialisation, 1 unnamed struct in a return type (named `Opt44B`; its bitfield order is a
bitfield-audit item), 2 alloca files (compat macro; fn_801DF530.cpp's own `__alloca`
prototype dropped on the host).

### Left for manual work / step 3

* sigfix `manual` (no variant compiles): 105 declarations: 41 C++ callers use a returned
  pointer as an integer (benign while pointers are 32-bit window offsets; needs caller
  retyping), 22 callers pass fewer arguments than the definition reads, 22 use a result of a
  `void` definition (mostly definitions that drop a tail call's result: fix the definition),
  4 pass a `u32*` where the definition writes a pointer (caller variable must change), 16
  other. Plus 23 rows skipped: 6 data declarations, 6 with a wip/ definition, 9 unusual
  declarators, 1 struct by value, 1 M1 hand-written prototype (`fileTableLoad`, intentional).
* Out of scope, unchanged (critical, non-draft): `def` 1,367 rows (241 definitions, mostly
  m2c `s32` pointer parameters and dropped tail-call results), `nodef` 299 (asm-only data,
  SDK functions), `struct-byval` 187, `conflict` 78, `draft-def` 61 (incl. 30 linkage rows:
  wip drafts that define outside `extern "C"`), `header` 31.
* Layout classes (shared headers): struct-size-diff 2,308, struct-raw 693, struct 447,
  struct-layout-diff 259, struct-opaque 40 non-draft rows.
* gen_tu.py hazard (for the build thread): the chunker reads both branches of an `#if`, and
  `generate()` picks the first definition of a name. A function defined in a TARGET_PC branch
  before its `#else` original (M1 already does this in 10 files, e.g. `rF fn_8017F400.c`;
  this step adds 10 more, listed by `ppcheck.py` as WARN-CHUNKS) would make a regenerated TU
  take the host version (inactive for MWCC). Before regenerating `src/tu`, gen_tu.py should
  drop TARGET_PC branches (e.g. `unifdef -UTARGET_PC` semantics) before chunking; that also
  makes the FE10_PROTO de-duplication guard unnecessary.

Log:
- 2026-11-14: baseline `build/port/sigfix/before.tsv` (= sigcheck.tsv of commit d22904dd);
  ppcheck.py and sigfix.py written; 6 sigfix runs (fixes between runs: M1 TARGET_PC code
  excluded, FE10_PROTO also in C++, p32arg constructors, variadic rule, `extern "C"` kept);
  parse failures and rC2 base.h fixed by hand; all checks green (see Results).

## P2 step 3a: wrong definitions, manual declarations, asm-only symbols, struct by value

Status: **done** (2026-11-14). Baseline `build/port/step3a/before.tsv` (= sigcheck.tsv at
a9750ad); the AUTOGEN summary above is the state after this step (`sigcheck.py --tsv
build/port/sigcheck.tsv`). Same rules as step 2: `src/game` edits only in TARGET_PC branches,
MWCC input proven unchanged with ppcheck, no shared struct headers.

### How definitions were edited

`tools/port/hostedit.py` (new) applies spec files (`@@func FILE SYMBOL` + host version of the
function; `@@sub`/`@@ins` for declaration lines; specs of this step in
`build/port/step3a/specs/`, not committed). For a function it writes the smallest TARGET_PC
form that tools/build/gen_tu.py's chunker still reads as one function: the parameter list is
switched inside the parentheses, a pointer return by a TARGET_PC-only `*` after the original
return type (`s32` -> `s32 *`, `void` -> `void *`), body changes as `#if TARGET_PC / host /
#else / original / #endif` line hunks grown until both sides are brace-balanced. It verifies
that the text with TARGET_PC undefined has the original tokens and with TARGET_PC=1 the host
tokens. The function head is therefore split over several lines (same tokens; this is where
git shows "deleted" lines). Only a `void` -> `int` return cannot be written that way: those 13
definitions are whole-function duplicates (`@@dup`, the only new WARN-CHUNKS, see Results).
Scope of a definition fix: parameter/return types, locals that carry those pointers, returning
a tail call's result. Raw-offset pointer fields inside m2c bodies (`M2C_FIELD(x, s32 *, off)`
holding a pointer) were left alone (body/layout work).

`tools/port/sigcheck_defok.txt` (new sigcheck input) lists every definition reviewed here
(191 fixed, 76 confirmed right from the asm or the body): never `fix=def` again, so the
disagreeing declarations become `auto` rows and sigfix rewrites them.

### 1. `fix=def` (1,367 rows, 240 definitions)

* m2c pointer parameters typed `s32`/`u32` and pointer returns typed `s32` (table accessors
  `chapterRecordAt`..`divineRecordAt` + their `lbl_804CB7xx` bases, allocators `heapAllocActive`/`D28`/`D9C`,
  `sheetLoad`/`3EC`, `fileTableGetFlags`/`838`/`8EC`/`AF0`, ...) and the dropped returns below:
  166 definitions (118 auto/, 48 region; specs a1-a3, r1-r6).
* dropped tail-call results (asm: `b fn_X`, or `bl fn_X` followed only by the epilogue):
  `itemRecordByName`/`B200` (-> `residentSymbolFind`), `eventParentGet`, `procTutEventFind`, `postEffectFindByTagNumber`,
  `procTreeSpawn`, `heapAllocAlignedTail`, `shopGridCellItem`, `residentRecordFindByName`, `unitAnimFilePathLookupByName`, `mapPathDownhillWalkFrom`/`A30`,
  `gameControllerSetWord60`, `unitAnimFilePathLookup`, `achieveEntryTextAt`, `residentRecordFindThunk`, `armyRecordNameText`, `procTalkWindowSpawn`,
  objects returned in r3 (`fontTplEntryClear`, `muRescueSpawnAlt`, `listIterCopy`, `procAutoSpawn`,
  `procDelaySpawn`, `procPointLightSpawn`, `procLockDec`), and `void` -> `int` as duplicates
  (`muEffectProcCount`, `fileTableIsReadyThunk`, `aiFindEventMoveTileForDefaultKey`, `aiFindDoorKeyTile`, `aiFindLooterMoveTile`, `aiCheckInvadeWithMoveScale`,
  `entryNodeOverrideSetByName`, `unitWeaponRankFor`, `sceneryCollectAdjacentFresh`, `battleBlowCountOfSide`, `gSceneWarpTextureSize`, `faceImageNameBuild`,
  `scriptCallFunctionByName`).
* confirmed right (76): plain-table/index/flag/count parameters the majority vote misread
  (`gMaterialTexMapLastTaken`.., `capacityRingGaugeDraw`: `r3` converted to float, `fileReadDoneCallback`: `cmpwi r3,0`,
  `saveStartReadSlotHeaderA`: r5 is the parent), and the "32-bit slot" definitions that only store or
  compare a pointer in a 32-bit field (`gfxSetStateCallback` GX callbacks, `tutorialPopupCreate` text,
  `fileTableReleaseByHandle`, `entryPickerGetWord20`.. readers): their callers now pass `ptr32<const void>`/`i32arg`
  (window offset) or receive `ptr32<T>`, consistent with the compressed-pointer model; the
  slots themselves are layout work (code pointers need the handle table).
* left (19 rows, 5 symbols): `sortWordRangeByFunction` (equiv sort over `u32*` while callers sort
  `Unit**`: element size differs on the host), `chapterVictoryConditionGet` (ModeArrays tables, unknown if
  pointers), `textDrawInFont2` (macro-generated), `frameEdgeSegmentDraw` (Tex struct return), `battleForecastWindowDraw` (wip).

### 2. Declarations sigfix could not fix (105 at the start, 141 after the def fixes)

* new host helper types (`port/include/fe10/endian.h`, C++ only): `p32ret` (return type when
  the caller code uses a returned pointer as an integer: converts to the checked window
  offset or to any pointer; one pointer member, returned in x0) and `i32arg` (parameter for a
  definition that keeps a 32-bit slot value, accepts pointers and integers). sigfix tries them
  as fallback variants: 52 + 7 declarations fixed.
* by hand (specs m1-m5): missing m2c arguments taken from the asm (`unitHoldsTransformItem` x3,
  `effectSetPosition`, `unitHeadingToPoint`), float/int order of unprototyped calls (`unitTurnAnimStart`,
  `drawStateMatrixSetDepth`), callers passing extra arguments (`...`), the PPC `u64` register-pair pad
  (`streamWriteU64Be(MemStream*, int pad, u64)` -> no pad on the host: `r4` is never read),
  wrappers that forward r3/r4 (`forgeOptionWindowMoveCursor`, `scriptTutShow`, `supportUnitRowFrameDraw` drops its stack
  arg), `battleRoundCountAtMostOne` (returns a bool, no parameter).
* left (51 sigfix `manual`, ~70 critical rows), by kind:
  - struct returned by value vs. caller-side hidden pointer (`void f(Vec* out, ...)` vs
    `Vec f(...)`): `gActorBoneWorldPosition`, `fxEntityJointPosFromName`, `fxEntityHitPoint`, `fxEntityCameraPoint`, `bioParamRowPick`,
    `frameEdgeSegmentDraw`, `unitUnlockFlags` -- on arm64 the result comes back in s0-s2 / via x8, not
    through the first argument: call sites must change.
  - out-parameters of the wrong width (`u32*` / `s32*` where the callee writes a pointer):
    `tplLoadAndBindFlags` (`fn_801A6F54.cpp`), `unitAdjacentAlliesWithSkill`/`unitFindNearbyDaunters`, `messageCmdRemoveSlot`.
  - `void` definitions whose result is used but whose r3 is not a clear value in the asm
    (`outfitModelStash`, `infoPanelsFadeIn`, `ctrlInfoStripHideNow`, `outfitModelRestore`, `baseCardSheetsPreload`, `unitEquipItem`,
    `eventStartFromResident`, `statCardPanelsSpawn`, `battleFieldsReset`, `unitSwapToAlternateClass`, `sceneryRefreshTerrainAfterChange`, `procBMapVisualizeKill`
    -> `nodeTableDestroyByScript` is itself `void`): callers are wrong or the definitions are incomplete.
  - functions passed as callbacks whose host type would change (`fileTableReleaseByHandle` to
    `gSceneDeferredCallAdd`, `shopRecipientCanReceiveItem` to `setCB`, `discErrorRequestComplete` as a DVD callback whose first
    parameter is really the s32 result), macro-generated wrappers in rD `fn_80092D04.cpp`
    (`WIN_CALL1`.. forward a string as `int`: `worldMapLoadCurve`, `worldMapCurveStartDraw`, `worldMapCurveShowInstant`,
    `worldMapCurveReset`, `worldMapCurveSetVisible`, `worldMapCurveSetDark`), shared-header declarations with
    incompatible includers (`rC2 decls.h` x10, `rC decls.h` x3, `rI fn_shop.h` x1),
    argument meaning unclear (`unitTurnAnimStart` from rK passes a flag where `b` is a pointer,
    `mapNormalAtPoint`, `textureRectBlurDraw`, `unitItemUseGateWithPrecheck` BOOL used as a pointer, `battleEventCodeFighterSide`).

### 3. `nodef` (299 rows): asm-only data and SDK functions

`port/include/fe10/host_decls.h` (new) holds the host types of symbols without a C
definition: 100 asm-only pointer variables (`void *`: sdata objects that are one relocated
word, 4/8-byte bss objects used as pointers; `lbl_804CBF40` stays `unsigned int`, the M1 MEM
heap handle) and 33 functions (MSL string/runtime by lib/map.json name, Revolution SDK
AI/GX/MEM/MTX/OS/VI prototypes, M1's host heap convention). It is **not force-included**:
a C unit that declares `extern char *lbl_X;` would conflict with `extern void *lbl_X;`. It is
the reference instead: sigcheck uses it for symbols without a C definition (ranked below any
C definition, never `def`/majority), and sigfix got a data-declaration mode (`FE10_PROTO
extern T name;`, C++ fallback `extern p32ret name;` for read-only integer uses) that rewrote
172 data declarations; 8 multi-declarator lines by hand. Left on purpose (40 rows): arrays,
vtables and mixed objects (`lbl_803CA870`, `lbl_8038C294`, ...: retyping `u8 x[48]` as
`void *x[12]` would silently change offset arithmetic; their host layout belongs to
gen_data.py / shared headers), `gAnimNodePoseSample`, `fn_8028C1A0`, `fn_8032D644`, `fn_80348D9C`
(unknown).

### 4. `struct-byval` (187 rows / 54 symbols)

PPC passes every struct argument by reference, so `void f(const u8* col)` and callers passing
`GXColor` by value agree on the Wii; on arm64 a 4-byte struct is passed in a register, a
3-float `Vec` in s-registers. Decision per symbol by the majority of call sites: where the
callers pass by value, the host definition takes a value type (`fe10_rgba`, `fe10_vec3`, new
`port/include/fe10/abi.h`) or the game's struct and uses its address inside, so the body is
unchanged (`gfxSetColourPacked`, `gfxSetVertexColours`, `unitFigureTintSet`, `mapHazeSet`, `moviePlayerDrawFrame`,
`missIconSpawn`, `effectIconSpawnActive`, `mapTileQuadDrawUniform`, `worldMapPointEffectCreate`, `movieFrameQuadDraw`, `trailColourSet`,
`scenerySetRGBA`, `colourRgbaLerp`, `skillTableStoreIfRoom`); where the callers pass pointers, the definition
takes a pointer (`numberPopupSpawn`). GX SDK colour arguments (`fn_80304C74`, `fn_80306DDC`,
`fn_80306EA0`) are pointers in host_decls.h (most game declarations say so; the P3 shim
dereferences). 4-byte colours returned as `u32` vs as a struct (`unitTintColourAt`,
`colourRgbaLerp`, `gfxClearColourGet`) carry the same bytes in w0 on arm64 (the values are built in
memory): harmless unless a caller shifts the u32. Left (117 rows): pointer-passing callers of
by-value definitions and vice versa (call sites must change: `gfxSetColourPacked` 29 C++
`C4*`/`Color4*` declarations, `gfxSetVertexColours` 10, `gfxClearColourSet`/`218A8`/`21958` (mixed 50/50),
GX colours passed by value 9), the sound `PLAY_ARG` macro family (`soundSfxStartWithArgAndLevels`,
`soundSfxStartAt`), conflicts `stringReplaceRange`/`tplEntryQuadDraw` (22), singles (`fxWeaponFlightStart`,
`unitTraceSpawn`, `procBuildFlashSpawn`, `cameraClampToMapBounds`, `itemSlotColour`, `gFogRecordColour`/`B8C`, `actionDoorChestChoiceStore`).
Tried and reverted (more rows after than before): by-value `gfxTextSetOffsetXColour`, `effectSetPositionFromVec`,
`noDamageIconSpawn`, `scrollbarSetColour` (their callers mostly pass pointers).

### 5. `conflict` (78 -> 75 rows) and `draft-def` (61 -> 58 rows)

| symbol | rows | assessment |
|---|---|---|
| easeOutCurve | 28 float-int | only C definition is an all-`s32` wip draft; 41 callers pass floats: the draft signature is wrong (f32 args, f32 return) |
| stringReplaceRange | 12 | wip `MslString` helper vs region copies; struct-by-value `Empty` tag argument: decide with the asm when the draft is promoted |
| unitIndexOfItem | 11 ptr-int | auto/ m2c copy `(s8*, u32)` vs rH `(Unit*, void* it)`: item pointer compared with 32-bit fields; promote the rH version |
| tplEntryQuadDraw | 11 struct-byval | equiv takes `GXColor2` by value, callers pass `GXC*`: pointer is the PPC view; fix with the shared colour header |
| unitInfoStatBarDraw | 7 | wip guess `(s8*, s32 x4, void*, s32, s32)` vs callers with 2 floats (unitInfoStatBarDrawThunk): draft wrong |
| statusOverlayDrawIcon | 2 -> 0 | **fixed**: auto/ copy now takes the texture pointer like the rF copy |
| mapBattleExitApplyResult | 1 -> 0 | **fixed**: auto/ copy `void*` like rG |
| faceCreateInFreeSlot | 1 | rG exact `(name, x, y, flags, int parent)` vs wip all-pointer draft; parent should be `void*` (asm check pending) |
| itemRowDrawScrolling | 1 | wip `(Slot*, int, ...)` vs caller `(void*, void*, ...)` |
| unitParamNumberDraw | 1 | rR exact `(x, y, void*)` vs wip `(x, y, a)` that calls numberReadoutDrawThunk with different argument order: needs the asm |
| fileNodeParent | 1 | auto/ returns a 32-bit field; a caller wants `FE*` (slot model: caller should use ptr32) |
| sceneryEntrySoundStart | 1 | sound: caller passes Vec/float where rN takes `Vec3i*`; order differs |
| trialResultDrawStats | 1 | wip `(s32*, s32, s32)` vs caller `(PData*, f32, f32)`: draft wrong |

draft-def (the only definition is a wip/ draft): 26 symbols. 30 rows are `linkage` (drafts
define outside `extern "C"`: `unitExpUntilLevelCap`, `unitExperienceAddWithLevelUp`, `battleClassChangeRecordSetup`, `scriptTableRegister`,
`sceneryStateReset`, `onBtTileOverlayDraw`, `scriptPointMarkerDraw`, `effectNameBannerSpawn`, `scriptPastMapCamera`, `scriptInstantPastMapCamera`,
`shadeBufferToTexture4bpp`, `unitListRowsDraw`; fix when promoted); the pointer rows mean the draft's signature
is a guess that disagrees with exact callers (`effectNameBannerSpawn`, `zmapLoadResources`, `animEventPointLightSpawn`,
`mapPathDownhillWalk`, `unitExperienceAddWithLevelUp`, `gfxSetCombinerOpCached`, `skillTableCompact`, `unitHeronBlissEffectId`, `unitHeronSorrowEffectId`,
`unitBreakSupportPair`, `aiDoRouteMoveClearOfBlockers` (4th arg `Filter*`: callers updated on the host), `waveWaterUpdate`,
`itemSlotCanBeDiscarded`, `fileReadChunkCallback`, `talkWindowSetColour`, `saveJobVerifyBanner`). Not fixed: drafts are out of scope.

### Results

| class | non-draft rows before | after |
|---|---|---|
| ptr-int | 1642 | 147 |
| fnptr-int | 5 | 0 |
| arr-ptr | 12 | 2 |
| struct-byval | 187 | 117 |
| ret | 164 | 16 |
| arity | 14 | 6 |
| float-promo | 2 | 0 |
| float-int | 35 | 35 |
| linkage | 30 | 30 |
| struct-size-diff | 2308 | 2351 |
| struct-layout-diff | 259 | 267 |
| struct-opaque | 40 | 41 |
| struct-raw | 693 | 693 |
| struct | 447 | 551 |
| int-width | 2384 | 2551 |
| float-width | 12 | 12 |
| fnptr-void | 98 | 104 |
| fnptr-sig | 6 | 6 |
| arity-extra | 336 | 430 |
| ret-ignored | 1207 | 1439 |
| fn-as-data | 52 | 52 |
| noproto | 42 | 34 |
| **all** | 9975 | 8884 |

| critical rows by fix | before | after |
|---|---|---|
| auto | 136 | 43 |
| auto+fwd | 111 | 44 |
| header | 31 | 74 |
| def | 1367 | 19 |
| draft-def | 61 | 58 |
| conflict | 78 | 75 |
| nodef | 299 | 40 |
| call | 8 | 0 |
| **critical** | 2091 | 353 |
| layout (struct-*) | 3747 | 3903 |
| minor | 4137 | 4628 |

symbols with critical rows: 562 -> 153

Critical rows down from 2,091 to 353 (562 -> 153 symbols). Layout and minor rows grow because
retyped definitions are now compared slot by slot (`struct` names, `ret-ignored` where a
definition now returns the pointer that callers ignore, `arity-extra`).

* Files edited in `src/game`: 605 (598 C/C++ sources, 7 headers) on top of step 2; tools:
  `sigcheck.py` (defok list, host_decls reference, `p32ret`/`i32arg` in `wrapper()`),
  `sigfix.py` (fallback variants `p32ret`/`i32arg`, data declarations, arr-ptr data rows),
  new `hostedit.py`, `sigcheck_defok.txt`; port: `endian.h` (`p32ret`, `i32arg`), new
  `abi.h` (`fe10_rgba`, `fe10_vec3`, included by `mwcc_compat.h`), new `host_decls.h`.
* ppcheck: 605 edited files / 826 preprocessed units, **all identical** (TARGET_PC undefined).
* gen_tu chunk check (WARN-CHUNKS) relative to HEAD: 0 before, **13 after**, all whole-function
  `void` -> `int` duplicates (auto `gSceneWarpTextureSize`, `muEffectProcCount`, `aiFindEventMoveTileForDefaultKey`, `aiFindDoorKeyTile`,
  `aiFindLooterMoveTile`, `aiCheckInvadeWithMoveScale`, `fileTableIsReadyThunk`; rD `fn_8009A720.cpp`, rF `fn_801CA138.cpp`,
  rG `fn_800C358C.cpp`, rH `fn_8012BA20.cpp`, rL `fn_small.cpp`, rT `fn_80026950.cpp`); the 20
  of M1/step 2 are unchanged. All other definition edits keep one function chunk.
* check_func: 32 edited exact files (17 auto/, 15 region incl. the M1 files
  `fn_80077F98.cpp`/`fn_80089AA8.cpp` and 4 duplicate files): all MATCH.
* M1: `tools/port/m1_check.sh` PASS persons/jobs/items, also `--sanitize`.
* clang `-fsyntax-only` (sigcheck flags) on all files: 153 failing files as before, all wip/
  or equiv/ drafts; 0 non-draft.

### Input for the shared-header step

* Critical rows left (353): struct-byval 117 (call sites, colour/vector header), ptr-int 147
  (nodef arrays/vtables 38, draft-def 26, conflict 18, def 19, call-site/header 46), float-int
  35 (wip `easeOutCurve`, `unitInfoStatBarDraw`), linkage 30 (drafts), ret 16, arity 6, arr-ptr 2.
* Struct returns through a caller-side hidden pointer (list in item 2) are an arm64 ABI break,
  not just a type mismatch: fix together with the `Vec`/`Tex`/`Bonus` headers.
* Layout rows: struct-size-diff 2,351, struct-raw 693, struct 551, struct-layout-diff 267,
  struct-opaque 41 (3,903 non-draft rows).
* Body-level leftovers seen while fixing definitions: m2c `M2C_FIELD(x, s32 *, off)` reads
  of pointer fields (need `fe10_p32` or Wii-layout structs), the MemStream helpers
  (`streamReadStringCopy`, `streamReadBytes`, `streamWriteU8`.. use the Wii offset 4 for `cur`, M1's host
  layout has it at 8), code pointers stored in 32-bit slots (`gfxSetStateCallback`: handle table),
  the MEM1/MEM2 address test in `fileTableReleaseByHandle`.
