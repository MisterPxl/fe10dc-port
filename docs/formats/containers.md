# Containers: LZ10, IS binary, pack, misc tables

All multi-byte integers on the disc are **big-endian** unless stated otherwise
(the only little-endian field is the LZ10 size). Strings are ASCII or
Shift-JIS; English text is plain ASCII inside Shift-JIS.

Readers: `tools/formats/lz10.py`, `isbin.py`, `pack.py`, plus the misc readers
mentioned below. All are Python 3.9, stdlib only, and work as CLI and library.

## Disc inventory (RFEE01 Rev 1, `files/`)

Survey of every file by extension and leading magic (after LZ10 where it applies):

| Count | Kind | Where |
|---|---|---|
| 1686 | `.cmp` = LZ10 + `pack` archive | `zmap/*/map.cmp`, `ymu/*/pack.cmp`, `xwp/`, `yme/`, `sky/`, `zbg/`, `zu/` |
| 758 | `.pak` = uncompressed `pack` | `zmap/*/map.pak`, `zu/*/*.pak` |
| 1075 | `.cms` = LZ10 + TPL | `Face/`, `illust/`, `intro/`, `gmap/tpl/`, `window/` |
| 874 + 467 | TPL (`00 20 AF 30`) | `*.tpl`; `s/xxx` (no extension, hashed names) |
| 7 | `.cms` = LZ10 + IS binary | `FE10Data`, `FE10Anim`, `FE10Battle`, `FE10Conversation`, `FE10Effect`, `FE10Growth`, `Cp/cp_data`, `Sound/sound_data*` |
| 239 | `.bin` = IS binary | `zmap/*/dispos_*.bin`, `Shop/`, `Tutorial/`, `gmap/rect/`, `window/Rect*`, `s/rect.bin`, `dictionary*.bin`, `FE8Data.bin`, ... |
| 214 | `.m` = IS binary (messages) | `Mess/` |
| 50 | `.cmb` event scripts (`cmb\0`) | `Scripts/` |
| ~4970 | `.ga` animations, `.g`/`.gs` models | `ymu/`, `xcam/`, inside packs |
| 10 + 2 | LZ10 bitmap fonts | `Fonts/` |
| 1186 / 2 | `.brstm` streams / `.brsar` sound archive (NW4R, see [sound.md](sound.md)) | `Sound/` |
| 20 | `.thp` movies (standard Nintendo THP: MJPEG + ADPCM) | `Movie/` |
| misc | `system/HomeButton/*` (Nintendo HOME menu, U8 `.arc`), `opening.bnr`, `client.bin` (GBA-style ROM header, unused leftover), `zzzzzzzz.zzz` (padding) | |

Sound (BRSAR/BRSTM/BRWSD) and THP are standard Nintendo SDK formats with
existing open-source decoders (e.g. vgmstream, ffmpeg for THP) and are not
re-documented here. `Sound/sound_data*.cms` is the game's own IS table that maps
game sound labels (`BGM_*`, `SND_GROUP_*`, voice labels) to BRSAR entries.

## LZ10 (`.cms`, `.cmp`)

Nintendo "LZ77 type 0x10" — the same scheme as the GBA/DS BIOS. Every
`.cms`/`.cmp` on the disc (2796 files) uses it; there is no LZ11/Huffman.

```
0x00 u8   0x10
0x01 u24  decompressed size, LITTLE-endian (if 0: u32 LE size follows; unused)
0x04      groups: 1 flag byte (MSB first), then 8 tokens
          flag bit 0: copy 1 literal byte
          flag bit 1: 2 bytes b0 b1: len = (b0 >> 4) + 3,
                      disp = ((b0 & 0xF) << 8 | b1) + 1, copy from out[-disp]
```

Extension convention: `.cms` usually wraps a single file (TPL or IS binary),
`.cmp` wraps a `pack` archive. The game picks the loader by the format strings
in main.dol (`%s%s/pack.cmp`, `face/minipack.cms`, ...). Confidence: verified
(round-trips all 2796 files).

### Writing (LZ10)

