# Chapter maps and events (FE10 / RFEE01 Rev1)

Covers the battle map grid (`zmap/*/map.cmp` → `map.bin`), unit placement
(`zmap/*/dispos_{n,h,c}.bin`), and the event script VM (`Scripts/*.cmb`).
It also describes the world map (`gmap/`) and gives short notes on `FE10Conversation.cms`.

Tools (Python 3.9, stdlib only, in `tools/formats/`):

| tool | input | output |
|---|---|---|
| `mapdata.py` | `zmap/<map>` dir, `map.cmp`/`.pak`, `zbg/*/bf.*`, or raw `map.bin` | ASCII terrain grid (`--terrain FE10Data.cms` resolves ids), `--props`, `--env`, `--json`, `--obj OUTDIR [--tex]` |
| `dispos.py` | `dispos_*.bin` | groups and units as text or `--json` |
| `cmb.py` | `Scripts/*.cmb` | pseudo-C listing (default), `--asm`, `--strings`, `--json` |

Each tool can also be used as a library: `mapdata.open_file()` returns a `MapData` with `.to_dict()`, `dispos.parse()` returns a dict, and `cmb.open_file()` returns a `Script` with `.functions`, `.decode()`, `.pseudo()` and `.to_dict()`.

Confidence tags: **[V]** verified against code or data across all files,
**[C]** read from the Ghidra code but not fully exercised, **[G]** a guess.

All `fn_*`/`lbl_*` names refer to `fe10-decomp/build/ghidra_c`.

---

## 1. Map ids ↔ chapters

`ChapterData` in FE10Data.cms (entries of 0xB4 bytes) links each chapter id
(CID) to its map and script, for example `C0101 / MCT0101 / bmap0101 / C0101`.
The scripts are `Scripts/<CID>.cmb`, loaded by `chapterScriptAndMessageLoad` through
`"Scripts/%s.cmb"`. **[V]**

| map dir | chapter |
|---|---|
| bmap0101 … bmap0111 | Part 1: 1-P, 1-1 … 1-9, 1-E (bmap01NN = chapter NN-1, last one = Endgame) |
| bmap0201 … bmap0205 | Part 2: 2-P, 2-1, 2-2, 2-3, 2-E |
| bmap0301 … bmap0315 | Part 3: 3-P, 3-1 … 3-13, 3-E |
| bmap0401 … bmap0406 | Part 4: 4-P, 4-1 … 4-5 |
| bmap0407a … e | 4-E-1 … 4-E-5 (scripts C0407a…e) |
| lmap01 … lmap12 | maps of the sub-chapters C0401a/b, C0402a/b, C0403a/b, C0404a/b, C0405a/b, C0406a/b (ChapterData). They have no dispos files. **[G]** they are the side maps of the Part 4 multi-army chapters |
| emapXXXXy | event-only stages for cutscenes (only `dispos_c.bin`) |
| tutorial01…04 | tutorial maps (scripts T01…T04.cmb) |
| bmap0000 / C0000 | trial or debug chapter (CID C0000) |
| always | `dispos_c.bin` with globally used units, read by fn_80044000 |
| test*, debug | development leftovers |

Data checks:
- bmap0101 = 1-P **[V]**. Micaiah (Light Mage) and Edward (`PID_EDDIE`, JID_BLADE) are in `mikata`. Leonardo joins in group `z01`. The boss is `PID_PUGO`, with Goon bandits.
- bmap0102 = 1-1 **[V]**. Nolan (`PID_NOYCE`, Fighter Lv7) joins. The boss is Isaiya (Myrmidon, wind affinity).
- bmap0201 is Elincia and Marcia against Zeffren. bmap0407e is Ike, Micaiah and Tibarn against `PID_ASTARTE`.

---

## 2. Map grid and scenery: `map.bin`

`map.bin` lives inside an LZ10 `pack` archive: `zmap/<map>/map.cmp` (one map,
`emap0201a`, ships an uncompressed `map.pak`). Battle backgrounds
`zbg/<bg>/bf.cmp|.pak` use the **same** format; 6 zbg test files use an older
layout (`mapbuilddescB`, `mapbuildinstB`, `mapcapacityB`, `mapextraB`, `mapfogB`, `maplightB`)
that is not decoded. The pack also holds the prop models `<name>.g/.gs[/.ga]` and one
shared `texpack.tpl` (see graphics.md). `map.bin` is an **IS binary container** with
labels `<map>:<section>`. **[V]**

Loader (80138000.c ~l.1170): `disposFilesLoad` (dispos preload) → `sceneryLoadMapData` mapdata →
`sceneryLoadLight` maplight → `sceneryLoadFog` mapfog → `sceneryLoadShader` mapshader →
`sceneryEntryLoadFromBuffer` ×N mapdesc → `sceneryLoadMapInst` / `sceneryEntryRead` ×N mapinst → `sceneryRefreshTerrainAfterChange`
(panels `sceneryLoadTerrainGrid`, roof `sceneryLoadRoofPanel`, links `sceneryLoadLinks`). The zmap path sets
`k = map+0xD0 = 0.2` (`lbl_804CDEC0`); the zbg path sets `k = 3.0` (`lbl_804CDEC4`). **[V]**

Tools: `mapdata.py` (ASCII grid), `--props` (descriptors and placed instances
with matrices), `--env` (light, fog, shader, links), `--json` (everything),
`--obj OUTDIR [--tex]` (one OBJ scene with panel surface and every prop placed through
gmodel.py, map space).

### 2.0 Coordinate systems **[V]**

| frame | definition |
|---|---|
| model units | what `.gs` vertices use. **1 tile = 5 model units** (`lbl_804CDE7C` = `lbl_804CF72C` = 5.0). House models are e.g. 15×10 for a 3×2 footprint |
| map space | engine units before the root matrix: X = tile column, Z = tile row, **Y = up**. Model → map scale is `k` (0.2), so 1 tile = `U = 5k` = 1.0 on battle maps |
| panel height | s16 `h`; `y = -h / 2000 · U`. **Negative h = up.** The divisor is header f32 @0x08 (always 2000.0; runtime keeps `1/2000` at `lbl_803EC898+0x1D424`) |
| engine world | `E4 · map space`, with `E4` (map+0xE4, built at 80138000.c l.2108) = `R0 · [S(-1,1,1) if map+0xCC] · Ry(map+0xE0 deg) · T(map+0xD4..DC)`. `R0 = Rx(+3π/2)` (`lbl_804CDEE0`) for battle maps (map+0xB1 == 0), identity for backgrounds. Translation, rotation and mirror are 0 by default |

Checks:
- Placed prop heights equal the panel ground under them: 82% exactly and 95% within
  0.5 tile, out of 7232 single-tile props on 128 maps.
- The big ground model (e.g. `bmap0101.gs`, 400×360 model units) is placed at tile
  (−23, −19), i.e. `-bg_origin`. Its surface matches −h/400 at the tile centres.
- The placed bbox centre of 98% of 15230 props falls inside its `rect`.
  The remainder are fences that sit on tile edges.

### 2.1 `mapdata` header (sceneryLoadMapData)

| off | type | meaning | conf |
|---|---|---|---|
| 0x00 | u8 | version: 4 (241 files), 3 (lmap06/09/10/11 + 4 zbg), 2 (test_taisen*, 1 zbg). Header is 0x20 / 0x24 / 0x28 bytes | V |
| 0x01 | u8 | skipped | V |
| 0x02 | u8 | width (tiles), → map+0x4C | V |
| 0x03 | u8 | height (tiles), → map+0x4D | V |
| 0x04 | u16 | mapdesc count | V |
| 0x06 | u16 | mapinst count | V |
| 0x08 | f32 | height divisor (2000.0). Runtime: map+0xC4 = 1/value | V |
| 0x0C | s8,s8 | `bg_origin` → map+0xAB/AC. Equals −(x,y) of the big ground instance in 94/128 maps. Used as `(64 − v)·5k` in the shadow projection (`mapCursorOverlayDraw`) | C |
| 0x0E | s8,s8 | `shadow_center` → map+0xAD/AE, about (w/2, h/2) | C |
| 0x10 | u8 | `shadow_size` → map+0xAF (32 or 64); half of it is the ortho extent (`mapOverheadTextureStageSetup`) | C |
| 0x11 | u8 | → map+0xB0: border width in tiles. `mapGridBuildFromScenery` sets the playable rectangle `Map +8..+0xB` to `border .. w - border`, `border .. h - border`; the AI skips units outside it (`MapOutU`, rQ `aiBuildUnitOrder`). 10 on `bmap0101` (see SERVICES.md, fe10.units 1.5) | C |
| 0x12 | u8 | `fow_fill` → `lbl_804CA734`: light of the tiles in the dark, 255 as bright as the others (`fogBufferRebuild`). 50 to 120 on the fog maps, 120 to 255 where only the outside is dark | V |
| 0x13 | u8 | skipped | V |
| 0x14 | u32 | flags, see below | C |
| 0x18 | u8 | grid overlay alpha (→ map+0xBB; replaced at draw time by the option value, fn_80134000.c l.2307) | G |
| 0x19 | u8[3] | grid overlay RGB (→ map+0xB8..BA): white or black | G |
| 0x1C | u8 | scroll enable (`lbl_804CB84C`). Only bmap0201 (2-P, the sea flight) sets it. Tile lookups then wrap (80118000.c) | V |
| 0x1D | s8,s8 | scroll step x,y (`lbl_804CB84F/50`; bmap0201: −1, 0) | C |
| 0x1F | u8 | scroll period (`lbl_804CB851`, 64) | C |
| 0x20 | ptr | (v≥3) affinity/effect name → `affinityIndexFromName` → map+0x4E (`invalid`, `fire`, `thunder`, `wind`, `water`, …) | C |
| 0x24 | f32 | (v≥4) `depth_clamp` → map+0xC8 = grid+0x1D428. Tile heights (+down) are clamped to it in `mapTriangleAtPoint` (10.0 typical) | C |

Flags @0x14:

| bits | meaning | conf |
|---|---|---|
| 0x10000000 | roof layer active. Set in exactly the 33 maps that have `roofpanel`/`roofindex` and roof props | V |
| 0x40000000 | props drawn in 3 extra passes (`sceneryDrawEntriesByFlags`) | C |
| 0x000C0000 | `lbl_804CB830`: 0x80000 → 1, 0xC0000 → 2, 0x40000 → 3. Value 1 appears on the night maps 2-2, 3-P, 3-1, 3-6, 4-1 and is excluded by several systems (`!= 1 && != 2`), and it is fog of war: `SetSight(1)` hides the enemies out of sight (`script_checks/fog`). Value 3 builds a darkened tile texture with `fow_fill` | G |
| 0x01F00000 | `lbl_804CB834` enum (0..0x15, `sceneryPickSightAndWeather`), copied into the battle struct +0x15FC (battle background set?) | G |
| 0x20000000, low bits 0x01..0x80 | set on almost all maps, meaning unknown | – |

### 2.2 Terrain panels: `uniquepanel` + `panelindex` **[V]**

- `panelindex`: one u16 per tile (`width*height`, padded to 4 bytes), indexing `uniquepanel`.
- `uniquepanel` entries are 0x0C bytes: s16 h[4] corner heights, ptr terrain name.
  - Corner order (from the edge vectors in `sceneryLoadTerrainGrid` and the quad order 0,1,3,2 in `sceneryOverlayBuild`):
    0 = (x0,z0), 1 = (x1,z0), 2 = (x0,z1), 3 = (x1,z1). **[V]**
  - The terrain name is hashed to a TerrainData id (`databaseTerrainHashAll` / `databaseTerrainIdFind`), as before. The result goes to `DAT_803ed8a5[y*64+x]`.
- Runtime: `sceneryLoadTerrainGrid` copies the panel corners to grid+0x15422 ("top" heights) and the
  base corners to grid+0x1D42C. It then marks planar tiles (both triangle normals
  within 0.999..1.001) in the bit set grid+0x2542C. Planar tiles are interpolated as one plane,
  other tiles as four triangles around the tile centre, whose height is the mean of the corners
  (`mapTriangleAtPoint`, `mapSurfaceHeightAt`). **[C]**
- **Heights and movement.** `mapGridEdgeFlagsFromHeights` compares the two corners each pair of neighbours has on its common edge, in the main
  layer (roof included). A difference of 0.2 tile (400 raw) or more closes that edge to movement and to the range fill.
  The slope inside a tile never blocks or costs anything. A cliff of the disc (崖) is a slope without a step: its terrain closes it,
  not its height. **[C]**; the slope was also seen in play (a bandit walked down 1.5 tiles in one tile).
- **Terrain closed on foot.** The last 23 bytes of the parameter block are costs by movement type. 水路, 湖, 海 are closed to most units but
  cost 2 for type 13, which bandits have: one crossed 水路 in play. 池, 崖, 岩, 堀 are open to type 10 (fliers) only, who cannot stop on 崖. **[V]** for 池 and 水路
- **Height in combat.** From 0.5 tile of difference (`battleHeightAdvantageCompute`, `battleForecastCompute`), the higher side gets a bonus. Size and exact conditions
  were only read in the code, not checked in play. **[G]**

### 2.3 Layers: main / base / roof

- **base** (`basepanel`/`baseindex`, all maps): corner heights only (terrain still comes
  from `uniquepanel`). This is the ground used for units, cursor and tile overlays: `mapGridCellHeightAverage`,
  `mapGridCornerHeightChecked`, `sceneryOverlayBuild`. Where a house stands, `uniquepanel` gives the roof top
  (e.g. −12199 = 6.1 tiles) and base gives the street level (−6000 = 3.0). Without a base
  layer, both arrays come from `uniquepanel`. **[V]** (prop heights match base)
- **roof** (`roofpanel`/`roofindex`, 33 maps): if header flag 0x10000000 is set,
  `sceneryRefreshTerrainAfterChange` walks every prop whose descriptor is a roof object (`sceneryEntryIsBlocking`:
  desc flag 0x800 or 0x1000, not 0x10) and that is still present (instance
  state bits 0x0C clear, `sceneryEntryIsClosed`). For those props it calls `sceneryLoadRoofPanel(map, rect clamped to the map, desc&2)`,
  which overwrites terrain and "top" heights in the rect with roof panels. With desc flag 2 it also overwrites the base heights.
  When the object is removed (bits 0x0C set, e.g. a broken wall), the tiles revert to the main layer. **[C]**

### 2.4 `mapdesc`: model descriptors (0x24 bytes, sceneryEntryLoadFromBuffer → 0xC0 runtime)

| off | type | meaning | conf |
|---|---|---|---|
| 0x00 | f32[6] | model-space bbox min xyz, max xyz (equals the .gs vertex bounds). Runtime +0xA0; used for culling (`sceneryEntryBoundsUpdate`) | V |
| 0x18 | u32 | flags (runtime +0xB8), see below | C |
| 0x1C | ptr | model name. Loads `<name>.g` (`gAnimSkeletonOpenDefault`), `<name>.gs` (`gModelResourceOpen`), `texpack.tpl`, and `<name>.ga` if flag 0x200 | V |
| 0x20 | u8,u8 | footprint w (x) and d (z) in tiles (runtime +0xBC/BD). Pivot for scaling and mirroring | V |
| 0x22 | u16 | skipped | V |

Descriptor flags. Draw-pass ids go to `gActorSetDrawPriority`; their materials are documented in materials.md.

| bit | meaning | conf |
|---|---|---|
| 0x2 | roof also rewrites base heights | C |
| 0x10 | pass 0x80; never a roof | C |
| 0x20 / 0x40 / 0x80 | passes 0x95 / 0x8C / 0x8B. 0x40 also sets object flags 0x30000 and enables ground snapping (`cameraGetActive`) | C |
| 0x200 | animated, `.ga` loaded | V |
| 0x800 / 0x1000 | roof object (0x800 also pass 0x94) | C |
| 0x2000 | translucent (pass 0x93 when a material named `map_trans` exists) | C |
| 0x4000 | animation loop end from node info 0x37 | C |
| 0x20000 | pass 0x8A. With 0x40000000 the instance gets flag 4 (not drawn) | C |
| 0x40000 | hidden while a unit stands on or next to the rect | C |
| 0x800000 | random animation start frame | C |
| 0x1000000 | door-like open animation (`procBuildAnimStep`, 8013C000 l.192) | G |
| 0x4000000 | sand pass on backgrounds | C |
| 0x8000000 | culling bbox min.y lerped by mapshader+0x58 | C |
| 0x10000000 | y scale = `easeInCurve(0,1,1,s,2)` instead of s (curve not decoded; mapdata.py uses s) | C |
| 0x100, 0x1, 0x100000 | common, meaning unknown | – |

#### Bridges and stairs

Heights of the base layer under every `brdg*` and `strs*` instance of the 43 `bmap*` packs, against the height of the instance. **[V]**

- Stairs (terrain `階段`): the origin of the model is at their foot. The base layer rises 0.5 tile per tile towards row 0 of the footprint, so 2 rows climb 1 tile and 4 rows climb 2.
  A `rot` of 64 puts the high side east, 192 west.
- Bridges (terrain `橋`): the base layer is flat, 0 to 0.15 tile above the origin. `brdg_day01` (28 x 8) covers a whole map.
- Not so regular: `strs_day03` and `strs_crm05` carry units on some columns only, `ladd01` stands on plain floor.

### 2.5 `mapinst`: placed props (0x14 bytes, sceneryEntryRead → 0xD0 runtime)

| off | type | meaning | conf |
|---|---|---|---|
| 0x00 | u8 | flags. Bit 0 = mirror X (150 props) | C |
| 0x01 | s8,s8 | tile x, y (map grid frame; may be negative or outside the map) | V |
| 0x03 | u8 | rotation: `deg = 360 − (rot·360 >> 8)`, stored as s16 1/64 deg at +0x0A | V |
| 0x04 | s8,s8 | sub-tile offset x, z in 1/64 tile (multiples of 8, ±32) | C |
| 0x06 | u16 | mapdesc index | V |
| 0x08 | s8[4] | rect x0, y0, x1, y1 (tiles). Used for roofs, hide-near-units and blocking (`sceneryEntryCoversTile`) | V |
| 0x0C | f32 | height in tiles, **negative = up** (equals −ground) | V |
| 0x10 | u8 | uniform scale × 64 (64 = 1.0; 40..112 seen) | C |
| 0x11 | u8[3] | skipped (always 0) | V |

Instance matrix (`sceneryEntryMatrixUpdate`, animation offsets 0), map space, column vectors.
`U = 5k`, `h = U/2`, `w,d = footprint·h`:

```
M = T(px·U, −height·U, pz·U)                     px = x + sub.x/64, pz = y + sub.z/64
  · T(h,0,h) · Ry(deg) · T(−h,0,−h)               rotate about the tile centre
  · [T(fw·U,0,0) · S(−1,1,1)]                     if flags & 1
  · [T(w,0,d) · S(s,sy,s) · T(−w,0,−d)]           if scale ≠ 1, about the footprint centre
  · S(k)                                          model → map units
world = E4 · M
```

`Ry` is PSMTXRotRad 'Y' (`[c 0 s; 0 1 0; −s 0 c]`). `mapdata.py` stores this matrix in `inst["matrix"]`.
Missing asset: bmap0312, zbg/bmap0312 and zbg/bmap0314 reference `ｌid_day01`
(full-width ｌ), which is not in the pack, so the prop is not drawn in the game either.

### 2.6 `maplight` (32 bytes, sceneryLoadLight / sceneryLightsInit) **[C]**, data **[V]**

| off | type | meaning |
|---|---|---|
| 0x00 | u8[2] | skipped (0) |
| 0x02 | s16[3] | light rotation a, b, c in **degrees** (`lbl_804CB840..44`). Not a vector |
| 0x08 | 4 × {u8 ambient RGB, u8 light RGB} | colour sets 0..3 (`lbl_80413BF8[i]` ambient, `lbl_80413BE8[i]` light). Scripts can change them (800DC000.c l.84) |

