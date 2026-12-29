# Phase 4: what to do next

Plan written on 2026-12-19 for [Phase 4 of the roadmap](ROADMAP.md#phase-4--fire-emblem-campaign--multi-game-editor-engine-reuse).
Phase 4 already has code: branch `feature/editor` (last work 2026-12-17, last merge 2026-12-18). This plan says how to
resume it with what `feature/modding` has gained since, and in which order.

**Step 0 was run on 2026-12-19** (results below); sections 1 and 2 describe the state before it.

Paths marked **(E)** came from `feature/editor`, where this file now lives. That branch has its own
`docs/port/EDITOR_PLAN.md` (E): architecture, decisions and engine limits stay valid there. This file
changes the **order** of its work and adds the points below.

**Gate.** Phases 1, 2 and 3 are still open: the Windows playthrough (`PLAYTHROUGH_PLAN.md`, not committed yet on `feature/modding`),
the Windows launcher checks ([MANUAL_TESTS.md](MANUAL_TESTS.md)) and the mod browser. `AGENTS.md`
keeps them first unless the user decides otherwise. Most of what they still need is a person at the
keyboard, so they can run next to steps 0 to 2. Do not close Phase 4 before them.

The method for bringing a whole game over, with what the FE7 port taught, is in [PORTING_A_GAME.md](PORTING_A_GAME.md).

## 1. Where Phase 4 stands

| Part | State | Evidence |
|---|---|---|
| Campaign source format v1, reader, writer, checker (`port/campaign/` (E)) | Done for a small game: move, HP, item uses, reach/rout, three dialogue triggers | Tests pass on macOS and, on 2026-12-19, natively on Windows x64 (3 of 3) |
| Campaign Studio (`port/editor/` (E)): live view of the real game, database, layout, dialogue, play | Works on macOS ARM64, Rev 0 | Core tests pass on Windows x64 (1 of 1). Window, game session and Rev 1 were never run on Windows |
| Example campaign The River Post (`sdk/campaigns/river-post/` (E)) | Two chapters played on macOS | Both borrow the prologue's map and two of its units |
| A map built from the project | Not started | Painting in **Layout** changes nothing in the game |
| Chapters that follow each other, army kept, saves | Not started | Each chapter is a separate session with a throwaway profile |
| Package, `fe10_host --campaign`, choice in the launcher | Not started | |
| Non-FE10 chapter | Not started, no game chosen | Recommendation: FE7 US, Lyn Hard Mode (`docs/port/EDITOR_POC_COMPARISON.md` (E)) |

The Windows results above come from the two branches merged in a scratch folder. Nothing was merged in
the repository, and the full game and editor were not built from that merge.

## 2. What changes the previous plan

1. **The branches merge without a text conflict** (`git merge-tree`, `feature/modding` `d23acde2` with
   `feature/editor` `d791f11a`). It gets harder with time: do it first.
2. **Half of M4.2a is already shown.** `tools/formats/` can now write LZ10, packs, IS containers,
   placements, data tables, messages, pictures and music. The game loaded a repacked `map.cmp` on
   Windows, Rev 1 (`tools/port/script_checks/formats/check.sh`). What is missing is the content of
   `map.bin` and a ground model.
3. **The game already has Seize.** The comparison counted it as missing for FE7. Five retail scripts (C0000,
   C0108, C0111, C0204, C0312) hold `event[location x, y, 13, ""] { set("gf_complete") }`, and the last
   four are exactly the chapters whose win condition is `MW_制圧` (seize). Spike 2c
   confirmed it: command 13 is Seize, for units with the skill `SID_HERO`.
4. **New records may be possible for a campaign.** [SERVICES.md](SERVICES.md#new-records-spike-no-go) rules them
   out *at run time*. But the person, class and item loaders allocate `count` records with `count` read from
   `FE10Data.cms`, and a campaign can supply that file before the game reads it. **Hypothesis**, to
   test in step 2. `ChapterData` has a fixed 60 records: chapters must reuse existing ones.
5. **The scripting services are complete** (units, map, battle, events, base, shops, `map.on_deploy`,
   `register_builtin`): most rules of another game can be tried in Luau before touching the engine.
6. **A defect to fix first.** `mess.py build` appends texts without aligning them: two edits in
   `e_common.m` left one text off a 4-byte boundary, while all 4,202 of the disc are aligned. The editor
   branch saw unaligned texts give cut names and a crash in `talkLinesFull`. Its own writer aligns.

## 3. Order of work

The previous plan finished the whole 3D map editor, then looked at saves, packages and the first
imported game. This one moves the **engine unknowns** (step 2) forward: they can force a change of the format,
and comfort features built before them might be redone.

```text
0 merge + Windows ─► 1 generated map ─► 2 engine spikes ─► 3 real campaign session ─► 6 FE7 slice ─► 7 exit
                            │                                       ▲                      ▲
                            └────────► 4 map editor ────────────────┴── 5 database, events ┘
```

### Step 0 · One branch, running on Windows

- [x] Merge `feature/modding` into `feature/editor`; keep working on `feature/editor`. In `ROADMAP.md`
      keep the Phase 1 to 3 text of `feature/modding` and the Phase 4 text of `feature/editor`.
- [x] Align texts in `mess.py build`, with a unit test.
- [x] Add `fe10_editor` and `fe10_editor_engine_tests` to the Windows build (`build.ps1 -Editor`). Expected two problems: the editor lives
      in `build\port-gfx\editor\`, away from the DLLs of `fe10_host.exe`; and `host.cpp` (E)
      passes the boot screens at fixed frames (451, 546), while Rev 1 has other timings. Wait for
      the screen instead, as the script checks do. *Result: the editor is now built beside the host; the
      fixed frames worked on Rev 1 in every run and were left alone.*
- [x] Run the graphics suites, `ppcheck` and the engine test (`EDITOR_PLAN.md`, "Verification record").
- [ ] Play The River Post by hand in the editor window.

**Done when** both River Post chapters are played from the editor on Windows x64, Rev 1, and a normal game still
starts with its saves unchanged.

### Step 1 · A map made from the project (M4.2a)

Handoff with the measured facts, files and traps: [M4_HANDOFF.md](M4_HANDOFF.md).

- [x] C++ writers in `port/editor/` (E) for LZ10, pack and `map.bin`. The release must not need
      Python: the readers in `tools/formats/` stay as the independent check.
- [x] **1a, rules only:** rewrite the terrain panels of `bmap0101` and keep its models (heights: with 1b). Compare with
      `mapdata.py` and with `map.size` / terrain read in the running game.
- [x] **1b, size:** a flat 16 × 12 playable area. Header byte 0x11 is a border the units cannot enter
      (10 tiles on `bmap0101`): a small map needs a smaller border or a larger grid around it.
- [x] **1c, ground:** model, node and textures written from nothing by `port/editor/ground.cpp`, one look per
      terrain preset. New projects use this map.

**Done when** a blank project gives a visible, playable flat map; two builds are identical; the cursor, units and
goal are right at the four edges. **Met on 2026-12-19** by the engine test on Windows x64, Rev 1. Nobody has tried it by hand in the editor window yet.

### Step 2 · Engine spikes (short, each ends with yes or no)

Each spike is a small test with a written result, not a feature.

| # | Question | Test | If no |
|---|---|---|---|
| 2a ✔ | Can a campaign add persons, classes and items? **Yes** (2026-12-19), also by hundreds. Items used from the menu need their effect registered by the host | Add one record of each **at the end** of the tables, boot, deploy the unit, fight, save, reload. Look for arrays sized by the old count and for ID limits | Take over unused records, as `sdk/examples/custom_skill_demo` does. Count how many are free: it sets the size of a campaign |
| 2b ✔ | Can our chapters follow each other in one session? **Yes** (2026-12-19), in any order, with a base and an ending, without a host hook | Emit `set("gf_complete")` and an end event as retail scripts do, instead of stopping the child process. Trace what chooses the next chapter after `displayClose` | Let the host choose the next chapter through a hook |
| 2c ✔ | Is command 13 Seize? **Yes** (2026-12-19), for a unit with `SID_HERO`. Command 42 (Arrive) lets the script choose the unit | Put it on the River Post goal. Try the hero, another unit, and Wait on the tile | `register_builtin` plus an area event |
| 2d ✔ | Do army, items and progress survive? **Yes** (2026-12-19), in the game's own saves, with the dead, the convoy and the flags | Finish chapter 1, save in the base, quit, resume; Battle Save in the middle of chapter 2 | Keep the missing part in `fe10.save` data |

**Done when** the four answers are in `EDITOR_PLAN.md` (E) and format v2 is decided from them: lasting army,
chapter order, objectives, records. **Done on 2026-12-19**: the answers are there and the user
accepted [format v2](EDITOR_PLAN.md#format-v2-after-spikes-2a-to-2d).

### Step 3 · A real campaign session (M4.1)

- [x] **Format 2** in `port/campaign`: [reader, writer, checker and schemas](../formats/campaign.md#format-2) (2026-12-19). Format 1 projects
      still open. Campaign Studio opens, edits and saves it in **Layout** (2026-12-22, [evidence](EDITOR_PLAN.md#format-2-in-campaign-studio-macos-arm64-rfee01-rev-0-2026-12-22)), then in **Scene**, plays it with **F5** and makes its package (same day).
- [x] **Builder, in memory:** files that mix the project with the disc (`FE10Data.cms`, messages, scripts, maps) are built on the player's
      machine, from their own disc ([what it makes](../formats/campaign.md#what-the-builder-makes), 2026-12-19). The River Post is played
      from New Game to the ending.
- [x] **Builder, package:** project → folder or ZIP with `campaign.json`, original assets and Luau, and a content hash
      ([format](../formats/campaign.md#package), 2026-12-20). `fe10_campaign_pack` checks it against the author's disc for copied files.
- [x] **`fe10_host --campaign <folder>`** (2026-12-20)**:** own profile, NAND and mods folders. A failure shows an error; it never
      starts the normal game with the wrong profile. It also registers the effects of usable items (`Built::effects`)
      and mounts the overlays and modules of the project.
- [x] **Save identity:** campaign ID, revision and content hash next to the save. A mismatch is refused. Each version has its own saves.
- [x] **Launcher:** a **Campaigns** screen next to Play; install from a ZIP like a mod ([how](../formats/campaign.md#install-and-play)).
- [x] The whole path by a person, on Windows (2026-12-20).
- [~] The same on macOS: a ZIP from the editor installs and starts from the launcher (2026-12-22). Still to play to the end, with a save resumed.

**Done when** The River Post, installed from a ZIP, is played from the launcher through both chapters with a save, a
quit and a resume, on Windows and macOS.

### Step 4 · Map editor (M4.2b to M4.2e)

Can start after step 1, next to steps 2 and 3.

- [x] Terrain and height brushes, river and ford; picture and rules change together; undo (2026-12-20, [evidence](EDITOR_PLAN.md#verification-record)).
- [ ] The same by a person, in the editor window.
- [x] Props from the 43 `bmap*` packs of the player's disc: place, rotate, move, delete, with their footprint (2026-12-20, 21 models).
- [~] Across the ford rebuilt on a blank map and played: `fe10_editor_engine_tests --ford` passes on macOS ARM64, Rev 0 (2026-12-21,
      [evidence](EDITOR_PLAN.md#verification-record)). Open: Windows x64, and a person building it with the tools.
- [x] **M4.2e, editing in the 3D view** (decided by the user, 2026-12-21): the Layout tools become pointer modes in
      the engine's own view, with real models, free camera, picking and updates without a restart. The grid stays as a
      secondary view. Plan and order: [EDITOR_PLAN.md](EDITOR_PLAN.md#m42e-editing-in-the-3d-view). The spike
      answered yes (2026-12-21, macOS ARM64, Rev 0): the running host takes a new map and unit tiles in about 50 ms.
      Edit mode is done (map and units standing still, no turn, no input) and Campaign Studio's Scene view uses it. The
      free camera, picking, the pointer tools and the grid under the scene are done (2026-12-22), and the user
      edited, saved, reopened and played a new campaign with them on macOS the same day. Windows is not checked.

**Done when** moving the ford changes the route of the player **and** of the enemy, after save and reopen, and the
same edit can be made with the mouse in the 3D view (M4.2e).

### Step 5 · Database, placement and events (M4.2)

Only what step 6 needs, in this order. Add a field to the format only with its game effect tested.

1. [x] Persons, classes, items: statistics, growths, caps, weapon ranks, equipment, skills (2026-12-22, macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#values-of-the-database-macos-arm64-rfee01-rev-0-2026-12-22)). Left out: range and price of an item, bases and growths of a class,
       a weapon type that the copied class does not have.
2. [x] Several players, allies, AI choice, reinforcements by turn, chests, doors, villages. **AI choice done** (2026-12-22, macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#behaviour-of-units-macos-arm64-rfee01-rev-0-2026-12-22)), except units with a staff. **Reinforcements by turn done** for the
       enemy, ally and other sides (same day and platform, [evidence](EDITOR_PLAN.md#units-that-arrive-macos-arm64-rfee01-rev-0-2026-12-22)), then for player units ([evidence](EDITOR_PLAN.md#player-units-that-arrive-macos-arm64-rfee01-rev-0-2026-12-22)). **Villages done** (`places`, kind `visit`,
       same day and platform, [evidence](EDITOR_PLAN.md#visits-macos-arm64-rfee01-rev-0-2026-12-22)). **Chests done** (kind `chest`,
       same day and platform, [evidence](EDITOR_PLAN.md#chests-macos-arm64-rfee01-rev-0-2026-12-22)). **Doors done** (kind `door`,
       same day and platform, [evidence](EDITOR_PLAN.md#doors-macos-arm64-rfee01-rev-0-2026-12-22)).
3. [x] Objectives: seize, boss, survive N turns, escape. Defeat: several units, turn limit (2026-12-22, macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#objectives-macos-arm64-rfee01-rev-0-2026-12-22)).
4. [x] Events by turn, area, talk and battle talk, with portraits (2026-12-22, macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#moments-and-portraits-macos-arm64-rfee01-rev-0-2026-12-22)). An enemy who joins after a talk is not part of it.
5. [x] Import of portraits, icons and music. **Portraits done** (2026-12-22, macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#own-portraits-macos-arm64-rfee01-rev-0-2026-12-22)). **Icons of items done** (same day and platform,
       [evidence](EDITOR_PLAN.md#own-icons-of-items-macos-arm64-rfee01-rev-0-2026-12-22)). **Music done**
       (theme of the map, [evidence](EDITOR_PLAN.md#music-of-chapters-macos-arm64-rfee01-rev-0-2026-12-22)). Themes of fights and phases stay those of the disc.

6. [x] Scenes in front of a picture, before and after the map, with own backgrounds, music and faces that move (2026-12-25, macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#scenes-macos-arm64-rfee01-rev-0-2026-12-25)).
7. [x] Units that walk on the map during a talk (2026-12-25, macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#units-that-walk-in-a-talk-macos-arm64-rfee01-rev-0-2026-12-25)).

8. [x] The world map with narration, before and after the map of a chapter: camera, lights, routes, portraits, chosen by the user on 2026-12-25 (macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#the-world-map-macos-arm64-rfee01-rev-0-2026-12-25)). Small figures that walk on it are not part of it.
9. [x] Black screens and whole pictures in scenes, asked for by the user on 2026-12-25 (macOS ARM64, Rev 0,
       [evidence](EDITOR_PLAN.md#black-screens-and-illustrations-macos-arm64-rfee01-rev-0-2026-12-25)).

Later: supports, forge, shops, custom 3D characters.

### Step 6 · First non-FE10 chapters (M4.3)

**Chosen by the user on 2026-12-22:** FE7 US, Lyn Hard Mode, Prologue and Chapter 1. Both maps are 15 × 10, with few units; Seize, then Rout.

- [x] Confirm the choice of game (section 4).
- [ ] Rebuild both chapters **by hand** in the editor first. An importer comes after, from the user's own ROM.
      Both exist outside the repository, and a bot plays them to the end with a save between them (2026-12-22, macOS ARM64, Rev 0, [record](GBA_RULES.md#the-two-chapters)).
      Their files were written directly, not with Campaign Studio, and nobody played them by hand.
- [x] Rules in Luau: GBA hit and damage formulas, weapon triangle, speed for a double attack, growths, EXP. Checked in the game on made-up numbers
      (2026-12-22, macOS ARM64, Rev 0), with the first list of gaps: [GBA_RULES.md](GBA_RULES.md). Not compared with the original yet.
- [x] Bonuses of a terrain (forest, fort, gate) in the format, the game and with F5 (2026-12-22, [evidence](EDITOR_PLAN.md#bonuses-of-terrain-macos-arm64-rfee01-rev-0-2026-12-22)).
- [x] Costs of a terrain in the format and the game: `costs`, which also gives a mountain the look of rock (2026-12-23, [evidence](EDITOR_PLAN.md#costs-of-terrain-macos-arm64-rfee01-rev-0-2026-12-23)).
- [x] Riders with sword and lance: the field `looks` of a class, with F5's host and in packages (2026-12-22, macOS ARM64, Rev 0, `script_checks/looks`, [format](../formats/campaign.md#database)).
- [x] The scene of a fight follows the terrain, with the field `fight` to choose it (2026-12-25, [evidence](EDITOR_PLAN.md#scenes-of-fights-macos-arm64-rfee01-rev-0-2026-12-25)).
      Before, each chapter had the scenes of the disc chapter whose place it takes: a town for the prologue of FE7. 2D battles stay out.
- [x] Chapter 2, asked for by the user on 2026-12-25: cracked walls, dropped items, an item of the victory, personal weapons,
      last words and the factor of effective weapons ([evidence](EDITOR_PLAN.md#last-words-macos-arm64-rfee01-rev-0-2026-12-25))
      ([evidence](EDITOR_PLAN.md#cracked-walls-items-to-win-and-personal-weapons-macos-arm64-rfee01-rev-0-2026-12-25), [record](GBA_RULES.md#chapter-2)). Not played whole with its real numbers.
- [ ] Compare with the original: movement, forecast, EXP, enemy turn. List the differences; do not hide them.
      Data compared with a Japanese ROM on 2026-12-23: units, values and maps agree but for a few points ([record](GBA_RULES.md#compared-with-the-japanese-rom)).
      Two were corrected the same day: a forest, and a bandit who walks to a tile (new `ai` `walk`, `script_checks/behaviour`). Nothing compared in a running game.
- [ ] No FE7 asset, text or data in the repository, nor in a package we share.

**Done when** both chapters are playable from start to end with a save between them, and the list of engine gaps is written.

### Step 7 · Phase exit

Same package on Windows x64 and macOS ARM64, from the launcher, with saves. Check that it contains no file
from a Fire Emblem disc or ROM. Update the roadmap, `EDITOR.md` (E) and the formats documents.

## 4. Decisions for the user

| Decision | Needed before | Proposal |
|---|---|---|
| Resume Phase 4 while Phases 1 to 3 are open? | Step 0 | Yes for steps 0 to 2, with the manual checks of Phases 1 and 2 done in parallel. Step 3 started on 2026-12-19 at the user's request |
| May campaign saves stop being readable on a Wii? | Format v2 (end of step 2) | **Decided 2026-12-19: yes**, for campaigns only, in their own profile. *Radiant Dawn* saves stay console-compatible |
| Which game for the first slice? | Step 5 | **Decided 2026-12-22: FE7 US, Lyn Hard Mode** |
| Who tests on macOS? | Step 3 | The tests run on macOS since 2026-12-21. The package from the launcher waits for the user, who will play it later (2026-12-22) |

## 5. Not now

Full-game conversions, other importers, pair-up, battalions, combat arts, a world map to walk on, GBA-style 2D battles, general
3D model import, plug-ins for the editor. Each waits for the gap list of step 6.

## 6. Rules for every step

- One or two root causes per session when debugging, then a handoff (`AGENTS.md`).
- Any edit in `src/game`: inside `#if TARGET_PC`, then `ppcheck`.
- Record separately what compiles, what runs, what matches the original and what was played by hand.
- A step that fails its check changes this plan; it is not worked around in silence.

**Start here (2026-12-22):** [M4_HANDOFF.md, Next session](M4_HANDOFF.md#next-session): step 6, the two chapters by hand. The asset browser is merged. By hand on macOS, when the user wants: a package
played from the launcher. Whenever Windows is available: `--ford` there and Across the ford built by a person in Campaign Studio (closes M4.2d).
