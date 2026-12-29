# Saving and loading in the native port (branch port-save, 2026-11-16)

Battle Save (map menu, player phase) and Resume Chapter (File Menu) work in the Mac port. The
port writes the Wii save format of [docs/formats/save.md](../formats/save.md): every CRC
matches, `tools/formats/savegame.py --fe10data orig/RFEE01/files/FE10Data.cms` parses every
slot to `DEBU` with the 0xFF tail in place, and a real Dolphin save (a real one, chapter 1 battle
save) resumes in the port.

## How it was checked

- **Round trip:** resume `prologue_pp1`, Battle Save again, compare the suspend slot with the
  one that was loaded: only the header CRC, save counter, save time, play time and the two
  play-time u64 in BMST differ. All unit, convoy, flag and map data is byte-identical.
- **Against a real save:** the port's New Game slot equals a Dolphin New Game slot except for
  times and random seeds; unit records, item records, support blocks and BMST have the field
  sizes and value ranges of a real Dolphin battle save (gold 5000 = 0x1388 big-endian,
  weapon EXP 31/71 on the rank thresholds, option words as in Dolphin).
- **Real save in the port:** a real Dolphin `FE10_US.dat` + `banner.bin` (a copy in a scratch
  NAND folder) shows both slots in the File Menu and resumes the chapter 1 battle save on the
  1-1 map.

## Fixes (all under `TARGET_PC`, preprocessor output without it unchanged)

Menus:
- Map menu item lists in Wii layout (`lbl_80379060`, `lbl_804CA068`), the s32 parent `Proc*`
  of the menu-opening callbacks (`mapMenuOpenUnlessHidden`, `menuGaldrListWindowOpen`, `actionOpenIntrConfirmMenu/AB04/AB2C/AB54`),
  the menu loop's close path in `menuNodeUpdate` (a menu that closes itself, e.g. the Yes/No dialog
  after Yes, stayed open) and `sceneryEntriesApplyOnLoad`: found here and, at the same time, in the main port
  thread; the merge keeps port-plan's versions (commits 7a386c41 and earlier).
- `cardStatusWaitButtonUnblock`: pad object `lbl_804CB5B8` through an MWCC-vptr class.

Save data:
- Convoy: the file statics of `convoyListsStaticInit` (convoy-waiting list `lbl_803E9000`, FGPT
  `lbl_803E9288`, item pool `lbl_803E92A0`) are now the window symbols the save code uses; the
  16 waiting items were missing from SOKO.
- Item record (`itemSlotWriteToSave` / `itemSlotReadFromSave`): uses (+4) and flags (+5) are two bytes, written
  as one big-endian u16; the native u16 swapped them (a uses value with bit 5 set looked like
  a forged weapon).
- RelianceData (`person +0xdc`) is big-endian FE10Data: `fn_8012E830.cpp`, `fn_8012E854.cpp`,
  `fn_8012E944.cpp`, `equiv/fn_801197F4.cpp` now use `FE10_BP32` / `FE10_BE32` like the loader
  `supportResolvePartners`. Before, every unit had 0 support partners (no support block in the save, no
  support points in the game).
- Unit bit-set members (+0x2ec, +0x348.. support bits) through an MWCC-vptr class
  (`VSave` in `fn_801213D0.cpp`).
- Raw blocks: `fe10_save_raw` / `fe10_load_raw` (`port/include/fe10/saveio.h`,
  `port/rvl-extra/save_io.cpp`) copy like `streamWriteBytes` / `streamReadBytes` but swap each element:

  | Data | Element sizes | Sites |
  |---|---|---|
  | bit-set objects (word based: `p[n >> 5] |= 1 << n`) | 4 | `saveBlock16Write/BF4/C08/C1C`, `unitFlagGroupWrite/D8`, `saveRecordWrite8/70/84/98` |
  | weapon EXP 12 x u16 | 2 | `itemSlotWriteToStream/220` |
  | unit +0x110 (two u16 bit-field words) | 2 | `unitStatusWrite/FC` |
  | unit flags +0x108/+0x10C (two u32) | 4 | `fn_801213D0.cpp` |
  | options bit-field words | 4 | `fn_8010940C.c`, `rP fn_8010940C.cpp` |
  | BMST +0 (8 x u16), gold, bonus EXP, +0x94 (3 x u16) | 2 / 4 | `fn_80062AE8.cpp` |
  | chapter history (60 x {u8 u8 u16 u32 s16 s16 u32}) | `1124224` | `fn_80062AE8.cpp`, `fn_800601E4.cpp` |
  | FGPT 6 x s16 | 2 | `fn_8024BCAC.cpp`, `fn_8024C434.c` |
  | system block clear records ({u64 s8 u8 u16 u32 u64}), +0x1bca u16 | `811248` / 2 | `fn_80245888.cpp` |

  Left raw on purpose: byte-based bit arrays (named flags, BMST +0x544), strings (BMST +0x30,
  +0x54, +0x914, tile-table string pool), s8 stat gains, the RAM-only `MIND` block, DEBU, the
  Path of Radiance block (never filled by the port).

## Test saves (`FE10_NAND_TEMPLATE`)

`FE10_NAND_TEMPLATE=DIR` (port/rvl-extra/nand_host.cpp): at start the title's data folder under
`FE10_NAND_DIR` is emptied and `DIR/FE10_US.dat` + `DIR/banner.bin` are copied in. It needs an
explicit `FE10_NAND_DIR` (the player's own saves in the default folder are never replaced).

Templates are kept outside git in `../private/saves/<name>/`:
- `prologue_pp1`: New Game slot 1 (Normal) and its battle save at the start of the prologue's
  first player phase (turn 1, no unit moved, cursor where the game puts it).

Resume presses (from boot, strap screens skipped): `830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5`;
the map is ready at frame ~2700 (vs ~24,500 when the prologue is replayed). playtest.py:
`nand prologue_pp1` + `resume` in a scenario, or `--nand NAME`; see
`tools/port/playtest/scenarios/prologue_pp1.scn` and the README.

Map menu input (remote sideways): `A` (0x800) opens it; `RIGHT` (0x2) moves the cursor up,
`LEFT` (0x1) down (from Unit, 2 x RIGHT = Battle Save); on the Yes/No dialog `UP` (0x8) = Yes.

## Still open

- Map menu: Guide (`tutorialMenuInit` is an abort stub: "templates must have C++ linkage") and
  Options (crash in `optionMenuHeaderDraw`) were not fixed here; Unit (`unitListOpen`) has a fix on
  port-plan (0b5cc588) that was not retested here.
- Normal saves between chapters (base) are not reached yet; the slot writer is the same
  `saveGameStateToStream` as the battle save, so they should work once the base screens run.
- Unit +0x121 (8 bytes) and DEBU are still raw (meaning unknown, probably bytes).