`sceneryLightsInit` fills the light environment ("GCamera.c" light sets at
`lbl_803B6710`, 9 × 0x128 bytes; `gLightAt(i)`):
- Light set 0: ambient = set 0 ambient, plus one type-1 light (directional) with colour = set 0 light and angles (a,b,c).
- Light set 1: the same with colour set 1. Light set 2 is a copy of set 1.
- Light set 3: ambient only (`lbl_804CDE88`, white).
- Colour sets 2 and 3 are unused at load time.

Which models use set 0 versus set 1 (map versus units?) is still open.

Direction (`gLightDirectionsBuild`): `dir = Rz(c)·Ry(b)·Rx(a)·(0,0,−1)` in map space, then through
the view and E4. All 252 files give a unit vector; 251 point down (indoor bg0103rom points up).
bmap0101: (−30, −150, −40)° → (0.010, −0.661, 0.750).

GX upload in `gLightsUpload` (per light slot 0..7, `GXLoadLightObjImm(1<<i)`):
- type 1/2 directional: `GXInitLightPos(dir·−10000)` in view space, `GXInitLightDistAttn(0,0,GX_DA_OFF)`, `GXInitLightSpot(0,GX_SP_OFF)`.
- type 3/4 specular: `GXInitSpecularDir`, `GXInitLightAttn`.
- types 5/7 point and 6 spot: `GXInitLightPos`, `GXInitLightDistAttn(ref, 0.5, GX_DA_STEEP)`, `GXInitLightSpot(30)`.
- Every type also calls `GXInitLightColor`, with colour scaled by an optional percentage byte.

### 2.7 `mapfog` (12 bytes, sceneryLoadFog / sceneryFogApply / gFogApply) **[C]**, data **[V]**

| off | type | meaning |
|---|---|---|
| 0x00 | u8 | skipped |
| 0x01 | u8 | enable |
| 0x02 | u8 | type − 1. Engine type = `enable ? t+1 : 0` (`lbl_804CB839`) |
| 0x03 | u8 | start |
| 0x04 | u8 | end. Distances = value · 5k (map units = tiles on battle maps; ×15 on backgrounds) |
| 0x05 | u8[3] | RGB |
| 0x08 | u8[4] | unused |

`GXSetFog(table[type], start, end, cam_near, cam_far, rgb+alpha)` with the type
table `{0, GX_FOG_PERSP_LIN, PERSP_EXP, PERSP_EXP2, PERSP_REVEXP, PERSP_REVEXP2}`.
After it come `GXInitFogAdjTable(width 608)` and `GXSetFogRangeAdj(1, 304)`. The fog colour is also
copied to `lbl_804CB0B4` (`gfxClearColourSet`, clear colour).
Sweep: 205 files have fog enabled, all with start < end. Battle maps typically use 30..85 tiles.

### 2.8 `mapshader` (sceneryLoadShader) **[C]**

| off | type | → map+ | meaning |
|---|---|---|---|
| 0x00 | u8 | – | version (0: 11 files, 1: 121, 2: 120) |
| 0x01 | u8[4] | 0x54..57 | 0x56 enables the bbox lerp of desc flag 0x8000000. The others are unknown |
| 0x05 | u8 | 0x58 | value/100, lerp factor |
| 0x06 | s16 | 0x5C | value/100 |
| 0x08 | u8, u8 | 0x64, 0x65 | |
| 0x0A | u8[4] | 0x66..69 | RGBA (usually ffffffff) |
| 0x0E | u8[4] | 0x60..63 | (v≥1) |
| 0x12 | u8 desc+1, u8, u8, u8[3] | – | (v≥2) material override on model `desc` (0 = none): material+0x25, +0x28, +0x2B..2D (+0x2E = `lbl_804CDE8F`) |

The rest of the section is the container's string pool (model names and so on). The consumers of
+0x54..0x69 are not traced yet (they go through `sceneryRootGet()` = the current map). **[–]**

### 2.9 `maplink` / `maplinkAt` / `maplinkAbs` (sceneryLoadLinks) **[C]**

Each is: u8[2] skipped, u16 count, count × {s8 x, s8 y, u8 v}. They write the per-tile
link word `DAT_803f1926[y*64+x]`:
- `maplink` sets the low byte = v.
- `maplinkAt` sets bits 8..11 = v.
- `maplinkAbs` sets `v + (~v & 0xF)·16`.

The bits are neighbour connections, read by `neighbourUnitsOpenVisit` / `neighboursTilesOpenVisit`:
1 = −x, 2 = +x, 4 = +y, 8 = −y. The `At` copy is tested together (0x101 …).
24 maps use maplink, 19 use maplinkAt, none use maplinkAbs. They probably mark walls and cliffs between tiles. **[G]**

### 2.10 Sweep

`mapdata.py` parses 252 of 258 files: all 128 zmap `map.cmp`, `emap0201a/map.pak`,
and 123 zbg `bf.cmp/.pak`. The 6 failures are the old-layout zbg test files.
`--obj` was spot-checked on bmap0101, bmap0404, emap0102a and lmap01 (≤1 s each, rest pose).

### 2.11 What can be reused when building a map? (RFEE01 Rev0 spot checks)

The terrain grid, the visible ground and the scenery are separate. On `bmap0101`,
`mapdata.py --props` gives 46 descriptors and 206 placements, including the
80 × 72 ground at (−23, −19) and a separate water model. The play grid is
32 × 30. The remaining 204 placements include 13 copies of `house_day05`
(3 × 2) and 45 of `fnce_day01` (1 × 1). At (16, 16) the base panel is at
height 2, the barrel model sits at 2 and the main barrel panel is at 2.5.
A visual edit alone does not update the terrain, heights or roof logic (§2.3).

The ground has reusable patterns **within** a mesh. In `bmap0101.gs`,
`GMesh.triangles()` gives 1,354 triangles in `map_base` and 476 in `map_wall`.
Group horizontal triangles in the first mesh by their minimum XYZ. Keep pairs
with four corners of a 20 × 20 model-unit square and a shared diagonal. This
finds 269 squares (including off-map scenery) with the same four UV0 assignments
relative to the square. One spans [13, 17) × [9, 13) in grid coordinates.
These 4 × 4 patches sample the same area of the paving atlas. All 269 are
part of the ground mesh and share a single placement.

Asset references are local to the pack. In `bmap0101`, `bmap0102` and `bmap0104`,
`house_day05.gs` differs at just one byte, the first layer's texture index
(4, 2 and 9 respectively). The three images from `TPLImage.decode()` have
identical dimensions and RGBA bytes. Resolve the material against its source
`texpack.tpl` before using the model elsewhere. Reuse varies by map. Counting
`mapinst()` by model name in each of the 43 `zmap/bmap*` directories found
repeated placements in 40. At the other extreme `bmap0407c` has just one
placement of `indr0407c`. These checks cover files on disc. Runtime loading
of rebuilt maps and reuse across other maps require separate verification.

## 3. Unit placement: `dispos_{n,h,c}.bin`

`dispos.py`. These are IS binary containers, LZ10-optional. Path built by `disposFilePathForKind` /
`disposRankNameForKind`: `zmap/<map>/dispos_<x>.bin`.

### 3.1 Which file **[C]**

The selector is the byte at `gameDataSettingsPtr(lbl_803CAB38)+0x11` (save/game settings,
probably difficulty):

| value | file | label suffix |
|---|---|---|
| 0 | dispos_n | `_n` |
| 1, 2 | dispos_h | `_h` |
| 3 | dispos_n | `_n` |
| 4 | dispos_c | `_c` |
| other | dispos.cmp | (none on disc) |

The data supports this reading:
- **c** = *common*. It holds the cutscene and event groups (`ev00`, `op01`, `ed00`, `first`, `C0101…`), shared by all
  difficulties. Event-only maps (emap*, always, tutorial*) have only `_c`. **[V]**
- **n** = normal and **h** = hard. Most maps have both, with fewer or weaker enemies in n
  (1-P: 4 enemies in n, 8 in h). **[V]**

The mapping to the US menu names Easy, Normal and Hard is unproven. The settings byte
0/1/2/3 sends JP "Normal" (US Easy?) to n, and the two harder settings both to h. **[G]**
US Hard therefore seems to share placements with Normal, with the difference coming from code (stat bonuses). This should be checked at runtime.

### 3.2 Layout **[C]** (loader disposReadAndFind, unit reader spawnRecordRead)

Labels: `<map>_date_<x>` holds a pointer to a build-date string. Every other label is a group,
named `<map>_mikata_<x>` (player), `_teki_` (enemy), `_midori_` (green/ally),
`_ki_` (yellow/other), `_zNN_` (reinforcement or joining units), `_evNN_`, `_opNN_`, `_edNN_`, and so on.
Scripts use the name without the suffix, for example `DisposRank("bmap0101_teki")` or
`InstantDispos("bmap0101_ev00_c")`.

Group:

| off | type | meaning |
|---|---|---|
| 0 | u8 | unit count |
| 1 | u8 | record version. Always 7; the reader only handles 7 |
| 2 | u8 | gtype (0..2). The loader turns 1/2/3 into runtime flags 2/4/8 (4 = units sorted first) **[C]** |
| 3 | u8 | group param. Copied into each unit (runtime +0x0D, +0x67). Values seen: 1, 9, 10, 14, 28, 40 (40 = event groups) **[G]** |
| 4 | unit[count] | 0x68 bytes each |

Unit (0x68 bytes):