`lz10.py compress IN OUT` (`compress(data)` in the library; `decompress IN OUT` or the old
`lz10.py IN OUT` for the other way). Hash-chain compressor with one-step lazy matching,
about 1.3 MB/s in pure Python. The output is valid LZ10 and decompresses to the input; it
is **not** byte-identical to the disc's files (sizes are within a few percent of the
originals). The encoder never emits displacement-1 matches by default (`--allow-disp1`
lifts that): none of the 2.7 million matches in the first 300 disc files uses one, so the
original encoder avoided them (the GBA "VRAM-safe" rule). Inputs of 16 MiB or more get the
u32 size header form.

Round trip verified (2026-12-19, RFEE01 Rev 1): all 2796 `.cms`/`.cmp` files decompressed,
recompressed (displacement-1 allowed and forbidden) and decompressed again give the original data;
the recompressed total is 1.001 times the original (16 minutes). Run
`tools/formats/tests/roundtrip.py FILES_DIR`. In the game (port on Windows x64,
`tools/port/script_checks/formats/check.sh`) a recompressed `FE10Data.cms` and `map.cmp` load; a
Wii or Dolphin was not tried.

## IS binary container

Intelligent Systems' relocatable data blob, used since FE9. It is a flat data
region plus a relocation table and a symbol table, essentially a tiny linker
object. Reader: `isbin.py`.

```
0x00 u32 file_size
0x04 u32 data_size            data = file[0x20 : 0x20 + data_size]
0x08 u32 pointer_count
0x0C u32 label_count          symbol table A (named tables / labels)
0x10 u32 label2_count         symbol table B; 0 except in 56 particle .gs files
0x14 u8[12] zero              (runtime writes a magic into 0x18..0x1E)
0x20 data[data_size]
     u32 pointer_offsets[pointer_count]   data-relative offsets of u32 fields
                                          that contain data-relative pointers
     {u32 data_offset, u32 name_offset}[label_count + label2_count]
     char names[]                          name_offset is relative to here
```

* At load time the game adds the data's base address to every field listed in
  the pointer table, then finds tables by label name (e.g. `PersonData`,
  `MESS_*`, `RID_*`). A pointer field with value 0 that is *not* in the table
  is a null pointer.
* The model loader residentDataLink treats table A as imports (resolved by name,
  residentSymbolAdd) and B as exports; plain data files only use A, and the game
  looks tables up by name there. See [graphics.md](graphics.md).
* Labels are Shift-JIS (many are Japanese, e.g.
  `CONV_INFO_DATA_C0105_クルト`).
* Files with `label_count = 0` (`dictionary.bin`, `conversationroom.bin`,
  `soundroom.bin`, `Face/facedata.bin`) are addressed from data offset 0.
* Porting note: a native loader can keep the blob as-is and relocate pointers
  (64-bit hosts must widen them or translate to offsets), or convert each table
  to native structs once at build time with the Python readers.

Confidence: verified for all 239 `.bin`, 214 `.m` and 7 `.cms` instances
(sizes and tables add up exactly).

### Known IS files and their labels

