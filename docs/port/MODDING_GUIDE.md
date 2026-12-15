# Modding guide: how do I mod X

Practical guide for mod authors. It names the disc paths, the format document, the tool in
this repository and, above all, what is not possible yet. Package layout and `mod.json`:
[MOD_FORMAT.md](MOD_FORMAT.md). The file system behind `files/`: [VFS.md](VFS.md). Mod layer
and texture replacement: [MODS.md](MODS.md).

Status: the package format and the VFS (M3.1 of [ROADMAP.md](ROADMAP.md)) are implemented;
what was checked is listed at the top of [VFS.md](VFS.md). The workflows below are what the
code and the format documents allow, not tested recipes.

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
- Tools in `tools/formats/` are readers in Python 3 (standard library only). The "no writer"
  notes below mean there is no tool in this repository that produces the file.

## Balance and data (characters, classes, items, skills, shops, chapters)

- **Disc paths:** `FE10Data.cms` (persons, classes, items, skills, terrain, chapters, ...),
  `FE10Growth.cms`, `Shop/shopitem_{n,h,m}.bin` (one per difficulty).
- **Format:** [fe10data.md](../formats/fe10data.md) (record layouts and confidence), and the
  container layers in [containers.md](../formats/containers.md) (LZ10 and the IS binary
  container).
- **Tool:** `tools/formats/fe10data.py` decodes all three files to readable tables (library and
  command line). `isbin.py` and `lz10.py` read the container layers.
- **Not yet possible:** there is no writer in this repository for `FE10Data.cms`,
  `FE10Growth.cms` or the shop files: no IS container writer and no general LZ10 compressor.
  (`tools/mods/font_build.py` and `refined_props.py` each carry their own LZ10 encoder for their
  own output; neither is a data editor.) A package could carry a rebuilt file under `files/`,
  and a C++ tool could patch the bytes in memory with `fe10::vfs::add_buffer()`, but nothing
  produces the bytes. Several fields are still unknown (fe10data.md, "Open questions").
- **Runtime edits by script.** A script mod ([SCRIPTING.md](SCRIPTING.md)) can now change a
  list of numeric fields of the person, job and item tables in memory (`fe10.data` `set`),
  and a few unit fields, as the game runs, without a writer for `FE10Data.cms`. Limits: the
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
- **Tools:** `tools/formats/mess.py` dumps a `.m` file with readable tags (`--json`,
  `--plain`, `--id`). `tools/mods/text_export.py` writes one TSV per message file with English
  next to Japanese. `tools/mods/font_build.py` builds a complete replacement `Fonts/<name>.cms`
  (LZ10, literal-only) plus its 4x texture sheets from a vector font; the "sharp-font" mod in
  MODS.md uses it.
- **Not yet possible:** there is no writer for `.m` files: nothing in this repository turns an
  edited TSV or JSON back into a `Mess/*.m` file. So a translation cannot be built with the
  repository's tools yet. Fonts are different: a rebuilt font file is possible with
  `font_build.py`. The game's two-byte codes are Shift-JIS and single-byte codes follow
  Windows-1252 on the US disc (MODS.md, "Sharp fonts"); a new script would need its glyphs in
  the font and codes the text renderer accepts. text.md does not say how.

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
- **Not yet possible:** there is no TPL writer in this repository, so a replacement of the
  `.tpl` or `.cms` file under `files/` cannot be produced here. UI layout files
  (`window/Rect*.bin`, `s/rect.bin`) are IS containers without a writer; `s/rect.bin` is only
  partly decoded (containers.md). Models (`.g`, `.gs`, `.ga`) have readers
  (`tools/formats/gmodel.py`) and no general writer.
- **Models that do have a script:** `tools/mods/refined_props.py` rebuilds round props inside
  `zmap/<map>/map.cmp` and writes the changed packs under `files/`; it keeps everything else
  of the pack ([REFINED_PROPS.md](REFINED_PROPS.md)). `tools/mods/battle_retarget.py` writes
  `.ga` motion files ([BATTLE_MODELS.md](BATTLE_MODELS.md)). They are examples of a pack being
  rebuilt for one purpose, not editing tools.

## Music and voices

- **Disc paths:** `Sound/strm/*.brstm` (all music and voice clips), `Sound/sound_us.brsar` (the
  sound archive), `Sound/sound_data_en.cms` (game label to archive label tables).
- **Format:** [sound.md](../formats/sound.md): RSTM 1.0 streams, RSAR 1.4 archive, the game's
  tables.
- **Tools:** `tools/formats/brstm.py` (info, decode to WAV), `brsar.py` (archive reader),
  `nwsnd.py` (library), `sound_data.py` (the game's tables).
- **What works:** replace a stream the archive already names. Put your own RSTM at
  `files/Sound/strm/<same name>.brstm` and the sound plays your stream. The engine checks the
  `RSTM` magic; a file that fails the check makes the sound silent. Sound.md says every stream
  on the disc is DSP-ADPCM; [P4_SOUND.md](P4_SOUND.md) says the host mixer also decodes PCM16 and
  PCM8, which this guide has not tested. Match the channel count and sample rate the game
  expects for that sound.
- **Not yet possible:** (1) there is no RSTM encoder in this repository, so you need a tool
  from outside it to make the stream. (2) A new `.brstm` cannot be added by dropping it in the
  folder: streams are found through the archive's file table, and no sound in the shipped
  archive names a new file. The 553 unreferenced streams on the disc are unreachable the same
  way. (3) Replacing the archive or the label tables needs a writer for them; none exists.
  Details: [VFS.md](VFS.md#sound).

## Maps

- **Disc paths:** `zmap/<map>/map.cmp` (LZ10 pack with `map.bin`, models and textures),
  `zmap/<map>/dispos_{n,h,c}.bin` (unit placement), `zbg/<bg>/bf.*` (battle backgrounds),
  `FE10Data.cms` for `ChapterData` and terrain tables.
- **Format:** [maps_events.md](../formats/maps_events.md) sections 1 to 3, and
  [graphics.md](../formats/graphics.md) for the models; [containers.md](../formats/containers.md)
  for `pack` and LZ10.
- **Tools:** `tools/formats/mapdata.py` (terrain grid, props, environment, JSON),
  `dispos.py` (placement groups and units), `pack.py` (pack reader), `gmodel.py` (models).
  `tools/mods/propview.py` previews a prop.
- **Not yet possible:** there is no map or dispos writer and no general pack writer; the
  only pack rebuild is the one inside `refined_props.py`. A custom chapter would also need a
  `ChapterData` entry (no `FE10Data.cms` writer), an event script (see below) and message
  text. The VFS can add new files by full path, but new directories are not enumerable and the
  game's own loaders look up files by fixed names; nothing here lets a new map be selected.
  The map documents still list open questions (map.bin flags, trigger kinds).

## Event scripts

- **Disc paths:** `Scripts/*.cmb` (50 files; `startup.cmb` is always loaded).
- **Format:** [maps_events.md](../formats/maps_events.md) section 4: container, trigger kinds,
  VM and opcodes. Header integers are little-endian, operands big-endian.
- **Tool:** `tools/formats/cmb.py` is a reader and disassembler (pseudo-C listing, `--asm`,
  `--strings`, `--json`).
- **Not yet possible:** there is no assembler or writer for `.cmb`. Scripts can be read and
  understood, not rebuilt. The format document lists unresolved trigger kinds and variable
  handling.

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
5. Share the ZIP only. It must not contain original game files.