| off | type | meaning | conf |
|---|---|---|---|
| 0x00 | u16 | serial, unique in the file (c: 2000+, n: 4000+, h: 6000+) | V |
| 0x02 | u16 | flags. See "Who stands on a player's record" below. Enemies usually have 0x0049 | C |
| 0x04 | ptr | PID_* | V |
| 0x08 | ptr | JID_* | V |
| 0x0C | u8,u8 | start x, y | V |
| 0x0E | u8,u8 | end x, y (unit appears at start, then moves or warps to end; often equal) | V/G |
| 0x10 | u8 | level | V |
| 0x11 | u8 | army: 0 player, 1 enemy, 2 ally, 3 other. Values 5, 7, 8, 9, 10 also occur (bit flags?) | G |
| 0x12 | u8 | initial laguz gauge (0..30). Only laguz JIDs have values other than 0 | V |
| 0x13 | u8 | small id (1..50), probably the AI team or group (`SEQ_TEAMCOMMANDERMOVE`) | G |
| 0x14 | s8[8] | per-unit stat modifiers (HP Str Mag Skl Spd Lck Def Res?) | G |
| 0x1C | u8 | unknown (0..32) | – |
| 0x1D | u8 | start facing. Values are {1,2,4,8,5,6,9,10}, which looks like an 8-direction bitmask | G |
| 0x1E | u8 | end facing (same value set) | G |
| 0x1F | u8 | unused (always 0) | V |
| 0x20 | ptr | affinity name (`invalid`, `fire`, `thunder`, `wind`, …) | C |
| 0x24 | ptr[7] | items IID_* (`/D` suffix = droppable) | V |
| 0x40 | ptr[5] | skills SID_* (`SID_FIXEDBEAST`, `SID_BOSS`, …) | V |
| 0x54 | ptr[5] | AI: attack sequence, move sequence, heal sequence, movement type `MTYPE_*`, last sequence (null becomes `SEQ_SAFETYMOVE`). See "What a unit does in its turn" below | C |

**What a unit does in its turn.** The sequences are small programs in `Cp/cp_data.cms` (LZ10), a label each: commands of 0x28 bytes that start with a
number, whose handlers and names (`CP_ALLUNITROD`, ...) are in a table of the executable (`lbl_8036A780`). The game runs the attack sequence, then the
move sequence if it did not act. Those that name nobody and no chapter, read from the file **[C]** and played on a map of lanes, for the enemy side and in part for
the ally side (`script_checks/behaviour`, macOS ARM64, Rev 0, 2026-12-22) **[V]**:

| Attack | Move | Effect |
|---|---|---|
| `SEQ_ALLUNITATTACK100` | `SEQ_NEARESTUNITMOVE` | attacks who it can reach, or else walks to the nearest opponent |
| `SEQ_ALLUNITATTACK100` | `SEQ_ATTACK2RANGEMOVE` | the same, but walks only when an opponent is within 2 x movement + range of its weapon (`CP_CHECKINVADE`: 9 yes and 10 no, for 4 and 1) |
| `SEQ_ALLUNITATTACK100` | `SEQ_NOMOVE` | attacks who it can reach, or else stays |
| `SEQ_NOMOVEATTACK100` | `SEQ_NOMOVE` | attacks from its tile only |
| `SEQ_NOATTACK` | `SEQ_NOMOVE` | does nothing |
| `SEQ_ALLUNITATTACK100` | `SEQ_LOOTERMOVE` | attacks who it can reach, or else goes to destroy the nearest village (4.2, "A village that falls"), or else walks to the nearest opponent |
| `SEQ_ALLUNITATTACK100` | one that starts with `CP_POINTMOVE` | attacks who it can reach, or else walks to a tile and stays |

A sequence starts with two commands that are not run: `0xfffffffe` with a pointer to its name at 0x18, then `0xffffffff` with its place in `CP_MOVSEQ_LIST` (121
names), the byte that a save keeps for the unit. `0x3e9` ends it. **`CP_POINTMOVE`** is number 0xc8 (`aiCmdPointMove`): u32 distance from the tile that counts as
arrived, u32 0xffff, u16 x and u16 y of the tile on the whole map, then u32 0 and flags. The tile is in the command, so the builder of campaigns writes it into a
sequence that only a chapter of the story uses (`SEQ_0...`, named nowhere else in the file), and keeps the name and the place of that sequence. Played, also after
a Battle Save (`script_checks/behaviour`, macOS ARM64, Rev 0, 2026-12-23) **[V]**.

`SEQ_ATTACKRANGEMOVE`, `SEQ_ATTACK1.5RANGEMOVE` and `SEQ_ATTACK3RANGEMOVE` differ only in the factor, and `SEQ_NEARESTUNITMOVE_FROM_2TURN` and `_FROM_3TURN` wait one and two turns
first (from the file only). `SEQ_ALLUNITATTACK100` also begins with commands for staves and for stealing.
**Staves.** The AI looks the staff of a unit up by its record in a list of the disc's items (`lbl_80387690`: `IID_LIVE` to `IID_MSHIELD`, filled by name in `aiItemIdTableResolveNames`),
and the row gives the function that picks who to use it on. A campaign's staff is a copy with its own record, so its healers did nothing, while the disc's Heal in the same hands healed. The two places
that search the list (`FindAct` in `fn_80165B48.cpp` and `equiv/fn_80169558.cpp`) now ask `fe10_item_original` first. `SEQ_ALLUNITATTACK100` and `SEQ_NOMOVEATTACK100` then heal
a wounded unit of their side, `SEQ_NOATTACK` does not (`script_checks/healers`, macOS ARM64, Rev 0, 2026-12-27) **[V]**.
The disc gives most of its healers `SEQ_ALLUNITROD100`, which was not tried.

**What kind of item it is.** When the game loads its items (`gameDatabaseItemsLoad`), `itemUseKindFromId` gives each a kind for the AI (+0x14 of the record in memory) by comparing its ID with a list: 0x81 heals (Heal to Physic, Herb
to Elixir), 0x83 to 0x88 the others, 0x13 or 0x85 an ID that is not in it. A copy was not, so no unit used its healing items, and a healer was not known as one. For a campaign the kind is now that of the item
it copies. The choice between healing items (`ItemVal` in `aiBetterItemSlot`, `aiUseItemOnSelf`, `aiTakeHealItemFromUnit`) compares records, and asks `fe10_item_original` too. Units with copies then do as those with the disc's
items (`script_checks/potions`, macOS ARM64, Rev 0, 2026-12-27) **[V]**.

**A wounded unit.** The heal sequence is not a program but a name and four bytes: `SEQ_NORMALHEAL` has 2, 30, 60, 1. Below 30 % of its HP a unit counts as wounded, until 60 %; the last byte lets it act on that. It uses
an item, or else walks to a healer or a tile that heals (`fn_8015F2DC.cpp`, `aiMoveToHealingTileAnywhere`) **[C]**; the item and the healer were seen **[V]**. Healers only go to units that count as wounded. `SEQ_NOHEAL` never does, so nobody heals that unit;
the `_NOACT` ones do, but do nothing themselves **[V]**. Flag 2 of the placement record keeps a unit on its tile in all this: 174 units of the disc with `SEQ_NOMOVEATTACK100` and `SEQ_NOMOVE` have it. The builder
sets it for `hold`, and `SEQ_NORMALHEAL_NOACT` for `idle`; before, both walked to a healer when wounded.

**Keys.** The AI opens chests only with flag 0x20 of the placement record, and doors with 0x10 (`unitSwapToAlternateClass`, `aiUseItemTreasureKey`, `aiUseItemDoorKey`). In the disc's files the 21 enemies with a key have neither: they
carry it for whoever defeats them. Four thieves of bmap0111 have 0x20, no key and `SEQ_LOOTERMOVE_ESCAPE_NODOOR`. The AI's list of these items (`lbl_80387380`: the two keys, Holy Water, the antidote, `IID_JACKLIGHT`) and `itemIsKey`
now know copies. With both flags set by a changed builder (not kept), an enemy with `SEQ_ALLUNITATTACK100` and a copied key opened a chest two tiles further and took the item, and another opened a door, as with the
disc's keys (2026-12-27) **[V]**. The builder does not set these flags.

**Units that arrive.** The disc puts them in a group of their own (`_zNN_`) and brings it with a turn event: `event[turn 8, 8, 0]` calls `DisposRank("bmap0103_z02")`, in
the player's phase. `DisposRank` waits until they stand. From the code (`disposReadAndFind`, `disposSpawnFromObject`, `unitRouteToFreeTile`) **[C]** and played for enemy, ally and other
(`script_checks/arrivals`, macOS ARM64, Rev 0, 2026-12-22) **[V]**:

- The third number of the event is the phase: 0 the player's, 1 the enemies'. C0307 has `event[turn 5, 5, 1]` with `DisposRank("bmap0307_z01")`. An enemy that comes so walks and attacks in that same
  phase, and a talk there is shown (played 2026-12-27). The phases follow each other in the order 0, 3 (other), 1, 2 (ally).
- In a group of gtype 1, as nearly all `_zNN_` groups are, a unit whose tile is taken goes to the free tile that costs it the least movement. In a group of another gtype
  the code leaves that unit out (not played).
- A record of side 1 to 3 with flag 8 makes a new unit, also when its PID is on the map or has died there.
- Around `DisposRank` the event may ask a flag with `get`: the group comes or not. An event of the enemies' phase knows a flag set in the player's phase of that turn (`script_checks/arrivals`, 2026-12-27) **[V]**.
- `ForceGetCount(1)` counts who is on the map: a rout does not wait for a group that has not come.

For the player the disc does the same: Sothe joins at turn 3 of C0103 with `bmap0103_z01`, flags 0x48. A group whose name contains `_mikata` follows the rules below at any turn
(`script_checks/members`, macOS ARM64, Rev 0, 2026-12-22) **[V]**.

**Who stands on a player's record [C]** (`fn_8010B964.cpp`, `disposSpawnOne`; played in `script_checks/progress/`):

| Flags | Disc use | Effect |
|---|---|---|
| 8 | 0x48, 0x1848, 0x184C | **joins**: the unit is made if its PID does not exist yet |
| 0x800 | 0x1C40, 0x1C44, 0x1848 | **forced**: this unit of the army stands here. `SID_HERO` has the same effect |
| neither | 0x440 | **a free place**: the first living unit of the army that is not on the map yet takes it, but nobody with `SID_HERO`. The PID of the record counts only if that unit has `SID_HERO`: then it comes here, even from another tile **[V]** |
| 4 | 0x184C, 0x1C44 | marks the leader (unit flag 0x100, `unitApplySpawnFlags`) |