| File | Labels / contents | Documented in |
|---|---|---|
| `FE10Data.cms` | `PersonData`, `JobData`, `ItemData`, `SkillData`, `ChapterData`, `TerrainData`, supports, ... | [fe10data.md](fe10data.md) |
| `FE10Growth.cms` | `FE10PersonGrowth` | [fe10data.md](fe10data.md) |
| `FE10Anim.cms` | `FE10AnimHeader`, `FE10AnimData`, `FE10AnimMotion`, `FE10AnimWeapon` (map/battle animation tables) | label list only |
| `FE10Battle.cms` | `FE10BUnit`, `FE10BWeapon`, `FE10BMotion`, `FE10BCam*`, `FE10BSFX*`, `FE10BMapData`, `FE10BTex`, ... (battle scene setup) | label list only |
| `FE10Effect.cms` | `EffectData`, `EIDTable` | label list only |
| `FE10Conversation.cms` | `CONV_INFO_DATA*` (base conversations), `CONVERSATION_*_YELL_DATA` | [maps_events.md](maps_events.md) |
| `FE8Data.bin` | `PersonData8`, `JobData8`, `ItemData8`, `ChapterData8`, ... — a second, smaller database with the same table names suffixed `8` (likely the Part 4 / endgame or transfer data set; unverified) | same layout family as FE10Data |
| `Cp/cp_data.cms` | AI ("CP" = computer player): `CP_ATKSEQ_LIST`, `CP_MOVSEQ_LIST`, `CP_HEALSEQ_LIST`, `MTYPE_*` | label list only |
| `Sound/sound_data_*.cms` | 3548 labels: `BGM_*`, `SND_GROUP_*`, voices; groups list `SND_GROUP_x`/`GROUP_x` name pairs | [sound.md](sound.md) |
| `Mess/*.m` | one label per message | [text.md](text.md) |
| `zmap/*/dispos_*.bin` | unit placement | [maps_events.md](maps_events.md) |
| `s/rect.bin`, `window/Rect*.bin` | `RID_*` image resources | below |
| `Face/facedata.bin` | portrait table | below |
| `Tutorial/tut_data_*.bin` | `TutDataHead`, `TUT_CHAPTER`, `TUT_CATEGORY`, `TUT_INITIAL`, `TUT_DATA` | label list only |
| `StaffRollData.bin` | `LBL_STAFFROLL_*` (credits timing, lyric) | label list only |
| `FE10Epilogue.bin` | `EPILOGUE_DATA` (who the ending shows) | [maps_events.md](maps_events.md#44-how-chapters-follow-each-other) |
| `FE10Intro.bin`, `Movie/caption_data.bin` | `FE10Intro`, `CAPTION_DATA` | label list only |
| `Shop/shopitem_{n,h,m}.bin` | shop inventories per difficulty | [fe10data.md](fe10data.md) if covered |

### Writing (IS binary)

`isbin.py` has an `ISBuilder`: `ISBuilder(ISBin(raw))` copies data, relocation table and
labels; edit with `put`/`put_u8/u16/u32`, `alloc(bytes)` (append, 4-aligned, returns the
offset), `set_ptr(field, target)` (adds the field to the relocation table, `None` makes
it a null pointer), `add_string(text)` (reuses an identical string already in the data,
else appends it), `add_label`/`remove_label`; `to_bytes()` writes header, data (padded to 4),
sorted pointer table, label table in the stored order and the name pool. `write_file(path,
raw)` LZ10-compresses for `.cms/.cmp`.

Guarantee: parse then write is **byte-identical** for every container of the disc. 465 of
465 (all `.bin`, `.m`, `.cms`, `.gs`, `.g` files that pass `ISBin.check`; includes the 56
particle `.gs` with a second label table) (2026-12-19, RFEE01 Rev 1). Limits: growing data
only appends (nothing is moved or compacted); label order is preserved as stored (the
name-sorted order of Mess, Shop and dispos files must be kept by the caller). The
port loads rebuilt files: see the check named under "Writing (LZ10)".

## `pack` archive (`.cmp` after LZ10, `.pak` raw)

Reader: `pack.py` (`pack.py FILE [OUTDIR]` lists / extracts).

```
0x00 char[4] "pack"
0x04 u16     file_count
0x06 u16     0
0x08 entry[file_count], 16 bytes:
       u32 0            runtime slot (the game writes a pointer here)
       u32 name_offset  absolute; NUL-terminated ASCII
       u32 data_offset  absolute; 32-byte aligned
       u32 size
     names, then data
```

Typical contents: a map pack (`zmap/bmap0109/map.cmp`) holds `bmap0109.g`,
`bmap0109.gs`, prop models (`tree_day01.g/.gs`, `reed01.g/.ga/.gs`),
`texpack.tpl` and `map.bin`; a unit pack (`ymu/<unit>/pack.cmp`) holds
`body.gs`, `skeleton.g`, `<unit>.tpl` and the idle/move `.ga` motions (the rest
of the motions are loose `ymu/<unit>/<motion>_<n>.ga` files). Confidence:
verified on all 2444 pack files.

### Writing (pack)

`pack.py unpack FILE OUTDIR` writes every entry plus `_order.txt`; `pack.py build INDIR -o
OUT.cmp|.pak` rebuilds (LZ10 for `.cmp`); the library has `build(entries)`, `pack_dir()`
and `unpack()`. Layout produced: header, 16-byte entry table, names, then every file
padded to 32 bytes (the last one too), which is how the disc's files are laid out.
Entry names are ASCII or Shift-JIS (`zbg/bmap0312/bf.cmp` has a full-width first letter);
the reader keeps raw names in `Pack.name_bytes`.

Round trip (2026-12-19, RFEE01 Rev 1): all 2444 packs (`.cmp` + `.pak`) rebuilt
**byte-identical** from their entries. Limits: names must be unique and without path
separators for the folder form; a prologue `map.cmp` rebuilt
from its folder was played in the port (same check).

## TPL (`.tpl`, `s/*`, LZ10-wrapped `.cms`)

Standard Nintendo/Dolphin TPL (magic `00 20 AF 30`); see
[graphics.md](graphics.md).

## `s/` directory and `s/rect.bin` (conversation backgrounds and CGs)

`s/` contains 467 TPL images with obfuscated 3-character names (`s/9s0`,
`s/1w8`, ...). They are never referenced by name from code; instead
`s/rect.bin` (IS binary, 471 labels) maps resource IDs to them:

* Labels are `RID_<Japanese description>`, e.g. `RID_クリミア-宮廷-玉座`
  ("Crimea – palace – throne room") or `RID_472-涙のミカヤ02` (numbered event
  CG).
* The message command `\x04R<name>|` / `\x04B<name>|` builds `"RID_" + name`
  and looks it up here (messageCmdShowPicture / messageCmdSetBackgroundByName, string `RID_` at
  0x804CA790; fallback `RID_ダミー`).

Record layout (partly guessed):

```
+0x00 ptr   name (the label string itself)
+0x04 u8    layer_count (1 or 3)       +0x05 u8 ?   +0x06 u16 0x0384 (900)
+0x08 f32   1.0 (scale)
+0x0C u16   ? (varies per image)        +0x0E u16 0x0081
+0x10 u32   0
+0x14 ptr[layer_count]  -> layer records (0x24 bytes each)
layer: +0x00 u8 1, +0x04 u32 0, +0x08 ptr TPL path ("s/9s0"), +0x0C u32 0,
       +0x10 u8 alpha?/flags (01 00 00 FF or 01 6D 00 FF),
       +0x20 u16, u16  (e.g. 0x0260, 0x0128: size or position; unverified)
```

The builder of campaigns adds pictures (2026-12-25): a TPL of 608x296 in RGB565, and a copy of a record with one layer, its name and its path changed, with a label. The game shows them with `[B<name>]`.

A script shows a picture without a text: `EvRectSet(RID, 1)`, then `RectSetXYS(RID, x, y, percent)`, and `RectKill(RID)` at the end (2026-12-25, `script_checks/frames`). The screen is 608x448; `x` and `y` are the top left corner of the
picture at its full size, and the size changes around its middle. The last field of a layer is thus its width and height: 608x448 for 126 records of one layer, 608x296 for 166, up to 1024 pixels a side for others, which the disc's scripts move across the screen.
`RID_MASK` (black) and `RID_WMASK` (white) cover the whole screen, the map too. They are records of `window/RectDesc*.bin`.

`window/RectBase_en.bin` etc. use the same RID record type for UI panels.

## `Face/facedata.bin` (portrait table)

IS binary without labels:

```
0x00 u32 count (316)
0x04 ptr records
record (0x30 bytes):
  +0x00 ptr FID     ("FID_NOYCE")          message/face ID used by \x05FL
  +0x04 ptr FID_L   ("FID_L_NOYCE")        large / alternate variant
  +0x08 ptr MPID    ("MPID_NOYCE")         name message ID
  +0x0C ptr file    ("NOYCE.cms")          LZ10 TPL in Face/ (or Face/wide/)
  +0x10 s16[6]      3 (x, y) anchors: eye A, eye B, mouth, in the large image   [C]
  +0x1C s16[2]      origin of the balloon image, taken off the anchors          [C]
  +0x20 u16 flags   1 eyes, 2 mouth, 4 registers FID_L                          [C]
  +0x22 u16 index   image of the 64x64 icon (0xFFFF: image 0)                   [C]
  +0x24 u8          0: a second set of mouths (only with create flag 0x400)     [C]
  +0x25 u8          depth, divided by 255                                       [C]
  +0x26 .. +0x2B    no reader found
  +0x2C s16 index   image in minipack.cms, -1 = none                            [C]
  +0x2E             no reader found
```

**Images of a face [C]**: 0 is the balloon (192x128 for the overlays to fit), 1 the large one, used for a name that contains `FID_L_`. With flags 1 and 2 both set, 2 to 7 are
mouths and 8 to 13 eyes. The icon is where +0x22 says. The size comes from the TPL, and the image stands at its bottom centre. The FID of a person in `FE10Data` (+0x10)
gives the icon of the map panel and the face of the status screen. `faceMiniIconDrawByNameSized` does not check +0x2C for -1: it then draws image 0 of the minipack.

**Moving parts stand behind the portrait** (2026-12-25, macOS ARM64, Rev 0): the game draws the frames of the eyes and the mouth first in depth, so the portrait must be clear where they stand. In `WAYU.cms` those
rectangles have no opaque pixel, in images 0 and 1. A portrait without holes blinks and speaks unseen. All images of a face share one palette there, and frames have exact sizes (13x14), not whole blocks.
Mouths 2 to 4 are those of the message command `[F:s]` (a smile), 5 to 7 the usual ones. When eye A has the same x as eye B, the game draws only one: one frame can hold both eyes.

**A face needs a palette [C]**, seen to fail (2026-12-22): `renderTextureLoadFromTable` always draws with one. An RGBA8 image stops the port with "unhandled tcg src 21". CI8 with an RGB5A3
palette works. The files in `Face/wide/` are narrower around the centre, by about 0.77 (measured on a few faces), for the 16:9 picture that widens them again.

**Adding records [C]**: `faceResidentFilesLoad` reads the count from the file and registers each record by its FID in the global name table; bit 2 of the byte at +0x21 also
registers its FID_L. A name that is not found gives `FID_DUMMY`. New records at the end of a moved table work in the game (2026-12-22, macOS ARM64, Rev 0).
`Face/wide/facedata.bin` is a second table, for 16:9: change both.

`Face/wide/` holds 16:9 variants with the same names, and `face/minipack.cms`
the small map-UI portraits. Each `Face/*.cms` is an LZ10 TPL with several
images (full portrait plus eye/mouth animation frames).

## `window/icon.cms` (icons)

LZ10 + TPL with two CI8 images, RGB5A3 palettes. `window/icon_wide.cms` is the same for 16:9, with cells of 18x24 and 24x32 that the game stretches.

| Image | Cells | Content |
|---|---|---|
| 0, 768x288 | 24x24, 32 a row | 4 rows of affinities, weapon types, buttons and marks, then 8 rows of items |
| 1, 1024x96 | 32x32, 32 a row | skills, and marks of classes |

**Which cell [C]** (`sheetIconDrawColoured`): the drawing functions take a frame, 0 for nothing, and cell = frame - 1. The icon of an item is frame `(u8)icon + 0x81`, so cell icon + 128: an item has
256 icons to choose from, however tall the sheet. The disc's items use all but 59, 254 and 255 (Rev 0). `#Pnnn` in a text is a frame too.

**Colors:** image 0 has a palette of 255 entries, 220 of them different. Merging the equal ones leaves about 36 for new icons without a change of the others. Moving the palette to the end of the file,
with 256 entries, works in the game (2026-12-22, macOS ARM64, Rev 0). `port/editor/portrait.cpp` (`draw_icons`) does both.

## Other single-purpose `.bin`

`dictionary.bin` / `dictionaryF.bin` (glossary entries), `conversationroom.bin`
and `soundroom.bin` (extras menus) are label-less IS tables of pointer-rich
records; dump them with `isbin.py` and inspect. Not yet decoded.
