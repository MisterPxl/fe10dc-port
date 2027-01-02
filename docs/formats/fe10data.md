# FE10Data.cms, FE10Growth.cms and Shop/shopitem_*.bin

Fire Emblem: Radiant Dawn (RFEE01 Rev1). The decoder is `tools/formats/fe10data.py`
(library and CLI). All three files are IS relocatable containers (see `isbin.py`).
`.cms` files are LZ10-compressed first. Integers are big-endian. "ptr" means a
relocated u32 pointer field: it is listed in the container's pointer table and holds
a data-relative offset, usually to a NUL-terminated Shift-JIS/ASCII ID string.
Offsets below are relative to the record start unless stated otherwise.

Confidence labels:
- **verified**: field meaning checked against known in-game values and/or the
  loader code in the DOL.
- **code**: offset, size and type taken from the Ghidra pseudo-C, but the meaning
  is not fully confirmed.
- **guessed**: inferred from data patterns only.

## Loader overview (main.dol)

`gameDatabaseLoad` (0x80109B18) looks up each table label with `residentDataFindByName(name)` and
either keeps a pointer into the file or expands the records into heap structs:

| Table | Loader | Runtime struct | Lookup |
|---|---|---|---|
| PersonData | `gameDatabasePersonsLoad` | 0xfc bytes, array `lbl_804CB794` | `personRecordById(id)` (1-based), by PID string `personRecordByName` |
| JobData | `gameDatabaseJobsLoad` (+ `jobRecordResolvePointers` fixup) | 0x11c, `lbl_804CB79C` | `jobRecordById(id)`, `jobRecordByName(JID)` |
| ItemData | `gameDatabaseItemsLoad` | 0x50, `lbl_804CB7A4` | `itemRecordById(id)`, `itemRecordByName(IID)` |
| SkillData | kept in file, `lbl_804CB7AC` | 0x2c raw | `skillRecordAt(idx)`, `skillRecordByName(SID)` |
| TerrainData | kept in file, `lbl_804CB7B0` | 0x10 raw | `terrainRecordById(idx & 0xff)` |
| DivineData | kept in file, `lbl_804CB7D8` | 0xc raw | `divineRecordAt(idx)` |
| ChapterData | stream copy, `lbl_804CB7D4` | 0xb4 (same as file) | `chapterRecordAt(idx)`, `chapterDataFind(chapter_no)`, `chapterRecordByName(CID)` |
| GroupData | kept in file, `lbl_804CB7E0` | 0xc raw | `groupRecordAt(idx)` |
| KiznaData | kept in file, `lbl_804CB7E4` | 0xc raw, scanned until null PID | functions around 0x80111A00 |
| RelianceData | `supportResolvePartners` | in place, PIDs resolved to person structs | person+0xdc → record |
| RelianceParam | `supportResolvePartners` → `lbl_804CB808` | 16 bytes | |
| 3SukumiData | `fn_80110000` area (line ~1704 of 80110000.c) | | |
| BioData | `80104000.c`, `80124000.c` | | |
| NOBTL_* | `fn_8011C000` area, label built with `strcpy("NOBTL_")` + name | | |
| FE10PersonGrowth | `fn_8011F9xx` (8011C000.c line ~2820) | | |

Table counts in the file header are read as `u32`. The game assembles them from
bytes (`b0<<24 | b1<<16 | u16`), which gives the same value. FE10PersonGrowth is
the exception: it uses a u16 count.

Common string enums (taken from DOL string compares):
- Weapon-rank strings: 12 chars, one per weapon type in the order sword, lance, axe,
  bow, knife, strike, fire, thunder, wind, light, dark, staff (`itemWeaponRankArrayFromName`).
  The letters map to weapon EXP thresholds: `-`=0, E=1, D=31, C=71, B=121, A=181,
  S=251, `*`/SS=331. In an item's rank string, `N` means no rank (`weaponRankFromName`).
- Item type (`weaponTypeFromName`): sword 0, lance 1, axe 2, bow 3, knife 4, blow 5,
  fang 5, flame 6, thunder 7, wind 8, light 9, dark 10, rod 11, ballista 13,
  item 14, acc 15, card 16, elemental 17, neutral 18.
- Affinity (`affinityIndexFromName`): invalid -1, fire 1, thunder 2, wind 3, water 4,
  dark 5, light 6, heaven 7, telius 8 (= Earth).

## DatabaseHead (0x0)

u32 0, ptr build date string ("2007/08/22 15:25:05"), ptr author string.

## PersonData (0xc): characters, 461 records (verified)

The table is a u32 count followed by variable-length records, laid out exactly as
the loader `gameDatabasePersonsLoad` walks them:

| Off | Size | Type | Field | Runtime | Conf. |
|---|---|---|---|---|---|
| 0x00 | 1 | u8 | skill count `n` | | verified |
| 0x01 | 1 | u8 | unused (always 0, the loader ignores it) | | code |
| 0x02 | 1 | u8 | base level | +0x1e | verified (Ike 11, Micaiah 1, Edward 4, Sothe 1) |
| 0x03 | 1 | u8 | female flag: if nonzero, the loader adds `SID_FEMALE` (`lbl_804CA4DC`) | | verified (code + data) |
| 0x04 | 4 | ptr | PID | +0x00 | verified |
| 0x08 | 4 | ptr | MPID (name message) | +0x04 | verified |
| 0x0c | 4 | ptr | MNPID (description message) | +0x08 | verified |
| 0x10 | 4 | ptr | FID (portrait) | +0x10 | verified |
| 0x14 | 4 | ptr | JID (default class) | +0x14 | verified |
| 0x18 | 4 | ptr | affinity string | idx at +0xe1 | verified |
| 0x1c | 4 | ptr | weapon-rank string | u16[12] at +0x32 | verified |
| 0x20 | 4·n | ptr[] | SID skills | skill list +0x4c | verified |
| +0 | 4 | ptr | extra skill (null in every record) | | code |
| +4 | 16 | ptr[4] | AID animation sets | +0xec..+0xf8 | verified (IDs) |
| +0x14 | 27 | bytes | stat block, see below | | |

The record ends at `(stat_block + 0x1e) & ~3`.

Stat block (offsets inside the 27-byte block):

| b | Type | Field | Runtime | Conf. |
|---|---|---|---|---|
| 0 | u8 | biorhythm type (0..9, 0xff for generic units) | +0xe4 | guessed |
| 1 | u8 | unknown, 0xff for generics, mostly 3 | +0xe5 | guessed |
| 2 | u8 | unknown, 0xff for generics, mostly 8 | +0xe3 | guessed |
| 3 | u8 | unknown bitmask (0/3/7/15/31) | +0xe0 | unknown |
| 4 | u8 | authority stars (Ike 3, Sanaki 4, Caineghis 5, Dheginsea 5) | +0x21 | guessed (strong) |
| 5..8 | s8×4 | laguz gauge: gain per turn, gain per battle, loss per turn, loss per battle (Tibarn 8,15,-4,-3) | +0xe8..0xeb (`personRecordSetBytesE8`) | guessed (strong) |
| 9..16 | s8×8 | personal base modifiers HP Str Mag Skl Spd Lck Def Res, added to the class bases | +0x22..0x29 | verified |
| 17 | s8 | con modifier, added to class con | +0x1f | verified (Edward -3 → 7, Sothe -2 → 8) |
| 18 | s8 | unknown (always 0) | +0x20 | unknown |
| 19..26 | u8×8 | growth rates, same stat order | +0x2a..0x31 | verified |

How this was verified:
- Ike's growths 65/55/10/60/35/30/40/15 match the published RD figures.
- Ike's bases are class (Brave) bases plus personal modifiers: 38+6=44, 9+15=24,
  1+1=2, 13+15=28, 11+12=23, 0+14=14, 9+12=21, 2+5=7. This matches his RD join
  stats.
- The same holds for Micaiah (Light Mage) and Edward (Myrmidon).

## JobData (0x924c): classes, 171 records (verified)

The table is a u32 count followed by variable-length records, walked by `gameDatabaseJobsLoad`:

| Off | Size | Type | Field | Runtime | Conf. |
|---|---|---|---|---|---|
| 0x00 | 4 | ptr | JID | +0x00 | verified |
| 0x04 | 4 | ptr | MJID (name message) | +0x04 | verified |
| 0x08 | 4 | ptr | Japanese internal name (half-width kana) | +0x08 | verified |
| 0x0c | 4 | ptr | MH_J (help message) | +0x0c | verified |
| 0x10 | 4 | ptr | previous class JID (promotes from); resolved to a pointer by `jobRecordResolvePointers` | +0x10 | verified |
| 0x14 | 4 | ptr | next class JID (promotion) | +0x14 | verified |
| 0x18 | 4 | ptr | alternate class JID (laguz transformed/untransformed) | +0x18 | guessed (strong) |
| 0x1c | 4 | ptr | natural weapon IID (IID_NAIL1, IID_BEAK1, ...) | +0x1c | guessed (strong) |
| 0x20 | 4 | ptr | AID animation | +0x20 | verified (ID) |
| 0x24 | 4 | ptr | base weapon ranks (12-char) | u16[12] +0xb8, raw ptr +0xe8 | verified |
| 0x28 | 4 | ptr | max weapon ranks | u16[12] +0xd0 | verified |
| 0x2c | 1 | u8 | con | +0xf0 | verified (Brave 12, Myrmidon 10, Light Mage 5) |
| 0x2d | 2 | u8,s8 | unknown pair #0 | +0xf1/0xf2 (`jobRecordSetPair`) | code |
| 0x2f | 2 | u8,s8 | unknown pair #1 | +0xf3/0xf4 | code |
| 0x31 | 1 | u8 | skill count `n` | | verified |
| 0x32 | 1 | u8 | class-type (SFXC) count `m` | | verified |
| 0x33 | 1 | u8 | unknown (0 or 21) | +0xfa | unknown |
| 0x34 | 1 | u8 | movement type: the column of a terrain's move costs (`mapMoveCostGridBuildForUnit`). Thief 11, Rogue 12, armours 4, ... | +0xf9 | code |
| 0x35 | 1 | u8 | movement | +0xf5 | verified (Hero 7, Myrmidon 6, Light Mage 5) |
| 0x36 | 1 | u8 | skill capacity (15/20/30/50/60) | +0xf7 | guessed |
| 0x37 | 1 | u8 | sight in the fog of war, in tiles (`unitEffectiveVision`): most on foot 3, riders and armours 2, Thief 4, Assassin 5, goddesses 20 | +0xf8 | verified in the game with copies of 0, 3 and 8 (`script_checks/fog`) |
| 0x38 | 1 | u8 | unknown (always 0) | +0xf6 | code |
| 0x39 | 3 | | padding | | code |
| 0x3c | 4·n | ptr[] | SID class skills | skill list +0x24 | verified |
| +0 | 4 | ptr | extra skill (SID_SOARING, SID_ROAR, ...) | +0xb4 | code |
| +4 | 4·m | ptr[] | SFXC_* class types (used for effectiveness) | flags u16 at +0xee | verified |
| +4m+4 | 32 | u8 | caps[8], bases[8] (s8), class growths[8], promotion gains[8] (s8) | caps +0x104, bases +0xfc, growths +0x10c, promo +0x114 | verified |