A record of a dead unit becomes a free place, even with 8 and 0x800: nobody comes back to life. A unit without a record stays in the
army, and a later group can bring it (flags 0x1C40). An unforced record does not create anyone: a first chapter
where everybody has 0x440 starts with no unit. In a save, force 0 is on the map, 5 in the army, 6 dead.

---

### 3.3 Writing

`dispos.py FILE --json > map.json`, edit, `dispos.py build map.json -o OUT.bin`
(`build(info)` in the library takes the dict of `parse()`). Units: change `pid`, `jid`,
`level`, `army`, `start`/`end`, `flags`, `stat_mod`, `items`, `skills`, `ai`, `affinity`;
add or remove entries of `units`; add/remove/rename groups (`name`) or change `date`.
`count` and `offset` keys are ignored (count = `len(units)`). `items_slots`/`skills_slots`
keep the slot position of null entries; they are used only while they still agree with
`items`/`skills`, so editing the compact lists is enough. Fields not in the JSON default
to 0/null; `pid` and `jid` are required; byte fields are range checked (0..255,
`stat_mod` -128..127), `version` must be 7, group names unique.

Layout written like the disc's files: date pointer, groups in the given order (each
`0x68`-byte units), then the sorted unique string pool; labels sorted by name; strings are
shared.

Verified (2026-12-19, RFEE01 Rev 1): all 201 `dispos_{n,h,c}.bin` rebuilt from
`parse()` are **byte-identical**. Unit 0x1F and group data outside the documented fields
are written as 0 (they are 0 on the disc). In the game (2026-12-19, port on Windows x64, Rev 1,
`tools/port/script_checks/formats/check.sh`): the game deployed the units of an edited file.

## 4. Event scripts: `Scripts/*.cmb`

`cmb.py`. Files are not compressed. **Header and table integers are little-endian.**
Bytecode operands are big-endian. Loading is done by `scriptCmLoadScript`, which byte-swaps the header
when the platform needs it, then `scriptTableRegister` (relocation, symbol registration). Scripts form a linked list
`lbl_804CB6A0`; `startup.cmb` is always loaded. **[V]**

### 4.1 Container **[V]**

| off | type | meaning |
|---|---|---|
| 0x00 | char[4] | `cmb\0` |
| 0x04 | char[20] | own file name |
| 0x18 | u32 | date as hex digits, `0x20061024` |
| 0x1C | u32 | runtime: next script |
| 0x20 | u16 | runtime: base slot of this script's static variables |
| 0x22 | u16 | number of static variables (startup.cmb has 3, chapters have 0) |
| 0x24 | u32 | string table offset (0x2C). String operands are relative to it |
| 0x28 | u32 | function table: u32 header offsets, terminated by 0 |

Function / event header (0x14 + 2n bytes, followed by code):

| off | type | meaning |
|---|---|---|
| 0x00 | u32 | name offset (0 = anonymous). Named functions go into the global symbol table (`residentSymbolAdd`), so they can be called by name from any script |
| 0x04 | u32 | code offset |
| 0x08 | u32 | runtime: owning script |
| 0x0C | u8 | trigger kind (0 = plain function) |
| 0x0D | s8 | argument count |
| 0x0E | s8 | trigger parameter count n |
| 0x0F | u8 | unused. Holds uninitialised compiler garbage, as do the 1–4 padding bytes after code |
| 0x10 | u16 | own index in the function table |
| 0x12 | u16 | frame size in slots (args + locals) |
| 0x14 | u16[n] | trigger parameters (integers, or string-table offsets) |

The code starts at the next 4-byte boundary and runs up to the next header.

### 4.2 Trigger kinds

The game scans all loaded functions by kind. The checks live in 8009C000.c and 800A0000.c, for example
`turnWindowActive` (kinds 3 and 6), `eventFlagBitFromNodeName`, `eventNodeMatchActionArea`, `nodePairFlagsMatch`, `kind9NodeMatchTest`, `eventNodeCriteriaMatch`.
String parameters named "flag/cond" are looked up first as a script function; if one exists, it is
called as the condition (`scriptVmLoadByName`). Otherwise the parameter is treated as a flag name, and the event fires only while that flag is **not** set.

| kind | name in cmb.py | params | conf |
|---|---|---|---|
| 1 | flag_set | flag (fires when the flag is set, for example `gf_complete`) | C |
| 3 | turn | turn_min, turn_max (0 = any), phase (−1 = any; compared to `lbl_803CAB38[0x11]`, turn = `+0x12`) | C |
| 4 | area | x0, y0, x1, y1 (≤0 = measured from the far edge), army (−1 = any), flag/cond | C |
| 5 | location | x, y, command id (below), flag/cond | C |
| 6 | turn_end | same as 3, different hook | C/G |
| 7 | after_action | none. Win/lose checks run after actions | G |
| 8 | talk | pid_a, pid_b, both ways, flag/cond (Talk command) | C |
| 9 | battle_talk | pid_a, pid_b (empty = anybody), both ways, flag/cond (boss quotes) | C |
| 10 | unit_retreat | pid (startup.cmb, player units) | G |
| 11 | unit_defeat | pid. After the fight, before the unit fades (last words, below) | V |
| 12 | clear_bonus | one string. Bodies call `Achieve_CLEAR_BONUS` and similar | G |
| 14 | base_conversation | title, flag/function (`拠点会話_*`) | G |
| 15 | unit_action | none. Bodies use `MindGetMe()` (tutorial hints) | G |
| 17/18/19 | – | 4/5/4 strings (C0000, C0110, C0314, C0404) | – |
| 20 | epilogue | pid, condition function (CFINAL.cmb) | G |

**Who runs them [C].** Kinds 1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 15, 17 and 18 are run by one proc,
`eventCallerStep`: a scanner (`kind1NodeFlagSpawn` 1, `kind2NodeMatchSpawn` 2, `kind3NodeMatchSpawn` 3, `kind4AreaEventSpawn` 4,
`kind6NodeMatchSpawn` 6, `kind7NodeSpawn` 7, `kind8NodePairSpawn` 8, `kind9NodeSpawn` 9, `battleTalkSpawn` 10/11,
`kind15NodeSpawn` 15, `kind17NodeSpawn` 17, `kind18NodeSpawn` 18) creates it with a kind (+0x34) and a
condition function (+0x38); it then walks all loaded functions and runs each one of that kind
whose condition holds, one VM call at a time (it returns and resumes while a function waits).
Kinds 5, 13, 14, 19 and 20 are run directly by `kind5NodeSpawn`, `kind19NodeSpawn` and
`scriptSystemInit`. There is no per-event "done" mark: a function fires every time its condition holds,
so talks, battle talks and area events rely on the flag parameter their body sets, and turn events
on their turn range. Functions of a suspended script (magic `cmbS`, set by `scriptCmSleepScript`) are not run (`eventCallerStep` tests byte 3 for 0x53), and
`scriptNodeNext` skips suspended files when it crosses from one file to the next. A turn event's
trigger is checked at every phase start, so C0101's turn 1 events matched again inside the
tutorial map that turn 3 opens; they did not run, which fits C0101 being suspended while T01.cmb
runs (not checked by reading the magic at that moment). Observed with the fe10.events
on_trigger hook (docs/port/SCRIPTING.md), Rev 0.

**Command ids of kind 5 [C].** The unit menu shows an entry when a kind 5 function has the unit's tile and the id, and its
flag is not set. Choosing the entry runs the function; choosing Wait does not.

| id | Menu entry | Who | Hidden while this flag is set | Seen in the game |
|---|---|---|---|---|
| 9 | Visit (`menuIsActiveVisit`) | any unit | `訪問隠す` | yes |
| 11, 12 | door, chest (`menuIsActiveDoorOrChest`) | next to the tile, with a key or `SID_KEYFREE` (below) | – | yes |
| **13** | **Seize** (`menuIsActiveConquer`) | a unit with the skill **`SID_HERO`** | `制圧隠す` | yes |
| 14 | Escape (`menuIsActiveEscape`) | any unit | `離脱隠す` | yes |
| 42 | Arrive (`menuIsActiveArrive`) | **the function itself decides** | `到達隠す` | yes |

- **Visit, as the disc writes it** (C0102, C0202): `VisitIn`, `TalkEvent_Visit(text)`, `VisitOut`, `set(flag)`, `MindGetItem(iid)`. The flag is the one in the event's
  parameters, registered by `Startup` with `regist`. `VisitIn` does nothing (`scriptVisitIn` returns 1). One talk may bring several units: `UnitTransferToForceByPID` once for each (C0108: Sothe with Tormod, for Muarim and Vika too; C0308). It does nothing for who is not there or has fallen **[V]**.
  `MindGetMoney(gold)` gives gold and says so (chests and base conversations: C0105, C0107; a visit of ours, `script_checks/places`, macOS ARM64, Rev 0, 2026-12-27) **[V]**.
  `MindGetItem` is a function of `startup.cmb`: it shows "You got ...",
  and with 7 items carried it asks which one to drop. Each village of C0202 has a second event with id 38 and the same flag, which plays an axe attack and `BuildDestruction`.
  Seen in the game without the two `Visit` calls (`script_checks/places`, macOS ARM64, Rev 0, 2026-12-22).
- **A village that falls, as the disc writes it** (C0202) **[V]:** the AI runs event 38. Command 0xCC of `SEQ_LOOTERMOVE` (`aiCmdLooterMove`) wants the skill `SID_VILLAGEDESTROY`, which only `JID_BANDIT` has, and takes the nearest
  tile it can reach with an event 38 whose flag is not set (`aiFindLooterMoveTile`). Without one the sequence goes on as `SEQ_NEARESTUNITMOVE`. The attack sequence runs first.
  `BuildDestruction(x, y)` looks on the tile, then on its four neighbours, for a model with flag 0x40000 (`sceneryFindAtFlagged`), then for one with 0x800 there, a roof object (2.3), which it takes away (`buildDestructionProcSpawn`). It shows the model with
  flag 0x20000 on the same tiles, which was hidden: `des_crm01` under `house_crm01`, `house_crm02` and `bar_crm01` on 0202. Without flag 0x800 nothing falls, and the event goes on. Played with a map of our own
  (`script_checks/raids`, macOS ARM64, Rev 0, 2026-12-27), also by a class with a sword. `house_day01`, `house_day02`, `house_day04`, `house_beg07` and the tents of 0304 have the flags too, without a ruin on their maps; not tried.
