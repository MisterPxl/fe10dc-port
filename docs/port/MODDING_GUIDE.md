# Modding guide: how do I mod X

Practical guide for mod authors. It names the disc paths, the format document, the tool in
this repository and, above all, what is not possible yet. Package layout and `mod.json`:
[MOD_FORMAT.md](MOD_FORMAT.md). The file system behind `files/`: [VFS.md](VFS.md). Mod layer
and texture replacement: [MODS.md](MODS.md).

Status: the recipes below marked **tested** were run in the game with files made by these tools
(2026-12-19, Windows x64, RFEE01 Rev 1, `tools/port/script_checks/formats/check.sh`: units of a map,
item and character numbers, a text, a repacked map, pictures, a music stream). The rest is what
the code and the format documents allow.

Two ways to change the game, which a package can combine:

| | Files (`files/`) | Script (`res/main.luau`) |
|---|---|---|
| Good for | New text, pictures, music, whole tables, fixed unit placement | Rules, random or conditional changes, everything that depends on the running game |
| Two mods changing the same thing | The same file: only the one with priority counts | Both run, in load order |
| Guide | This page | [SCRIPTING.md](SCRIPTING.md) and the [example mods](SCRIPTING.md#example-mods) |

When a script can do it, prefer the script: it holds none of the game's data, so it is small and
free to share, and it works with other mods.

## Rules for every mod

- Bring your own game. Never put original game files in a mod, a ZIP or a repository. A mod
  ships only the files you made or changed, under `files/<disc path>`.
- The disc path is the path inside the disc's `files/` folder (`Mess/e_common.m`). Paths compare
  case-insensitively for ASCII letters.
- Disc files are applied when a game session starts. Restart the game (Play again from the
  launcher) after a change.
- A replacement file must keep the format the game expects. The game does not validate it;
  a malformed file can crash it.
- The format documents in `docs/formats/` have confidence marks (verified, from code,
  guessed). Fields that are guessed are guessed.
- **A rebuilt file still holds the original.** A patched `FE10Data.cms` or a rebuilt `Mess/*.m` is
  mostly the game's own data. Use it for yourself; to share, publish the edits (the JSON below)
  and let each player build the file from their disc, or use a script.
- Tools in `tools/formats/` are Python 3, standard library only. `DISC` below is the disc's
  `files/` folder (`orig/RFEE01/files`), `MOD` your mod's folder. Every writer was checked against
  the disc: reading a file and writing it without a change gives the same bytes back (the format
  documents give the numbers, and the two lossy exceptions: CMPR pictures and ADPCM sound).

## Balance and data (characters, classes, items, skills, shops, chapters)

- **Disc paths:** `FE10Data.cms` (persons, classes, items, skills, terrain, chapters, ...),
  `FE10Growth.cms`, `Shop/shopitem_{n,h,m}.bin` (one per difficulty).
- **Format:** [fe10data.md](../formats/fe10data.md) (record layouts and confidence), and the
  container layers in [containers.md](../formats/containers.md) (LZ10 and the IS binary
  container).
- **Tested recipe.** Look the names up, write the changes as JSON, build the file:

  ```
  python tools/formats/fe10data.py DISC/FE10Data.cms --table items
  ```

  ```json
  { "item":   { "IID_IRONSWORD": { "might": 9, "price_per_use": 12 } },
    "person": { "PID_EDDIE": { "growth_str": 60, "base_lck": 12 } },
    "job":    { "JID_BLADE": { "cap_spd": 28 } } }
  ```

  ```
  python tools/formats/fe10data.py patch DISC/FE10Data.cms edits.json -o MOD/files/FE10Data.cms
  ```

  An unknown ID or field, or a value out of range, is refused and nothing is written. The same
  command patches `FE10Growth.cms` (`growth`) and the shop files (`shop`, once per difficulty);
  fields and limits: [fe10data.md](../formats/fe10data.md), "Writing". The shop and growth
  patches were not run in the game.
- **Not possible:** new records. Persons, classes, items and skills are looked up by position in
  several places, so the tables keep their size; take over a record nobody uses
  (`sdk/examples/custom_skill_demo`). Terrain, supports and the small tables have no field
  names in the patcher: `isbin.ISBuilder` edits their bytes. Several fields are still unknown.
- **Runtime edits by script.** A script mod ([SCRIPTING.md](SCRIPTING.md)) can change a
  list of numeric fields of the person, job and item tables in memory (`fe10.data` `set`),
  and a few unit fields, as the game runs, without touching `FE10Data.cms`. Limits: the
  change lives in memory only (nothing on disc changes, and it ends with the game), it is not
  checked against the game's own computations in long play, saves keep nothing of it, and
  only the listed fields are writable (skills, terrain, text and the other tables are not).
  [`sdk/examples/growth_randomizer/`](../../sdk/examples/growth_randomizer/README.md) is a worked example.
- Switches for some rules (level-ups, speed, danger zone) are port settings, not mods; see
  MODS.md.

## Translation and text

- **Disc paths:** `Mess/e_*.m` for English (the files without the `e_` prefix are Japanese).
  `Mess/e_common.m` holds UI and system text. Fonts: `Fonts/*.cms`.
- **Format:** [text.md](../formats/text.md): Shift-JIS strings with control codes in an IS
  container that has labels (message IDs) and no pointer table; fonts are LZ10 bitmap fonts
  with a glyph table of 16-byte records.
- **Tested recipe.** Export, keep only the messages you change, build:

  ```
  python tools/formats/mess.py DISC/Mess/e_common.m --json common.json --escape
  python tools/formats/mess.py build DISC/Mess/e_common.m edits.json --escaped -o MOD/files/Mess/e_common.m
  ```

  `edits.json` is `{"MIID_IRONSWORD": "Old Sword"}`; the messages you leave out stay as they are.
  Control codes appear as tags (`[A]` waits for the button, `[NewPage]`...): keep them, they drive
  the portraits and the windows ([text.md](../formats/text.md)). A TSV file works as well
  (`id<TAB>text`), which suits a translation; `tools/mods/text_export.py` writes one per
  message file with English next to Japanese.
- **From a script:** `events.set_message` (a loaded message), `events.patch_messages` (a file, in
  memory): nothing of the original is in your mod.
- **Fonts:** characters must exist in Shift-JIS (single-byte codes follow Windows-1252 on the US
  disc) and in the font. `tools/mods/font_build.py` builds a replacement `Fonts/<name>.cms` and
  its 4x texture sheets from a vector font (MODS.md, "Sharp fonts"). Which codes the text
  renderer accepts for another script is not known.
- Text does not wrap: break lines where the original does.

## Textures and UI

Textures do not go through `files/` and the VFS. Aurora replaces a texture when the game binds
it, by a key made from the texture's bytes (MODS.md, "Texture replacement").

- **Where in the package:** `textures/portraits/` (`Face/`), `textures/illustrations/`
  (`illust/`), `textures/fonts/` (`Fonts/*.cms` sheets), `textures/icons/` (`window/icon*.cms`),
  `textures/other/` and the rest. Files are named `tex1_{w}x{h}_{hash}[_{tlut hash}]_{fmt}.png`
  or `.dds` (the Dolphin texture-pack scheme). A replacement may be any whole multiple of the
  original size.
- **Format:** [graphics.md](../formats/graphics.md), section TPL: textures live in `.tpl`,
  LZ10-wrapped `.cms` and inside packs.
- **Tools:** `tools/formats/tpl.py` decodes TPL to PNG. `tools/mods/extract_textures.py` writes
  every disc texture to PNG with stable names. `tools/mods/texkeys.py` computes the key of every
  disc texture. `tools/mods/build_pack.py` places upscaled PNGs into a mod folder under their
  keys. `tools/mods/textgfx.py` and `font_hd.py` re-draw label graphics and font sheets.
- **Textures built at run time** (movie frames, render-to-texture) have no key and cannot be
  replaced (MODS.md).
- **Replacing the file itself** (tested) changes the picture at its own size, for every renderer:

  ```
  python tools/formats/tpl.py encode picture.png MOD/files/window/<name>.tpl --format CMPR
  ```

  It writes a file with one picture. Most `.cms` files hold several: build those with
  `tpl.build_tpl()` from Python, each picture in the size and format of the original
  (`tools/port/script_checks/formats/make.py` does it for the file menu). Palette formats (CI) and
  mip levels are not written. For sharper pictures, use `textures/` above.
- **Not yet possible:** UI layout files (`window/Rect*.bin`, `s/rect.bin`) have no editor (the
  containers can be rebuilt with `isbin.ISBuilder`, the meaning of `s/rect.bin` is only partly
  known). Models (`.g`, `.gs`, `.ga`) have a reader (`tools/formats/gmodel.py`) and no general
  writer.
- **Models that do have a script:** `tools/mods/refined_props.py` rebuilds round props inside
  `zmap/<map>/map.cmp` and writes the changed packs under `files/`; it keeps everything else
  of the pack ([REFINED_PROPS.md](REFINED_PROPS.md)). `tools/mods/battle_retarget.py` writes
  `.ga` motion files ([BATTLE_MODELS.md](BATTLE_MODELS.md)). They are examples of a pack being
  rebuilt for one purpose, not editing tools.

## Units on the map as 2.5D sprites

`sprites/<model>/` in a package replaces the 3D model of a map unit with pictures that face the camera:
one sheet for each motion, a row for each direction. Draw them, or let `tools/mods/sprite_bake.py` make
them from your disc (for yourself: those are game data). Format and limits:
[UNIT_SPRITES.md](UNIT_SPRITES.md).

## Music and voices

- **Disc paths:** `Sound/strm/*.brstm` (all music and voice clips), `Sound/sound_us.brsar` (the
  sound archive), `Sound/sound_data_en.cms` (game label to archive label tables).
- **Format:** [sound.md](../formats/sound.md): RSTM 1.0 streams, RSAR 1.4 archive, the game's
  tables.
- **Tools:** `tools/formats/brstm.py` (info, decode to WAV), `brsar.py` (archive reader),
  `nwsnd.py` (library), `sound_data.py` (the game's tables).
- **Tested recipe.** Find the file of a sound, encode a WAV (16 bits, mono or stereo) under its name:

  ```
  python tools/formats/sound_data.py DISC/Sound/sound_data_en.cms resolve BGM_MAP01 --brsar DISC/Sound/sound_us.brsar
  python tools/formats/brstm.py encode music.wav MOD/files/Sound/strm/fe10_bgm_map01_32k.brstm --loop-start 0
  ```

  `--loop-start` is the sample the loop returns to; leave it out for a voice or a jingle. Keep the
  channel count and the sample rate of the original (`brstm.py info <file>` prints them). Encoding is
  slow in Python: allow a few minutes for a whole piece. Decoding a disc stream and encoding it again
  costs 28 dB of signal to noise at worst, 32 on average; `--pcm16` is lossless, larger, and
  plays in the port (macOS, Rev 0).
- **Not possible yet:** a new sound. Streams are found through the archive's file table, so a new
  `.brstm` in the folder is never asked for (the 553 unreferenced streams of the disc are in the
  same case). Sequenced sound effects, the archive and the label tables have no writer.
  Details: [VFS.md](VFS.md#sound).

## Maps

- **Disc paths:** `zmap/<map>/map.cmp` (LZ10 pack with `map.bin`, models and textures),
  `zmap/<map>/dispos_{n,h,c}.bin` (unit placement), `zbg/<bg>/bf.*` (battle backgrounds),
  `FE10Data.cms` for `ChapterData` and terrain tables.
- **Format:** [maps_events.md](../formats/maps_events.md) sections 1 to 3, and
  [graphics.md](../formats/graphics.md) for the models; [containers.md](../formats/containers.md)
  for `pack` and LZ10.
- **Units (tested).** Export the placement file, edit, build. One file per difficulty:

  ```
  python tools/formats/dispos.py DISC/zmap/bmap0101/dispos_n.bin --json > map.json
  python tools/formats/dispos.py build map.json -o MOD/files/zmap/bmap0101/dispos_n.bin
  ```

  Change a unit's person, class, level, army, tiles, items, skills, AI or stat changes; add or
  remove units of a group. Keep `serial` unique: event scripts name units by it. The terrain is in
  `mapdata.py`: a unit on a wall does not move. From a script, `map.on_deploy` does the same
  without the file.
- **Map pack (tested with its own content).** `pack.py unpack DISC/zmap/bmap0101/map.cmp folder`, change
  files, `pack.py build folder -o MOD/files/zmap/bmap0101/map.cmp`. The entries must keep their
  names.
- **Tools:** `tools/formats/mapdata.py` (terrain grid, props, environment, JSON; reads only),
  `gmodel.py` (models). `tools/mods/propview.py` previews a prop.
- **Not yet possible:** an editor for `map.bin` (terrain, props): its container can be rebuilt with
  `isbin.ISBuilder`, but no tool writes the grid, and the map documents still list open
  questions. A chapter can replace one of the disc's, with its own event script, and choose the next one
  ([maps_events.md](../formats/maps_events.md), 4.4). An added `ChapterData` record was not tried. From a script, `map.set_terrain` changes the
  rules of a tile, not its look.

## Event scripts

- **Disc paths:** `Scripts/*.cmb` (50 files; `startup.cmb` is always loaded).
- **Format:** [maps_events.md](../formats/maps_events.md) section 4: container, trigger kinds,
  VM and opcodes. Header integers are little-endian, operands big-endian.
- **Tool:** `tools/formats/cmb.py` is a reader and disassembler (pseudo-C listing, `--asm`,
  `--strings`, `--json`).
- **Not yet possible:** there is no assembler for `.cmb`. `cmb.py` has a `Patch` class for small
  changes (numbers, strings, appended code; see `tools/port/script_checks/e2`), not a compiler. The
  format document lists unresolved trigger kinds and variable handling.
- **From a script:** `events.on_trigger` skips an event, `events.set_param` changes when or where
  one fires, `events.register_builtin` adds a command, `units.spawn` and `units.move` act on the map
  ([SCRIPTING.md](SCRIPTING.md#fe10events)).

## Saves

Saves are not mods. `tools/formats/savegame.py` reads and rewrites the NAND save with
recomputed checksums ([save.md](../formats/save.md)); save import is in [SAVE.md](SAVE.md)
and [SAVE_TRANSFER.md](SAVE_TRANSFER.md).

## A page in the launcher

A mod can have its own page in the launcher's Mods screen, declared with `panel` in
`mod.json` ([MOD_FORMAT.md](MOD_FORMAT.md#panel)): headings, text, the controls of its
`settings`, and `status` lines. Scripts do not run in the launcher, so a status line shows the
value the mod's script last wrote while the game ran (or a fallback text). The page is plain
text and controls only: no markup, images or files.

## Packaging your mod

1. Copy `sdk/examples/template_mod/` and edit `mod.json` ([MOD_FORMAT.md](MOD_FORMAT.md)).
2. Put your changed files under `files/<disc path>`, textures under `textures/`.
3. Test by placing the folder in the mods folder (Settings, General, Open folder, Mods) and
   pressing Play. Check the launcher's Mods screen for warnings.
4. Zip it with `mod.json` at the root or inside one enclosing folder. The folder or ZIP name
   becomes the mod's folder identity; keep it between versions.
5. Share the ZIP only. It must not contain original game files, nor files rebuilt from them
   (see "Rules for every mod").
