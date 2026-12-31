# Mod layer: settings, mod folder, texture replacement, overlay menu

Branch `mod-layer` (worktree `../fe10-mods`, based on `port-plan`). Graphics builds only
(`tools/port/host_build.sh --aurora ../deps/aurora`).

Related: [MOD_FORMAT.md](MOD_FORMAT.md) (package format), [VFS.md](VFS.md) (disc overlay and
virtual files), [MODDING_GUIDE.md](MODDING_GUIDE.md) (how to make a mod).

Files: `port/include/fe10/mods.h`, `port/rvl-extra/settings.cpp`, `port/rvl-extra/mods.cpp`,
three hooks in `port/rvl-extra/gx_aurora.cpp` (init, SDL events, frame start), tools in
`tools/mods/`. Research for the game-side switches: [MOD_HOOKS.md](MOD_HOOKS.md).

## User folder

Packaged macOS and Windows apps use the same mod layout. Open **Settings → General
→ Open folder → Mods** to locate the active directory. It defaults to `mods/` under
`~/Library/Application Support/Radiant Dawn/` on macOS and
`%APPDATA%\Radiant Dawn\` on Windows. Developer runs may use a different profile
(`FE10_USER_DIR`) or mods directory (`FE10_MODS_DIR`).

```
settings.ini                    all switches (written by the menu; INI, keys "section.key")
mods/
  <mod>/
    mod.json                    optional manifest, read first (MOD_FORMAT.md)
    mod.ini                     optional legacy manifest: [mod] name, description, priority, default,
                                variants, labels (menu names of the variants, same
                                order; folder names stay as they are), categories = ignore
    textures/
      portraits/                Face/ portraits and their eye/mouth parts
      illustrations/            illust/ art
      fonts/                    Fonts/*.cms glyph sheets (sharp text)
      other/                    everything else (and any unknown subfolder)
      icons/                    window/icon*.cms sheets: item, weapon, skill, affinity icons
      <cat>-original/           only "categories = ignore" mods: shown while <cat> = original
    sprites/<name>/             pictures instead of the 3D map units (UNIT_SPRITES.md)
    videos/<name>.webm          replacement movies (HD_MOVIES.md)
    (text/, patches/            reserved for later mods)
```

`settings.ini`:

```
[textures]
portraits = hd          ; hd | original
illustrations = hd
fonts = hd
other = hd
icons = hd
labels = hd
movies = hd             ; replacement movies (HD_MOVIES.md)
movie_sound = video     ; video (menu: Japanese) | game (menu: English)
movie_subtitles = on    ; on | off
[mods]
hd-textures = on        ; one line per mod folder, default on
[speed] / [battle] / [text] / [map]   placeholders the menu already stores (MOD_HOOKS.md)
```

Unknown keys survive a save, so older and newer builds can share the file.

## Launcher mod manager

The launcher's **Mods** screen reads the same installed folders and manifests
(`mod.json`, else `mod.ini`) as the game. It uses `name`, `description`, `default`, and the
ordered `variants` and labels. Keys, IDs, dependencies and load order: [MOD_FORMAT.md](MOD_FORMAT.md). Variant choices use the folder name in `settings.ini`, so changing a
display label keeps the existing selection.

A mod whose `mod.json` has `settings` shows its controls under its row while it is switched
on: On/Off buttons, option buttons, and minus and plus buttons for numbers. A string setting
without options is shown but is edited in `settings.ini`. The rules are in
[MOD_FORMAT.md](MOD_FORMAT.md#settings).

Drop one folder or ZIP on Home or **Mods** and choose **Install**.
The package must contain a root `mod.json` or `mod.ini`, optionally inside one enclosing folder.
The installer accepts stored and deflated single-volume ZIP32 archives, checks CRCs,
rejects links and unsafe paths, and stages files before publishing a new folder.
For a raw Dolphin texture pack without a manifest, use the separate in-game
installer below.

When a mod with the same folder ID is already installed, the launcher asks whether to
replace it. The ID is the name of the folder that holds the manifest, or the ZIP or
folder name when the manifest is at the package root, so keep that name between versions.
On **Replace mod** the new package is copied and checked again. The installed folder is
then set aside under a hidden name, the new one takes its place, and the old one is
deleted. If the new package fails a check, the installed mod is untouched. If the
final move fails, the old folder is put back.

The **Mods** screen lists the mods on the left and shows the selected one on the right: version,
author, description, problems, shared files, variant and settings. In the list, Up and Down
choose a mod, Confirm turns it on or off, and Right goes to its details. There, Left and Right
change a value; Back returns to the list. With the mouse, a click on a row shows the details and
a click on its switch turns the mod on or off. **Install mod** offers a ZIP or a folder.

**Remove** in the details asks for confirmation and then deletes that mod's folder from the
mods folder. A linked folder loses its link and keeps the target's files. Replacing or
removing a mod keeps its entries in `settings.ini`, so its switch, variant and place
in the order carry over to the next version.

Drag a row by its handle or use **Move up** and **Move down** to set priority. Once a
custom order is saved, higher rows take precedence for both disc files and texture
replacements with the same source key. Mods installed later start below the saved list.
Until the first reorder, the game keeps its existing defaults. A higher `mod.ini`
`priority` wins for textures, and later folder names alphabetically win for disc files.
The launcher initially lists mods in texture priority order.

The list names the mod that wins ("Wins over", "Partly hidden by") when the saved order contains at
least one of the two. Otherwise it only says that they share files, because disc files and
textures have different defaults.

The conflict count covers matching disc paths and matching Aurora replacement keys across
enabled mods, using each mod's selected variant and active texture categories. Disc paths
are compared case-insensitively for ASCII letters. A disc match indicates that the packs
contain the same path under `files/` or `overlay/`; a path the disc does not have is added as a new file ([VFS.md](VFS.md)).
Texture counts include different filename extensions that resolve to the same replacement
key. The count describes exact replacement keys, including identical wildcard keys.
Disc file changes are applied at game startup.

The launcher walks each active mod root once when the screen opens or a package is
installed. Toggles, variants and reordering reuse those file lists. Files changed on
disk while the screen stays open are counted the next time it opens.

## Adding texture packs (texpack.cpp, 2026-11-28)

Since 2026-12-23 the menu entry is **Mods > Set Mod Folder** (modbuild.cpp, MOD_MENU.md
"Rework"): the chosen folder is used in place (`[textures] hd_folder`), nothing is copied. The
copy installer below, which also takes a ZIP, is **Mods > Add texture pack** and `--fe10-install-texpack`.

**Add texture pack...** (osascript Folder/ZIP dialog, then
`fe10_texpack_install` on a worker thread: the folder is copied with `cp -cRL` (APFS clone), a
ZIP extracted with `ditto -x -k`, into `<mods>/<name>/textures/` plus a `mod.ini`; a pack that
already has `textures/` keeps its layout; nothing is installed without at least one
`tex1_*.png|.dds`), **Open mods folder** (Finder) and **Rescan mods folder**. The frame hook polls
`fe10_texpack_poll()` and rescans after an install. A folder in `mods/` without `textures/`,
`files/` and `mod.ini` is registered as a whole (recursively) under "other", so a Dolphin pack
folder can be dropped in as it is. Test without the dialog:
`fe10_host --fe10-install-texpack <folder|zip>` (uses `$FE10_USER_DIR/mods`, in the app
`~/Library/Application Support/Radiant Dawn/mods`).

## Texture replacement

Aurora already has it (`deps/aurora/lib/gfx/texture_replacement.cpp`, `aurora::texture`): when
the game binds a GX texture, Aurora hashes the texel data and looks for a registered file

```
tex1_{w}x{h}_{texhash:016x}_{fmt}.png|.dds                     direct formats
tex1_{w}x{h}_{texhash:016x}_{tluthash:016x}_{fmt}.png|.dds     CI4 / CI8 / CI14X2
```

texhash = XXH64 (seed 0) of the base level's GX bytes; tluthash = XXH64 of the palette entries
the base level uses (min..max index). This is the Dolphin texture-pack naming scheme. The
replacement may be any integer multiple of the original size (the upscales are 4×).

`mods.cpp` only decides which folders are registered: each (mod, category) pair is one
Aurora `ReplacementGroup`, registered or unregistered when a switch changes. Aurora drops its
converted-texture caches on (un)registration, so a switch takes effect on the next bind without
reloading any game file (tested: HD → original → HD in one run, file menu background).

The game hands GX its textures exactly as they sit in the files (TPL in `.tpl/.cms/.cmp`
packs, font sheets in `Fonts/*.cms`), so the keys can be computed offline:

- `tools/mods/texkeys.py [--files DIR] OUT.tsv [prefix...]`: key for every TPL image and
  every font sheet on the disc (20,704 TPL images → 12,632 distinct keys; ~2 min).
  Checked against Aurora's own dump at runtime: all 17 static textures of the boot/title/file
  menu path matched, including CI8 palettes.
- `tools/mods/build_pack.py --keys OUT.tsv --out <mods dir> --id <mod> SRC_DIR...`: links the
  upscale outputs (named like `upscale/` names them) into a mod folder under their keys
  (symlinks by default, `--copy` for a portable folder). Re-runnable while the upscale run is
  still going; files younger than 2 minutes are skipped.
- `tools/mods/font_hd.py FONT.cms SHEET OUT.png VECTOR_FONT [--latin VECTOR_FONT]`: prototype
  for sharp fonts, see below.

Current pack (2026-11-15, upscale run still going): `final_illust` (hand-picked) first, then
`upscale/work/pt/all`: 7,163 portraits, 170 illustrations, 1,057 other = 8,390 of 12,631 keys.

Not keyable: textures the game builds at runtime (render-to-texture, EFB copies, movie frames).
Known so far: one 608×448 CMPR texture on the title path (`tex1_608x448_fa8e88dad89962f0_14`,
no TPL/font source on the disc).

Debugging: `FE10_TEX_DUMP=DIR` makes Aurora write every bound texture without a replacement
to `DIR/texture_dumps/tex1_*.dds` (DIR must exist); misses also appear in the log as
`missing runtime key`. Compare with `texkeys.tsv` to find unkeyed textures.

## Sharp fonts (item 3)

The 12 fonts (`Fonts/*.cms`, docs/formats/text.md) are GX I4 sheets of 256×256 with a glyph
table (code, sheet, x, y, w, h, offsets, advance). The sheets are static and keyable, so sharp
text needs no game change: draw 4× sheets with the same layout and put them in
`textures/fonts/`. `font_hd.py` draws each glyph from a vector font and fits it into the
glyph's original ink box (×4), so spacing and baseline stay unchanged.

Encoding: single-byte codes are Windows-1252 on the US disc (accented Latin at 0x80..0xFF),
two-byte codes Shift-JIS. Fonts: talk/system/alpha/fe_font (+ `_w` variants for 16:9),
bigkana, ruby, debug.

Tested 2026-11-15: all 20 `system.cms` sheets drawn with Optima (Latin) + Hiragino Sans (JP)
and loaded as a mod: the file menu text renders sharp (comparison
`upscale/work/modlayer/schrift_original_vs_scharf.png`). Small issues: a few glyphs look
heavier (e.g. "fi", the full stop) because the ink-box fit stretches them; the 640×480-class
internal resolution still limits how sharp text can get (item: internal resolution).

Open: which vector fonts match the originals (the talk font is a humanist sans, the menu titles
use a serif). Option B: upscale the sheets with the DAT model like the other textures (keeps the
exact look, less crisp).

## Button glyphs: Xbox / PlayStation / Switch (mod `button-icons`, 2026-11-21)

The game draws every controller prompt (help bars, menus, tutorials, `@[A]`-style message
tags) from one icon sheet: `window/icon.cms` image 0 (768x288 CI8, 24x24 cells; the 16:9
`icon_wide.cms` has the same layout in 18x24 cells). Row 1 = GameCube, row 2 = Classic
Controller, row 3 = Wii Remote + Nunchuk; the rest of the sheet is weapon/item icons.
`window/ctrlinfo.tpl` images 2-6 are the GameCube control overlay. No font holds button glyphs.
Since the port always presents a sideways Wii Remote, row 3 is what players see.

`tools/mods/button_icons/build.sh KENNEY_DIR` draws the cells from Kenney's "Input Prompts"
vectors (CC0; https://kenney.nl/assets/input-prompts, 5 MB; three PlayStation glyphs drawn
in `glyphs/`) with a dark backing and ring, pastes them into the 4x HD sheet (other icons stay
HD) and writes one mod with three variants `Xbox/`, `PlayStation/`, `Switch/` (whole sheets,
because Aurora replaces whole textures). `mapping.tsv`: Wii button -> SDL position, from the
default pad bindings of input.cpp (Wii 2 = south, 1 = east, A = west, B = north, + = start,
- = back, Home = guide). `styles.tsv`: position -> glyph per style. SDL3 positions are
physical, but input.cpp maps Nintendo controllers by label (below), so the Switch glyphs carry
the Xbox letters: Wii 2 / confirm shows Switch "A".

`mod.ini` key `categories = ignore` (new): the mod's textures follow only its own switch, not
the texture categories or F2. Menu "Textures" -> "Button icons: Original / Xbox /
PlayStation / Switch" = `[mods] button-icons = on|off` + `button-icons.variant`; a variant
change re-registers the texture groups, so it is live (tested: Xbox -> off -> PlayStation ->
Switch in one run). `FE10_SET_AT` now also re-applies mod switches. The "restart needed" note
under mod variants shows only for mods with a `files/` overlay.

Not replaced: the title screen's "Press the (+)": same pixels as the sheet's + cell, but not
bound from icon.cms, from any TPL on the disc (incl. the 468 extension-less TPLs in `s/`,
which texkeys.py skips) or a font, and not reported as a missing runtime key either; source
unknown. Also the Wii power glyph and ctrlinfo image 7.

## Overlay menu (item 1)

Since 2026-11-22 the menu is drawn in the game's style and opens with Select+Start, from the
file menu (Minus) and from the map menu: [MOD_MENU.md](MOD_MENU.md). The ImGui window below is
its "Advanced View".

Dear ImGui comes with Aurora (`aurora::core`, imgui v1.91.9b-docking). `fe10_mods_frame()` runs
on the game thread right after `aurora_begin_frame`, inside Aurora's ImGui frame; F1 opens and
closes the window "FE10 Mods": texture categories (Original/HD), mod list with file counts and
"re-scan", and the planned switches as stored-but-inactive checkboxes. F2 flips all texture
categories at once (A/B comparison). Changes are saved to `settings.ini` immediately.

Pages (2026-11-16, renamed since): Graphics, Textures, Mods, Speed, Controls, Touch, Planned. While the menu
is open the game receives no input (input.cpp); a controller navigates the menu (Dear ImGui
gamepad navigation, d-pad/stick + A), touch works as a mouse (touch.cpp).

Test helpers: `FE10_MENU=1` opens the menu at start, `FE10_TEX_FLIP=N[,M]` presses F2 at those
frames. `FE10_SHOT` captures the EFB, which does not include the ImGui overlay.

## Graphics settings (item 3)

`settings.ini [graphics]`, page "Graphics":

| key | values | applied |
|---|---|---|
| `resolution` | `window` (default: the window's pixels, Retina), `1` (the game's 640x448-class frame buffer), `2`, `3`, `4` | live (`VISetFrameBufferScale`) |
| `msaa` | `1`, `4` (WebGPU allows only 1 or 4 samples) | at start |
| `anisotropy` | `1`, `4`, `16` (default 16) | at start |
| `vsync` | `on`, `off` (default off, as before) | live; turbo switches it off while active |
| `aspect` | `16:9` (default: the game's own widescreen mode, docs/port/WIDESCREEN.md), `4:3` (pillarbox), `stretch` (fill the window, the old behaviour) | stretch/4:3 live, 16:9 on/off at start |
| `black_borders` | `on`, `off` (default off): black instead of the ornamental side panels of 4:3 scenes in 16:9 (WIDESCREEN.md) | live |

With MSAA on, Aurora has no asynchronous readback, so `FE10_SHOT` writes nothing; use
`FE10_PRINT_WINID=1` and `screencapture -l <number>` (captures only the game window, with the
ImGui overlay). The game itself uses no CPU readbacks.

## Turbo (item 5)

`os_rvl.cpp` keeps the console clock as piecewise linear segments; `fe10_os_set_turbo(f)` starts
a new segment with rate f (OSGetTime stays monotonic, the timer thread re-plans). Retrace,
alarms and OSGetTime all run f times faster, so the whole game (animations, menus) speeds
up; sound keeps playing at normal pitch. Settings `[speed] turbo_factor = 1.5|2|3|4`,
`turbo_mode = hold|toggle`; binding: action "turbo" (Tab / RB). Measured: 1,800 frames take 34 s
normally and 12 s with Tab held at 3x (including ~4 s start-up). A "Turbo 3x" badge shows in the
top right corner while it is on.

Movies always play at normal speed and to their end: while the THP player runs (state "playing",
endless background movies excepted), `fe10_gameplay_frame` reports it with `fe10_input_set_movie`,
and turbo ("Max" too) and the scene tempos pause until it is over, also when turbo is switched in
the middle. The sound of a movie always plays in real time and the pictures follow it, but what
counts game frames beside it does not (title of the chapter card, movies without sound).
`FE10_FAST` runs stay fast. `FE10_TRACE_TURBO=1` prints the start and end of each movie.

Units standing on the map keep their normal tempo while turbo or a scene tempo (`speed.enemy`
etc.) is on: rE unitModelAnimAdvance steps every map unit, original map model or battle model, and
advances idle motions (`wait_N` and `twait_N`, the wounded stance) by the real time since the last game
frame (`fe10_map_idle_step`, gameplay.cpp) instead of one frame. Walking, attacks and everything
else run at the turbo speed. At normal speed and in `FE10_FAST` runs the step is exactly one
frame. Decoration keeps its normal tempo in the same way (`fe10/calm.h`): map cursor, treasure veils, animated
map props, blinking unit icons, the menu hand and pulsing highlights, the orb of the main menu, the
moving menu background, units in the unit list and effects that run until they are removed.
Weather too: rain, falling snow and embers, haze, cloud shadows, rippling and scrolling water on the
map, and the snow, fog and light particles over the background pictures of talk scenes. They move by
`fe10_calm_tick()` (0 or 1 per game frame) and are still drawn in every frame. Effects the game waits
for (attacks, spells, doors, fades) stay fast.
`FE10_TRACE_IDLE=1` prints the game frames and idle frames per second once a second.

## Level-ups (item 17, 2026-11-19)

Menu section "Game rules", settings.ini `[rules] levelups = original | fixed | max | half | none` (default
original), live. The level-up stat roll is `statGrowthRollCount(growth, blossom)` (rO, one 0..99 roll per
stat via `randPercentCheck`; growths of 100+ give whole points first, Blossom rolls twice), called
for the 8 stats by `levelUpGainsRoll` (caps each gain at the room left, at least one stat) and,
for BEXP, by `levelUpGainsApply` (exactly three stats). Found by tracing the roll callers during a
forced level-up (`FE10_TRACE_RNG=1` prints every chance roll with its caller; bot `setexp 6 99`
+ `act 6 1 1` from prologue_pp1). On the host `levelUpGainsRoll` calls `fe10_levelup_gain`
(port/rvl-extra/gameplay.cpp): original = the game's roll; fixed = no randomness, gain =
round((growth x level)/100) minus the same for level-1 (a counter starting at 50, Blossom as
its doubled chance); max = every stat with growth > 0 rises. Caps, the at-least-one rule and the
BEXP rule stay. Test (Edward lv 4 -> 5): original +HP +Str +Spd +Def, fixed +HP +Str +Spd +Lck +Def,
max all eight.

Since 2026-12-29 also half (the game's roll with half of every growth) and none (nothing rises, without the
at-least-one rule, and with bonus EXP too).

## Rules of the player's army and Hard (2026-12-29)

Launcher and F1 pages **Rules** and **Hard**, settings.ini `[rules]`, live. All are off by default, change nothing in the save and
are ideas from Path to Dawn ([SOURCES.md](SOURCES.md)), written here from the game's own code. The game asks for them through
`src/game/rules.h`; the answers are in `port/rvl-extra/gameplay.cpp`.

| Key | Values | Effect | Where |
|---|---|---|---|
| `casual` | off, on | Who falls leaves the map healed and is back for the next chapter, with items and supports. This is what the game does for `SID_LIVE_PARTY`. Not once `gf_gameover` is set: a lord's fall still ends the game | `unitHandleZeroHp` |
| `exp` | 1, 2, 3, 5, 10 | EXP from fights and staves, 100 at most. Not bonus EXP. `on_exp` handlers of mods get the result | `CalcExp`, `unitExperienceAwardWithGrowth` |
| `weapon_exp` | 1, 2, 3, 5, 10 | How fast weapon ranks rise | `unitGainWeaponExp` |
| `weapon_uses` | original, unlimited | Weapons do not wear out. Staves and items do | `battleWeaponUseDecrement` |
| `bow_range` | original, half, none | The 30 hit that bows lose for each tile away from range 2, for every army | `battleBowRangeModCompute` |
| `hard_triangle` | off, on | The weapon triangle on Hard, and its arrows | `weaponTriangleBonus`, `weaponTriangleDraw` |
| `hard_affinity` | off, on | The bonus of the chapter's affinity on Hard | `unitAffinityBonusFill`, `unitAffinityIconDraw` |
| `hard_ranges` | off, on | Ranges of enemies on Hard, under the cursor and marked, also in the preparations | `mapCursorFrameUpdate` and four more |

| `enemy_level` | 0 to 20 | Levels on top for enemies who level up by themselves, which are most of those without a name. The level cap of the class stays | `unitAutoLevelRandomStats` |
| `enemy_hp`, `enemy_power`, `enemy_speed`, `enemy_defence` | -100 to 100 | Added to the growth rates of those enemies: HP; strength and magic; skill, speed and luck; defence and resistance. A growth of 0 stays 0 | the same |
| `boss_hp`, `boss_stats` | 0 to 40, 0 to 20 | Added to HP, and to every other stat, of bosses (`unitIsBoss`), who do not level up. The caps of the class stay | `unitInitFromSpawnRecord` |
| `ironman` | off, on | See below | `ironman.cpp` |

The settings for enemies are on the page **Enemies**. They count when a unit is made: enemies already on a map stay as they are.
A campaign gives its enemies exact stats and none of them levels up by itself, so only the settings for bosses count there.
Check: `script_checks/enemies/check.sh`, on the prologue's map.

**Ironman** belongs to a game, not to the setting: it counts for games started while it is on, and stays when it is switched off.
Rewind, checkpoints, Restart Chapter and Casual are off in such a game. A unit that falls for good is written at once to
`ironman/<number of the game>.txt` in the user folder, and any save of that game that is read later has it among the fallen. The number
is the playthrough ID of the save ([save.md](../formats/save.md)). The save itself has nothing of it: moved to a Wii or another
computer without that folder, it is an ordinary game. Who only retreats, and who ends the game, is not written down.
Check: `script_checks/ironman/check.sh`, with a battle save from before the death. Not tried: a save in the base, a unit that carries another,
and parties that somebody else leads.

Check: `tools/port/script_checks/rules/check.sh NEW_FOLDER` (macOS ARM64, Rev 0). It plays a small campaign. Not seen in the game:
`hard_affinity`, the ranges in the preparations, and Casual in the chapters of the disc, where a script may count the dead.

## Unlock Hard mode (2026-11-23)

Menu section "Game Rules", settings.ini `[rules] unlock_hard = on | off` (default **on**), live.
In the US release the new-game difficulty window offers Easy / Normal / Hard (message ids
`FM_NORMAL` / `FM_HARD` / `FM_MANIAC`, difficulty 0 / 1 / 2); Hard is drawn grey and refused
(SFX_SYS_MISS1) until a game was cleared on Normal. That is the original lock, not a port bug:
`procRankSeleWinUpdate` (input, asm 0x80194DC0 `lwz r0, 0x20(r3); rlwinm. r0, r0, 0, 29, 29`) and
`fileMenuDrawRankPrompt` (draw) test bit 2 of the system data clear flags (`saveSystemBlockAddress()` +0x20, saved at
system block 0x1C; `saveEntryAddRecord` sets 2/4/8/1 for clears on difficulty 0/1/2/3). On the host
both checks also ask `fe10_unlock_hard()` (gameplay.cpp); the flag in the save stays as it is.
The chosen value goes the normal way (`lbl_804CB93A` → `newGameStateInit(lbl_803CAB38, 1, 2, 1)`,
header +0x35, options +0x11).
Test (playtest.py --fast, fresh NAND): new_game presses to the difficulty window (frame 5800), UP
(wraps Easy -> Hard), 2 = confirm: the prologue starts and the new slot has difficulty 2 in its
header and options while the system clear flags stay 0. With `FE10_SET_AT=100:rules.unlock_hard=off`
Hard is grey and the confirm is refused, as in the original.

## Tempo, text, skips and danger zone (items 6, 7, 8, 10, 2026-11-19)

`port/rvl-extra/gameplay.cpp`, menu pages "Speed" (speeds, text) and "Mods" (danger zone).
Everything defaults to the original behaviour; all switches are live.

| settings.ini | values (default first) | how |
|---|---|---|
| `speed.map` | original, fast | the 13 Game Speed readers of the map movers (rE) read the option through `FE10_GAMESPEED` → `fe10_gamespeed()`, which reports "Fast" (2) |
| `speed.battle` | 1, 1.5, 2, 3 | clock factor (as the turbo key, `fe10_input_set_scene_speed`) while proc `E_BMainSeq2` (script 0x8038224C, the 3D battle scene) runs |
| `speed.enemy` | 1, 2, 3, 5 | ... for the whole phase of another army (`E_BMapMain` runs and the phase side lbl_803CAB38+0x11 is not the player), its battle scenes and EXP windows included (the higher of the two factors). At 3x and 5x outside battle scenes only every 3rd / 5th frame is drawn (dynamic render skip, `fe10_gfx_set_scene_render_every`, gx_aurora.cpp), so the host draws ~60 frames a second; vsync is off while any scene factor is above 1 |
| `speed.enemy_button` | removed 2026-12-23 | A stepped `speed.enemy` during the enemy phase; the key is ignored in older settings files |
| `speed.windows` | 1, 2, 3 | ... while `E_ExpWindow` / `E_GrowSeq` (EXP bar, level-up) run |
| `battle.anims` | game, map, off | unitSideFromFlags replaces the Attack Animations option (before the "at home" and By Unit rules) |
| `text.instant` | off, on | talkMessageUpdate prints whole pages and procMessWaitSpawn skips `[W]` pauses, as Message Speed "Max" |
| `text.auto` | off, slow, normal, fast | messageCmdKeyWaitFade (`[A]` wait) gives its wait proc (procTalkKeyWait2Update, advances when its counter reaches 1) a timeout: 75/45/20 frames + 5/4/2 frames per character printed on the page |
| `text.skip_read` | off, on | each conversation text is hashed (FNV-1a 64) when it starts (talkOpenByName, talkOpenById, talkTextSetById) and added to `$FE10_USER_DIR/read_text.bin` when the next text starts or the Talk proc is gone; a text already in the set makes messageSkipReadyUpdate act as if the skip button (pad 0x800, Wii 1; see INPUT.md "Game pad bits") was pressed, so the game's own skip runs (flag rules such as `[sd]` still apply) |
| `map.danger_zone` | off, on | mapDangerAreaRebuild (part of the per-move grid rebuild mapUnitsAndFogRefresh) marks the threat area of every enemy unit as if the player had marked each one (unit flag 0x800, the game's own orange-bordered tiles drawn by mapTerrainOverlayDraw). Only armies hostile to the player are marked: the game's own filter (armyRelationTableBuild mode 1) is "hostile to the side whose phase it is", which without this check marked the player's own units during the enemy phase. Like single marks, the zone is hidden during the enemy phase. Switching it calls mapUnitsAndFogRefresh at the next free map cursor of the player phase |
| `map.danger_color` | original (default), yellow, green, pink, white | colour register 4 of the marked-area pass (rL mapTerrainOverlayDrawSetup, restored after the hidden-items veil in mapTerrainOverlayDraw) while the global danger zone is on (`fe10_danger_rgb`). The game draws marked areas in 0xFF6000, nearly the orange of a selected enemy's attack tiles; `original` keeps it. Single marked enemies with the zone off stay orange. Applies at once, no rebuild of the area |
| `map.battle_models_on_map` | off, on | Prototype, restart needed: chosen map units are drawn with their battle-scene model (zu/) instead of the map model (ymu/); see [BATTLE_MODELS.md](BATTLE_MODELS.md). `map.battle_models_scale` (default 1.8) and `map.battle_models_units` (`<ymu>=<zu>:<weapon pak>,...`) tune it; `map.battle_models_motions` = map (default: map-model motions retargeted by tools/mods/battle_retarget.py, mod folder `battle-models/motions`) or battle; env `FE10_BATTLE_MODELS=0/1`, `FE10_BATTLE_MODELS_SCALE`, `FE10_BATTLE_MODELS_UNITS`, `FE10_BATTLE_MODELS_MOTIONS`; `map.battle_models_weapons` = `<ymu>=<xwp>@<node>[*scale],...` overrides the weapon of the equipped item |
| `map.battle_models_stances` | on, off | Units with a battle model stand and run like in battle where the review of 2026-12-26 chose it, by the weapon in hand (sword, lance, bow, none, ...); off = map motions everywhere. See [BATTLE_MODELS.md](BATTLE_MODELS.md) |

The clock factors are 1 while a conversation is on screen, and the turbo key wins over them.
Tests: `FE10_TRACE_TALK=1` prints conversation hashes (new/read), auto-advance delays and scene
speed changes; `FE10_SET_AT="F:section.key=value;..."` changes a setting at mod frame F (live
switch tests, e.g. `3000:map.danger_zone=on` from prologue_pp1).

## Hidden items (2026-11-21)

`map.hidden_items` (off | on, default off; menu "Mods" > "Hidden items"). Buried treasures
are chapter-script events: kind 4 (area x0,y0,x1,y1,army,flag) whose flag name starts with the
Shift-JIS text 埋宝 (埋宝１..), body `GetRndTreasure(item, flag)`; they fire only while the flag is
unset (eventNodeMatchActionArea). `fe10_hidden_begin()` (gameplay.cpp) walks the event list (scriptNodeNext,
names via scriptNodeStringAt, flag table lbl_803CAB38 +0x144 names / +0x344 hashes / +0x544 bits) and
builds a 64x64 mask of the tiles of every unfound treasure. mapTerrainOverlayDraw (marked-tile draw) then
draws a soft light veil per tile (Veil()): stacked translucent layers (corner texel of the
tile-border texture, colour register 4 with low alpha) add up to a gradient: 12 ground octagons
(halo) and 14 tapered columns in the x-z plane whose bases step up and tops sway, the whole
breathing over 150 frames, plus 3 tiny faint glints drifting up. Strength: FE10_HID_AG / _AV /
_AS (alpha per layer, defaults 16 / 14 / 170) for tuning. No tile fill.
Found treasures vanish because the script sets the flag. Spoiler by nature (shows every spot of the chapter). 54 events in 29 chapter scripts use it
(C0104..C0406; chapter n of part 1 is C01(n+1), e.g. 1-5 = C0106).

Digging can fail: GetRndTreasure (startup.cmb) only works for force 0 and succeeds when unit
field 0xC (UnitGet(u, 0xc)) >= GetRnd(101), or always on a tile with TT kind 0x15; only success
calls `set(flag)`. A failed dig keeps the flag clear, so the veil stays, as the treasure does.
`map.treasure_sure` (off | on, default off; menu "Mods" > "Always find treasure"): scriptGetTT
(script GetTT) answers 1 for kind 0x15, which only GetRndTreasure asks, so v3 = rnd and the dig
always succeeds (the game's own "sure" path; the following ClrTT finds no entry and does nothing).
Tested 2026-11-21 from ch1_5_pp1 with the bot (Ilyana unit 25: turn 1 to 4,6, turn 2 to 3,3, Wait):
on -> "You got a Concoction", items 2 -> 3, veil gone; off -> same moves, dig failed (items 2,
veil stays). Bot notes: the first OK on a unit opens the Movement Cost tutorial prompt, 0x200
twice declines it and deselects.

While a tutorial script (T0x.cmb) runs the chapter script is suspended (magic `cmbS`), the event
walker scriptNodeNext skips it and no veil is drawn (the game does not check those events either).

Test: `FE10_NAND_TEMPLATE=private/saves/ch1_5_pp1` (1-5 = C0106, treasures at 3,3 and 11,11),
settings `[map] hidden_items=on`, `FE10_TRACE_HIDDEN=1` (scripts, events, tile count),
`FE10_HID_TEST_SET=N` calls the script command `set` (scriptSet) for 埋宝２ at the N-th draw:
the count drops 2 -> 1 and the veil at 11,11 is gone in the next frame (checked 2026-11-21).

## Checkpoints (2026-12-24)

Mod menu page "Rewind and Checkpoints", settings.ini `[checkpoints] enabled = on|off` (default off), `keys = on|off`
(default on). Saves the running map as a file of its own. See [CHECKPOINTS.md](CHECKPOINTS.md).

## Rewind (2026-11-22)

Menu section "Rewind", settings.ini `[rewind] enabled = on|off` (default off),
`per_chapter = 1..10|0` (0 = unlimited, default 3), `rng = new|same`. Button R / LB (input
action `rewind`) or the map menu entry "Rewind". Details and tests: [REWIND.md](REWIND.md).

## Cloud saves (item 16, 2026-11-19)

`port/rvl-extra/cloud.cpp` uses `cloud.saves = off | icloud` (default off) in
`settings.ini`. On desktop, open **Saves → Cloud saves** in the launcher or **Cloud** in
the in-game settings. Changes apply when the next game session starts. Browsing local
saves in the launcher does not start synchronization. Windows has no built-in iCloud
provider. The existing `FE10_CLOUD_DIR` directory override works on both platforms.
The macOS iCloud provider requires the configured container to be present in iCloud Drive.
See [iCloud setup](IOS.md#icloud-save-sync) for the signed app and container configuration.
The NAND data folder's files (`FE10_US.dat`, `banner.bin`) are mirrored
to the iCloud container's `Documents/Saves`:

- at the first game NAND use: cloud files newer than
  the local ones (modification time) replace them, the local file goes to `backup/<name>.<mtime>`
  first. If backup fails, the local file stays in place. Local files the cloud does not have (or has older) go up;
- after the game closes a save file it wrote (`NANDClose`, mode not read-only): copy up
  (temporary name + rename, same modification time).

The iOS build uses the app's container (see [iCloud setup](IOS.md#icloud-save-sync)). The macOS path is
`~/Library/Mobile Documents/<container with ~>/Documents/Saves`, tests = `$FE10_CLOUD_DIR`.
Runs with `FE10_NAND_TEMPLATE` never sync unless `FE10_CLOUD_DIR` is set. Tested on the Mac
with a scratch folder: first run pushes the template saves, a Battle Save is pushed after its
`NANDClose`, a second run with newer cloud files pulls them and keeps the old ones in backup/.
On 2026-12-14, the macOS ARM64 launcher saved the Cloud setting and opened its Saves
screen without copying the scratch mirror. The Rev 0 game then pulled the fixture at
startup, and the in-game Cloud page reported the session status. This used a local folder
override. The signed iCloud provider still needs verification.

## Input (items 13, 14, 11)

See [INPUT.md](INPUT.md) "Implementation".

## Build notes

`host_link.py` must know the ImGui library (`$<TARGET_FILE:imgui>` in `FE10_EXTERN_LIBS`),
otherwise it generates stubs for the ImGui symbols and the link fails with duplicates.

## Disc file overlay and the font builder (2026-11-15)

`dvd_rvl.cpp` now serves `<user dir>/mods/<mod>/files/<disc path>` instead of the disc file
for every enabled mod (FST entry number kept, length taken from the new file; applied at
DVDInit, so it needs a restart). Since 2026-12-14 `overlay/` is accepted next to `files/` and
paths outside the FST become new files ([VFS.md](VFS.md)). The launcher order governs overlapping replacements.
Without a saved order, later mod folder names alphabetically win.

`tools/mods/font_build.py FONT.cms MODDIR VECTOR_FONT [--latin VECTOR_FONT]` builds a complete
replacement font: new glyph boxes that fit the vector glyphs (the original boxes are cut tight
around the old pixels: the I is 3 px wide, a g has 5 px below the baseline, so redrawing only
the sheets squeezed and clipped letters), Latin advances and side bearings from the vector
font, condensed by one common factor chosen so typical English text is ~98% as wide as with
the original advances (fits the game's windows), Japanese kept monospaced at the original
advance, glyphs re-packed onto 256x256 sheets. Writes `MODDIR/files/Fonts/<name>.cms`
(LZ10, literal-only) and the 4x sheets as `MODDIR/textures/fonts/tex1_…png`. The pick was
Palatino (2026-11-15); tested in game with system.cms (file menu text).
`font_hd.py` (sheets only, original boxes) is kept for comparison but superseded.

### Sharp-font mod (installed 2026-11-15)

Palatino; a bold variant existed until 2026-12-27 (see "8x sheets" below). `tools/mods/build_font_mod.sh`
builds `build/mods/sharp-font` with a `variants` line in `mod.ini` (folders
`<mod>/<variant>/files|textures`, setting `[mods] sharp-font.variant`; the menu shows the
variants as radio buttons (`labels = ...` in mod.ini can rename them); the font files switch
at the next start). Replaced: alpha, ruby,
system, talk, bigkana (+ `_w` 16:9 variants), and fe_font by tracing (next section). Kept
original: debug. Installed as a symlink
`~/Library/Application Support/fe10_host/mods/sharp-font`, next to `hd-textures`
(9,543 of 12,732 keys at install time). Only system.cms is verified in game so far (file
menu); talk.cms needs a dialogue scene.

### Ancient Language script (2026-12-22)

`fe_font` / `fe_font_w` hold the invented script of the Ancient Language (Micaiah, the herons,
Volug, ...): message text after the code `#F01` is drawn with it, letter by letter from the
English text. No vector font has these shapes, so `tools/mods/font_trace.py FILES/Fonts OUTDIR...`
traces the game's own glyphs: the two files are two samplings of the same outlines (a pixel of
`_w` is 21/16 as wide), and for each of the 71 glyphs one smooth shape is fitted that gives both
pictures when reduced to their pixels (rms coverage error at most 0.09, a warning above 0.10).
It writes one 8x sheet per font as a texture replacement; the font files, and with them all
metrics, stay the original ones. Every sharp-font builder runs it.
Quick look in game: save `prologue_pp1`, Micaiah attacks the bandit ("O light, gather").

### 8x sheets, one weight, same spacing everywhere (2026-12-27)

- The sheets are drawn at **8x** (2048x2048): at 3840x2160 the game enlarges the font 4.7 times, so 4x
  sheets were soft there. Sizes, widths and spacing are still measured at 4x (`M` in `font_build.py`), so
  the text sits exactly where it did.
- Next to each sheet are its 4x and 2x versions (`_mip1`, `_mip2`). Without them the 8x sheet is jagged at
  1440p and below. The game's fonts have no mipmaps, so Aurora picks the nearest level; patch
  `0012-short-mip-chains.patch` moves the switch to "reduced to half or less", else 4K would get
  the 4x level. The patch only acts on replacements whose levels stop before 1x1.
- The **bold variant is gone** on all systems. `sharp-font` always uses the first entry of `variants`, so
  settings with another variant (`Bold`, `Palatino fett`) and mods built before load the regular font.
- Pillow lays text out with its **basic** engine everywhere (`Layout.BASIC`). It took Raqm by itself where
  FriBiDi is installed (Linux), which measured other widths.
- Latin letters come first on the sheets: English text needs one sheet instead of five.

## Versions of the built mods (2026-12-23)

Each mod that `build_all.py` or `build_battle_models.py` makes from the player's disc has a number of its
own: `tools/mods/mod_versions.tsv` says what the current scripts make, `version = N` in the
built mod's `mod.ini` what the player has. When the installed number is lower (the game was
updated in the mod menu or by hand), the page "Rebuild Your Mods?" comes once before the game and
offers only the affected mods; after "Later" the mod menu's **Mods** page keeps the entry. Nothing
is shown when nothing changed. Left out: mods the player has switched off (on the page before the
game), HD texture packs, own mods, links to mods of a package. `hd-movies` has no number: its
films are the player's own and converted one by one.

Mods made by 0.3.0 or older have no number. They count as version 1, or as the version whose file
(column `since`) they hold: 0.3.0 made today's font and battle models, 0.2.0 older ones.

When a script changes what a mod looks like:

1. raise the mod's version in `mod_versions.tsv` and say in its note what is new (shown to players),
2. build the mods with a macOS release package and run `mod_versions.py write MODSDIR`.

Before a release, `mod_versions.py check MODSDIR` compares freshly built mods with the stored digests:
"DIFFERENT" means step 1 was forgotten (or the change does not matter: then only `write`).

## Icon category (2026-12-09)

Original or HD icons switchable on the Textures page. New category `icons`
(`[textures] icons = hd | original`, menu row "Icons (items, weapons, skills)", also flipped by F2).
It holds the keys of `window/icon.cms`/`icon_wide.cms` images 0 and 1, incl. the 11 brightened
palettes the game uses to flash the affinity icon on the map (whole sheet re-uploaded with another
TLUT, so 11 extra keys). The HD set is the OpenModelDB pixel-art model 4x-Fatality-MK2 run on the
square 4:3 sheets, each cell squeezed to 3/4 width for the 16:9 sheets
(`upscale/scripts/install_icon_set.sh`, outside the repo).

The button-icons mod ships the whole sheet (glyphs + icons) and has `categories = ignore`. So that it
follows the switch too, a mod folder may hold `textures/<cat>-original/`: mods.cpp loads it instead
of `textures/<cat>/` while that category is set to original (button-icons: its glyphs on the
original icons, 4x bilinear). Mods without `categories = ignore` simply drop out as before.
The game-style menu loads its icon.cms glyphs with category 4 (gamemenu.cpp).

## Text label category (2026-12-10)

Many UI words are not font text but small pictures in the window/ sheets: "Time"/"Clear" on the
save slots, "Turn"/"Victory" on the map, Hit/Dmg/Crt, Lv/HP/Exp in the unit window, the status
screen tabs (Items, Ability, ...), Conditions labels, the map help words (Move, End, Cancel ...).
They are 1x pixel lettering (8-12 px high, 1 px outline or drop shadow); the AI upscale of the HD
pack turned them into soft blobs. `tools/mods/textgfx.py` re-sets them with a real font instead:
per text line it fits font size, horizontal scale, letter spacing, position, outline width and
shadow offset to the original's coverage, takes the colours (vertical fill gradient, outline,
shadow, opacity) from the original pixels and renders at 4x. Spec: `tools/mods/textgfx_labels.json`
(43 textures + their 16:9 `_w` twins, fonts Arial Rounded Bold, Helvetica Neue Medium, Avenir
Next Demi Bold (status tabs), Helvetica Bold, Palatino Italic: macOS system fonts, the PNGs are not shipped in
the repo). "parts" re-sets only boxes of a sheet (terrain_en #10: Turn/Victory and the turn digits 0-9,
digits as a `uniform` set in Palatino Bold with one shared gradient). Fits keep 3 px off the left/right
texture edge (the game's filtering eats the outer texels), outlines take one dark colour per label,
`crisp` steepens the alpha ramp of the save-file style labels (Time/Clear).

Phase banner (Player/Enemy/Partner/Other Phase, `yme/EID_PHASE*_E.cmp`): every letter is its own
64x64 texture (#4-#12) that flies in separately. `tools/mods/textgfx_phase.json` re-sets the 33
letters in Baskerville SemiBold Italic; `gain` 0.75 lowers the opacity because the sharp glyphs
carry more light than the soft originals in the additive glow. Source dir for that spec is the
extracted `yme/` folder.

Category `labels` (`[textures] labels = hd | original`, menu row "Text labels (Time, Turn, HP ...)",
also flipped by F2): the hd-textures pack holds them in `textures/labels/` and no longer in
`other/`, so Original shows the game's own pixel lettering.