- **Door and chest, as the disc writes them** (C0103, C0104): `DoorOpen(x, y)` or `TBoxOpen(x, y)`, then `set(flag)`, and `MindGetItem` for a chest. Both were played (`script_checks/chests` and `doors`, macOS ARM64, Rev 0, 2026-12-22):
  the unit stands **next to** the tile, not on it. `doorOrChestTargetsScan` looks at the four neighbours with a mask (1 chests, 2 doors) and `twoPassFlagScan` keeps those with an event 12 or 11.
  `aiTileCallbackAddMapObjects` is the same test for the AI, which also wants a free inventory slot for a chest.
- **Who may open [C]** (`menuIsActiveDoorOrChest`, `unitUnlockFlags`, `keyItemOpenFlags`): a unit with the skill `SID_KEYFREE` opens everything, with nothing spent. One with `SID_KEY50` does so from
  the chapter number 50 on; before that its entry shows greyed without the right key. Anybody else needs `IID_TREASUREKEY` (chests) or `IID_DOORKEY` (doors) in the inventory; a third item
  gives the mask 0x80, not identified. **The game compares the item with these very records**, so a copy of a key under another ID opens nothing.
  For a campaign the host puts the disc's record in place of the copy (`fe10_item_original` in `keyItemOpenFlags`, also for staves, set by `port/editor/campaign_host.cpp`). `SID_KEYFREE` belongs to `PID_SOTHE` and
  `PID_HEATHER`, `SID_KEY50` to `PID_VOLKE`; both are hidden skills (type 3, no cost).
- **The model of a chest [V]:** every event 12 of the disc's battle maps but one has the model `trsr01` on its tile (flags 0x80200, 1 x 1, animated), and the terrain `宝箱`, closed on foot. `TBoxOpen` looks for
  a model on the tile with flag 0x200 and without 0x410 (`sceneryFindEntryByFlags`), starts its animation and writes the object 0x23. The exception is (1, 14) of `C0000`, on stairs.
- **A door is a roof [V]** (2.3): its model has flag 0x1000 and not 0x10, and the header flag 0x10000000 is set. The `roofpanel` of its tile has the closed terrain (`扉` or `外扉`: `databaseTerrainIdFind` reads both
  as `扉`, 182, which nobody enters, fliers neither) and the main panel the open ground. `DoorOpen` finds the model with `sceneryFindEntryByFlags(0x1000, 0x10)`, writes the object 0x21, plays the animation and marks the instance as gone, so `sceneryRefreshTerrainAfterChange` no longer
  applies its roof panels **[C]**. The maps of the disc have a different model each (`gate_day01` on 0104 with event 11 at (18, 12), `indr0405dr01`...). Breakable walls (`壊れる…`) and towers have the same flags.
  A roof layer that equals the main one except under the doors is enough. The menu asks which door to open, even when there is only one. A Battle Save keeps the open doors.
- **A ballista is a map object of type 7 [V]:** `SetShooter(x, y, dir, "IID_...")` (`scriptSetShooter`, `mapObjFindOrInsertKind7`), called as the chapter starts, on the tile of the archer. It keeps the number of the item in 8 bits, the shots left, and `dir`: 1 left, 2 right, 4 south, 8 north limit
  the targets to that side (`mapRangeClipToSide`); 0, which the disc never uses, leaves all sides. C0107 has `SetShooter(9, 5, 4, ...)` with the model `shot01` on (9, 6), the tile in front, whose terrain `アーチ` nobody on foot enters. The shot turns the model that it finds on the tile or beside it (`sceneryFindAtFlagged`).
  The window of the terrain `アーチ` or `投石器` adds the name, the might and the shots left of a ballista within one tile (`mapObjFindNear`, `terrainInfoPanelDraw`). Who may shoot has the skill `SID_SHOOT`, of the classes ARCHER, SNIPER, SNIPER_SP and SAGITTARY (menu: `menuIsActiveBallista`).
  The AI shoots with the command 0x70 of an attack sequence (`SEQ_ALLUNITATTACK100_SHOOT100`): it walks to a ballista in reach, or uses that under it. The attribute `sh` of its item keeps the strength out of the attack.
- **A breakable wall is a door with HP [V]:** `SetFragile(x, y, hp)` (`scriptSetFragile`) writes a map object of type 4 with the HP left and the full HP, kept with the list of traps in a save. The disc calls it from
  `RegistLocationTT`, 5 to 70 HP: C0105 `SetFragile(11, 9, 40)`. The model is a roof as that of a door (`wall_sand_br01` on 0105, `indr0205br01` on 0205, doors too, as `gate_day01` on 0104), with the roof terrain
  `壊れる射壁`, `壊れる外射壁` or `壊れる土嚢`, closed to everybody. The menu shows `MMM_FRAGW` ("Break Wall") for a unit whose weapon reaches the tile. At 0 HP the event 58 of the tile runs, as the disc writes it:
  `DoorOpen(EventGetX(), EventGetY()); set(flag)`. Played with a map of our own (`script_checks/walls`, macOS ARM64, Rev 0, 2026-12-25): the damage is the attack power, and the HP left come back with a Battle Save.
  A wall of the disc was not attacked.
- **Any roof can be broken so [V]:** a model without animation (`fdtr03`, given the flag 0x1000) under the terrain `枯れ木` falls too, and the menu then says `MMM_FRAGT` ("Break Terrain"). `SetTerrData(x, y, "terrain")` before `DoorOpen` changes a tile for good:
  it writes an object 0x11, and units walk there at once. `BuildInstHide(x, y)` after `MapLoad` and `BuildInstShow(x, y)` need a model with the flag 0x80000 on the tile. A Battle Save keeps them all. Two tiles whose corners differ by 0.2 of a tile or more
  are not connected (`mapGridEdgeFlagsFromHeights`). Played with a map of our own (`script_checks/trees`, macOS ARM64, Rev 0, 2026-12-28), an enemy walked over it too.
- **Last words [V]:** a `unit_defeat` with `TalkEvent_Die("MS_...")` for an enemy, and `LocalDieTalkWithBgmChange` with `BGM_DEAD1` for a leader, with `gf_complete` after the words of a boss (C0202) and `gf_gameover` before those of a
  leader (C0104). Several `unit_defeat` for one person all run, in the order of the file. `TalkEvent_Die` is `BGMQuietOn(500)`, `TalkEvent`, `BGMQuietOff(1000)`. Played with an enemy, a boss and a leader of our own
  (`script_checks/moments`, macOS ARM64, Rev 0, 2026-12-25): the unit kneels while it speaks.
- `SID_HERO` belongs to `PID_MICAIAH` and `PID_IKE` in `FE10Data.cms`. The chapters of other leaders give it in their script:
  `UnitAddSkill(unit, "SID_HERO")` (C0201 to C0205, C0310, C0313, C0403, C0406) and take it back at the end with `UnitClrSkill`.
- **Area, talk and battle talk [C]** (`eventNodeMatchActionArea`, `nodePairFlagsMatch`, `kind9NodeMatchTest`), all played (`script_checks/moments`, macOS ARM64, Rev 0, 2026-12-22):
  - The body sets the flag of its parameters itself, or the event comes again. In 8 and 9 that text may name a function of the script instead (`TalkCheck_0308_ZIHARK`), which says whether the event may run. In 4 it is only a flag.
  - The `int` of 8: with 1, either of the two may start the talk; with 0, only the first. The `int` of 9: with 1, the two may be attacker or target; with 0, the first must be the attacker. An empty second person means anybody.
  - Both compare persons, so two units of one person are the same to them. In 4, an army of 0 is the player's, and an `x1` or `y1` (the last tile) of 0 or less counts from the far edge.
  - A boss with words for everybody starts them with `BossTalkExclusion(pid)` (of `startup.cmb`), which is true when that unit is in the fight, and returns: that unit has an event of its own (C0102).
  - After a talk the unit may still act. Its menu no longer has **Talk**.
- For 42 the game first runs the function with `Check()` true (`kind5NodeCriteriaRun`): it must return 1 to show the entry. C0103 compares
  `MindGetMe()` with Laura there. Without the `Check()` branch the entry never shows. The game asks nothing for 9, 13 and 14.
- **Escape, as the disc writes it** (C0102, C0104): any unit may choose it. The body fades and walks the unit out, calls `UnitEscape(unit)`, then does `set("gf_complete")` only when that unit, or the one it carries
  (`UnitGet(unit, 4)`), is the leader. It asks Yes or No too. `UnitEscape` moves a player unit to side 5 with the flag 0x4000. A later group can bring it back: the loop of a free place (`disposSpawnOne`) tests the flag
  0x200000 and `SID_HERO`, not 0x4000 **[C]**. In the next chapter it is in the army as before **[V]** (`script_checks/goals`, macOS ARM64, Rev 0, 2026-12-22).
- **Other ends, as the disc writes them:** a boss is an `event[unit_defeat PID]` that sets `gf_complete` (C0202); N turns to survive are an `event[turn N+1, N+1, 0]` that sets it (C0201: 9 for 8 turns);
  a turn limit is the same with `gf_gameover` (C0302: 13 for 12 turns); each unit that must live has its own `unit_defeat` with `gf_gameover`. All four **[V]**, same check. The chapter record has room for three victories and
  five defeats; the disc uses up to two and four.
- Seize and Arrive ask "... and clear map?" with No selected. The event body then only does `set("gf_complete")`.
- The goal shown on screen is separate: `BMSetWinTerm(0, "MW_制圧")`, or the chapter's record.
- Ids 38, 45, 55, 58 and 59 also exist on the disc; they were not traced.

Evidence: the code, and `tools/port/script_checks/seize/check.sh` (9 of 9, Windows x64, Rev 1, 2026-12-19).

### 4.3 VM and opcodes **[V]**

