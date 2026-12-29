# Phase 4 handoff: Campaign Studio

**State on 2026-12-22, `feature/editor`.** Campaign Studio makes, edits, plays and packages a campaign on maps of its own, and the launcher
installs and starts the ZIP on macOS. Verified on macOS ARM64, Rev 0. Windows x64 and Rev 1 were not run since the 3D view (M4.2e).
Start with **[Next session](#next-session)**; the history before it is for reference. Evidence: [EDITOR_PLAN.md](EDITOR_PLAN.md), "Verification record".

**2a answered yes:** persons, classes and items can be added at the end of their tables, deployed, saved and
reloaded. Limits: [fe10data.md](../formats/fe10data.md#adding-records).
**2b answered yes:** three of our chapters, a base and the ending in one session, in the order we choose, with the game's own
flow. How: [maps_events.md](../formats/maps_events.md#44-how-chapters-follow-each-other).
**2c answered yes:** command 13 is Seize, for a unit with the skill `SID_HERO`; command 42 (Arrive) lets our script choose the unit.
Table of commands: [maps_events.md](../formats/maps_events.md#42-trigger-kinds).
**2d answered yes:** army, dead units, items, convoy, gold and flags survive a save in the base and a Battle Save.
**Format 2 is decided and written** (2026-12-19): reader, writer, checker, schemas, and an example, `sdk/campaigns/river-post-2`.
Reference: [campaign.md](../formats/campaign.md#format-2). Campaign Studio edits, plays and packages it.
**The builder turns a format 2 project into files of the game, in memory** (`port/editor/build.hpp`). The River Post is played with them from
New Game to the ending, save and resume included, and a made-up campaign passes 54 chapters.
**The package is done** ([format](../formats/campaign.md#package)): `fe10_campaign_pack` writes a folder or a ZIP, checked against the author's disc.
`read_package()` (`port/campaign/package.hpp`) reads a folder and computes the content hash.
**A player can install and play a campaign** ([how](../formats/campaign.md#install-and-play)): drop the ZIP on the launcher, **Campaigns**, **Play**. Each version has its
own saves. The launcher starts `fe10_host --campaign PACKAGE FILES`, which builds everything in memory and refuses to start on any error.
**Played by hand on Windows** (2026-12-20): install, both chapters, save, quit, resume, ending. The exit of step 3 only lacks macOS ([PHASE4_NEXT.md](PHASE4_NEXT.md)).
**A map can have heights** (2026-12-20): `heights` in the project, the **Height** tool, deep water and cliffs. The ford decides the route of both
sides in the game.
**A map can have scenery** (2026-12-20): `props` in the project, the **Scenery** tool, 21 models taken from the player's disc.
**Across the ford on a map of our own** (2026-12-21, macOS ARM64, Rev 0): `fe10_editor_engine_tests --ford` saves, reopens and plays it from
Campaign Studio: crossing, battle, goal, The Beacon, a moved ford, a defeat. The other map tests also pass there: first macOS and Rev 0 runs of M4.2b and M4.2c.
**Decided 2026-12-21 (user):** the map is to be edited in the engine's own 3D view, with the tools as pointer modes and real models
([M4.2e](EDITOR_PLAN.md#m42e-editing-in-the-3d-view)). The grid stays as a secondary view.
**M4.2d stays open** (`[~]`): the user has no Windows machine for now (2026-12-21). Two checks wait for it: `--ford` on Windows x64,
Rev 1, and the chapter built by a person with the tools. Neither blocks M4.2e, which can start on macOS.
**M4.2e spike answered yes** (2026-12-21, macOS ARM64, Rev 0): the running `fe10_host` takes a new map and new unit tiles in about
50 ms, without a new process (`Session::reload`, `fe10_editor_engine_tests --reload`). A restart took 2.1 s to its first picture.
[Record](EDITOR_PLAN.md#reload-without-a-restart-m42e-step-1-macos-arm64-rfee01-rev-0-2026-12-21).
**M4.2e step 2, edit mode, done in the host** (2026-12-21): `Session::edit` shows the map and units standing still, with no HUD,
turn or input, and reloads at any moment (`--edit`). [Record](EDITOR_PLAN.md#edit-mode-m42e-step-2-macos-arm64-rfee01-rev-0-2026-12-21).
Campaign Studio's Scene view uses edit mode and reloads on each map edit (decided by the user, 2026-12-21).
**M4.2e step 3, free camera and matrices, done** (2026-12-21): right drag turns, middle drag moves, the wheel zooms; each
frame carries the camera, view, projection and viewport (`--camera`). [Record](EDITOR_PLAN.md#free-camera-and-matrices-m42e-step-3-macos-arm64-rfee01-rev-0-2026-12-21).
The user tried the gestures by hand the same day: they work, and the speeds feel right.
**M4.2e step 4, picking, done** (2026-12-21): each frame carries the ground's corner heights; `rd::pick` (`port/editor/pick.hpp`)
gives the tile and point under the pointer. The game's heights match `mapdata.py`, and the Scene view outlines the tile (`--pick`).
[Record](EDITOR_PLAN.md#picking-m42e-step-4-macos-arm64-rfee01-rev-0-2026-12-21).
**M4.2e step 5, pointer tools, done in Campaign Studio** (2026-12-21): the six tools act on the Scene picture, with the
grid's commands and undo. Units and scenery are clicked on their model (a box). Checked by the UI test, not yet by hand.
[Record](EDITOR_PLAN.md#pointer-tools-m42e-step-5-macos-arm64-2026-12-21).
**Live add and removal of units, done in edit mode** (2026-12-21, asked by the user): placing, removing or changing a unit
no longer starts a new session (`recast` in `port/editor/host.cpp`). The game's engine stays: the user dropped the idea of an
own renderer. [Record](EDITOR_PLAN.md#live-add-of-units-macos-arm64-rfee01-rev-0-2026-12-21).

**Units of the disc, done in Campaign Studio** (2026-12-22, asked by the user): a panel beside **Scene** to drag persons and
classes onto the map, and a window for the selected unit. Units first; items, scenery and terrain may get the same panel
later. [Record](EDITOR_PLAN.md#units-of-the-disc-in-the-scene-macos-arm64-rfee01-rev-0-2026-12-22).

**M4.2e step 6, grid as secondary view, done** (2026-12-22): **G** or the button at the end of the tool bar shows the grid under
the picture. A crash of the editor's own picture upload was fixed the same day.
[Record](EDITOR_PLAN.md#grid-under-the-scene-m42e-step-6-macos-arm64-rfee01-rev-0-2026-12-22).

**Tried by hand** (the user, 2026-12-22, macOS): the tools in **Scene** go very well. At the user's request outlines are now
faint behind the models, from the depth of the game's picture. [Record](EDITOR_PLAN.md#outlines-behind-the-models-macos-arm64-rfee01-rev-0-2026-12-22).

**M4.2e met on macOS** (the user, 2026-12-22): "everything passes", after save, reopen and **F5** on a new campaign.
**Format 2 in Campaign Studio, part 1 of 4, done** (2026-12-22): open, edit and save without loss. [Record](EDITOR_PLAN.md#format-2-in-campaign-studio-macos-arm64-rfee01-rev-0-2026-12-22).
**Part 2 of 4, done** (2026-12-22): Scene shows and edits these chapters, also tried by hand. A crash of the reload, hidden until now, is fixed. [Record](EDITOR_PLAN.md#format-2-in-scene-macos-arm64-rfee01-rev-0-2026-12-22).
**Part 3 of 4, done** (2026-12-22), also tried by hand: F5 plays a chapter through the builder of the packages. [Record](EDITOR_PLAN.md#f5-for-a-chapter-of-format-2-macos-arm64-rfee01-rev-0-2026-12-22).
**Part 4 of 4, done** (2026-12-22), also tried by hand: **Make package**, and **New campaign** in format 2. [Record](EDITOR_PLAN.md#package-from-the-editor-and-new-campaign-macos-arm64-rfee01-rev-0-2026-12-22).

**Step 5, item 1, done** (2026-12-22): statistics, level, growths, caps, weapon ranks, skills and weapon numbers in format 2, in the builder and in the
**Database** pages, each checked in the game. [Record](EDITOR_PLAN.md#values-of-the-database-macos-arm64-rfee01-rev-0-2026-12-22).
**Step 5, item 2, started** (2026-12-22): `ai` chooses what an enemy, ally or other unit does, checked in the game.
[Record](EDITOR_PLAN.md#behaviour-of-units-macos-arm64-rfee01-rev-0-2026-12-22).
**Reinforcements by turn, done** (2026-12-22): `turn` brings an enemy, ally or other unit, checked in the game and with F5.
[Record](EDITOR_PLAN.md#units-that-arrive-macos-arm64-rfee01-rev-0-2026-12-22).
**Visits, done** (2026-12-22): `places` gives a tile a text and an item, once, checked in the game and with F5.
[Record](EDITOR_PLAN.md#visits-macos-arm64-rfee01-rev-0-2026-12-22).
**Docked panels merged** (2026-12-22, from `feature/editor-docks`): Outliner, Details, Asset browser, Project checks, and documents in tabs. [Record](EDITOR_PLAN.md#docked-panels-macos-arm64-rfee01-rev-0-2026-12-22).
**Chests, done** (2026-12-22): `places` of kind `chest`, opened with a copied key or by a copy of Sothe or Heather, checked in the game. [Record](EDITOR_PLAN.md#chests-macos-arm64-rfee01-rev-0-2026-12-22).
**Doors, done** (2026-12-22): `places` of kind `door`, opened with a copied key or by a copy of Sothe or Heather, checked in the game and after a Battle Save. [Record](EDITOR_PLAN.md#doors-macos-arm64-rfee01-rev-0-2026-12-22).
**Player units that arrive, done** (2026-12-22): `turn` on `join`, `forced` and `free`, checked in the game over three chapters, after a Battle Save and with F5. It ends item 2 of step 5.
[Record](EDITOR_PLAN.md#player-units-that-arrive-macos-arm64-rfee01-rev-0-2026-12-22).
**Objectives, done** (2026-12-22): the victories `boss`, `survive` and `escape`, up to three more units in the `defeat`, and a turn limit, checked in the game; F5 for all but the escape. It is item 3 of step 5.
[Record](EDITOR_PLAN.md#objectives-macos-arm64-rfee01-rev-0-2026-12-22).
**Moments and portraits, done** (2026-12-22): `moments` play lines at a turn, in an area, in a talk or before a fight, and `side` shows the speaker's face, checked in the game and with F5.
[Record](EDITOR_PLAN.md#moments-and-portraits-macos-arm64-rfee01-rev-0-2026-12-22).
**Own portraits, done** (2026-12-22): `portrait` gives a character a PNG of the project as its face, in the balloons, on the map, in the status screen and with F5. It is the first part of item 5 of step 5.
[Record](EDITOR_PLAN.md#own-portraits-macos-arm64-rfee01-rev-0-2026-12-22).
**Own icons of items, done** (2026-12-22): `icon` does the same for an item, on the map, in the status screen, in the lists and with F5. Second part of item 5.
[Record](EDITOR_PLAN.md#own-icons-of-items-macos-arm64-rfee01-rev-0-2026-12-22).
**Music, done** (2026-12-22): `music` gives the map of a chapter a piece of the disc or a WAV of the project, also with F5. It ends item 5 and step 5.
[Record](EDITOR_PLAN.md#music-of-chapters-macos-arm64-rfee01-rev-0-2026-12-22).
**Bonuses of terrain, done** (2026-12-22): `avoid`, `def`, `res` and `heal` on a terrain, for forests, forts and gates, checked in the game. First engine gap of step 6.
[Record](EDITOR_PLAN.md#bonuses-of-terrain-macos-arm64-rfee01-rev-0-2026-12-22).
**Scenes, done** (2026-12-25): dialogue in front of a picture, before the map and after the victory, with places, expressions and music, and own portraits whose eyes and mouth move; in the game and with F5.
[Record](EDITOR_PLAN.md#scenes-macos-arm64-rfee01-rev-0-2026-12-25). The two chapters of FE7 use it, outside this repository ([record](GBA_RULES.md#the-two-chapters)).

## Next session

Platform: macOS ARM64, RFEE01 Rev 0 (`orig/RFEE01/files`), build `build/ci-gfx` (tools in `build/ui-tools/bin`, not on PATH). Keep working on `feature/editor`.

**Waiting for the user, blocks nothing.** Play a package from the launcher on macOS, which closes step 3 of [PHASE4_NEXT.md](PHASE4_NEXT.md). Nobody has done it yet:

1. `open -n "build/ci-gfx/editor/Campaign Studio.app" --args COPY_OF_RIVER_POST_2`, then **File → Make package...**
2. `open "dist/Radiant Dawn.app"` (made by `tools/macos/make_app.sh -b build/ci-gfx/fe10_host`), drop the ZIP on the window, **Install**, **Play**.
3. Win chapter 1 with Arrive, save, **F1 → Return to launcher**, **Play**, load the save, win chapter 2 with Seize, see the ending.

This also covers what no test has: the system's save dialog, a drop with the mouse, a save resumed from the launcher. An installed campaign shows in
`campaigns/` of the user folder: check it before writing that the game was played.

**Next work here: step 6 of [PHASE4_NEXT.md](PHASE4_NEXT.md)**, the Prologue and Chapter 1 of FE7 US in Lyn Hard Mode (chosen by the user on 2026-12-22). Done: the rules in Luau and the first list of gaps,
[GBA_RULES.md](GBA_RULES.md). **F5** runs the rules of a project (`--rules`). The bonuses of a terrain (forest, gate, fort) are fields of the format, with F5 and in the game ([record](EDITOR_PLAN.md#bonuses-of-terrain-macos-arm64-rfee01-rev-0-2026-12-22)). Both chapters are rebuilt **in a folder outside this repository** (ask the user for the place) and a bot plays them to the end, with a save between them ([record and gaps](GBA_RULES.md#the-two-chapters)).
Now: the user plays them by hand, also with **F5**; the gaps that are left are in [GBA_RULES.md](GBA_RULES.md#gaps-of-the-engine).
The data was compared with a Japanese ROM ([record](GBA_RULES.md#compared-with-the-japanese-rom)); a comparison in a running game, or with an American copy (`AE7E`), is open.
**An enemy who walks to a tile** (`walk` with `to`) and the **`costs` of a terrain** work since 2026-12-23 ([record](EDITOR_PLAN.md#an-order-to-walk-to-a-tile-macos-arm64-rfee01-rev-0-2026-12-23), [record](EDITOR_PLAN.md#costs-of-terrain-macos-arm64-rfee01-rev-0-2026-12-23)).
Add a field to the format only with its game effect tested.
**Riders with sword and lance** work since 2026-12-22: the field `looks` of a class ([campaign.md](../formats/campaign.md#database)), and Kent and Sain have both weapons.
The same work found that battle scenes of format 2 campaigns opened **without fighters** for most new classes, and with empty hands: fixed in the host ([why](../formats/fe10data.md#adding-records)). The bots had not shown it, as the fight still counted.
Left out of the music on purpose: the themes of fights (`SND_BATTLE_BGM_DATA`), the jingles of the phases, the music of the base and the preparations, and music that starts with a moment.
Left out of the moments on purpose: an enemy who joins after a talk (done since, on 2026-12-26: [Moments](../formats/campaign.md#talks-that-recruit)), a flag or an item from a talk, the words of a dying boss.
To try by hand when the user wants: change values in **Database**, a **Behaviour** or a **Turn of arrival** (also of a player unit), or **Add a visit**, **Add a chest** or **Add a door** on an empty tile, or another **Victory**, **Also defeat if lost** or a **Turn limit** in **Goal**, or a line with **During the chapter...** and a **Portrait** in **Dialogue**, then **F5**. Also **Choose a PNG...** in **Database → Characters** and **Items**, with a drawn face and icon, and **Use a WAV file...** in **Goal**, with a real piece of music. The merged panels were not tried by hand with any of these.

**The asset browser is merged** (2026-12-22): cards with pictures for units and scenery, and any model of the disc as scenery. Its plan and what is left:
[ASSET_BROWSER_PLAN.md](ASSET_BROWSER_PLAN.md). The catalogue of the disc is the member `Studio::catalog`.

**Smaller open points**

- An enemy with a staff did not heal in the test ([maps_events.md](../formats/maps_events.md), "What a unit does in its turn"). Try `SEQ_ALLUNITROD100` first, then compare with a healer of the disc.
- Reload: a change of map size or slot needs a new session; memory over long sessions (400 reloads with units in and out pass).
- **F5** says only when it starts that a class allows fewer HP than a character has (Bandit: 45). **Project checks** does not know the disc's limits.
- `File → Open The River Post` still opens the format 1 example. Format 1 has no conversion to format 2 but [by hand](../formats/campaign.md#from-format-1-to-2).
- Classes that transform (laguz) cannot be packaged.
- Null-page reads in `gModelLayerDraw` with some units (emulated as 0, no crash): which unit causes them is not known.
- When Windows is available: `--ford`, `--reload`, `--tale`, `--fall`, `--fresh`, and a chapter built by hand; then mark M4.2d done in ROADMAP.md and PHASE4_NEXT.md.

**Checks to run after a change in the editor** (all passed on 2026-12-22 with the bonuses of terrain). Build every target first: an old test binary has given a false pass.

```bash
export PATH=$PWD/build/ui-tools/bin:$PATH
ninja -C build/ci-gfx fe10_host fe10_editor fe10_editor_tests fe10_editor_ui_tests fe10_editor_engine_tests \
  fe10_campaign_pack fe10_campaign_build fe10_campaign_check
ctest --test-dir build/ci-gfx/editor -j3 --output-on-failure
# modes: flat hills chase props ford reload edit camera pick units army tale fall fresh arrive goals rules, or none; four at a time, ford is the longest (2 min)
build/ci-gfx/editor/fe10_editor_engine_tests --tale sdk/campaigns/river-post $PWD/build/ci-gfx/fe10_host $PWD/orig/RFEE01/files
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/campaign/check.sh NEW_FOLDER   # 57 PASS, 35 s
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/values/check.sh NEW_FOLDER     # 42 PASS, 15 s: the values of the Database
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/behaviour/check.sh NEW_FOLDER  # 69 PASS, 30 s: the `ai` of units, also after a Battle Save
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/costs/check.sh NEW_FOLDER      # 64 PASS, 15 s: the `costs` of a terrain
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/arrivals/check.sh NEW_FOLDER   # 79 PASS, 25 s: the `turn` of units
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/members/check.sh NEW_FOLDER    # 78 PASS, 50 s: the `turn` of player units, also after a Battle Save
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/places/check.sh NEW_FOLDER     # 42 PASS, 30 s: the visits of a chapter
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/chests/check.sh NEW_FOLDER     # 48 PASS, 20 s: its chests
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/doors/check.sh NEW_FOLDER      # 54 PASS, 30 s: its doors, also after a Battle Save
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/walls/check.sh NEW_FOLDER      # 52 PASS, 30 s: its cracked walls, items to win and personal weapons
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/walks/check.sh NEW_FOLDER      # 158 PASS, 30 s: units that walk during a talk


FE10_HOST=FOLDER/fe10_host tools/port/script_checks/goals/check.sh NEW_FOLDER      # 191 PASS, 35 s: its victories and defeats, four games at once
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/moments/check.sh NEW_FOLDER    # 259 PASS, 25 s: its moments and portraits, five games at once
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/scenes/check.sh NEW_FOLDER     # 57 PASS, 14 s: scenes in front of a picture, faces that move
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/portraits/check.sh NEW_FOLDER  # 53 PASS, 9 s: own pictures as faces
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/icons/check.sh NEW_FOLDER      # 49 PASS, 9 s: own pictures as icons of items
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/music/check.sh NEW_FOLDER      # 84 PASS, 50 s: the music of chapters, from a recording
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/gba/check.sh NEW_FOLDER        # 8 PASS, 20 s: the rules of sdk/campaigns/rules/gba.luau
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/terrain/check.sh NEW_FOLDER    # 19 PASS, 20 s: the bonuses of terrain
FE10_HOST=FOLDER/fe10_host tools/port/script_checks/looks/check.sh NEW_FOLDER      # 16 PASS, 20 s: a rider with sword and lance, on the map and in battle scenes
```

Each `check.sh` looks for the campaign tools beside `fe10_host`. In `build/ci-gfx` they are in `editor/`, so give it a FOLDER with links to the three.
Under AddressSanitizer: `build/editor-asan` (ninja, then ctest; build `fe10_campaign_build` by name).

**Traps met on the last parts**

- A picture that the game draws wrongly can leave a broken pipeline in the developer's `pipeline_cache.db` ([where](BATTLE_MODELS.md)). A new `FE10_USER_DIR` does not help: runs from a build folder
  share one cache. Every later run can then stop at its start, with correct code too. Keep a copy and remove the broken rows.
- `FE10_SND_WAV` records game time, not real time: with `FE10_FAST=1` a run of 40 s gives more than 8 minutes of sound.
- The headers of a TPL must not overlap its data: with mipmaps read from there, Metal stops with an assert.
- The builder's files must not change for a project without the new field: an earlier `s.text()` alone moves every text of the script. Build the commit before with `git archive` and `cmake -S port/editor`, then `diff -r`.
- A door is a roof object: `flat()` writes a roof layer only when the map has one. The rules of a closed door are in that layer, the open ground in the main one. Plain scenery with the same model stays open.
- The game reads the terrain `外扉` as `扉`: write the name it reads, or the host stops the Scene with "Terrain at ...".
- `SID_HERO` is more than Seize: a free place never takes a unit that has it, and a record with the PID of such a unit brings it, whatever its flags. The builder uses it to keep a
  `forced` unit for its turn.
- The unit of an objective must be safe in every earlier chapter, and only the unit of a `defeat` is. A late unit is not, so a test needs a chain: see `members/make.py`.
- **Door** and **Chest** ask which one, even when there is only one: `pick`, then OK.
- `build/campaign` compiles with `-Werror`, `build/ci-gfx` does not: build both after a change of `port/campaign`.
- A new global in a file of `src/game` needs a value (`= 0`) and `FE10_PROTO`: the host link takes one without a value for a missing symbol and puts a stub in its place.
- A copied person needs a class with a battle model of its own: `PID_HEATHER` works with `JID_ROGUE_F`, not with `JID_BLADE`. `fe10_campaign_pack` says so.
- `Studio::moment_fields` runs while the panel holds a reference to a line: change `c.moments` only, never the whole chapter. A UI test must not keep a reference to a chapter over an undo.
- After a **Talk** the unit has not acted: a bot script needs **Wait** then. When every unit has acted the turn ends by itself, and a `pick 0x800 End` then ends the next one.
- The Scene gives the host a project of **format 1**. A new field of a format 2 chapter must be left out in `rd::stage(..., play = false)`, or the scene does not start. Only the engine tests see it.
- A bot profile that has played once has a save: New Game asks more, and `NEWGAME` then goes wrong. Use a new `FE10_USER_DIR` for each run.
- The bot's `phase 1` misses an enemy phase of less than 400 frames and then waits 20,000. `arrivals/bot.txt` uses `phase 9 2200`: it ends the turn and waits that long.
- Two player units side by side have **Trade** in their menu: Wait is one entry further down.
- `host.cpp` follows the units of a chapter played with **F5**. A new way to enter or leave the map must be added to `follow()`.
- A mod can act on units only while the player's cursor is free: `units.give_item` fails before that. `script_checks/values/watch` tries again each frame.
- Clicks that a tool sends to Campaign Studio in the background do nothing. The UI test clicks through ImGui instead; the unit window covers the page list
  until it is closed.
- A class that lowers a cap below a statistic of the copied person is accepted: the game limits the statistic each time it reads it (from the code).
- A test that waits for a defeat must not depend on luck: the sentry missed and died of the counterattacks. Take the weapon of the victim away.
- **Arrive** and **Seize** ask Yes or No, side by side, with the cursor on No: left, then Confirm.
- A format 2 chapter played with **F5** goes through `rd::stage(..., play)` then `rd::build(..., alone)`, never `rd::plan`. Its result is the end of the script's
  `FlagSet` or `UnitDefeat` event.
- `campaign::pack` takes a project in memory: a package can hold changes that the project folder does not have yet.

Known on the way: `fe10data_dump` does not link in `build/ci-gfx` (`_fe10_bm_heap_reset` undefined), outside Phase 4;
`fe10_editor_tests` and `fe10_editor_ui_tests` must run from `sdk/campaigns/river-post` (use `ctest`).

To open the launcher, start `fe10_host.exe` from its own folder: from the root of the checkout it finds `orig/RFEE01` and goes straight to the game.
Campaign saves may stop being readable on a Wii, in their own profile only (decided 2026-12-19).
`script_checks/chapter.py` writes a whole event script from nothing, for any check.
Read `AGENTS.md` first. [EDITOR.md](EDITOR.md) explains the editor, [maps_events.md](../formats/maps_events.md) the map
format, [graphics.md](../formats/graphics.md) the models.

## Where things are (Windows worktree, 2026-12-20)

- Branch `feature/editor`, in its own git worktree beside the main checkout (which stays on `feature/modding`
  and has uncommitted work of the user: leave it alone).
- Steps 0 to 3 are committed (`13a9ab3e`), then `feature/modding` (`a2b1d930`, the split launcher) is merged in. Pushed since.
- Still to do by hand: play The River Post, then a new project, in the editor window on Windows.

Local set-up of that worktree, to know before cleaning anything:

- `orig/RFEE01` is a **junction** to the extract of the main checkout. Deleting it recursively could delete the
  user's game files. Remove the junction itself (`cmd /c rmdir`), never its content.
- `build/port-gfx` was configured with `FETCHCONTENT_SOURCE_DIR_*` pointing at `build/port-gfx/_deps` of the main
  checkout. Deleting that folder breaks this build.
- The compiler, `cmake` and `ninja` are not on PATH: source `build/env.sh` of the main checkout (Git Bash).
- With `python -I`, add `-X utf8`: `PYTHONUTF8` is ignored and Japanese output stops with an encoding error.

## Commands

From the root of the editor worktree, in Git Bash:

```bash
ninja -C build/port-gfx fe10_host fe10_editor fe10_editor_engine_tests fe10_graphics_tests
ctest --test-dir build/port-gfx -L '^graphics$' -j 5 --output-on-failure --no-tests=error   # 11 suites, 3 s
W=$(cygpath -m "$PWD")
build/port-gfx/fe10_editor_engine_tests.exe sdk/campaigns/river-post \
  "$W/build/port-gfx/fe10_host.exe" "$W/orig/RFEE01/files"                                  # about 70 s
python -X utf8 -I tools/formats/mapdata.py orig/RFEE01/files/zmap/bmap0101
```

Reference on 2026-12-19, Windows x64, Rev 1: 11 of 11 suites, both engine tests pass, `ppcheck` with no edited file.

On macOS the engine test is `build/ci-gfx/editor/fe10_editor_engine_tests`; `--reload` takes about 20 s, `--edit` about 70 s, `--camera` about 20 s, `--pick` about 10 s.
With `--flat`, `--hills`, `--chase` or `--props` before the sample, the engine test plays the generated maps instead (about a minute each, they can run at the same time). An output folder as the last argument
receives the rebuilt archives, and with `--flat` pictures of the game. Keep it outside the repository: it holds
disc data. The two engine tests can run at the same time.

```bash
cmake -S port/campaign -B build/campaign -G Ninja -DCMAKE_CXX_COMPILER=clang++ && ninja -C build/campaign
ctest --test-dir build/campaign -j 4 --output-on-failure    # formats 1 and 2, no disc, 5 s
tools/port/script_checks/records/check.sh NEW_FOLDER        # spike 2a, about 1 minute; add "base" for the base save, 2 to 3 minutes
tools/port/script_checks/chapters/check.sh NEW_FOLDER FLAT_CMP   # spike 2b, under a minute; FLAT_CMP is the flat.cmp of the --flat test
tools/port/script_checks/seize/check.sh NEW_FOLDER           # spike 2c, half a minute
tools/port/script_checks/progress/check.sh NEW_FOLDER FLAT_CMP  # spike 2d, a minute and a quarter
ninja -C build/port-gfx fe10_campaign_build fe10_campaign_pack fe10_host
build/port-gfx/fe10_campaign_pack sdk/campaigns/river-post-2 orig/RFEE01/files NEW.zip
tools/port/script_checks/campaign/check.sh NEW_FOLDER        # package, builder and game, 45 s; add "all" for 54 chapters, 3 minutes
build/port-gfx/fe10_host --campaign PACKAGE_FOLDER orig/RFEE01/files    # set FE10_USER_DIR to a scratch folder for tests
python -X utf8 tools/formats/tests/test_writers.py
```

## How a map is built

| File | Role |
|---|---|
| `port/editor/radiant.hpp`, `radiant.cpp` | `grounds`: each terrain preset, its FE10 name, colours and pattern. `plan()` checks the project and places it on the map |
| `port/editor/map.cpp` | `scene()` rebuilds `map.cmp` in memory: `repaint()` for `bmap0101`, `flat()` for our own `map.bin` |
| `port/editor/ground.cpp` | `ground()`: model, node and textures of a flat map |
| `port/editor/props.cpp` | `furnish()`: models, textures and descriptors from the disc. The list is `sceneries` in `radiant.hpp` |
| `port/editor/formats.cpp` | LZ10, pack and IS container |
| `port/editor/host.cpp` | `mount()` puts the archive at `zmap/bmap0101/map.cmp`; `check_terrain()` compares the size and each tile with the running game |

A format 1 preview keeps the map path `bmap0101`: the prologue's `ChapterData` record asks for it. Keep format 1 projects working.

## How a campaign is built

| File | Role |
|---|---|
| `port/editor/build.cpp` | `build()`: placements, scripts, messages, titles, flags, maps and the ending of the whole campaign |
| `port/editor/records.cpp` | `FE10Data.cms`: added persons, classes and items, and the chapter records |
| `port/editor/script.hpp` | `Script`: writes one event script (CMB); also used by the format 1 preview |
| `port/campaign/package.cpp` | `pack()`, `read_package()`, `write_package()`, content hash. Needs no disc |
| `port/editor/pack.cpp`, `pack_tool.cpp` | `check_package()` against the author's disc, and the tool `fe10_campaign_pack` |
| `port/editor/build_tool.cpp` | `fe10_campaign_build CAMPAIGN DISC_FILES NEW_FOLDER`, for checks only. The output holds disc data |
| `port/editor/campaign_host.cpp` | The session: reads and builds the package, moves the process to the campaign's profile, mounts, registers item effects |
| `port/ui/campaigns.cpp`, `mod_install.cpp` | The launcher's list, and the install of a ZIP or folder |
| `tools/port/script_checks/campaign/` | `verify.py` compares with the Python readers, `wide.py` makes the 54-chapter campaign, `check.sh` plays both |

## Left out on purpose

- **Steps between tiles.** Neighbours share their corners, so the ground has no gap and the game never adds a wall. A cliff is a slope with the terrain 崖.
- **Reachable goals.** `lay()` refuses a unit or goal in deep water or on a cliff, but does not check that a route exists: fliers need none.
- **Scenery** is a fixed list. Left out: animated models, roofs that open when a unit enters (they need the roof layer), bridges.
- **The River Post has no terrain preset.** Shallows cost 3 for Nell, so crossing costs 6 and she has 5 movement: the first
  chapter would no longer end in one turn, as the engine test plays it.

## Facts and traps (Rev 1)

- 1 tile = 5 model units. Panel heights are s16, **negative = up**, 2000 per tile.
- **Two kinds of height.** Units and cursor stand on the *base* layer; terrain comes from the *main* layer. Write both.
- **池 is closed to bandits, 水路 is not** (movement type 13 pays 2). Read the cost of every type before adding a preset.
- **The roof layer wins** over the main one at load. A generated map has none, and header flag 0x10000000 is clear.
- **Panels are shared** between tiles, and their count has no field: `mapdata.py` deduces it from the next section.
- **Terrain is a Japanese name** in Shift-JIS. An unknown name gives a wrong ID, not an error. The ID is the index of the
  record in `TerrainData`, not its byte at 0x0C.
- **Texture indices belong to the pack.** A prop of another pack needs its textures added to ours and its indices changed.
- **Confirm during the turn banner** opens the map menu instead of selecting the unit: let the test settle first.
- One placement, one model and no water section are enough, also in the `bmap0101` slot.
- **Reload in place** (`host.cpp`, `reload()`): new VFS buffer, then the battle scene's sequence, `mapViewSettingsSaveToBuffer`, `sceneryRootReleaseOrSpawn` with
  **no parent** (with one it starts a process and frees later), `mapLoadChapterData`, `mapViewSettingsLoadFromBuffer`, `hudPresetPlain`, `cameraSnapFocusAndEye`.
  A reload error still ends the host with `fail()`, like the first mount.
- **Edit mode** (`compile(plan, true)`): the opening ends in `yield` and a jump back. The host starts the session on the map
  model, not on turn 1, passes no key, and moves units with `unitSetTilePosition` and the map refresh, not `fe10.units.move`
  (that needs the free cursor of the player phase).
- **Units in edit mode:** `spawn`, `remove` and `give_item` refuse without the free cursor; `set_still_map` lifts that rule
  around the editor's calls. A removed player unit stays in the army, so move it to side 1 first (`unitMoveToStateList`).
  `spawn` makes the model before the items: drop it and make it again (`unitModelStop`, `unitModelStart`). `unitModelRestartIfChanged` is
  not enough, it keeps the model when only the weapon changed.

- **Bot scripts:** hurting a unit makes the game offer its lesson about items. Answer it with `tutno 1`.
- A new usable item has no effect until `<IID>_UFX` is registered: `campaign_host.cpp` does it each frame until the game knows the name of `base`.
- **`fe10_user_dir()` keeps its first answer.** `prepare()` reads the normal one, sets the variables, then calls `fe10_user_dir_changed()`. No setting may be read before.
- Raise `builder_version` when the builder would put records or flags elsewhere for the same project: old saves would be read wrongly.
- **Flags:** the game keeps a pointer to the name, so lasting flags go in `startup.cmb`. With the 128 places full, `gf_complete` fails silently.
- **The ending needs `FE10Epilogue.bin`** with our characters: with none of them in it, the game crashes.

- **Bot scripts:** `act` does not find an adjacent enemy on the prologue map when the two units start there. `chapters/bot.txt` goes through the menus.

## Not known yet

- Why a bandit of the disc's `dispos` left a neighbour with 1 HP alone in the enemy phase (spike 2b, side run).
- What the header flags 0x20000000 and 0x01 to 0x80 do: `flat()` keeps those of `bmap0101`.
- Who reads `bg_origin`, `shadow_center` and most of `mapshader`.
- Whether 28 tiles of ground are enough for every zoom and angle of the map camera. The default view is fine.

## Rules

- At most one or two root causes per session, then a new handoff.
- No disc data in Git: no extracted file, generated `map.cmp`, or game screenshot.
- The readers in `tools/formats/` stay the independent check: do not generate a map with the code that checks it.
- Record what compiles, what runs and what was seen on screen as separate facts, in `EDITOR_PLAN.md`, "Verification record".