The record ends at `(stat_block + 0x23) & ~3`. The loader forces the runtime Luck
base (+0x101) to 0, so the class Luck base byte is ignored. Runtime +0xfb (max
level) is computed, not stored: 40 if the class has `SID_ANIMALIZE` (laguz),
otherwise 20.

How this was verified: the caps of Myrmidon (30/20/10/20/20/30/20/10), Hero (Brave),
Vanguard (65/37/15/40/37/30/32/23), Rogue and Light Mage match the published RD
maximum-stat tables exactly. The bases were checked through the person sums above.
Class growths are not the player growths; the game presumably uses them for
generic units (guessed).

## ItemData (0xdf24): items and weapons, 296 records

The table is a u32 count followed by variable-length records (`gameDatabaseItemsLoad`):

| Off | Size | Type | Field | Runtime | Conf. |
|---|---|---|---|---|---|
| 0x00 | 4 | ptr | IID | +0x00 | verified |
| 0x04 | 4 | ptr | MIID (name) | +0x04 | verified |
| 0x08 | 4 | ptr | MH_I (help) | +0x08 | verified |
| 0x0c | 4 | ptr | weapon type string | idx +0x12 | verified |
| 0x10 | 4 | ptr | second type string (usually the same) | idx +0x13 | code |
| 0x14 | 4 | ptr | rank string (E..S, `*`, N) | u16 wexp +0x18 | verified |
| 0x18 | 4·3 | ptr[3] | EID effect IDs | +0x40..0x48 | verified (IDs) |
| 0x24 | 2 | u16 | icon index, only the low byte is used ([sheet](containers.md#windowiconcms-icons)) | +0x16 | [C] |
| 0x26 | 2 | u16 | price per use: a shop asks value × uses | +0x10 | verified (own prices in the shop, 2026-12-26, `script_checks/shops`) |
| 0x28 | 1 | u8 | might | +0x1c | verified (Ragnell 18) |
| 0x29 | 1 | u8 | hit | +0x1d | verified (Ragnell 80, Iron Sword 90) |
| 0x2a | 1 | u8 | crit | +0x1f | verified (Killing Edge 30, Ragnell 5) |
| 0x2b | 1 | u8 | weight | +0x1e | verified (Ragnell 20) |
| 0x2c | 1 | u8 | uses | +0x1b | verified |
| 0x2d | 1 | u8 | weapon EXP gained | +0x1a | guessed |
| 0x2e | 1 | u8 | min range | +0x20 | verified |
| 0x2f | 1 | u8 | max range | +0x21 | verified (Ragnell/Thunder 2) |
| 0x30 | 1 | u8 | unknown (1, 2, 0xff for legendary weapons) | +0x15 | unknown |
| 0x31 | 3 | | padding | | code |
| 0x34 | 1 | u8 | unknown (always 4) | +0x2c | code |
| 0x35 | 1 | u8 | attribute count `a` | | verified |
| 0x36 | 1 | u8 | effectiveness count `e` | | verified |
| 0x37 | 1 | u8 | flags: bit0 stat bonus present, bit1 growth bonus present | | verified |
| 0x38 | 4·a | ptr[] | attribute strings, turned into flag bits at +0x38/+0x3c by `itemFlagKeywordParse` (infinity, valuable, healing, twice, longfar, magsw, eqA, sealsteal, stormsw, ...). `eqA` to `eqI` make a weapon personal: only a person with the skill `SID_EQ_A` to `SID_EQ_I` can use it (played with copies, `script_checks/walls`). `revatr` (0x400 at +0x3c) turns the weapon triangle around in `weaponTriangleBonus`; no item of the disc has it (played with copies, `script_checks/triangle`). `blow` (0x4) keeps claws and breaths for who has `SID_LYCANTHROPE`, that is, has transformed, or `SID_FINALBOSS`; it also says `infinity` and `valuable` (played with copies without it, `script_checks/beasts`). `resire` (0x2000) gives the damage to who strikes, whatever the weapon type (played with copies, `script_checks/tomes`) | | verified |
| +0 | 4·e | ptr[] | SFXC_* effective-against classes | flags at +0x0c | verified |
| +0 | 10 | s8 | (if flag bit0) bonus to HP Str Mag Skl Spd Lck Def Res Mov Con | +0x22..0x2b | verified |
| +0 | 8 | s8 | (if flag bit1) growth bonus (unused in this file) | +0x2d..0x34 | code |

The record ends at `(end + 3) & ~3`. The stat-bonus order was verified with the
stat boosters: Seraph Robe HP+7, Energy Drop Str, Spirit Dust Mag, Secret Book Skl,
Speedwing Spd, Ashera Icon Lck, Dracoshield Def, Talisman Res, Boots Mov+2, and
Statue Frag Con. Ragnell gives Def+5.

## SkillData (0x127f0): 142 records × 0x2c (fixed)

| Off | Type | Field | Conf. |
|---|---|---|---|
| 0x00 | ptr | SID | verified |
| 0x04 | ptr | MSID (name) | verified |
| 0x08 | ptr | MH_SKILL help | verified |
| 0x0c | ptr | MH2_SKILL help 2 | verified |
| 0x10 | ptr | EID effect 1 | verified (ID) |
| 0x14 | ptr | EID effect 2 | verified (ID) |
| 0x18 | ptr | IID of the skill's item (scroll/icon) | guessed |
| 0x1c | u8 | skill index (equals the record index) | verified |
| 0x1d | u8 | category? (1 normal, 2 Astra/Adept/Cure, 3 internal: HERO/FEMALE/HIGHER, Tempest/Serenity) | guessed |
| 0x1e | u8 | capacity cost. Category 3 with cost 0 marks the skills that players never see (`SID_FLY`, `SID_HIGHER`, ...) | guessed |
| 0x1f | u8 | icon index (increases with record index) | guessed |
| 0x20 | u8 | entry count of list A | verified (structure) |
| 0x21 | u8 | entry count of list B | verified (structure) |
| 0x22 | u16 | unknown (always 0) | |
| 0x24 | ptr | list A: `{u8 flag, pad[3], ptr ID}`×count | verified (structure) |
| 0x28 | ptr | list B: same format | verified (structure) |

The ID lists mix SID, PID, JID and SFXC entries. For example, Adept's list A holds
SID_ADEPT plus three herons, and its list B holds SFXC_HUMAN and SFXC_ALIZE. This
looks like a "cannot learn" list (A) and a "can learn" list (B), with flag 1 for
specific IDs and 0 for class types. The meaning is guessed. Every skill also has
its own label `SID_*` in the container.

## TerrainData (0x14f20): 199 records × 0x10

The table starts with u32 0 instead of a count. The game hard-codes 199 entries
(`databaseTerrainHashAll`).

| Off | Type | Field | Conf. |
|---|---|---|---|
| 0x00 | ptr | Japanese name (hashed by `databaseTerrainHashAll`) | verified |
| 0x04 | ptr | MT_ message | verified |
| 0x08 | ptr | parameter block (0x2c bytes, shared between variants) | verified |
| 0x0c | u8 | not the id used on maps: that is the record index (`databaseTerrainIdFind`; 進入禁止 has index 167 and 254 here) | code |
| 0x0d | 3 | padding / unknown | |

Parameter block: [0..2] avoid, def and res bonus for set A; [3..5] the same for
set B, for units that fly; [6] heal %; [7] flags; [8,12,16] ptr EID and two SFX IDs;
[20..42] 23 move costs per movement type (0xff = impassable). Verified in the game on
2026-12-22 (macOS ARM64, Rev 0, `script_checks/terrain`): set A in the forecast, set B for a
Dragon Knight, and the healing at the start of a turn. `battleTerrainBonusSet` chooses the set and
reads the bonuses as signed bytes; the AI looks for tiles that heal (`aiMoveToHealingTileAnywhere`, code only).
The costs were verified on 2026-12-23 (same platform, `script_checks/costs`) for types 0, 1, 4, 6, 8, 10, 11 and 13: the byte at 20 + type is what a unit pays
(`mapMoveCostGridBuildForUnit`), and a negative one closes the tile. Types by the classes that have them: 0 to 3 on foot, 4 and 5 armor, 6 and 7 mages, 8 and 9 riders, 10 fliers,
11 and 12 thieves, 13 the Bandit, 14 to 17 laguz and dragons, 18 villagers. **Flag 1** says that nobody stops there (崖, 溶岩, 森), fliers included: when a map starts, the
game puts a unit of such a tile on the nearest one that is free (`spawnTileCheck`, seen in play). The other flags are guessed.

**Free records.** No record can be added: 199 is in the code. No map, script or placement of the disc names these
ones, all variants whose first record is used in their place (a search of the 386 files of `zmap`, `Scripts` and the root, Rev 0, 2026-12-22):
平地５ to 平地７ (5 to 7), 湿地２ to 湿地５ (9 to 12), 雪原３ to 雪原５ (18 to 20), 石畳３ to 石畳５ (23 to 25), 洞窟３ (28), 海岸 and 海岸２ (48, 49),
荒地１ to 荒地３ (52 to 54), 浅瀬２ (56) and more. The builder of campaigns gives them to terrains with bonuses of their own, in this order
(`own_terrains`, `port/editor/radiant.hpp`): the name stays, the parameter block is a new copy and the message is new.

## BattleTerrIndex / BattleTerrName

BattleTerrIndex is a u16 terrain count (199), a u16 map count (44), then per map:
a ptr map name (`bmap00`, ...) followed by 199 × u16 indices into BattleTerrName,
where 0xffff means none. The record is padded to 404 bytes. BattleTerrName is an
array of ptrs to background names (`bg0101街`, ...). The records end exactly at BattleTerrName.

Read in the code (2026-12-25) and seen in the running game with tables of our own (macOS ARM64, Rev 0, `tools/port/script_checks/fights`):

- `battleSceneRecordFill` prepares a fight. It takes the terrain of the attacked unit (of the attacker when there is only one unit) and the name of the map, and
  `battleTerrainFindByName` looks both up here. When a shot passes over a terrain with flag 0x20, that terrain counts instead.
- No index (0xffff): the game takes the first one of the row, of terrain 0. All maps of the disc give one there. A map without a row gets a fixed default name.
- A name is a record of `FE10BMapData` in `FE10Battle.cms` (119 records of 16 bytes after a u16 count: ptr name, then up to five u16 indices into
  `FE10BMapModel`, 0xffff for none). `FE10BMapModel` has 146 records of 24 bytes: ptr folder of `zbg/`, then more. The second and third model are the
  views used when both fly, among others (guessed).
- 13 names there have no place in this table. Some are tests or for events; others say "for general use" (汎用): `bg汎用01草原1` to `3` (grassland, `bg0001grd`), `bg汎用02森林` (wood, `bg0002wod`),
  `bg汎用03岩山` (rocky mountain, `bg0003clf`), `bg汎用04雪山` (snowy mountain), `bg汎用05崖淵` (edge of a cliff, `bg0005clf`). They work when a table names them.
- The game finds both tables by their labels, so a file can move them. The builder of campaigns writes new ones at the end, with one row for each chapter
  (`add_fights`, `port/editor/records.cpp`).

## ChapterData (0x24278): 60 records × 0xb4 (fixed)

The loader copies each record unchanged into a 0xb4-byte runtime struct.

| Off | Type | Field | Conf. |
|---|---|---|---|
| 0x00 | ptr | CID (`C0101`, `CFINAL`, `T01`) | verified |
| 0x04 | ptr | MCT name message | verified |
| 0x08 | ptr | map file (`bmap0101`, `lmap11`, `tutorial01`) | verified |
| 0x0c | ptr | script / dispos name | guessed |
| 0x10 | ptr | message file name (`C0406` for 0406a/b) | guessed |
| 0x14 | ptr×4 | always null | |
| 0x24 | 3 × 0x20 | per-difficulty conditions: ptr[3] MW_* win conditions, ptr[5] ML_* lose conditions. The order is probably Easy/Normal/Hard in JP terms (Normal/Hard/Maniac in the US release) | guessed |
| 0x84 | u8 | chapter number (lookup key in `chapterDataFind`), 0x50+ for tutorials | verified (code) |
| 0x85 | 3 | unknown | |
| 0x88..0x8f | u8×8 | unknown; 0x89 and 0x8a look like small counts, 0x8b is s8 (-2), 0x8c: the battle preparations, 0 none, 1 the usual ones (`sallyProcStart`, [maps_events.md](maps_events.md)); 0x8e and 0x8f flags. 0x8d not zero: optional chapter, its low bits are the difficulties that play it (`chapterFlagBitByKind`) | 0x8c verified (played with 0 and 1), 0x8d verified (code), the rest unknown |
| 0x90 | ptr | affinity string (chapter biorhythm/affinity?) | guessed |
| 0x94 | ptr | RID base room | guessed |
| 0x98 | ptr | battle background name | guessed |
| 0x9c | ptr | weather (晴れ, 曇り, 室内, 夜, ...) | guessed |
| 0xa0 | ptr | RID second room | guessed |
| 0xa4 | ptr | PID leader (Micaiah or Ike) | guessed |
| 0xa8 | 12 | unknown (always 0) | |

**More chapters than the disc.** The table can grow, and the numbers 56 to 79 are free: 55 is `CFINAL`, 80 to 83 are the tutorials. Seen on
2026-12-28 with a trial build of the campaign builder (macOS ARM64, Rev 0): 24 records added at the end, `C0556` to `C0579`, with their own maps, scripts and
messages. A campaign of 54 chapters that used 24 of these numbers ran to the ending in one session, with forced wins, and a save made before chapter 79 resumed
there with the same army and items. With the 54 of the disc that makes 78.

- Every number up to the highest one needs a record: at the end of a chapter the game holds the number before the next one for a moment (`BMSetChapter` takes
  the number less one), and an unknown number crashes in `soundMapBgmLookup`.
- `SND_MAP_BGM_DATA` has a row without a chapter that serves those it does not name.
- The menu of a unit showed Order in chapter 79 and not in chapter 2. Probably `gameDataChapterNotMainStory`, which is true from chapter 4 on.
- The history of a save has 60 entries, in play order: one playthrough stays at 60 chapters at most, whatever the number of records.
- Not tried: battle preparations in such a chapter, Windows, Rev 1. The campaign builder does it: it fills the slots of the disc first, then `C0556` and on.
- 78 chapters in one campaign, 50 of them played in one session to the ending: `tools/port/script_checks/campaign/check.sh NEW_FOLDER all`.

## Small tables

| Label | Layout | Conf. |
|---|---|---|
| DivineData (0x146c4) | u32 count 9, then {ptr affinity, u8 atk, u8 def, u8 hit, u8 avoid, u8[4]}. Fire = Atk+1 Hit+5, Earth = Avoid+15, ... | guessed (strong) |
| DivineParam (0x270fc) | u32 count 64 (8×8 affinity pairs), then {ptr aff_a, ptr aff_b, u8, u8, u16} | layout verified, meaning unknown |
| RelianceData (0x1a2b4) | supports: u32 count 71, then {ptr PID, u32 n, n×{ptr partner PID, s8 unk (0/-1), u8 unk (0..4), u16 0}}. Each person lists itself first. `supportResolvePartners` stores the record pointer in person+0xdc | layout verified (ends exactly at ChapterData); field meanings guessed |
| RelianceParam (0x146b4) | 16 bytes, `32 64 96 97 0f 1e 03 05 04 01 02 02 01 00 ff fe` (C/B/A thresholds 50/100/150?) | guessed |
| GroupData (0x26cac) | u32 count 45, then {u32 id, ptr JP name, ptr MG_ message} (armies such as 暁の団) | verified |
| KiznaData (0x26ecc) | bonds: u32 count 46, then {ptr PID a, ptr PID b, u8 unk (1), u8 value (10, 5), u16 0}. The runtime iterates until a null PID | layout verified; in Rev 0 the 46th record names two Japanese test units (`ヘル`/`デス（Ｍ１−５Ｂ）`) with no person record, so the game's null-terminated scan sees 45 (the script table `kizna` keeps 46) |
| 3SukumiData (0x27400) | weapon triangle: u32 count 27, then {ptr attacker type, ptr defender type, s8 damage, s8 hit, u16 0}. Sword vs axe = +1/+10, sword vs lance = -1/-10 | verified |
| GameData (0x14734) | 0x88 bytes, read as u16[68] (pairs such as 40/28, 15/15, 100/100). Probably global constants | unknown |
| BioData (0x27548) | 10 × float[4] (biorhythm curves?) | guessed |
| BioParam (0x275e8) | 5 × {float, s8[8]}, e.g. 0.8 / +10 +10 0 +10 +20 | guessed |
| NOBTL_TABLE (0x27624) | u32 22. Each `NOBTL_<NAME>` label holds {ptr owner PID}, then {ptr PID, u32 0} pairs until a null PID: characters that will not fight each other | layout verified |

## FE10Growth.cms (label FE10PersonGrowth)

The file is u16 count (375), u16 0, then 0xc-byte records {ptr PID, u8
abs_level_first, u8 abs_level_last, u16 0, ptr rows}. `rows` holds
`last-first+1` rows of 8 bytes (HP..Res), giving the absolute stats at each
absolute level (tier×20 + level). For example, Ike's first row (abs level 31 =
Hero lv 11) is 44/24/2/28/23/14/21/7.

The reader at 8011C000.c (~line 2820) indexes rows by `absolute level - first`,
clamped to `last - first`. It compares each row with person bases plus class
bases, so it is probably used for fixed/average stats, for example auto-leveled
units or FE9 save-transfer adjustment (purpose guessed; layout verified).

## Shop/shopitem_{n,h,m}.bin

These are uncompressed IS containers, one per difficulty. The labels are suffixed
with a chapter ID:
- `SHOP_PERSON_<CID>`: 4 bytes (often 01 02 03 04 or 06 06 06 00): the
  shopkeepers, that of the weapon shop first and that of the item shop second. 1 is Muston, 2 is Aimee; 0 crashes the
  screen. Seen for the first two bytes (2026-12-26); the others are not read by these two shops.
- `WSHOP_ITEMS_<CID>` (weapon shop) and `ISHOP_ITEMS_<CID>` (item shop):
  {ptr IID, u32 unk} pairs, terminated by a null IID. In the item shops, unk is
  often `01 nn 00 00`, which may mark limited or bargain stock (guessed).
- `FSHOP_ITEMS_<CID>` (forge): 60 × {ptr MIK_* weapon kind, ptr MDV_* material,
  ptr optional third ID}.
- `FSHOP_CARD_DATA`: u32 count 12, then {ptr MESS_FSHOP_CARDnn, 8 unknown bytes}.

## Writing (patcher)

`fe10data.py patch FILE EDITS.json -o OUT [--compress auto|yes|no]` edits `FE10Data.cms`,
`FE10Growth.cms` or `Shop/shopitem_*.bin` in place and writes the container (LZ10 for
`.cms` by default). Tables: `person` (key PID), `job` (JID), `item` (IID), `skill` (SID),
`chapter` (CID), `growth`, `shop`:

```json
{"person": {"PID_IKE": {"growth_str": 60, "job": "JID_X", "weapon_ranks": {"sword": "S"}}},
 "item":   {"IID_IRONSWORD": {"might": 9, "price_per_use": 120, "type": "sword"}},
 "job":    {"JID_BRAVE": {"cap_hp": 99, "promo_str": 2, "skill_0": "SID_X"}},
 "growth": {"PID_IKE": {"31": {"hp": 7}}},
 "shop":   {"C0102": {"weapons": ["IID_IRONSWORD", {"iid": "IID_X", "unk_4": 0}],
                      "items": [], "person": [1, 2, 3, 4]}}}
```

Field names are the flat names of `fe10data.field_names("person", db, "PID_IKE")`: numbers
(`level`, `base_hp`, `growth_str`, `cap_spd`, `promo_res`, `might`, `price_per_use`, `unk_b3`,
...), ID/string references (`job`, `affinity`, `face`, `skill_0`, `attribute_1`, `effect1`,
`map`, ...). References take a string or `null`; an existing identical string is reused,
otherwise it is appended to the data. `weapon_ranks`/`base_ranks`/`max_ranks` take
`{type: letter}` and rewrite the 12-character string. Unknown tables, ids, fields, wrong
types and out-of-range values (u8 0..255, s8 -128..127, u16) are refused with an error and
nothing is written. Growth keys are absolute levels (`tier*20+level`, as in the table).

Shop lists are replaced by a new list at the end of the data (`{ptr, u32}` entries and a null
word) and the `WSHOP_ITEMS_<CID>` / `ISHOP_ITEMS_<CID>` label is moved (created if
missing; the old bytes stay as dead space). Entries default `unk_4` to 0; item-shop entries
on the disc often carry `01 nn 00 00` there, copy it if you need a limited stock.

Limits: record sizes are fixed; lists cannot grow or shrink (`skill_N` / `attribute_N` /
`effective_vs_N` edit an existing slot only; item stat bonus/growth fields exist only on
records that already have the block); terrain, supports, bonds, skill sub-lists and the
small tables are not patchable yet (use `isbin.ISBuilder` directly).

Verified (2026-12-19, RFEE01 Rev 1): an empty patch of `FE10Data.cms`, `FE10Growth.cms` and
the three shop files is **byte-identical** (5/5; the two `.cms` also survive
LZ10-compress/decompress); edit tests (numbers, new and existing strings, rank dict, growth
row, shop replacement, error cases) re-read correctly through `parse_*` with every other
field unchanged. In the game (2026-12-19, port on Windows x64, Rev 1,
`tools/port/script_checks/formats/check.sh`): a patched `FE10Data.cms` gave the new item and
character numbers. Patched growth and shop files were not run.

## From records to a unit

Read in the code of `unitInitFromSpawnRecord` (makes a unit) and checked in the running game with changed copies (2026-12-22, macOS ARM64, Rev 0,
`tools/port/script_checks/values/check.sh`), except where noted:

- **Level**: the higher of the person's level and the one in the `dispos` record.
- **Statistics**: class base plus person modifier plus level-ups, kept between 0 and the class cap each time they are read (`fn_80122460.cpp`). Luck of the class counts as 0. Con has no cap.
- **Weapon ranks**: the base ranks of the class; a rank of the person replaces that of its type; then the class's highest rank limits both
  (`unitWeaponRankAdjust`). A unit placed with a weapon above its rank gets the rank of that weapon (`unitRaiseWeaponRanksFromItems`).
- **Rank strings** have 12 characters: sword, lance, axe, bow, knife, strike (`blow`), fire (`flame`), thunder, wind, light, dark, staff
  (`rod`). `-` is none, `*` is SS.
- **Skills**: those of the person and the class in one list of 18 places. `SlotAdd` writes through a null pointer when it is full (from the code only).
- **Level-up**: a statistic at its cap is not rolled. A growth of 100 always gave the point, one of 0 never did.

## Adding records

The person, job and item tables can grow **at their end**. `fe10data.append(b, "person", [("PID_NEW",
"PID_EDDIE")])` adds a copy of a record under a new ID; `patch` then changes it (library only, no command).
Records are contiguous, so the table moves to the end of the data and its label with it.

In the game (2026-12-19, Windows x64, Rev 1, `tools/port/script_checks/records/check.sh OUT base`, 16 of 16): a new
character (462) of a new class (172) with a new sword (297) was placed by a `dispos` file, had the stats and names of its
own records, fought with its battle model, gained EXP and used up its sword. It came back from a Battle Save
and, four chapters later, from a save in the base, and was on the map of 1-4. The same with 300 more records before each new one (762, 472, 597).

- **Order.** Saves store numbers with a table of names and look each name up again, so a save
  made with the small tables loads with the large ones, where the numbers differ. Event scripts can also ask for a
  person by number (`scriptMessSetPersonNameArg`): never insert before the disc's records.
- **A missing ID** is safe in a save: without the new tables the unit is gone and the rest loads.
- **Limits.** The loaders allocate by the count in the file. Persons stop at 32767 (a s16 in the talk context),
  classes and items at 65535 (u16). Far below that, the save slot counts: 98,304 bytes, no bounds check in the writer
  (`streamWriteString`). Each record costs its ID without the prefix, plus one byte, in every slot. The save after four chapters uses 27,600 bytes; the one with
  900 more records 41,258. A full late-game army was not measured.
- **A battle scene finds its models by the disc's IDs.** `FE10Battle.cms` has a table by `AID_*`, `PID_*` and `JID_*` for the fighters
  (`battleUnitRecordForUnit`) and one by item ID for the weapon in hand (`battleWeaponByItemId`). A new class on a person without an `AID_*` in the first table finds nothing: the scene
  opens **without fighters** and closes at once, while the fight itself counts. A new weapon finds nothing either: empty hands. The run above
  did not show it, as its person kept the `AID_*` of a character of the story. Campaigns answer with the copied IDs (`fe10_unit_look`, `fe10_item_look`, set in
  `port/editor/campaign_host.cpp`; 2026-12-22, macOS ARM64, Rev 0, `script_checks/looks`). A mod that adds records itself does not have this.
- **An item used from the menu does nothing under a new ID.** The game finds its effect by the name `<IID>_UFX`
  (`itemUseEffectHandlerFind`) and finds none: a copy of the Vulnerary shows 8/8 uses, but "Use" is grey. Weapons do not need
  it. Registering the data of the copied item's name under the new one (`residentSymbolAdd`) is enough: a copy of the Herb then
  heals 10 HP (2026-12-20, `port/editor/campaign_host.cpp`).
- **The game knows a staff by its record.** How much it heals (`itemHealAmount`: `IID_LIVE` 10, `IID_RELIVE` 20, `IID_RECOVER` 120, each plus the
  magic of the user), its animation (`itemApplyUseEffect`) and what it heals at the start of a turn (`itemTurnRecoveryBonus`) compare the item with the records of
  the disc. A copy healed the magic only, with no animation; its `might` counts for nothing. For a campaign the host puts the disc's record in place
  of the copy (`fe10_item_original`, `port/editor/campaign_host.cpp`; 2026-12-26, macOS ARM64, Rev 0, `script_checks/staves`; the start of a turn
  from the code only). The AI does the same with the staff of a healer ([Staves](maps_events.md)). A mod that adds items itself does not have this.
- **An item lying on a map tile** keeps only the low byte of its number (`mapObjFindOrInsertKind7`): 297 would become 41. This already
  holds for the disc's items 256 to 296 (the skill scrolls and a few more). A chest names its item by its ID string and is not affected, from the code only.
- **Supports.** Without a `RelianceData` record a character has none, and the support menu shows it in
  grey. A support record that belongs to an unknown person would crash at boot (`supportResolvePartners` does not check), from the code only.
- A level-up works, with the growths and caps of the new records (2026-12-22, macOS ARM64, Rev 0, `script_checks/values`).
- Not run: a class change, a new laguz class, the forge, the epilogue. All code that knows an item by its ID: [items_by_id.md](items_by_id.md), a class or a character: [people_by_id.md](people_by_id.md).

## Open questions

- Person block bytes 1, 2 and 3, and the exact semantics of the biorhythm byte.
- Job bytes 0x2d..0x30 (two u8/s8 pairs), 0x33, 0x34 and 0x37.
- Item byte 0x30, whether 0x26 really is price per use, and the second type string.
- Skill list A/B semantics (flag meaning) and skill byte 0x1d.
- Chapter bytes 0x85..0x8f and the difficulty order.
- Terrain set A vs set B, and the meaning of the 23 movement-type columns.
- GameData, BioData and BioParam semantics.