The interpreter is `scriptVmRun`, a switch on the opcode byte. The VM state has:
+0x08 the current function header, +0x0C the PC, +0x14 the frame base (locals), +0x18 the stack pointer.
Global variables live at `lbl_804CB6A8` (absolute slot numbers). All values are 32-bit.
Function calls go through `scriptVmPushFrame`: the args become the first locals, the rest of the frame is
zeroed, and four slots of saved state are pushed. Return values are pushed to the caller.

Operands: B = u8, H = u16 BE, b = s8, I = u32 BE.

| op | mnemonic | operand | effect |
|---|---|---|---|
| 00 | nop | – | (any unknown opcode is also a no-op) |
| 01/02 | ldL | B/H n | push local[n] |
| 03/04 | ldidxL | B/H n | i=pop; push local[n+i] |
| 05/06 | ldptrL | B/H n | i=pop; push ((int*)local[n])[i] |
| 07/08 | leaL | B/H n | push &local[n] |
| 09/0A | leaidxL | B/H n | i=pop; push &local[n+i] |
| 0B/0C | leaptrL | B/H n | i=pop; push (int*)local[n]+i |
| 0D–18 | ldG … leaptrG | B/H n | same six forms on global slots |
| 19 | push | b | push sign-extended byte |
| 1A | push | H | push u16 (negative numbers are written as push + neg) |
| 1B | push | I | push u32 |
| 1C/1D/1E | pushs | b/H/I | push string_table + offset |
| 1F | deref | – | push *(top) (top is kept) |
| 20 | pop | – | discard |
| 21 | assign | – | v=pop, a=pop, *a=v, push v |
| 22–2E | add sub mul div mod neg bnot lnot or and xor shl shr | – | integer arithmetic (neg/bnot/lnot are unary) |
| 2F–34 | eq ne lt le gt ge | – | signed compare, a = second, b = top: `a OP b` |
| 35/36 | streq/strne | – | strcmp of two string pointers |
| 37 | call | B, or (B&0x7F)<<8 \| B2 when B&0x80 | call function #idx of the same script |
| 38 | callname | H str, B argc | resolve name in the global symbol table. Native builtin (entry+8 == 0) → `scriptVmCallNative`, otherwise a script function. Unknown name → pop args, push 0 |
| 39 | retv | – | return pop() |
| 3A | jmp | H | pc = (address of operand) + s16 |
| 3B | jnz | H | jump if pop() ≠ 0 |
| 3C | orjmp | H | `\|\|` short-circuit: if top ≠ 0 then top=1 and jump, else pop |
| 3D | jz | H | jump if pop() == 0 |
| 3E | andjmp | H | `&&` short-circuit: if top == 0 then keep 0 and jump, else pop |
| 3F | yield | – | suspend the script (resumes later; `scriptVmSetStatus(6)`) |
| 40 | nop4 | I | skipped |
| 41 | popn | b | drop n values. Used for compiled-out debug `printf(fmt, …)` arguments |
| 42/43 | inc/dec | – | a=pop; (*a)++ / (*a)-- |
| 44 | dup | – | push top |
| 45/46 | ret0/ret1 | – | return 0 / 1 |
| 47 | store | – | v=pop, a=pop, *a=v |

These checks pass over all 50 scripts (≈137k instructions):
- Every jump target lands on an instruction boundary.
- Every function ends in a return.
- Every `callname` argc matches the builtin registration table, except `VOICEAllStop`, `StaffRoll` and `WarRecord`, which are registered with 0 args but called with 1.

`scriptStreamFindByName` is a separate operand-length scanner used to find strings in code.

**Builtins.** There are 656 natives, registered with `scriptRegisterCommand(name, fn, argc)`. The registry is
`lbl_804CB6B0`, 16-byte entries {name, fn, 0, u8 0, u8 argc}. cmb.py embeds the table
(`cmb.BUILTINS[name] = (argc, address)`), which was extracted from the Ghidra C and main.dol.
Script-defined helpers such as `UnitCheckLive` and `DisposUnitGetByPID` live in `startup.cmb`
(586 functions) and C0000.cmb.

**Name lookup and 16-bit operands [C].** Natives and named script functions share the global
name hash (rO `residentSymbolAdd`: bucket `h37 % 0x7EB`, appended at the tail; `h = c + h*37`). The
lookup `residentSymbolFind` compares only the 31-hash (`g = c + g*31`) and returns the **last** match in
the bucket, so a function registered later under the same name (a later function of the same
script, a later script) hides an earlier one for `callname` and `scriptVmLoadByName`; `call` (0x37) by
index is unaffected. The interpreter reads the 16-bit operands of `push` (0x1A), `pushs` (0x1D)
and `callname` (0x38) with `Fetch16`, which **sign-extends**: values and string offsets from
0x8000 up become negative. The disc uses that for `push`: `0xD8F0` (-10000) 11 times (C0101 #9,
C0308 #7, startup.cmb #108, #582, #583) and `0xFCBD` (-835) once (startup.cmb #367), which
`cmb.py` shows unsigned (55536, 64701); so the table's "push u16" is really s16. No disc string
offset of `pushs` or `callname` reaches 0x8000. Both were
used and confirmed in game by the lot E2 check (a patched C0101 `Startup` hid the disc's one);
see docs/port/SERVICES.md. On the PC port, mod builtins (`fe10.events.register_builtin`) are
entries of the same table whose function word is a handle `0xFE10xxxx`, not an address.

The pseudo-C listing comes from a symbolic stack. Arguments are named `aN`, locals `vN`, globals `GN`.
`discard(...)` marks values dropped by `popn`. The switch selector is kept in temporaries `tN`.
Control flow stays as `if (...) goto loc_XXXX`.

---

### 4.4 How chapters follow each other

Traced in the code and played with our own scripts (2026-12-19, Windows x64, Rev 1,
`tools/port/script_checks/chapters/check.sh`, 9 of 9). The game controller (`lbl_803832E0`) runs one chapter like this:

1. Loads `Scripts/<script>.cmb` of the current `ChapterData` record (`mapHeapSetupFromChapter`), then runs `Startup` and
   `Opening0`.
2. If the script has a function `Opening1`, opens the **base**, then runs `Opening1`. Without it, no base. The record does not
   decide this. Played with a base before `C0105`.
3. If byte 0x8C of the record is not zero, opens the **preparations** (`sallyProcStart`), then runs `Opening2`. With 0 there, as in the records of 1-1 to 1-3, `Opening2` runs at once. The disc has 1 in the usual
   chapters and 2, 5 or 6 in some of the endgame, tutorials and C0000, not studied. Played with 1 (`script_checks/preparations`, macOS ARM64, Rev 0, 2026-12-27) **[V]**.
   - The script prepares them in `Opening0` or `Opening1`, after `MapLoad`: `SallySetByGroupRank(group)` takes the tiles of a group of the army, before `InstantDisposRank` of the same group.
   - `UnitDontMoveSallyByPID` (of `startup.cmb`): the unit must come and stays on its tile. `UnitForcedSallyByPID` alone: it must come (from its name and use, not played).
   - `UnitNeverSallyByPID`: in red in Choose Units, nobody can choose it.
   - `SallyAddByGroupRank` adds the tiles of another group (C0109, C0405; not played).
   - The flags end with the preparations (`prepProcDtor`). Whoever was not chosen is in the army and can come with a later group.
4. The map. A script ends it with `set("gf_complete")`; the event of kind 1 on that flag then runs (those of the disc fade out, call
   `AllUnitEscape`, `UnitResetStatusWholeForce(5)`, `MapFree`). `set("gf_gameover")` gives Game Over, then the title
   (seen with the flag set by the bot, not after a real defeat).
5. `chapterAdvanceToNext` picks the next chapter: **the current number + 1**. It skips optional records (byte 0x8D not zero) not
   meant for the current difficulty. Then the save screen, and back to 1.

- **Choosing another chapter.** `BMSetChapter(n - 1)` at the end of the `gf_complete` event leads to chapter `n`.
  Played: 2 to 5, and 5 to 55. No hook in the host is needed. On the disc only the tutorials use this command.
  A script can choose: conditions, or a question with `Dialog2Items`, then one `BMSetChapter` for each way. The field `next` of a campaign
  does this ([Ways on](campaign.md#ways-on), played with `script_checks/ways`).
- **The ending** starts when the next record is named `CFINAL` (number 55, `gameChapterIsFinal`). Its functions `BeforeEpilogue`,
  `AfterEpilogue` and `GrandFinale` may be empty. The epitaphs come from `FE10Epilogue.bin`;
  then the screen that saves the clear data.
  - **`FE10Epilogue.bin`**, label `EPILOGUE_DATA`: a count (72 on the disc), then records of 0x2C bytes in the order of the screen. Pointers to
    the person (+0x00) and to the names of three messages: `MEP_ALIVE_...` (+0x04), `MEP_PARTY_COMMON` (+0x08), `MEP_DEAD_COMMON` (+0x0C). Then pairs
    of another person and another message (Micaiah has one for Pelleas at +0x18). The byte at +0x28 (`epilogueEntryAvailable`) was not studied, nor when
    the last two messages are used. The texts and the epithets (`MNPID_...`) are in `Mess/e_epilogue.m`.
  - **If nobody in the table is in the game, the ending crashes** (null text in `epilogueMessageUpdate`). New characters need their own table.
- **The army** carries over by itself: a `dispos` record places the existing unit (flags: 3.2). Level, EXP, items,
  skills, the convoy, the gold and the dead are kept, also through a save in the base and a Battle Save.
- **Flags** are 128 bits with a name each, and they are saved by **position**, without the name.
  - **The game keeps a pointer to the name**, not a copy. Register lasting flags from `startup.cmb`, which stays loaded.
  - **With no free position, a registration fails without a message.** With 101 flags more than the disc, `gf_complete` had no
    position left: no chapter could be won. 100 worked with a small script; the campaign format stops at 96.
  - `global("G_...")` takes the first free position. The flag lives for the whole game and the saves. The disc registers its own in
    `RegistGlobalFlags` of `startup.cmb` (positions 8 to 26; no script of the disc uses `G_reserve_for_talk0`). Add new ones after
    them, and never reorder them between two versions of a campaign.
  - `regist("...")`, in the `Startup` of a chapter, takes positions from the end. The flag lives for that chapter, Battle Save included.
  - `set` on a name that was not registered does nothing, without a message.
- **The map is loaded again in the middle of a chapter.** The battle scene frees it before each battle and loads it after
  (`mapBattleExitStep`, `mapBattleExitRestore`); the commands `MapFree`, `MapLoad` and `MapReload` (`scriptMapFree`, `scriptMapLoad`,
  `scriptMapReload`) do the same from a script. `MapLoad` (`mapLoadChapterData`) reads `map.cmp` again by name, so a new file
  in its place is taken, and it rebuilds the tactical map. `mapViewSettingsSaveToBuffer` and `mapViewSettingsLoadFromBuffer` keep the state of the map
  objects across it. Played: the editor's host replaces a chapter's map this way in about 20 ms (2026-12-21, macOS
  ARM64, Rev 0, [EDITOR_PLAN.md](../port/EDITOR_PLAN.md#reload-without-a-restart-m42e-step-1-macos-arm64-rfee01-rev-0-2026-12-21)).
- **An opening that never ends** (`yield`, then `jmp` back to it, at the end of `Opening0`) keeps the game in event state:
  the map and the units are drawn, units in their idle pose, with no HUD, cursor, turn banner or input. The game
  reports turn 1, phase 0. `UnitSetPos`'s code moves units there (2026-12-21, macOS ARM64, Rev 0, editor edit mode).
- **The map's name is inside `map.bin`**, in its labels (`bmap0101:...`). Under another file name the map loads empty (8 x 8, black) until
  these are changed too.
- **Titles.** The save screen uses the messages `MCT0102_0` (part, a short field: a long text runs into the next one), `_1` (number) and `_2` (name). The card shown by
  `ChapterTitle` is a picture (`window/title/<language>ch<number>.cms`): a campaign brings its own or leaves the command out.
- **Still from the record:** the conditions on screen, music, weather, battle background, base room and party. With our scripts
  alone, `C0102` still shows "Defeat boss".
- **A copied record works.** Bytes 0x14 to 0xB3 of record 1 copied over records 2 to 54 gave 54 chapters in one session. Each record
  keeps its own ID, name, map and script (+0x00 to +0x0C). Set in each copy: message file (+0x10), goals (+0x24: three difficulties of
  0x20 bytes, victory text at +0, defeat text at +0x0C), number (+0x84) and leader (+0xA4). Writer: `port/editor/records.cpp`.

### 4.5 How a script walks units

Read in the scripts of the disc and in the code, and played with scripts of our own (2026-12-25, macOS ARM64, Rev 0, `tools/port/script_checks/walks`).

- `UnitMovePos(unit, x, y)` (`scriptUnitMovePos`) starts one walk and returns at once. Several in a row set out together. `UnitMoveWait()` of `startup.cmb` waits for all of them.
  Example: C0102, turn 1: `TalkEvent_Map`, `UnitMovePos(v1, 11, 8)`, `UnitMoveWait()`, then the next talk.
- The unit is on its new tile at once for the rules (`unitSetTilePosition`); then `muWalkSpawnForPath` shows the walk, about 12 frames for each tile. Its drawn position is the two f32 at unit +4 and +8.
- The way comes from `unitRouteToFreeTile`: around ground that is closed to the class, and over tiles where other units stand. When the last tile is taken, the unit stops at the last free one of the way, or at the nearest free one.
- **With no way to the tile** that path can lead anywhere and has no end mark: the unit walked off the map and never stopped. Whether a script of the disc can ask for that was not looked at. A real way (`mapPathDownhillWalk`) always ends on its tile with 0x40. In the port, `UnitMovePos` then leaves the unit where it is.
- While the player skips an event (`lbl_804CB700 & 0x8001`) there is no walk: the unit is put on the tile.
- **Camera:** it follows a unit that walks while the unit has the option 0x40, which is on by default. `UnitFocusOn` and `UnitFocusOff` (`scriptUnitFocusOn`, `scriptUnitFocusOff`) change it. `UnitFocusByPID_Wait` goes to a unit first.
- **Departure:** the scripts walk the unit to the edge, wait, and call `UnitEscape` (C0101, `ED_03`). A player unit goes to side 5 with it and is still in the army.
- **By person:** `UnitMovePosByPID`, `UnitEscapeByPID` and `UnitFocusByPID` of `startup.cmb` do nothing for somebody who is not on the map (sides 0 to 3).
- **Rescue:** a carrier moves the unit it carries, and `UnitEscape` takes both away. `UnitTstStatus(unit, 4)` is true for one who is carried, with 2 for one who carries.
- **Openings only:** C0101, C0111, C0201, C0301 and C0302 move whole groups with `InstantDisposFirstRank(group)` and `DisposContinueRank(group)`, which find the units by the serial of their placement (unit +0x37E).
  `zmapReleaseResources` clears it before each 3D battle scene, so this does not work later in a chapter.

## 5. The world map

Read in the code and in the scripts of the disc, and used by the builder of campaigns (`port/editor/world.cpp`, `script_checks/worlds`, macOS ARM64, Rev 0, 2026-12-25). **[V]** unless marked.

- **Maps.** `lbl_80387D10` in the DOL has 16 bytes for each: ptr name (`GID_0302`), u16 picture, ptr message file, ptr `gmap/rect` file. The number of the picture chooses one of four fixed files of
  `gmap/tpl/`: 0 `gmap_zentai` (1024 x 960, of which the code takes 760 rows), 1 `gmap_dayne`, 2 `gmap_crimea`, 3 `gmap_tokasakusen`. The size of 1 and 2 comes from the file.
- **Two screens.** Each picture has a copy `_w` for 16:9, squeezed to 0.7638191 of its width, towards the middle, in a frame of the same size. The code squeezes lights, routes and portraits in the same way.
- **Script.** `GMapBuild(name)`, `GMapSetCurrentGID(name)`, `GMapHazeOff(0)`, `GMapKill(name)`. Names and commands as in the disc's scripts:

| Command | Meaning |
|---|---|
| `GMapMove(x, y, sx, sy, frames, mode)` | The pixel x, y of the picture goes to the middle of the screen of 608 x 448, and the scale is sx, sy / 10000. Mode 0, 1 or 2 is the kind of movement; 2 slows down at the end |
| `GMapPointOn(i, x, y, size, rgb)`, `GMapPointOffAll()` | One of 20 lights, at a place **of the screen**: it does not follow the camera. Size in percent |
| `GMapCurveEntry(name)`, `GMapCurveDraw(name)` | Loads a route, then lets it grow. Eight at once |
| `FaceCreate(i, face, x, y, ms, flags)`, `FaceDelete(i, ms)`, `FaceDeleteImmAll()` | A portrait at a place of the screen. Flags 0x680f looks to the right, 0x680e to the left. On a 16:9 screen the place moves towards the middle **of the map**, wherever that is |

- **Text.** The window `[RGMAP会話]` (`RID_GMAP会話`) has a dark strip at the bottom, a plate for the name and no portraits. `[R背景会話]` hides the map.
- **Routes**, `gmap/curve/NAME.bin`, big-endian: u32 0, char name[0x18] at 4, u32 frames at 0x1C, u32 number of points n at 0x20, u32 kind of line at 0x24 (1 to 8, a width in `linedefineN.bin` and an image of `gmap.tpl`; 3 is the most usual),
  u32 colour at 0x28 (0 red, 1 green, 2 blue), u32 0, then n x {f32 place[3], f32 tangent[3]}, a Hermite spline with z = 0. The whole picture is 608 wide and 448 high. The size is 0x30 + 24n; files of 20 bytes are stubs.
  The colour grows brighter and darker all the time.

Bits that only the port knows (`#if TARGET_PC`), for campaigns: 0x100 in the mode of `GMapMove` corrects the place for 16:9, 0x1000 in the size of `GMapPointOn` takes pixels of the picture, 0x100000 in the flags of
`FaceCreate` keeps the place of the screen. No script of the disc uses them.

## 6. Brief: other files

- **gmap/rect/RectGmapNNNN*.bin** are IS containers. Each label `RID_GMAPNNNN<name>` has a 0x3C-byte
  record: ptr name, u32 0x01000384, …, ptr texture `gmap/tpl/gmap_NNNN.cms` (+0x20),
  then position and size data (for example `00f0 0150`). These are world-map sprite rectangles, the same
  "RID" rect format as `window/Rect*.bin` and `s/rect.bin`. **[G]**
- **FE10Conversation.cms** (LZ10 + IS container): `CONV_INFO_DATA` = u32 count (101)
  followed by 0x30-byte entries {ptr CID, ptr MID title, ptr MID text, ptr FLG_ flag,
  ptr PID[7], u32 value (2/3…)}. These are base conversations, each also labelled
  `CONV_INFO_DATA_<CID>_<title>`. The file also has `CONVERSATION_FE8_YELL_DATA` and
  `CONVERSATION_MINI_YELL_DATA` (not decoded). **[C]** layout from data, no parser written.

---

## 7. Open questions

- Which US difficulty uses which dispos file. Read the settings byte +0x11 at runtime.
- Unit bytes 0x11 (high values), 0x13, 0x14..0x1B (stat modifiers?), 0x1C, and the 0x1D/0x1E facing encoding. Also group byte 3.
- map.bin: the low flag bits; what the `lbl_804CB834` enum (flags 0x1F00000) selects.
- map.bin: which light set (0 or 1) lights props versus units; consumers of mapshader +0x54..0x69 and the shader version-2 material override fields.
- map.bin: the `easeInCurve` y-scale curve (desc flag 0x10000000), several descriptor flag bits, the exact meaning of the maplink bits, and the old 'B' layout of 6 zbg files.
- Trigger kinds 2, 13, 17, 18 and 19. Exact hook points of kinds 3 vs 6 and 7 vs 15.
- Which runtime pointer is used for global variable slots (`lbl_804CB6A8`) versus the per-script static base (+0x10 of the VM state is set but not used by any opcode seen).
- The meaning of lmap01..12 for the Part 4 sub-chapters.
