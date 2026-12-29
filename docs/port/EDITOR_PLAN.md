# Phase 4 editor architecture and delivery plan

Decision record for [Phase 4](ROADMAP.md#phase-4--fire-emblem-campaign--multi-game-editor-engine-reuse),
2026-12-16. The branch `feature/editor` starts at `feature/modding` (`43dae4f`). This work
leaves the earlier phases and their Windows checks open.

**First workflow** — Design a game in a live Radiant Dawn scene. Place units, edit
classes, items, objectives and dialogue, then play the result in the native engine. Start with
[The River Post](../../sdk/campaigns/river-post/), a two-chapter original fixture.
Choose a historical title and design its importer after this workflow has a stable contract.

**Available now** — The [v1 source format](../formats/campaign.md), reader, writer,
checker, [editor and RD preview](EDITOR.md). The editor and the game run in separate
processes. The editor receives the actual Aurora color buffer and routes input to KPAD.
The host runs the map, events, movement, AI, menus and battles. The editor has no
parallel combat implementation. The layout grid is a planning tool. The current
adapter reuses existing scene and model slots. Campaigns in format 2 are packaged, installed and played from the
launcher with [their own saves](../formats/campaign.md#install-and-play). New models and donor importers remain open.

**Next session (2026-12-17)** — Start with the [M4.2a archive round trip](#m42a-native-map-generation)
on `feature/editor`. Use the existing editor preview while the release launcher and
packaging work remain open. The [map milestones](ROADMAP.md#native-3d-map-editor--next-four-increments)
lead to a hand-built map for The River Post.

## Decisions

| Area | Choice and reason | Cost or review point |
|---|---|---|
| Core | C++17 library `fe10_campaign` under [port/campaign](../../port/campaign/). Use CMake, standard containers, filesystem paths and the existing [JSON reader](../../port/include/fe10/json.hpp). The checker and future host can share the same validation rules. | Keep this target independent of SDL, graphics, Luau execution and the DOL split. Test it with exceptions and RTTI disabled as on the host. |
| Desktop | Separate C++20 `fe10_editor` executable using the port's Aurora, SDL3 and Dear ImGui docking build. Use a single native window with dockable panels, tables and a custom grid canvas. Use SDL pickers. | The pinned Aurora provider selects ImGui 1.91.9b-docking. Check text input, fonts, keyboard navigation, scaling and accessibility on both platforms early. No reliance on ImGui internal docking APIs or multiple OS viewports. |
| Launcher | Keep RmlUi in [prelaunch](../../port/ui/prelaunch.cpp). Add campaign selection to Play. Use the existing process return path. | RmlUi suits the launcher and controller navigation. Recreating docking and large editable tables there would add a second set of editor widgets. |
| Documents | UTF-8 JSON, stable string IDs, one shared database and one document per chapter. Use JSON Schema for editing hints and the C++ checker for cross-file rules. | Human-readable diffs and no additional parser. A strict reader must reject unsupported revisions before any write. Split the database only if actual merging or load time demands it. |
| Rules | Use [Phase 3 Luau](SCRIPTING.md) and its typed [SDK](../../sdk/luau/fe10.d.luau) for optional rules. Keep common triggers, objectives and dialogue declarative. | Add a versioned service when a required operation is missing. Avoid exposing console addresses or requiring per-platform plug-ins. Opening a project must never execute its scripts. |
| Conversion | Build a dedicated FE10 adapter. Use [tools/formats](../../tools/formats/) as independent readers for round-trip checks. Later, give each donor title its own offline importer. | The existing readers describe FE10 records and confidence levels. They cannot guarantee writer correctness or compatibility with another title. Python is useful for tests and offline analysis. Players should need only the packaged runtime. |
| Preview | Launch a fresh `fe10_host` process with an immutable build and a separate writable profile. | Restarting costs time but follows the existing session model and avoids stale VFS buffers, Wii pointers and VM state. Consider faster refresh only after measuring iteration time. |
| Campaign saves | They may stop being readable on a Wii, in a profile of their own (user, 2026-12-19). *Radiant Dawn* saves stay console-compatible. | A campaign must never write into the normal profile. |
| Campaign format 2 | Lasting army, ordered chapters, three objectives, own records and story flags. Table: [Format v2](#format-v2-after-spikes-2a-to-2d). | Follows the four engine spikes. Format 1 projects keep working. |
| Map editing surface | **Decided 2026-12-21 (user):** edit in the engine's own 3D view, not on a grid of icons. Selection, paint, place, goal, height and scenery become pointer tools in the live scene, like the move, rotate and scale tools of a game engine. Units and scenery show their real models. The **Layout** grid stays as a secondary view of the tactical rules. | Needs an edit mode in `fe10_host`, a free camera, picking from the host's matrices and updates without a restart. Plan: [M4.2e](#m42e-editing-in-the-3d-view). The engine still does all the rendering; the editor only draws overlays. |

The desktop choice reuses [the graphics build](../../port/CMakeLists.txt), the
[standalone launcher precedent](../../port/ui/preview.cpp) and existing ImGui tables
in [input.cpp](../../port/rvl-extra/input.cpp). Adding a second desktop framework would
also add a second rendering, input and packaging integration. Keep UI objects out of the
model so this decision can be revisited after the first usability check. The checked
Aurora and Dear ImGui dependencies carry MIT notices. Retain the applicable notices in
distributions and keep new project source under the repository licence.

## Ownership and data flow

```text
Manual JSON         Editor commands                   Future per-title importer
     |                     |                                    |
     +---------------------+------------------------------------+
                           v
           fe10_campaign   Project, references, source checks
                           |
                   FE10 target checks
                           |
             FE10 adapter and package builder
                           |
             immutable campaign build + diagnostics
                           |
           Prelaunch or editor preview -> fe10_host child
                           |
                VFS + versioned services + Luau
                           |
                      FE10 engine
```

- **Source** owns names, IDs, declarative intent and original assets. The game has no
  authority to rewrite a project. No editor state, host pointer, absolute path, source
  ROM offset or FE10 table number belongs in the source.
- **Editor** owns selection, dirty state, undo history, camera and layout. Its commands
  modify the typed [Project](../../port/campaign/campaign.hpp). A drag stroke is one
  command. A rename updates every reference in the same transaction. A delete lists
  dependants and offers reassignment before applying it.
- **Adapter** owns all target-specific conversions. Assign FE10 indices in a reproducible
  mapping with reserved values recorded. Keep a reverse map from every generated
  element to its source file, field and ID. Never truncate a value, drop an event or
  silently substitute an existing game character.
- **Host** owns allocation, disc validation, service versions and session lifetime. A
  native service may use game internals on the game thread. The editor and rule modules
  see IDs, typed values and versioned APIs only.

## Engine constraints

Evidence comes from the current port and its format notes. The optional CLI pass assumes
one active map, one live slot per placement and a direct mapping of source values. Its
bounds are necessary checks for that projection. Reserved entries, other live units and
gameplay rules may reduce capacity.

| Surface | Evidence and consequence | Next check |
|---|---|---|
| Grid | [map_size and map_cell](../../port/mods/fe_common.hpp) use 64-wide layers of 0x1000 bytes. The [map header](../formats/maps_events.md) has byte dimensions. Check each axis ≤64 and at most 256 terrain IDs. | Check pathfinding, AI, rendering, fog, terrain lookup, suspend and rewind before raising any bound. Map geometry and a grid are separate inputs. |
| Deployment | [Unit service](../../port/include/fe10/svc_fe.h) and [UNIP](../formats/save.md) expose 254 slots, seven inventory entries each. Live HP is signed 8-bit. Check 254, 7 and 127 respectively. | Count global, inactive and reinforcement units too. Check the tile layer and slot lifetime when spawning or removing. |
| Tables | [Field descriptors](../../port/mods/fe_data.cpp) store class move and item uses as unsigned bytes. Check ≤255. [FE10Data](../formats/fe10data.md) table counts can be wider than individual references. | Trace all consumers including skill byte indices, sentinel IDs, string encoding, ITBL remaps and loader fixups. Observed retail counts are samples, not proven maxima. |
| Progression | [ChapterData](../formats/fe10data.md) uses a byte chapter number. [BMST](../formats/save.md) has 60 history entries. Check ≤60 chapters in a linear playthrough. | Reserve special IDs, test transitions, and verify history on save, reload and completion. A byte ID alone cannot guarantee 255 playable chapters. |
| Sides and armies | [Game state](../../port/include/fe10/svc_fe.h) exposes four phases. [Save data](../formats/save.md) stores three army budgets and four force counters. | The four v1 side labels describe deployments. Define separate phase, allegiance and economy mappings before adding factions. |
| Events and rules | [Luau SDK](../../sdk/luau/fe10.d.luau) observes talk and event boundaries and has forecast, damage, EXP and growth hooks. [Map and events](../formats/maps_events.md) describe distinct map, placement and script loaders. | Need a safe chapter entry, message presentation, objective completion and transition path. An observation callback cannot implement these. |
| Persistence | [Mod saves](MOD_SAVES.md) follow slot writes through a stamp. Existing sidecars depend on the mod folder, are ignored on stamp mismatch and do not rewind. | Isolate campaign profiles. Bind builds and explicit migrations to saves, and test rewind or disable it for unsupported state before shipping. |

## Ordered work and acceptance checks

### 1. M4.1 source contract

- [x] Define v1 and load a two-chapter example in a game-independent test. Check IDs,
  wrong types, malformed or oversized documents, file boundaries, broken references,
  objectives, occupancy and source versus FE10 limits.
- [~] Edits and disk reads now share validation, with navigation to source errors
  and projection limits. Return a complete list of
  file, field, record ID, severity and message for clickable diagnostics. Preserve
  incomplete drafts separately from the last valid build.
- [~] The deterministic writer stages and reopens the project, checks for external
  changes and rolls back failed publication. Automate recovery from an interrupted
  multi-file save. Test a read-only folder, disk-full
  simulation, external edits and migration failure without damaging the original.

### 2. M4.1 build and session contract

The [development session](EDITOR.md#runtime-boundary) already projects an in-memory
edit without a package. It intentionally ignores optional files and uses disposable
profiles. The following steps describe the distribution path still to build.

**Since 2026-12-20** item 1 is replaced by the [package](../formats/campaign.md#package): declared sources and a computed content hash. It has no
generated `mod.json`, ID map or converted file, because the game builds those from the package on the player's machine.
Items 2 to 4 are done as [described there](../formats/campaign.md#install-and-play), with two choices: a campaign uses none of the player's mods, and
each version has its own saves instead of a migration.

1. **Build a staging directory** from declared sources only. Keep the manifest,
   database and chapters, put approved resources in `files/` and `res/`, and emit a
   generated `mod.json` for the [existing catalog](MOD_FORMAT.md) inside the isolated
   build. Derive a stable folder from the campaign ID. Record the input hashes, format,
   revision, target adapter version, required service versions and generated ID map.
   Build twice and compare sorted paths and hashes. Refuse collisions and unsupported
   conversions. Package only redistributable inputs. Generate any disc-derived buffers
   locally from the verified installation.
2. **Select one campaign** from the launcher alongside the default game. Keep builds
   out of normal mod discovery. Stage only its generated package for the first preview.
   Later allow explicitly compatible mods in user priority order. Document the effective
   order from low to high as disc, campaign files, enabled compatible mods, then memory
   buffers per [VFS](VFS.md). Report collisions before launch, including a campaign
   buffer that would override a file mod.
3. **Implement preview** as `fe10_host --campaign <built-directory>`. Resolve the
   installed revision before changing profile roots. Share argument parsing between
   [host_main.cpp](../../port/rvl-extra/host_main.cpp) and
   [gx_aurora.cpp](../../port/rvl-extra/gx_aurora.cpp). Both currently recognize exact
   three-argument game sessions. Preserve those invocations, [runSession](../../port/rvl-extra/gamesetup.cpp),
   recovery and exit code 42. A failed campaign must return an explicit error before
   boot. Never silently boot the base game with the wrong profile.
4. **Separate writes** using a private user directory, NAND and mods folder per campaign,
   and a disposable copy for previews. Set all three before settings, NAND or scripts
   initialize. Never inherit a NAND template, cloud sync or the player's mod state into
   a preview. Record campaign ID, revision, content hash, adapter version and ID map
   identity alongside the stamped save. Reject mismatches unless an explicit migration
   validates a copy. Keep the console save layout untouched.

**Acceptance** — Extend [session tests](../../port/ui/launcher_session_tests.cpp) with a
fake child, non-ASCII and spaced paths, mismatched revisions, disabled scripting, a
missing required service, cancellation, failure, return and relaunch. Check the default
profile and a second campaign byte for byte. Real host acceptance requires the user's
own verified RFEE01 installation. Ordinary unmodded sessions must still work.

### 3. M4.1 engine adapter

- **Records first.** Prove one original person, class and item can be registered before
  lookup, read back and restored through a save. Current `fe10.data` 1.1 updates selected
  numbers on existing rows. Extend through the [registry](SERVICES.md) or generate
  validated local overlays before the loader reads them. Verify counts, relocation,
  endianness and ID remapping with [fe10data.py](../../tools/formats/fe10data.py).
- **Map and deployment.** The current staging area is a translated footprint on
  `bmap0101`. Build an original test scene next. Compare dimensions,
  terrain and placements with [mapdata.py](../../tools/formats/mapdata.py),
  [dispos.py](../../tools/formats/dispos.py) and a live state dump. Implement bounded
  placement as a single operation updating unit, map and AI state. Validate each
  difficulty selection independently.
- **Objectives and dialogue.** Add a narrow event bridge for start, unit loss, reach,
  rout and transition. Persist consumed triggers. Test victory and defeat including a
  simultaneous outcome, text completion, skip, suspension during dialogue and reload.
  Prefer structured events over emitting opaque `.cmb` instructions without a writer.
- **Rules.** Compare a default run and a single Luau rule change against the same
  inputs. Record missing operations as small service changes with version checks,
  updated type declarations and tests. Avoid a game-specific switch in shared code.

**Acceptance** — Run the two original chapters in order, finish and resume a battle save
on Windows x64 and macOS ARM64, and verify that the default game remains unchanged.
Run [ppcheck](../../tools/port/ppcheck.py) for game edits and
[gameplay comparisons](GAMEPLAY_VERIFY.md) on unaffected FE10 paths. Keep compilation,
execution, differential results and interactive play as separate evidence.

### 4. M4.2 standalone editor

| Increment | User workflow | Acceptance |
|---|---|---|
| Project and database | New, open, save as, duplicate a chapter, edit records in searchable tables, jump to references from an inspector. | Create the example from an empty project without a disc. Rename a class, undo, redo, save and reopen with identical references. |
| Map and deployment | Edit the [native 3D map](#native-map-editor) and its tactical grid, place and move units, edit inventory and objectives. Show coordinates, bounds and diagnostics. | Paint a stroke, undo once, resize safely, prevent collisions and navigate to an invalid target. Then add AI, groups, reinforcements, doors and chests as the adapter supports them. |
| Events and content | Edit ordered triggers and dialogue with character selection. Add skills, growths, caps, supports and terrain costs in versioned increments. | Preview start and outcome sequences with keyboard and mouse. Preserve Unicode through save and reopen. Report missing engine glyphs or unsupported fields before export. |
| Assets and preview | Import original artwork, audio and models into a managed workspace. Use the existing Aurora scene stream for native preview. Build and launch from a snapshot. | Check provenance, dimensions, encoding, conversion and asset hashes. Keep edits during a session out of that session. Return focus and show errors at the originating field. |

At each increment test keyboard-only operation, focus after dialogs, text composition,
high DPI and a small window. Keep UI state in the editor profile. Core commands and
serializers run without graphics in CI.

#### Native map editor

**Starting point.** [Across the ford](../../sdk/campaigns/river-post/chapters/crossing.json)
describes a 5 × 3 area at (15, 17) on `bmap0101`. Its three `ford` cells project to
(17, 17) through (17, 19). Reading the Rev 0 main panels with
[mapdata.py](../../tools/formats/mapdata.py) found paving on all 15 cells.
[radiant.cpp](../../port/editor/radiant.cpp) translates positions and goals.
[compile.cpp](../../port/editor/compile.cpp) emits the event script and deployments.
The host still loads the original 32 × 30 scene. Painting in **Layout** currently
leaves both the visible ground and the rules of movement unchanged.

Keep the source portable. Extend the [campaign contract](../formats/campaign.md)
with versioned map data, stable asset references and separate fields for the
surface, corner heights, tactical terrain and scenery. Preserve v1 projects with
their existing scene binding. Keep asset resolution and binary generation in the
RD adapter. The editor owns the tools and undo history. The native host owns
rendering, movement, AI and combat.

##### M4.2a Native map generation

1. **First change** — Round-trip a tiny synthetic archive in a disc-independent
   test. Then read the verified local `zmap/bmap0101/map.cmp`, rebuild its
   LZ10-compressed pack and compare entry names and decoded contents. Preserve
   unknown entries. Check truncated inputs, offsets, alignment and lengths.
   The [pack](../../tools/formats/pack.py), [LZ10](../../tools/formats/lz10.py)
   and [IS binary](../../tools/formats/isbin.py) readers give independent checks.
2. Mount the rebuilt archive under the same path with the existing
   [host VFS buffers](../../port/editor/host.cpp) before the first map read.
   Verify the buffer was used and replay the existing chapter. Change one
   known panel in a test copy and read it back in the running engine to rule
   out fallback to the disc. Report a failed build before launching the scene.
3. Generate a flat 16 × 12 test map from a blank source. Emit the map header,
   panels and indices, descriptors, placements and matching ground geometry.
   Resolve the local material and texture bindings. Check camera bounds,
   lighting and links against the [map format](../formats/maps_events.md).
   Replace the fixed scene dimensions in the adapter for generated maps.
   Keep deployment, cursor, goals and event coordinates in the same frame.

**Pass when** two builds from the same source and disc revision agree. Decode the
result with the format readers, then check the dimensions, corner heights,
terrain, unit spawn and cursor at the four edges in `fe10_host`. A rebuilt copy
of the retail scene proves the loader path only. The flat map must render and
be playable. Keep disc files, generated buffers and captures out of Git.

##### M4.2b Terrain and elevation

Add surface and terrain brushes, corner heights, cliffs, banks, water and a ford
to Campaign Studio. Let designers inspect the visible mesh and the tactical
layers independently. Rebuild affected faces, edges and main/base panels in
one undoable edit. Flag unsupported terrain mappings, broken seams, unreachable
goals and invalid spawns before play.

**Pass when** the designer can move the ford, undo the stroke, save and reopen.
With the same ground unit, confirm that deep water blocks the chosen route
and that both movement range and enemy pathfinding follow the relocated crossing.

*Findings from `fe10.map` 1.1 (2026-12-17, Rev 0, prologue; [SCRIPTING.md](SCRIPTING.md#fe10map)).*
The game rebuilds its tactical terrain layer (`Map + 0x100D`) in `sceneryRefreshTerrainAfterChange`: main panels,
then the roof panels of closed roof objects, then each type 0x11 entry of the map object list
(`SetTerrData`), then the derived stop and wall flags. So the runtime grid equals the
`mapdata.py` roof layer, not the main layer (28 house tiles differ in `bmap0101`), and a
terrain-only change can live in the object list without touching `map.bin`: a blocked tile left
a unit's range and the blue range on screen. The range flood fill (`mapMoveCostRelax`) reads terrain
only through that layer and the per-unit cost table; terrain 167 ("no entry") also stops the map cursor. Changing
heights, panels or the visible mesh is not covered by this path.

##### M4.2c 3D scenery

Index the 43 local `zmap/bmap*` packs for the verified revision. Start with
one house, fence and barrel. Use [the source pack and material bindings](../formats/maps_events.md#211-what-can-be-reused-when-building-a-map-rfee01-rev0-spot-checks)
to resolve each model. Check texture identity before sharing assets across maps.
Provide searchable thumbnails, isolated inspection, placement, rotation, move
and delete. Show footprints and height. Validate overlaps and update terrain,
obstruction and roof panels where required.

**Pass when** moving an obstacle opens its old route and blocks its new footprint
in RD. Undo and reload restore both visuals and movement. Test a shared house
from two packs with different texture indices. Report unsupported model features.

##### M4.2d Native playtest

Rebuild Across the ford by hand on a blank map. Keep The Beacon as a transition
check. Extend [the engine test](../../port/editor/engine_tests.cpp) to cover
the new route, enemy phase, battle, victory and defeat. Return to editing,
change the crossing and relaunch from a fresh snapshot. Retain the current
borrowed-scene test as a regression case.

**Pass when** the same saved project completes this loop on Windows x64 and
macOS ARM64. Record the platform, disc revision, visible scene and gameplay
checks separately. Verify a normal game boot still reads the original map and
the player's saves remain untouched. Use the [build and test commands](EDITOR.md#verification)
and record any missing checks here before starting a title-specific importer.

##### M4.2e Editing in the 3D view

Decided by the user on 2026-12-21: the map is edited where it is seen, in the engine's own
3D view. The tools of the **Layout** bar (select, paint, place, goal, height, scenery) become
modes of the pointer in **Scene**, as move, rotate and scale are in a game engine. Units,
scenery and ground show their real models; the round icons are only kept on the grid, which
stays as a secondary view of the tactical layer. The engine renders; the editor draws only
overlays (selection, footprints, brush, gizmos) over the frame it receives.

Order of work, each step with its own check:

1. **Spike: update without a restart.** Rebuild `map.cmp` (and the placements) in memory and
   make the running host reload the map scene in place. Yes or no, with the cost of a reload.
   If no, measure a restart from a warm process and decide with the user before going on.
   **Answered yes (2026-12-21, macOS ARM64, Rev 0):** about 50 ms in the host, about 0.2 s seen by
   the editor, against 2.1 s for a restart to its first picture. The host frees and loads the map
   as the game does around a battle scene, then moves the units. Evidence in the
   [verification record](#reload-without-a-restart-m42e-step-1-macos-arm64-rfee01-rev-0-2026-12-21).
   The map slot, the units and the event script stay those of the first snapshot.
2. **Edit mode in `fe10_host`.** Load the chapter's map with its units and scenery standing
   still: no event script, no turn, no menu. Units use their map models in their idle pose.
   **Done in the host (2026-12-21, macOS ARM64, Rev 0):** `Session::edit` starts a session whose
   opening never ends, so the game stays in event state. A reload moves units directly, at
   any moment. [Evidence](#edit-mode-m42e-step-2-macos-arm64-rfee01-rev-0-2026-12-21).
   Campaign Studio's Scene view uses it since the same day, with a reload on each map edit.
   Units can be added, removed and changed by a reload. [Evidence](#live-add-of-units-macos-arm64-rfee01-rev-0-2026-12-21).
3. **Free camera and matrices.** Orbit, pan and zoom driven by the editor through the channel.
   The host sends its view and projection matrices with each frame.
   **Done (2026-12-21, macOS ARM64, Rev 0):** the Scene view turns with a right drag, moves with a
   middle drag and zooms with the wheel. [Evidence](#free-camera-and-matrices-m42e-step-3-macos-arm64-rfee01-rev-0-2026-12-21).
4. **Picking.** The editor turns the pointer into a tile and a height from those matrices and
   the map's corner heights. Check the four corners and a cliff against `mapdata.py`.
   **Done (2026-12-21, macOS ARM64, Rev 0):** each frame carries the ground's corner heights, and
   `rd::pick` finds the tile and the point under the pointer. The Scene view outlines that tile.
   [Evidence](#picking-m42e-step-4-macos-arm64-rfee01-rev-0-2026-12-21).
5. **Pointer tools.** Select, paint, place, goal, height and scenery act on the picked tile,
   with the same commands and undo history as the grid. Overlays: hovered tile, selection,
   footprint, brush, rotation handle.
   **Done in Campaign Studio (2026-12-21, macOS ARM64):** checked by the UI test on a fake game;
   not yet tried by hand on the real picture. [Evidence](#pointer-tools-m42e-step-5-macos-arm64-2026-12-21).
6. **Grid as secondary view.** Both views edit the same document; an edit in one shows in the
   other at once.
   **Done (2026-12-22, macOS ARM64, Rev 0):** the grid can stand under the picture of the Scene view;
   **Layout** keeps the full-size grid. [Evidence](#grid-under-the-scene-m42e-step-6-macos-arm64-rfee01-rev-0-2026-12-22).

**Pass when** a designer moves the ford, a unit and a house in the 3D view with the mouse
only, undoes one step, saves, reopens and plays the changed route, and the grid shows the same
state. Record the platform, disc revision and reload time.

### 5. M4.3 choose a donor and validate the first slice

The [candidate comparison](EDITOR_POC_COMPARISON.md) recommends FE7 US in Lyn Hard Mode,
and the user chose it on 2026-12-22. The first rules are in [GBA_RULES.md](GBA_RULES.md). For each
already decompiled candidate, record the repository
and exact revision, build reproducibility, documented data layouts and coverage of the
opening two maps. Review the licence before reusing code. A readable decompilation alone
does not grant permission to copy code, dialogue, art or other content.

Rank candidates by the number of unverified engine changes required for the first two
chapters. Break ties in favour of reproducible source behavior and small, independently
testable maps. Fill out the following evidence for each candidate before committing to one.

| Question | Required evidence |
|---|---|
| Can the data be read locally? | User-supplied input revision, record counts, stable IDs, layout documentation and a reproducible extraction check. |
| How much maps directly? | Map sizes, terrain mapping, placement groups, AI, objectives, dialogue and event ordering. Classify each as direct, transformed, hand-authored or blocked. |
| Which rules differ? | A trace of movement, combat, progression and turn order. Identify the service or missing capability for each difference. |
| Can progress survive a reload? | A reference checkpoint at the chapter boundary and one mid-map, including inventory, flags and RNG assumptions. |
| Can someone else reproduce it? | Source-only tooling, explicit provenance, local inputs and a discrepancy report. No original game content in this repository. |

An importer writes a **new** project and a report of lossy or unsupported fields. Preserve
manual edits on reimport by comparing the previous import with the current project.
A successful import is still an authoring result. The roadmap exit requires a selected,
packaged, playable non-FE10 slice with saves on both targets.

## Verification record

### Rules of a project with F5, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Step 6 of [PHASE4_NEXT.md](PHASE4_NEXT.md). **F5** runs the Luau modules of a format 2 project; before, only a package did.

- **In the game:** `--rules` plays the same fight from Campaign Studio with [gba.luau](GBA_RULES.md) and without: 12 and 21 HP left. A syntax error and an error at the first turn end the test, and the editor shows `main.luau:1:` with the message.
- **How:** `stage()` keeps the modules only for a chapter that is played. `session.cpp` writes them as the only mod of the private mods folder, with the manifest a campaign gets (`rules_manifest`). `host.cpp` stops the test when
  `fe10_scripts_failure()` names a reason, and refuses a build without the script runtime.
- **Unchanged:** opening a project and its Scene run no code of it. Format 1 projects play without their modules.
- **Not tested:** by hand, Windows, Rev 1, rules that use `fe10.save`, a module that is changed while the game plays (the next **F5** takes it).


### Bonuses of terrain, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Step 6 of [PHASE4_NEXT.md](PHASE4_NEXT.md), first engine gap of [GBA_RULES.md](GBA_RULES.md#gaps-of-the-engine): `avoid`, `def`, `res` and `heal` on a terrain ([format](../formats/campaign.md#terrain)).

- **In the game:** `script_checks/terrain` plays the same fight four times. A fort (avoid 25, defense 2, heal 20) and a wood (avoid 20, defense 1, resistance 3) count in the forecast and in the damage,
  the wood's resistance against magic, nothing for a defender that flies. Nell gets 6 of 30 HP back at the start of turn 2. Without the fields the presets give their own numbers. The terrain window shows "Fort" and 25, 2, 0.
- **With F5:** `--rules` plays a fight on a road with 4 defense and 10 % healing: 28 HP left instead of 21 for the sentry, 29 for Nell. A change of a bonus while the game plays needs a new **F5**; the test checks that the reload refuses it.
- **How:** the game has 199 terrains and no room for more, so each such terrain takes a record that the disc does not use ([fe10data.md](../formats/fe10data.md#terraindata-0x14f20-199-records--0x10)). The Scene is staged without the fields.
- **Independent check:** `verify.py` reads `TerrainData` and `BattleTerrIndex` with the Python reader: the taken records are the preset with the project's numbers, all others are unchanged.
- **In the editor:** **Database → Terrain → Bonuses**, with the preset's numbers in grey and **As the copy**. The UI test types them, restores and undoes.
- **Without the fields** four campaigns build the same bytes as before.
- **Not tested:** by hand, Windows, Rev 1 (that its files leave the same records unused was not searched), healing of a flier, a Battle Save on such a tile, whether the enemy's choices change with the bonuses.

### Music of chapters, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Step 5, item 5 of [PHASE4_NEXT.md](PHASE4_NEXT.md), last part: `music` on a chapter names a piece of the disc or a WAV in `art/` of the project
([format](../formats/campaign.md#music)). `script_checks/music` packages a campaign of four chapters and plays it to the fourth map.

- **In the game, from its trace and its own recording:** a WAV with an intro and a loop, a piece of the disc, a WAV without a loop, and the theme of the slot for a chapter without `music`.
  The files are made-up tones: the loop is one unbroken tone for 49 s, 55 passes over its end, and the file without a loop starts again more than 30 times.
- **In the editor:** **Goal → Theme of the map** (85 titles of the disc) and **Use a WAV file...**. The UI test does both, with undo. **F5** plays an own file, a piece of the disc and the default (`--goals`; the labels were read once from
  the trace with a temporary change of `session.cpp`, the test itself only sees that the chapter starts and ends).
- **How:** [sound.md](../formats/sound.md#own-music-of-a-campaign). `music.cpp` writes a stream of PCM without loss, byte for byte what `tools/formats/brstm.py --pcm16` writes for the file of the check.
- **Independent check:** `verify.py` reads the tables and the streams with the Python readers: only the themes and the volume of the labels in use change, and every sample is that of the WAV.
- **Fixed in the port:** a PCM stream whose loop starts inside a block gave noise there (`Voice::next` in `snd_engine.cpp`). The disc has no PCM stream, so its own sounds do not change.
- The River Post, a campaign with moments and one with icons build the same files as before, byte for byte. A build with music is clean under AddressSanitizer.
- **Not tested:** listening to it (only measured), a real piece of music, the file dialog by hand, a save and a rewind with own music, Windows, Rev 1, the console.


### Own icons of items, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Step 5, item 5 of [PHASE4_NEXT.md](PHASE4_NEXT.md), second part: `icon` on an item names a PNG in `art/` of the project
([format](../formats/campaign.md#pictures)). `script_checks/icons` packages a campaign with two made-up pictures, one shared by two items, and plays it in 9 s, 46 PASS.

- **Seen in the game:** the own icons in the panel of the map, the status screen and the list of items, and the disc's icon of an item without one. 16:9 picture.
- **In the editor:** **Database → Items → Choose a PNG...**, with the field of the portraits. The UI test does it, with save and reopen. **F5** shows it (`--goals`: a cyan weapon, its pixels counted).
- **How:** the game has one sheet for all icons, and an item holds a number of one byte ([containers.md](../formats/containers.md#windowiconcms-icons)). `icon_cells()` takes the cells that no item of the disc uses, then
  those that no item of the campaign shows. `draw_icons()` puts the pictures there, in the 4:3 and the 16:9 sheet, with the colors that the other cells leave.
- **Independent check:** `verify.py` compares every other cell of both sheets with the disc's, pixel by pixel, and the own ones with their picture.
- The River Post and a campaign with moments build the same files as before, byte for byte. A build with icons is clean under AddressSanitizer.
- **Limits, in the builder only:** 254 pictures build and 259 are refused. With that many the colors are visibly off (up to 63 of 255 a pixel in the mean).
- **Not tested:** a 4:3 picture, the battle forecast, a shop, Windows, Rev 1, the file dialog and the preview by hand, a drawn icon (only made-up test pictures).
- **Known:** an HD texture pack knows the sheet by its content, so it no longer replaces the sheet of a campaign with own icons (from [MODS.md](MODS.md), not tried).

### Ground textures of the disc, macOS ARM64, RFEE01 Rev 0, 2026-12-26

A flat map shows the grounds of the game's own maps in place of the computed pictures of step 1c. Nothing changes in the format.

- **Where they are.** The ground of a battle map is one sheet of 512 x 1024 pixels in `texpack.tpl` (CMPR, three mip levels), made of squares of 256 or 128 pixels that repeat
  without a seam. Water is a texture of 256 x 256 of its own. Nine squares of five maps (`bmap0104`, `0202`, `0203`, `0303`, `0404`) make the eight presets and the margin: `grounds` in `radiant.hpp`.
- **How.** `ground.cpp` copies the blocks of a square from each level, without decoding them. A square covers 4 x 4 tiles, as on the disc's maps. The map is built when the game or the editor
  loads the campaign, so a package still has no data of the disc.
- **Found on the way:** the ground of every flat map was multiplied by its own texture, also the computed ones ([materials.md](../formats/materials.md) 7.1). A white last layer ends that.
- **Light:** that of `bmap0202`, a clear day, in place of that of the first map of the game. Units and scenery on a flat map are brighter too. The fog stays the black one
  of the first map: that of `bmap0202` is pink, and shows when the camera of the Studio goes far away.
- **Without a disc:** `fe10_editor_core` builds sheets whose blocks say where they are, and follows each one to its place. A missing map or another layout is refused and leaves the archive alone.
- **Seen in the game:** four chapters imported from The Blazing Blade, and a map with strips of the terrains. Building a map of 30 x 30 tiles takes about 35 ms.
- **Limits:** water does not move, and the edge between two terrains is a straight line.
- **A texture for each terrain.** The field `look` of both formats ([format](../formats/campaign.md#terrain)) names one of 35 squares of 10 maps: `looks` in `radiant.hpp`.
  A preset is a default look, and a map copies only the textures that it uses. **Patches of snow** is a square of 512 pixels: only its two smaller levels are copied,
  so that it too covers 4 x 4 tiles. The Scene shows a new choice at once: `fe10_editor_engine_tests --army`. All 35 were seen in the running game.
- **Not run:** Windows, Linux and Rev 1.

### Less friction in Campaign Studio, macOS ARM64, RFEE01 Rev 0, 2026-12-26

Four gaps met while building Chapter 3 of The Blazing Blade in the editor. [How they work](EDITOR.md).

- **Files changed elsewhere.** A save refused them already, but the only way on was to reopen or to save a copy. `ProjectFiles::stamp` (dates and sizes) is compared once a
  second, then the bytes. The project is read again only after two equal looks, since a script may still be writing. A reload is one undo step.
  `fe10_editor_core` and `fe10_editor_ui` cover both answers, an added chapter, a deleted file and a half-written one.
- **Weapon of a new unit.** `weapon_for` replaces the Bronze weapon that every placement added to the items. With the disc, each of the 114 classes that start
  with a weapon gets it when the campaign has it, and nothing otherwise: `fe10_editor_engine_tests --units`.
- **Duplicate entry** and **names instead of unit IDs**: the same two tests.
- **In the real application**, on a copy of a campaign: the automatic reload, the question with unsaved changes and **Reload**, a Warrior who gets the Iron Axe of the campaign,
  a Bishop who gets nothing, the list of bosses with four Bandits, a duplicated terrain. **Keep mine** and **Save a copy** were not clicked there.
- **Not run:** Windows, Linux and Rev 1. Nothing that the builder writes has changed, so the checks in the game were not run again.

### Allies to keep alive, talks of a recruit, flags of moments and hidden lines, macOS ARM64, RFEE01 Rev 0, 2026-12-26

What Chapter 4 of The Blazing Blade needs besides the recruit: it is lost when an ally dies, the recruit then talks to that ally, and the end depends on whether he came and still lives. All four are optional and in format 2.

- **Defeat:** `others` takes units of the sides `ally` and `other`. The event is the one of a player unit: the game knows who fell by the character.
- **Talk:** `unit` may be one that joins in another talk of the chapter. The game shows **Talk** for the player's units only, so there is nothing to forbid before.
- **Flags:** `set` on a moment calls `set` of the script after the lines, as a victory does. Restarting a chapter loads the state of its start, flags included ([RESTART.md](RESTART.md)). With F5, a line tied to such a flag asks for it in the game.
- **Hidden lines:** `unless` on a line is the contrary of `if`. So a recruit who died says nothing at the end: his `death` sets the flag that hides his lines.
- **In the game:** `script_checks/goals` has a fifth campaign, lost as an ally dies. In `script_checks/turncoats` a recruit starts a talk, two talks set flags that the victory and the next chapter know, and the flag of a talk
  nobody had stays unset. Lines with `unless`, alone and with `if`, show and hide as they should.
- **A whole chapter with it:** Chapter 4 of The Blazing Blade, in a private campaign, made with the panels of Campaign Studio and without a script. The panels were driven by a program without a window, not by hand in the application.
  Played by the bot: seven turns held to the victory, lost as the ally dies and as the leader dies, the recruit and his talk with the ally, and the three ends (he came, he fell, nobody spoke to him).
  The bot restores hit points, and ends the last two of these early with `gf_complete`; no person has played the chapter or judged how hard it is.
- **Found on the way:** the **Add line** button scrolled out of sight with a long dialogue; now only the lines scroll. A picture that is already in `art/` is no longer copied when it is chosen again.
- **Still missing:** two units cannot arrive on the same tile, not even at different turns; a wave of enemies needs one unit for each arrival; enemies do not break a cracked wall.
- Not run: Windows, Linux, Rev 1, a Battle Save after such a flag, a unit of the side `other`.

### Units that a talk recruits, macOS ARM64, RFEE01 Rev 0, 2026-12-26

What Chapter 4 of The Blazing Blade needs: a [talk](../formats/campaign.md#talks-that-recruit) with `joins` brings an enemy, an ally or another unit into the army. The field is optional.

- **How:** as the disc does for Brad, Jill and Ziharc (`C0104`, `C0308`). After the lines the event sets the flag of the talk and calls `UnitTransferToForceByPID` of `startup.cmb`, which checks that the unit lives, with force 0.
  It also sets the flags of the other talks with the same unit. The disc shares one flag between them. Its music for a recruit (`TalkEvent_Join`) is not used: the map keeps its theme.
- **The checker** treats who joins this way like a visit without a turn: it may never have joined.
- **In the game:** `tools/port/script_checks/turncoats/check.sh`, 11 checks. An enemy, an ally and an enemy who arrives at turn 2 join and keep their items; the first acts in the same turn; a second speaker has no **Talk** left; one dies
  before the talk and one is never talked to, and their places of the next chapter are free; the rout is won as the last enemy joins.
- **In the files:** `verify.py` compares the flags and the call of each talk.
- **In Campaign Studio:** `fe10_editor_core` and `fe10_editor_ui` tick **Joins the army after it**, untick it, change the unit, remove the line and undo. A copied chapter has the unit as a member who must stand there. Not looked at in the real application.
- Not run: Windows, Linux, Rev 1, a Battle Save after the talk, a unit of the side `other`.

### Shops on the map, macOS ARM64, RFEE01 Rev 0, 2026-12-26

A place can be an `armory` or a `vendor`, an item has a `price`, and the campaign has `gold`. [The format](../formats/campaign.md#shops), [in Studio](EDITOR.md).

- **How:** `port/editor/campaign_shop.cpp` gives the event scripts of a campaign four commands: `CampaignShopLoad`, `CampaignShopReady`, `CampaignShopOpen` and `CampaignShopClose`. The game asks the host for them through
  `fe10_campaign_command` in `scriptVmCallNative`, for function words `0xFE11xxxx` only, and the hook is set only while a campaign plays. The stock and the shopkeepers are labels that exist during the visit.
  `BMSetMoney` sets the gold in the first chapter. A shop registers the flag of its place but never sets it, so it stays open.
- **The lists.** Armory: sword, lance, axe, bow with crossbows, knife, tome. Vendor: staff, item with cards, and Bargain, which stays empty. Anything else is not shown, without an error, so the builder refuses it.
  Since 2026-12-27 a vendor sells tomes too: `tabScrollListEntryListIndex` picks the page of an item there, and puts them on the page of the staves while `fe10_campaign_shop` is set, which is only while a campaign's vendor is open.
  Since 2026-12-29 there is a third kind, `secret`: with the value 2, `tabScrollListEntryListIndex` puts everything on the third page, that of the bargains, and `shopStockListBuild` opens the screen on it. `needs` of a shop goes to the host by chapter and tile; `fe10_may_visit`, in the test of the menu entry (`menuIsActiveVisit`), looks for the item in the seven slots of the unit. `secret/check.sh` plays both, and a thief who steals the item.
- **In the game:** `tools/port/script_checks/shops/check.sh`, 10 checks: the gold at the start, prices, the visitor and somebody else who get an item, a visitor with a full pack, too little gold, a vendor, the refusals, and a Battle Save
  of turn 2 resumed with the shop open and the gold that was left. The pictures were looked at: both screens, the map after them.
- **In the files:** `verify.py` compares the gold, the price of each item and what each shop sells.
- **In Campaign Studio:** `fe10_editor_core` and `fe10_editor_ui`: adding and removing, the stock, renamed items, the price, the gold, undo. The panels were drawn to a picture with the disc's items and looked at, not in the real application.
- Campaigns without a shop, gold or price build the same files as before, byte for byte, so `builder_version` stays.
- **Not run:** Windows, Linux, Rev 1, hard and maniac modes, a rewind after a purchase, the gold in the next chapter, and more items than a list shows at once.

### Research: a shop on the map, macOS ARM64, RFEE01 Rev 0, 2026-12-26

Chapter 4 of The Blazing Blade does not need it: its event list in the ROM has no shop. Chapter 3 has an armory, Chapter 5 too, and 23 of the lists have at least one.
**Chapter 4 needs something else first:** an enemy who changes side when the leader talks to him. That is [built](#units-that-a-talk-recruits-macos-arm64-rfee01-rev-0-2026-12-26) since.

Question: can a unit walk into an armory or a vendor, as in the GBA games, with the game's own shop screen? **Yes.** A throwaway prototype opened both shops from a visit, bought a sword and went back to the map.

**What the game has.** No map of the disc has a shop. The base and the preparations open them (`procBaseWeaponShopSpawn` weapons, `procBaseItemShopSpawn` items). The preparations do so over the loaded map. Both functions take a parent process and the label of a
stock list, any label. No function of the event scripts opens a shop, so the host has to add one.

**What it needs**, in this order (as `basesShopTablesLoad`, `shopItemListLoad` and `prepProcDtor` do for the preparations):

1. Preload the interface pictures (`basesRectFileNameByLanguage`) and `shop/shopitem_{n,h,m}.bin`, wait until both are there, then register them with `residentFileLoadLinkedFlags`. Without this the game crashes: the labels are unknown.
2. A shopkeeper for the chapter: `SHOP_PERSON_<CID>`, 4 bytes, weapons first and items second. It is 0 in the first chapters of the disc, and 0 crashes. 1 is Muston, 2 is Aimee. There is one pair for each chapter, not for each shop.
3. Open the shop as a child of the event process (`eventParentGet`). The script must yield once (`WaitF`): it then stands still until the player leaves.
4. Release both files. The shop leaves a black screen: `FadeIn` brings the map back. `Fade(3, 300)` does not.

**Seen in the game** (hidden window, bot, pictures): both screens over the map, items of the disc and of the project with their prices, 5000 G to 4500 G, the sword in the bag of the unit that was chosen, the map again, and the next unit moving.

**What a campaign lacks:**

- **Gold.** A campaign starts with 0 G. `gameDataMoneySet` sets it, and saves have it already.
- **Prices.** The game counts a price for each use. A copy keeps that of its `base`: 2 uses of a Herb at 60 cost 120.

**What differs from the GBA games:** the shop lists the whole army as buyers, not only the visitor. No way to sell was seen in it.

It is [built](#shops-on-the-map-macos-arm64-rfee01-rev-0-2026-12-26) since.

### Mouth and eyes in Campaign Studio, macOS ARM64, RFEE01 Rev 0, 2026-12-26

The [`mouth` and `eyes`](../formats/campaign.md#pictures) of a character had to be written in `database.json`, with coordinates measured by hand. [How it works](EDITOR.md).

- **The place.** `place_of` looks for the frame that is most like a part of the portrait. The 16 characters with both in an existing campaign were made by a script that knows the places: it finds all 32 of them, in 1 to 2 ms each.
  The worst case, a flat picture of 2048 x 2048, takes half a second.
- **The rhythm** is read in the decompilation. Mouth (`portraitMouthUpdate`): open, half open, closed, half open, each for 1 to 8 frames. Eyes: a blink every 60 to 571 frames (`faceEyeCtrlRestWait`), and a lid that moves by one step of five in each frame
  (`portraitEyeStep`). The pauses of the mouth between sentences are our own: in the game the text makes them. The preview has not been compared with the game side by side.
- **The builder** and the editor cut the sheets with the same `cut`, so both refuse the same ones.
- **Checked:** `fe10_editor_picture` (cut, place, pose, rhythm) and `fe10_editor_ui` (choosing, the place, drags, undo, wrong sheets, a larger portrait).
- **In the real application**, on a copy of a campaign: a portrait that speaks, blinks and smiles, a drag, undo, and a mouth removed and chosen again in the file dialog, which came back to its place.
- **Not run:** Windows, Linux, Rev 1.

### Writing dialogue in Campaign Studio, macOS ARM64, RFEE01 Rev 0, 2026-12-26

A chapter of The Blazing Blade has 38 to 85 lines, and each took a click on **Add line**, a trigger, a speaker and a side, in a field that did not wrap. [How it works](EDITOR.md).

- **The field.** The ImGui of Aurora (1.91.9b) cannot wrap a text that is edited, so `port/editor/prose.cpp` is a field of our own: wrap, selection, words, clipboard, undo and accents. The wrap is only drawn; a line break in the project is one
  that the author typed. The text of a visit uses it too.
- **The next line.** `reply` takes the moment and the flag of the line before, and of the last two speakers the other one. In the four chapters that exist this gives the right speaker for 82 of 183 lines, against 43 for the
  speaker of the line before; most of the others are somebody who has not spoken yet or a third person. **Tab** (`voices`, `recast`) does those.
- **Checked:** `fe10_editor_core` (who answers, from which place, in a scene, on the map and in front of an illustration) and `fe10_editor_ui` (the keys, a drag, empty lines, undo).
- **In the real application**, on a copy of a campaign: a long text with accents, four lines with **Enter** and **Tab**, an empty line that goes away, a double click and a drag.
- **Not run:** Windows, Linux, Rev 1, an input method with a window of its own (Japanese, for instance). The builder has not changed.

### Units that a visit recruits, macOS ARM64, RFEE01 Rev 0, 2026-12-26

What Chapter 3 of The Blazing Blade needed: a [visit](../formats/campaign.md#recruits) has a `unit` that joins with it, and [`moments`](../formats/campaign.md#moments) have the kind `arrival`. Both are optional.
In that game the visit and a turn event share one flag: the archer comes with the visit, or by himself at turn 3. Here the unit has a `turn` for that; without one the visit can be missed for good.

- **How:** each such unit has a group of its own (`_mikata_v0` for the first place). The visit calls `DisposRank` with it. The turn event asks for the flag of the place first, sets it and calls the same group.
- **In the game:** `tools/port/script_checks/recruits/check.sh`, 8 checks in the game. A unit comes with the visit beside its taken tile; one that came and walked away stays where it is at its turn; one comes by itself, and the
  visit is over then; one joins at the victory; two never join, and their `forced` places of the next chapter are free. Each says its lines once.
- **In the files:** `verify.py` compares the groups, the two events, their order and the lines of each arrival.
- **In Campaign Studio:** `fe10_editor_ui` chooses whom a visit **Brings**, then the trigger **A unit arrives**, and removes the unit: the visit stays and brings nobody. Not looked at in the real application.
- Not run: Windows, Rev 1, a Battle Save between the visit and the turn, a Seize by such a unit.

**Found on the way:** the labels of the goals held the ID of the chapter, and the game keeps 11 letters of a label (`chapterWinTermSet`, `chapterLoseTermSet`). A longer ID showed `MW_mercenari` in place of the goal. They now hold the number of the chapter.

### Cracked walls, items to win and personal weapons, macOS ARM64, RFEE01 Rev 0, 2026-12-25

What Chapter 2 of The Blazing Blade needed ([record](GBA_RULES.md#chapter-2)): [`places`](../formats/campaign.md#places) with the kind `wall`, `drop` of a unit, `item` of a victory, `only` and `effective` of an item.
All are optional. Since 2026-12-28 an item also has `reaver`, which turns the [weapon triangle](../formats/campaign.md#reaver) around: the builder gives the copy the attribute `revatr`, and Campaign Studio has a box for it, only for a weapon that the triangle counts.
And `effect`: a weapon that [drains, pierces or halves](../formats/campaign.md#effects). The builder gives a copy that drains the attribute `resire`; the host does the two others through `fe10_weapon_effects`, called at the end of `battleStatsPrepare`, after the scripts. Campaign Studio has the list **Beside the damage**.
Since 2026-12-29 the list has `backfires` too, and an item has [`magic`](../formats/campaign.md#magic), with the box **Strikes as magic**. The host does both. For a strike that backfires, `fe10_weapon_strike` in `battleBlowResolve` moves the damage to +0x488 of the user and sets +0x486 to 1:
the game's own answer to a strike (`battleCounterBlowResolve`, the skill Counter) then takes the HP and shows it, on the map and in animated battles. `weapons/check.sh` plays them.
Since the same day two staves of the GBA games: `enrages` and `warps`, in the list **What it does** of a copy of Sleep or Rescue. The disc still has the handlers `IID_BERSERK_UFX` and `IID_WARP_UFX` without an item. That of Warp is whole (`procWarpSeqPlaceUnit`), and the host only gives it a least distance of 5 (`warpRangeShowForTarget`).
That of Berserk only ended the other statuses (`itemUseBerserkStaff`): it now sets the turns of Shock and a mark (`fe10_enrage` in `fn_8010889C.cpp`). The game already has a pass of the computer over the player's units after End; `aiTeamIsAutomatic` lets an enraged unit in. `fe10_ai_unit`, called by `procCpSetupOrderRun` for each unit, gives it the orders of an attacker and sets `fe10_everyone_hostile` until it has chosen (`aiPerformStartIfEnabled`).
The host compiles `equiv/fn_8015F680.cpp`, not the file of the same name beside it: `selection.tsv` in the build folder says which. `fury/check.sh` plays both staves.
Since the same day `places` have the kind [`ballista`](../formats/campaign.md#ballistae). Campaign Studio has **Add a ballista** for a tile of a flat map, and brings the disc's Ballista when the project has none. `ballistae/check.sh` plays them, and `verify.py` compares the weapon, the model, the terrain and the orders.
Since the same day a project can have its own lines of [promotion](../formats/campaign.md#promotion): `promotes` and `gains` of a class, `classes` of an item, `"promotion": "items"` in `campaign.json`.
The builder writes the next class (+0x14) and the gains (last 8 bytes) of the class records. The host answers for the two tests of the game's items, `unitCanUsePromoteItemBasic` and `unitCanUsePromoteItemForItem`, through `fe10_promotes`, and `fe10_promotion_by_item` ends the EXP past level 20 in `unitExpUntilLevelCap`.
A chapter tried alone brings the next classes of its units. Campaign Studio has **Promotes to** and **Gained on promotion to it** for a class, a box for each class that an item promotes, and **Promotion only by an item** in the campaign settings.

- **In the game:** `tools/port/script_checks/walls/check.sh`, 11 checks in the game and 52 lines in all. Three walls close three lanes: nobody crosses, a wall of 1 HP falls at the first blow, one of 100 stays. After a Battle Save
  and a resume the walls are as they were, and the second blow takes the other one down, so its HP were kept. A weapon of another character gives no **Break Wall**, one's own does. The defeated enemy leaves its item, and the victory gives its own.
- **In the files:** `verify.py` compares the HP, event, model, turn and terrain of each wall, the mark of the dropped item, who gets the item of the victory, and the letter and the kinds of a weapon.
- **In Campaign Studio:** `fe10_editor_ui` adds and removes a wall. It also clicks the item dropped, the item of the victory, the owner and the kinds. They were looked at in the real application, with a campaign that uses them.
- **The rest:** the 21 campaign checks of `script_checks` pass, and the 11 projects without the new fields that were compared build the same files as before. Editor tests 7 of 7, format tests 5 of 5.
- Not run: Windows, Rev 1, a try by hand, an enemy next to a wall, a bow over one, a full pack at the victory.

### Ways on (2026-12-28)

- A chapter can lead elsewhere than to the next one of the list: `next`, a list of ways with conditions and a question ([format](../formats/campaign.md#ways-on)).
- **How:** no hook. The script of the victory tests flags, `BMGetTurn` and `CampaignLevels` (a command of `campaign_shop.cpp`, for sums of levels), asks with
  `Dialog2Items`, then calls `BMSetChapter`. The checker follows every way with the army that can be there.
- **In the game:** `tools/port/script_checks/ways/check.sh`, twelve chapters whose wrong ways lead to traps.
- **In the files:** `verify.py` compares the conditions, the order, the questions and the chapter each way leads to.
- **Arrivals too** (2026-12-29): a unit has `flags`, a count with `most` or `least`, beside `if` and `unless`, and a player unit that joins can have all three. `conditions()` in `build.cpp` gives each different condition of a chapter a group of its own; the script adds up the flags and compares, at the turn and again at the victory for who joins.
  A door has `set`. The checker takes such a member for one who may never have joined. Campaign Studio has **Flags counted** under the turn of arrival and **Flags set as it opens** for a door. `tallies/check.sh` plays two games, `verify.py` reads the comparison back from the script.
- **In Campaign Studio:** the section "What comes next" of a chapter, and "Flags set by the visit" of a visit. `fe10_editor_ui` clicks them; the panels were not looked at in the real application.
- Not run: Windows, Rev 1, a try by hand, a promotion among the levels gained.

### Several routes in one campaign (2026-12-28)

- 78 chapters in place of 54, a way to the ending from any chapter, and members who leave the army for good ([ways](../formats/campaign.md#ways-on), [departures](../formats/campaign.md#departures)).
- **How:** 24 records at the end of ChapterData with the numbers 56 to 79 ([why these](../formats/fe10data.md#chapterdata-0x24278-60-records--0xb4-fixed)), rows for them in the music table, and
  `UnitTransferToForceByPID` with force 7 in the script of the victory. No hook.
- **In the game:** `script_checks/routes/check.sh` for the routes and departures, `script_checks/campaign/check.sh NEW_FOLDER all` for 50 of 78 chapters in one session. macOS ARM64, Rev 0.
- **In the files:** a campaign without the new fields and with 54 chapters at most gives the same bytes as before, except the numbers in the titles after a way that skips chapters.
- **In Campaign Studio:** "The ending" among the places a way leads to, and "Who leaves the army". The panels were not looked at in the real application.
- Not run: Windows, Rev 1.

### Dead trees that fall (2026-12-28)

- A place `tree` closes its tile as a wall does, falls to attacks and leaves another terrain on the tile beside it, such as a bridge over a river ([format](../formats/campaign.md), [how the game does it](../formats/maps_events.md)).
- **In the game:** `tools/port/script_checks/trees/check.sh`, 62 lines: a tree in each of the four directions, an enemy and two units on the trunks, the HP, trunks and terrains after a Battle Save. macOS ARM64, Rev 0.
- **In Campaign Studio:** Add a dead tree, Turn, HP and Leaves. `fe10_editor_ui` clicks the first two; the panel was not looked at in the real application.
- Not run: Windows, Rev 1, a flier over a standing tree, a map with heights.

### Black screens and illustrations, macOS ARM64, RFEE01 Rev 0, 2026-12-25

A scene can play in front of black, or over a picture that shows whole on the screen ([format](../formats/campaign.md#black-screens-and-illustrations)).
`script_checks/frames` plays one campaign in 4:3 and 16:9 at once, in under half a minute: every line passes.

- **Seen in the game**, in both formats: a text without a name, a voice called `??` and a portrait in front of black; a picture of the project of 4:3, a wide one and a tall one, with all sides on the screen; three of the disc, larger than the screen;
  a picture without a text; before the map, at its start, at the victory and after it.
- **By hand-written bots**, looked at in 16:9 pictures: the same at a turn, in an area, in a talk, before a fight, at a death and at the defeat, and the map comes back; the scenes skipped with PLUS in the `intro` and at the victory.
- **How:** the commands and windows of the disc's own scripts ([containers.md](../formats/containers.md#s-directory-and-srectbin-conversation-backgrounds-and-cgs), [text.md](../formats/text.md)), no hook and no change in the game code.
- **Found by failing:** the builder could not write a negative number in a script, and said "too much dialogue". It now does as the disc: the number, then `neg`.
- **`verify.py`** reads the windows, the pictures, their places and their sizes again without the builder's code.
- **In Campaign Studio:** **Dialogue** has **Black screen** and **Illustration**. `fe10_editor_ui` clicks them. **F5** plays an illustration after the victory (`FE10_GOAL=scene fe10_editor_engine_tests --goals`). Not looked at in the real application.
- **The rest:** the 22 other campaign checks of `script_checks` pass; 51 projects without the new fields build the same files as before; graphics tests 15 of 15, format tests 35 of 35, editor tests with ASan and UBSan 6 of 6.
- **Known:** with nine games at once on one computer, some pictures of a trial stayed black, also before any such scene. Two at a time, the same campaigns show everything. The cause was not looked for.
- Not run: Windows, Rev 1, a comparison with Dolphin, a Battle Save after such a scene.

### The world map, macOS ARM64, RFEE01 Rev 0, 2026-12-25

A line of the `intro` or the `outro` can open a world map, with a camera, lights, routes and portraits ([format](../formats/campaign.md#the-world-map), [what the game does](../formats/maps_events.md#5-the-world-map)).
`script_checks/worlds` plays one campaign in 4:3 and 16:9 at once, in under a minute: every line passes.

- **Seen in the game:** two maps of the project and that of the disc; camera, lights, routes and portraits at their places in both formats; a map before and after a background, in the `intro` and the `outro`; a text of two pages.
  By hand-written bots, looked at in pictures: 20 lights, 5 portraits and 8 routes at once; the scene skipped with PLUS in the `intro` and in the `outro`, and the chapter goes on.
- **How:** the game knows its maps by name and has four pictures. The builder replaces two of them and writes the scripts as the disc's are. Three bits that no script of the disc uses tell the port to count places
  in pixels of the picture, or of the screen for portraits: on 16:9 the disc's own scripts leave the camera beside its place. `ppcheck`: identical.
- **A fault of the port, corrected:** the lines of the routes did not show, only the arrow heads, on the maps of the disc as well ([P4_GFX.md](P4_GFX.md)). The scenes of *Radiant Dawn* itself were not played again, nor compared with Dolphin.
- **`verify.py`** reads the scripts, the texts, the routes and the pictures again without the builder's code.
- **In Campaign Studio:** the map of a line, camera, lights and routes with their numbers. `fe10_editor_ui` clicks them. Not looked at in the real application, and nothing is placed by a click on the picture.
- **The rest:** the 21 other campaign checks of `script_checks` pass; 47 projects without the new fields, the FE7 chapters among them, build the same files as before; graphics tests 15 of 15, format tests 5 of 5, both also with ASan and UBSan but for the interface.
- Not done: small figures that walk on the map. Not run: Windows, Rev 1.

### Scenes of fights, macOS ARM64, RFEE01 Rev 0, 2026-12-25

A fight takes the 3D scene of the terrain where the attacked unit stands, and a terrain can name another one with `fight` ([format](../formats/campaign.md#terrain)).
`script_checks/fights` plays 17 packages, six at a time, in under a minute: 17 PASS.

- **Before:** the scenes came from the disc chapter whose place a chapter takes. A first chapter on a plain fought in a town, a third one indoors.
- **Seen in the game:** the fourteen scenes, each read from the disc by the game and looked at in pictures; the scenes of the presets `bushes`, `shallows` and `paved`. The prologue of the FE7 campaign, in a copy: Lyn is attacked in a wood.
- **How:** the builder writes the game's two tables again ([fe10data.md](../formats/fe10data.md#battleterrindex--battleterrname)), no hook. `verify.py` reads them with `fe10data.py`.
- **Choice of the scenes:** 30 were compared in pictures. Those of the disc for general use, which no map names, give the plain, the wood and the mountain.
- **Not a fault of a scene:** the ground or the fighters can be missing in the first seconds of a scene seen for the first time, in fast mode with several games at once. The same scenes were whole when four games ran instead of six, and again with the same cache.
- **Found by failing:** the tile behind an opened door or a fallen wall lost the bonuses and costs of its terrain. It keeps them now; `verify.py` sees it, in `script_checks/fights`.
- **In the editor:** **Database → Terrain → Scene of a fight**, clicked by `fe10_editor_ui`. Not looked at.
- Not run: Windows, Rev 1, two fliers over each scene, shots over water, a bridge made of scenery.

### Last words, macOS ARM64, RFEE01 Rev 0, 2026-12-25

A [moment](../formats/campaign.md#moments) of the kind `death`: lines as a unit falls. The builder writes a `unit_defeat` event before the one that ends the chapter, as [the disc](../formats/maps_events.md#42-trigger-kinds) does.

- **In the game:** two more campaigns in `script_checks/moments`, 259 PASS with the others. A hurt enemy says nothing; one who dies speaks and is answered, then leaves its item; a boss speaks before the lines of the victory; the leader, killed in the enemy's
  phase, before those of the defeat.
- **In Campaign Studio:** **During the chapter → A unit falls**, clicked by `fe10_editor_ui` and looked at.
- **Found by looking:** the Scene of a campaign whose characters have a `mouth` or `eyes` did not open ("unknown field mouth"), since the story scenes. The copy for the Scene, in format 1, now keeps only what that format has, and a test builds one with every newer field.
  The Scene and **F5** of the three-chapter campaign were then seen to work.
- Not run: Windows, Rev 1, a death on the turn of a green or yellow unit, by poison, or in a Battle Save.

### Units that walk in a talk, macOS ARM64, RFEE01 Rev 0, 2026-12-25

A line of `events` can have `walk` instead of a text: units go to a tile, together, and the next line waits ([format](../formats/campaign.md#units-that-walk)).
`script_checks/walks` packages two campaigns and plays them five times in half a minute, 152 PASS.

- **Seen in the game** (each tile of each walk in the log, and pictures): one unit around closed ground and past another one; four sides at once; the unit that enters an area; both sides of a talk, who can still act; somebody else before a fight; two
  who leave, and the player's one in the next chapter; after the victory; a line whose flag is not set; the places after a Battle Save and a resume; PLUS before and during a walk; somebody who is carried; somebody behind a closed door.
- **How:** the functions of the disc's own scripts ([maps_events.md](../formats/maps_events.md#45-how-a-script-walks-units)), no hook.
- **Found by failing:** with no way to the tile, the game walked the unit off the map for good. The builder refuses the ways it can know, and `UnitMovePos` of the port (`TARGET_PC`) leaves the unit where it is.
- **In the editor:** **Dialogue → Does → Units walk**, with who, where, **Leaves the map there** and **Another unit**. The Scene and the layout mark where the selected unit is sent. The UI test does it, with undo; one picture of the panel was looked at.
  **F5** plays it: `fe10_editor_engine_tests --goals`, case `talk`.
- **Independent check:** `verify.py` reads the walks again in the scripts: who, where, who leaves, and that the script waits.
- The River Post and the three campaigns of `moments` build the same files as before, byte for byte, so `builder_version` stays. The new bot command `drawn` logs where the units are drawn.
- **Not tested:** Windows, Rev 1, a flying unit, a map with heights, a walk by hand in the editor, the events of the disc after its prologue with the change in `UnitMovePos`.

### Scenes, macOS ARM64, RFEE01 Rev 0, 2026-12-25

Dialogue in front of a picture, before the map (`intro`), after the victory (`outro`) or during a chapter, and portraits whose eyes and mouth move ([format](../formats/campaign.md#scenes)).
`script_checks/scenes` packages a campaign with made-up pictures and plays it in 14 s, 57 PASS.

- **Seen in the game:** two own pictures and one of the disc; the places, who leaves, a voice from outside, the darker ones; closed eyes in a scene and in a balloon; the map after the opening scene; the closing scene after the victory. 16:9 picture.
- **Heard only as a trace** (`FE10_TRACE_BGM`): the music starts, changes with a new background and ends before the map.
- **Found by failing:** the frames of a face stand behind the portrait, which needs holes there ([containers.md](../formats/containers.md#facefacedatabin-portrait-table)). F5 gave up on a chapter with an opening scene
  ("RD could not place the units"), as it waited for units while the lines waited for the player: it now counts from the map on, and shows the scene.
- **In the editor:** **Dialogue** has the opening and closing scene as triggers, **Background**, **Music from here**, places, expression, eyes, and who leaves. The UI test does it. **F5** plays them: `fe10_editor_engine_tests --goals`, case `scene`
  (`FE10_GOAL=scene` for it alone). The `mouth` and `eyes` of a character had no panel until 2026-12-26.
- **Independent check:** `verify.py` reads the scenes again, line by line, with the places, the pictures and the records.
- The River Post and the campaign of `portraits` build the same files as before, byte for byte. Balloons with a portrait changed on purpose: a rest after commas and sentences, and pages that end with a sentence.
- **Not tested:** a 4:3 picture, Windows, Rev 1, the panel by hand, a Battle Save after a scene in the middle of a chapter, skipping a scene with the skip button.

### Own portraits, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Step 5, item 5 of [PHASE4_NEXT.md](PHASE4_NEXT.md), first part: `portrait` on a character names a PNG in `art/` of the project
([format](../formats/campaign.md#pictures)). `script_checks/portraits` packages a campaign with two made-up pictures and plays it in 9 s, 50 PASS.

- **Seen in the game:** both own faces in the balloons, left and right; the small one in the panel of the map; the face in the status screen. 16:9 picture.
- **In the editor:** **Database → Characters → Choose a PNG...**, a preview, and **Use the face of the copy**. The UI test does it, with save and reopen. **F5** shows the picture
  (`--goals`: a talk with a magenta face, its pixels counted).
- **How:** `png.cpp` reads the PNG with a decoder of its own, `portrait.cpp` makes a face file with three images (balloon, large, icon) of 256 colors, and `add_faces()` adds a record to both tables of faces.
  `Built` holds them in memory, as the rest. What the game reads in a record: [containers.md](../formats/containers.md#facefacedatabin-portrait-table).
- **Found by failing:** the game's drawing of faces needs a palette. The first version (RGBA8) stopped the game.
- **Independent check:** `verify.py` reads the records, the face of the person and the pictures again, with the Python readers.
- The River Post and a campaign with moments build the same files as before, byte for byte. A build with a portrait is clean under AddressSanitizer.
- **Not tested:** a 4:3 picture, Windows, Rev 1, the file dialog and the preview by hand, a ZIP with `art/` installed from the launcher, a face that a painter drew (only flat test pictures).

### Moments and portraits, macOS ARM64, RFEE01 Rev 0, 2026-12-22

A format 2 chapter can have `moments`: lines that play at a turn, in an area, in a talk or before a fight. A line can have a `side`, and then shows a portrait
([format](../formats/campaign.md#moments)). `script_checks/moments` plays three campaigns at once in 26 s, 138 PASS.

- **Seen in the game** (texts in the order of the game, and pictures): lines of the opening with portraits; an area, once, and silent when a unit ends its move there again; a talk with an ally, one with an
  enemy, and one between two player units started by the second; the lines of turn 2, with a text of two balloons, a second line in the same balloon, a face that takes the side of another and one that
  changes side; a line whose flag is not set stays silent; a plain window after a conversation; an enemy with words for one unit and others for anybody else, once each; an enemy who attacks in its own phase, with its words first; the victory.
- **Talk** comes first in the menu, and is gone after the talk. The unit may still act.
- **Portraits:** the game has a table of faces by name. The builder adds a record for each character who speaks with one: the picture of the person it copies and the name of the campaign.
  Both tables (4:3 and 16:9) get them. The disc's records do not change.
- **F5:** `fe10_editor_engine_tests --goals` has a fourth chapter, with a talk to an enemy. Its pictures show both faces.
- **Independent check:** `verify.py` reads the conversations again, line by line, with who speaks and on which side, the parameters of each event and both tables of faces.
- Four campaigns without the new fields (The River Post, two of `goals`, `places`) build the same files as before, byte for byte.
- **Not tested:** a Battle Save resumed after a moment, more than three faces in a conversation, an area where several units pass, a 4:3 screen, Windows, Rev 1, and the panel by hand.

### Objectives, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Step 5, item 3 of [PHASE4_NEXT.md](PHASE4_NEXT.md): the victories `boss`, `survive` and `escape`, more units in the `defeat`, and a turn limit ([format](../formats/campaign.md#victory-defeat-and-events)). The events
are those of the disc ([maps_events.md](../formats/maps_events.md#42-trigger-kinds)). What was settled:

- **Somebody on the map.** The first unit of the defeat is there from the start; the others may come later. An escape could empty the map before its unit leaves, so that unit is one of the defeat's, there from the start.
- **Who is safe.** Every unit that the defeat names, so later chapters can count on all of them.
- **Who has left.** A free place that opens later would take them (from the code), so a chapter with an escape cannot have one.
- **The result of F5.** A `unit_defeat` event is no longer always a defeat: the host reads `gf_gameover` when an event ends.

Evidence:

- **In the game:** `tools/port/script_checks/goals/check.sh`, 8 checks in the game and 175 lines in all, 35 seconds, four campaigns at once. A boss falls while his soldier stands; two turns are survived; one unit leaves, then the
  leader, with a third still on the map, and all three are in the next chapter. Lost: another unit dies, one that came at turn 2 dies, a limit of 2 turns runs out. The screen of the conditions shows five defeats.
- **In the files:** `verify.py` compares the texts of the goals and every event that ends a chapter. The River Post and the campaigns of `members/` and `places/` give the same files as with the builder of the commit before, so
  `builder_version` stays.
- **With F5:** `fe10_editor_engine_tests --goals`: a boss, one turn to survive, a limit of one turn. An escape was not played with F5.
- **In Campaign Studio:** `fe10_editor_ui` chooses each victory, ticks another unit and undoes. Not seen on screen, not tried by hand.
- The other `check.sh` of the handoff's list, the campaign and editor suites, and the modes of `fe10_editor_engine_tests` listed there pass. Core and format suites pass with AddressSanitizer.
- Not run: Windows, Rev 1, a unit that leaves while it carries another, a Battle Save in a chapter with a turn limit.

### Player units that arrive, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Sixth and last part of step 5, item 2 of [PHASE4_NEXT.md](PHASE4_NEXT.md): [`turn`](../formats/campaign.md#arrivals) on a player unit that joins, is forced or is a free place. It uses the groups and turn events of
the other sides. What was settled:

- **The army.** Later chapters count on everybody who joins. So the victory brings the groups with a `join` once more behind the dark screen, before everybody leaves the map: who has not come joins, the others only move, and the
  dead stay dead.
- **Who is kept for later.** A free place takes the first member who is not on the map, so it could take somebody who is `forced` at a later turn. The game leaves out units with `SID_HERO`: the script gives it to them at
  the start and takes it back when they come.
- **The defeat.** Its unit must be there from the start, so the player always has somebody on the map. The unit of an objective may come later; for a Seize it gets the skill when it comes.

Evidence:

- **In the game:** `tools/port/script_checks/members/check.sh`, 12 checks in the game and 71 lines in all, 50 seconds. Three chapters: four join at turn 2, one beside its taken tile, and one of them dies; the chapter is won at turn 3
  before two others come at turn 9. In the next one they fill places at turn 3, one of them the place of the dead. A Battle Save made at turn 1 and resumed still brings those of turns 2 and 3, and Seize
  works for a unit forced at turn 2 and for one that joins at turn 2.
- **Found by it:** the record of a free place names the first of the army. When that unit has `SID_HERO`, the game brings it instead of a free member. The builder now writes a name that no campaign has.
- **In the files:** `verify.py` compares the groups of the player, the turn events and who joins at the end. The River Post and the campaign of `arrivals/` give the same files as with the builder of the commit before, so
  `builder_version` stays.
- **With F5:** `fe10_editor_engine_tests --arrive` has a player unit that joins at turn 2.
- **In Campaign Studio:** `fe10_editor_ui` gives a free place a turn and undoes, and cannot give one to the unit of the defeat. Not seen on screen, not tried by hand.
- The other `check.sh` of the handoff's list, the campaign and editor suites, and all 16 modes of `fe10_editor_engine_tests` pass. Core and format suites pass with AddressSanitizer, and the builder then gives the same files.
- **Unexplained:** `build/campaign`'s suite failed once, while four games and two other suites ran. The output was not kept. It then passed 31 times in a row, 25 of them with four games running. Its tests stop a tool after
  10 seconds, so a slow machine is the first suspect, not a finding.
- Not run: Windows, Rev 1, a chapter won before a `forced` unit comes, a late unit when no tile is free.

### Doors, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Fifth part of step 5, item 2 of [PHASE4_NEXT.md](PHASE4_NEXT.md): [`places`](../formats/campaign.md#places) with the kind `door`. The builder writes a location event with command 11 and `DoorOpen`, puts the
disc's gate `gate_day01` on the tile and gives the map a roof layer, [as the disc does](../formats/maps_events.md#42-trigger-kinds). A map without a door has no roof layer, as before.

- **In the game:** `tools/port/script_checks/doors/check.sh`, 15 checks in the game and 48 lines in all. Four doors close four lanes: no unit crosses a closed one, a copied key opens and is spent, a copy of Heather
  opens without one, a chest key and empty hands do not, a door opens once, and a unit then walks through. After a Battle Save and a resume, the two open doors are open, the two others closed, and a unit walks through.
  The closed gate, the open one and the range that goes through it were seen in pictures.
- **In the files:** `verify.py` compares the event, flag, model, turn, closed terrain and open terrain of each door, and that only doors bring a roof layer.
- **In Campaign Studio:** `fe10_editor_ui` adds a door, turns it, removes it and undoes. `fe10_editor_engine_tests --arrive` shows one in the Scene and starts F5 with it. Opening one with F5 was not played.
- The other `check.sh` of the handoff's list, the campaign and editor suites, and all 16 modes of `fe10_editor_engine_tests` pass. Core and format suites and
  the builder pass with AddressSanitizer. The test's limit for a lit picture went from 150 to 100 bright samples: the gate hides much of a map of 5 x 3 tiles.
- **Found by `--arrive`:** the game reads the terrain `外扉` as `扉`, so the host refused the Scene. The builder now writes `扉`.
- Not run: Windows, Rev 1, a try by hand, an enemy with a key, a flier over a closed door, a door on a slope.

### Chests, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Fourth part of step 5, item 2 of [PHASE4_NEXT.md](PHASE4_NEXT.md): [`places`](../formats/campaign.md#places) with the kind `chest`. The builder writes a location event with command 12 and puts the
disc's model `trsr01` on the tile, [as the disc does](../formats/maps_events.md#42-trigger-kinds).

- **Keys of a campaign:** the game compares an item with the two key records of the disc, so a copy opened nothing. `keyItemOpenFlags` now asks the host which record a copy stands for. `ppcheck`: identical.
- **In the game:** `tools/port/script_checks/chests/check.sh`, 8 checks in the game and 41 lines in all: a copied key opens and is spent, a copy of Heather opens without one, a door key and empty hands do not,
  a chest opens once. The closed and open chest were seen in pictures.
- **In the files:** `verify.py` compares the event, flag, item, model and terrain of each chest.
- **In Campaign Studio:** `fe10_editor_ui` adds a chest, chooses its item, drags a unit onto it (refused), removes it and undoes. `fe10_editor_engine_tests --arrive` shows one in the Scene and with F5.
  Opening one with F5 was not played.
- The other `check.sh` of the handoff's list, the campaign and editor suites, and all 16 modes of `fe10_editor_engine_tests` pass. Core and format suites and
  the builder pass with AddressSanitizer.
- Not run: Windows, Rev 1, a Battle Save after a chest, a chest with a full pack, an enemy that could open one.

### Visits, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Third part of step 5, item 2 of [PHASE4_NEXT.md](PHASE4_NEXT.md): [`places`](../formats/campaign.md#places) with the kind `visit` in format 2. The list has a `kind` so that chests and doors can join it.
The builder writes one location event for each, with command 9 and a flag of its own that `Startup` registers, [as the disc does](../formats/maps_events.md#42-trigger-kinds). A project
without the field gives the same files as before, so `builder_version` stays.

- **In the game:** `tools/port/script_checks/places/check.sh`, 6 checks in the game and 35 lines in all, half a minute. Three lanes over two turns: a visit with a speaker and an item, once;
  one with a full pack, where the game asks what to drop; one without speaker or item, left with Wait and taken the turn after. The texts, "You got ..." and the drop window were seen in pictures.
- **In the files:** `verify.py` compares the tile, flag, registration, item and texts of each place.
- **With F5:** `fe10_editor_engine_tests --arrive` has a unit visit the tile where it starts. It first failed: the Scene is a format 1 project and refused the field. `rd::stage` now checks
  the tiles of the places, then leaves them out of the scene.
- **In Campaign Studio:** `fe10_editor_ui` adds a visit in **Layout** and in **Scene**, chooses its speaker and item, removes it and undoes. The blue tiles with their bubble were seen in the Scene
  of the real window. So was the panel of a visit. The button in the Scene was not, and nobody tried any of it by hand.
- `port/campaign` tests, the editor suites, the other `check.sh` of the handoff's list and all 16 modes of `fe10_editor_engine_tests` pass; after the last change to the panel only
  `--arrive`, `--army`, `--units` and `--tale` ran again. Core and format suites and the builder pass with
  AddressSanitizer, and the builder then gives the same files.
- One picture out of about 110 showed a black map with only the HP bars, between the item window and the return of the HUD. 45 pictures in a row at that moment, in two more runs, did not show it again.
- Not run: Windows, Rev 1, a Battle Save made after a visit and resumed.

### Docked panels, macOS ARM64, RFEE01 Rev 0, 2026-12-22

- **What changed:** a neutral dark theme with the system's interface font, documents in tabs, and four panels that dock (Outliner, Details, Asset
  browser, Project checks) around the viewport. The window of a unit and the inspector of Layout are one panel, Details. `studio_shell.cpp` has the frame.
- **UI test:** it finds widgets by the name given to `ui::note` instead of pixels, and also covers tabs, the outliner, closing and resetting panels, and the
  tool bar in a window of 1000 pixels. The five editor suites pass.
- **In the real game:** `fe10_editor_engine_tests` without a mode and with `--ford`, `--tale`, `--fall`, `--fresh`, `--arrive` and `--edit`; `--smoke` and
  `--rd-smoke`. Four sessions at once can pass the 60 seconds of `--arrive`: run it with at most one other.
- **Not checked:** Windows x64 (fonts, `layout.ini`), and moving a panel by its tab with a real mouse.

### Units that arrive, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Second part of step 5, item 2 of [PHASE4_NEXT.md](PHASE4_NEXT.md): [`turn`](../formats/campaign.md#arrivals) on enemy, ally and other units of format 2. The builder writes a
group for each side and turn, and one turn event for each turn, [as the disc does](../formats/maps_events.md). A project without the field gives the same files as before, so
`builder_version` stays.

- **In the game:** `tools/port/script_checks/arrivals/check.sh`, 7 of 7 and 63 lines in all, about 25 seconds. Six lanes over three turns: an enemy at turn 2 and one at turn 3 who
  walks in that turn, an ally, an other unit, a tile that is taken, a character who died before. A second chapter is won by rout at turn 1 with a unit still to come.
- **In the files:** `verify.py` compares the groups, and the turn events with what each brings.
- **With F5:** `fe10_editor_engine_tests --arrive`, 45 seconds. The host used to wait for every unit at the start of the chapter; it now follows those that
  arrive once they are there, and lets go of the dead.
- **In Campaign Studio:** `fe10_editor_ui` changes **Turn of arrival** and undoes. Not seen on screen, not tried by hand.
- `port/campaign` tests, the editor suites, `campaign/check.sh` (45), `values/check.sh` (34), `behaviour/check.sh` (49) and the 15 other modes of
  `fe10_editor_engine_tests` in the handoff's list pass. Core and format suites and the builder pass with AddressSanitizer.
- Not run: Windows, Rev 1, a Battle Save made before an arrival and resumed, more than one group at a time on a crowded map. Player units cannot arrive later yet.

### Behaviour of units, macOS ARM64, RFEE01 Rev 0, 2026-12-22

First part of step 5, item 2 of [PHASE4_NEXT.md](PHASE4_NEXT.md): [`ai`](../formats/campaign.md#behaviour) on enemy, ally and other units of format 2. The builder writes
[sequences of the game](../formats/maps_events.md); a project without the field gives the same files as before, so `builder_version` stays.

- **In the game:** `tools/port/script_checks/behaviour/check.sh`, 13 of 13 and 48 lines in all, about 16 seconds. Thirteen lanes between deep water, two
  turns: each of the five behaviours with a target in and out of reach, the limit of `near` (9 tiles, not 10), no `ai`, and an ally.
- **In the files:** `verify.py` compares the sequences of every unit. It also knows deep water and cliffs now.
- **In Campaign Studio:** the list was seen in the real application (**Layout**). `fe10_editor_ui` changes it, takes the first choice again and undoes.
- `port/campaign` tests, the editor suites, `campaign/check.sh` (43), `values/check.sh` (33) and all modes of `fe10_editor_engine_tests` pass. Core and
  format suites and the builder pass with AddressSanitizer.
- An enemy with a staff did not heal in this test. Solved on 2026-12-27: the AI did not know a copied staff ([cause](../formats/maps_events.md), `script_checks/healers`).
- Not run: Windows, Rev 1, the `other` side with an `ai`, laguz, ranged weapons. Not tried by hand.

### Costs of terrain, macOS ARM64, RFEE01 Rev 0, 2026-12-23

[`costs`](../formats/campaign.md#terrain) on a terrain, by the kind of a class. A terrain with costs takes over a record like one with bonuses; a project without them gives the same files as before.

- **In the game:** `costs/check.sh`, 64 lines. Fifteen lanes, one turn: each of the seven kinds and a promoted class on an opened cliff, the cliff as it is, a plain that is closed.
  The first version moved the units that start on an opened cliff to other tiles: [flag 1](../formats/fe10data.md) of the preset. The builder clears it now.
- **The Scene** is a format 1 project without costs, so `stage` looks at who stands where in the chapter itself.
- **In Campaign Studio:** **Database → Terrain → Costs of movement**. `fe10_editor_ui` changes them and takes them back.
- Not run: Windows, Rev 1, laguz. Not tried by hand.

### An order to walk to a tile, macOS ARM64, RFEE01 Rev 0, 2026-12-23

`walk` with `to`, for the bandit of FE7 who takes a forest and waits. A project without it gives the same files as before, so `builder_version` stays.

- **How:** the order of the game holds the tile, so the builder writes `Cp/cp_data.cms` with one changed sequence for each tile ([layout](../formats/maps_events.md)).
- **In the game:** `behaviour/check.sh`, 69 lines. Six new lanes: a target in reach, out of reach, a walk of several turns, away from the target, an ally, a tile that
  is taken. The game is also saved on turn 2 and resumed: every unit of the 19 lanes goes on as it would have. With **F5**: `--arrive`.
- **In the files:** `verify.py` reads the order again. With 40 tiles, 40 orders change, all of chapters of the story, and no name or place; 41 tiles are refused.
- **In Campaign Studio:** `fe10_editor_ui` chooses the order, changes the tile and undoes. The green mark was not looked at in the real application.
- Not run: Windows, Rev 1, the `other` side. Not tried by hand.

### Values of the Database, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Step 5, item 1 of [PHASE4_NEXT.md](PHASE4_NEXT.md). Format 2 has [optional fields](../formats/campaign.md#database-1) for the level, statistics, growths, weapon ranks and
skills of a character, the caps, highest ranks and skills of a class, and the might, hit, critical, weight and rank of a weapon. A project without them gives the same
records as before, so `builder_version` stays.

- **In the files:** `verify.py` reads each field again with the Python readers. It fails when the source is changed after the build.
- **In the game:** `tools/port/script_checks/values/check.sh`, 33 of 33. The River Post with every field changed: statistics, level, skills and HP
  above the disc's cap on the map; ranks accepted and refused; attack, speed, hit and critical of a forecast as calculated by hand; growths of 100 and 0
  over a level-up, and a statistic at its cap that is not rolled. The numbers in the game's own forecast window were seen on a picture.
- **In Campaign Studio:** the pages of **Characters**, **Classes** and **Items** were seen in the real application with the disc's catalogue, and two caps and
  a skill were changed there by scripted clicks. `fe10_editor_ui` edits one field of each kind and takes it back with undo.
- `port/campaign` tests, `campaign/check.sh` (43 of 43) and all modes of `fe10_editor_engine_tests` pass. The core and format suites pass
  with AddressSanitizer, and so does `fe10_campaign_build` on the changed River Post, with the same files.
- Not run: Windows, Rev 1, **F5** on a project with these fields, staves with changed numbers, a full skill list. Not tried by hand.

### Fixes from the audit of phase 4, macOS ARM64, RFEE01 Rev 0, 2026-12-22

- `Document::unplayable` holds the `scene_problem` of the selected chapter: `rd::stage`, then `rd::plan`, in both formats. Before, a direct edit that the game refuses
  stopped every later reload without a message, and the first click of **Place** in a new project was such an edit. New projects now
  have a second character, a Brigand, as the first enemy.
- **Place**, **Goal** and a dragged unit go through `Studio::commit`. A tile that takes no unit records no undo step.
- `rd::plan` refuses two movements for one class of the game (the host writes one record per class, the last unit won). Not in the
  scene of format 2: a package has a record for each class.
- An error of the project is tried again when it changes. Undo keeps the zoom, the pan and the unit window. **Paint** shows its colour
  in the scene.
- `fe10_editor_core` and `fe10_editor_ui` have a check for each, which fails without the fix, and pass with AddressSanitizer and
  UndefinedBehaviorSanitizer. All modes of `fe10_editor_engine_tests` pass in the real game.
- Not measured: the movement of two such units read from the game's memory. Not tried by hand, on Windows or on Rev 1.

### Package from the editor and New campaign, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Last of four parts. `campaign::pack` also takes a project in memory, so **Make package** packs what is on the screen. The checks run before
the system's dialog asks for a name (74 ms for a new campaign). A file that the dialog agreed to replace is replaced only once the new
one is written. The ID `new-campaign` is refused: two campaigns with one ID take each other's place in the launcher.

`blank()` makes format 2: Guide with a Bronze Sword in the army, a Raider for the first enemy, Arrive as the goal.

- `fe10_editor_engine_tests --fresh` (32 s) wins a new campaign with **F5**, then makes its package from the File menu: the same bytes as
  `campaign::write_package` from the saved folder, over an older file and under a name without `.zip`. The ZIP of The River Post made in the
  editor is identical to that of `fe10_campaign_pack`.
- That new campaign's ZIP, unzipped, was played by `fe10_host --campaign` from New Game to the save after the victory.
- `fe10_editor_ui` covers the refusals (no disc, ID to change) and the new campaign. All engine modes, the campaign tests, `campaign/check.sh`
  and AddressSanitizer on the core and UI tests pass.
- `--fall` had failed once by luck: the sentry missed and fell to Nell's counterattacks. She has no weapon there now.

The user then tried it in the window and answered that everything passes.

**In the launcher** (same day): `Radiant Dawn.app` from `tools/macos/make_app.sh`, with a profile of its own, was given the new campaign's ZIP
(`open -a`). It asked, installed it and listed it. **Play** started the game, which made its save file in the campaign's own folder. The normal
profile did not change. The test stopped there, at the first screens.

Not checked: a ZIP written through the system's save dialog, one dropped with the mouse, a whole game started from the launcher on macOS with
its save resumed, Windows x64 and Rev 1.

### F5 for a chapter of format 2, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Third of four parts. `rd::stage` with `play` makes a format 2 campaign of the one chapter: everyone who stands there joins there, with
the items of their real `join`. Chapters have one order and each victory always sets its flags, so whether a line tied to a flag
shows is known in advance. The host gives this campaign to `rd::build`, the builder of the packages, and the game places its units
itself. With `alone`, the only difference with a package, the title has the chapter's real number and the script stops at the
victory, before the fade and the next chapter. The host reads the result from the end of the script's own events (`FlagSet`: won, `UnitDefeat`: lost).
Protocol `0x52440008`.

- `fe10_editor_engine_tests --tale` (70 s) plays The River Post in format 2 in Campaign Studio: Nell fights and chooses Arrive, F5 goes on
  to the second chapter, its line tied to the flag shows, Ivo stands on the free place, Nell chooses Seize. `--fall` plays a
  defeat. The host checks HP and movement of each unit against the project. Names, items and goals were looked at in the pictures.
- `fe10_editor_core` covers the campaign of one chapter: army, items, flags set or not, a speaker who is not on the map.
- Packages did not change: `script_checks/campaign/check.sh` passes to the ending, with save, resume, defeat and the item effect.
- `--army`, format 1 (`--ford`, `--edit`, `--units`, `--props`, `--reload`, `--camera`, `--pick`, borrowed scene) and AddressSanitizer on the
  core and UI tests pass.

The user played a copy of the campaign from the window with F5 and found no problem.

Not checked: Windows x64 and Rev 1. The panel follows the first 32 units only.

### Format 2 in Scene, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Second of four parts: **Scene** shows and edits a chapter of a [format 2 project](EDITOR.md#format-2-projects). **F5** and packaging from
the editor stay closed. `rd::stage` (`port/editor/radiant.cpp`) makes a format 1 snapshot of the chapter as the story brings it if
nobody died, and says which unit of the chapter each unit of the snapshot is. `rd::plan` with `edit` accepts several players,
copies of one person and all four sides. The units show the disc's person and class with the HP, movement and items of the
campaign; their own names and records only exist in the package.

- **One person twice.** The game moves a player unit whose person is on the map already instead of adding another
  (`unitFindByPersonName` in `units_spawn`). Such a unit, and allies and others, come in as enemies and then change side
  (`unitMoveToStateList`), with a new map model for the colour (`join_side`, `port/editor/host.cpp`).
- **A crash of the reload, older than this change.** The host works between the game's update, which lists what to draw, and the
  drawing. A reload frees the map model while `sceneryOverlayDraw` is still listed for it. In all earlier tests the new model
  got the same address, which hid it; on this 5 x 3 map it moved (`0x...ba3220` to `0x...bef3e0`) and the game read freed memory. The
  host now empties the list with the game's own `GCamera_ResetDisps` (`gCameraRenderCommandsClear`) and does not send the one incomplete picture.
- `fe10_editor_engine_tests --army` (7 s): both chapters of The River Post in format 2. Nell and Ivo, both copies of
  Edward, stand as players and swap tiles; Ike and Edward join; Ivo takes the free place; a second one stays empty; units
  become allies, others and enemies again in the running game; the leader comes back with other HP; a broken project
  keeps the last map. Colours, weapons and tiles were looked at in its pictures.
- `fe10_editor_core` and `fe10_editor_ui` cover the projection, IDs, items and army of placed units, free places, and the same gestures in
  Scene. Both also pass with AddressSanitizer.
- Format 1: `--ford`, `--edit`, `--units`, `--props`, `--reload`, `--camera`, `--pick` and the borrowed-scene test pass.

Tried by hand (the user, 2026-12-22, macOS), in the window on a copy of The River Post in format 2: "everything passes".

Not checked: Windows x64 and Rev 1.

### Format 2 in Campaign Studio, macOS ARM64, RFEE01 Rev 0, 2026-12-22

First of four parts: open, edit and save a [format 2 project](EDITOR.md#format-2-projects) without losing a field. Still closed:
**Scene**, **F5** and packaging from the editor. `deploy_unit` (`port/editor/document.cpp`) keeps side, deployment, inventory and
army in step; `Studio::deployment` is its panel. A project that is already broken accepts any step (`Document::force`), so
that a new chapter order can be repaired unit by unit.

- `fe10_editor_core`: The River Post in format 2, opened and saved elsewhere, gives the same bytes. One change alters one
  document and undo brings all back. Renamed characters and flags keep their references; side and deployment changes, a new
  chapter and a broken order are checked with the reader.
- `fe10_editor_ui` clicks through it: free place to forced unit and back, a refused change of side, the Place tool, Seize, flags,
  new records, chapters added, copied, swapped and repaired in two steps. No game session starts. Both tests also pass with AddressSanitizer.
- **With the real disc:** a project edited in the panels (a free place, a third chapter, Seize in the first) passes
  `fe10_campaign_check --fe10-limits`, packs, builds, and `script_checks/campaign/verify.py` finds no difference.
- Format 1 did not change: `--ford`, `--edit`, `--units`, `--props`, `--reload`, `--camera`, `--pick` and the borrowed-scene test pass.
- The panels were looked at in pictures drawn off screen from the UI's draw lists, not in the window.

Not checked: a person using it in the window, the edited campaign played in the game, Windows x64 and Rev 1.

### Outlines behind the models, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Asked by the user: the part of an outline that passes behind what the game drew is now drawn at a quarter of its opacity.
In edit mode the host copies the depth of the picture (`GXCopyTex`, Z24X8, 608 x 448) and sends it with the frame (protocol
`0x52440007`). `rd::hidden` compares a world point with it, 0.1 tile of margin, and `Studio::point_at` cuts each line where
that changes. Where the GPU cannot read the depth back (MSAA), lines are drawn whole as before.

- `fe10_editor_engine_tests --pick` checks it on the flat ground, the hill, its cliff and the ford: the ground is not
  hidden, a point 0.4 above it is not either, a point 0.4 below it is. `fe10_editor_tests` does it without a disc.
- **Seen in the editor window:** a house selected, with its front and top edges plain and the footprint behind its walls faint.
- `--ford`, `--edit`, `--units`, `--props`, `--reload`, `--camera`, the borrowed-scene test and `ctest` pass. `--rd-smoke`
  takes 5.2 s for 180 pictures, against 4.8 s before.

**By hand** (the user, same day, macOS): the pointer tools and the scenery in **Scene** "go very well". The steps of the pass
condition of M4.2e (undo, save, reopen, **F5**, grid) were not reported one by one. Later the same day, asked for save, reopen and
**F5** on a new campaign with a river, a ford and a house, the user answered that everything passes: M4.2e is met on macOS.

Not checked: Windows x64 and Rev 1.

### Grid under the scene (M4.2e step 6), macOS ARM64, RFEE01 Rev 0, 2026-12-22

A button of the tool bar, or **G**, shows the grid of **Layout** under the picture (`beside`, `Studio::scene`). It is the
same `canvas()`, so tools, selection and undo are shared. It is off at first and takes the room the picture leaves, at
least 170 pixels or 45 % of the height. The tool bar shows icons alone when its column is too narrow (window of 1000 pixels).

- **UI test** (fake game): painting on the grid reaches the game in the same frame; painting in the picture; a unit moved
  on the grid; a drag from one view to the other does nothing; a class dropped on the grid, and a click opening its window.
- **Seen in the editor window** with the real game: the grid under the scene, and Nell moved on it with the keys (D, F).
  She moved in the scene at once.
- All of `--ford`, `--edit`, `--units`, `--reload`, `--camera`, `--pick` and the borrowed-scene test pass; `ctest` 3 of 3.

**Crash fixed on the way.** Campaign Studio crashed twice in **Scene**, after 19 s and 88 s, in Metal under `WriteTexture`:
the main thread wrote the picture while Aurora's render worker submitted a frame, and Dawn's device is not thread-safe. The
code dates from the first live editor. The picture is now written on the render worker, by an encoder task (`Viewport`,
`port/editor/main.cpp`). Waiting for the worker instead (`aurora::gfx::synchronize`) cost about 3 s over 180 pictures.
After the fix `--rd-smoke` takes 4.8 s, as before, and two windows ran three minutes each in **Scene** without a crash.

Not checked: the grid under the scene with a real mouse, a large map in it, a window of 1000 pixels on screen, Windows x64
and Rev 1.

### Any class or person in the scene (spike), macOS ARM64, RFEE01 Rev 0, 2026-12-22

A temporary change, not kept, spawned every record of `JobData` and `PersonData` in edit mode with `fe10.units.spawn`,
24 per reload (side enemy, no items; classes on `PID_GOON`, persons with their own class).

- All 171 classes and 460 of 461 persons spawned; `PID_DUMMY` is refused. No crash.
- **Seen on sample pages:** map models show, including mounted, laguz, bird and dragon ones. `JID_GODDESS_AURA` showed
  only its HP bar.
- They come unarmed: neither record gives an inventory.
- A page of classes printed null-page reads in `gModelLayerDraw` (emulated as 0). Which class causes them is not known.

Not checked: every picture one by one, play (F5) with such a unit (AI, battle models, names), saves, Windows, Rev 1.
The preview's projection still accepts only the two presets.

### Live add of units, macOS ARM64, RFEE01 Rev 0, 2026-12-21

In edit mode a reload now adds, removes and changes units (`recast`, `port/editor/host.cpp`). A unit that keeps its ID,
person, job, side, HP, movement and items moves. Any other leaves the map and comes in again by the game's reinforcement
path (`fe10.units.spawn`). In play a reload still only moves units.

- **Run** (`--edit`): an enemy added, an enemy removed, the player unit brought back with other items, twenty alternations
  and a return to the first project; every tile is checked and play goes on. A reload takes about 55 ms.
- **Endurance** (temporary change of the test): 400 alternations, 604 units added. All 254 unit slots were used and the
  pool wrapped with no error.
- **Seen on pictures:** added units stand on their tiles with their weapons, removed units are gone. Before the model was
  made again after the items, an added unit had empty hands.
- Regression on the same build: the borrowed-scene test, `--ford`, `--reload`, `--rd-smoke` and `ctest` (3 of 3) pass.

Not checked: by hand in Campaign Studio; names on the HUD in play after a live add (play starts its own session); a
character of the same preset with other HP; Windows x64 and Rev 1.

### Pointer tools (M4.2e step 5), macOS ARM64, 2026-12-21

**Models are picked by a box** (asked by the user the same day). A unit's box is its tile, 0.2 narrower on each side and
1.3 high. A piece of scenery's is its footprint with the catalogue's `top` as height. Both stand on the lowest corner of
their tiles (`rd::stand`). The nearer of box and ground wins. A dragged model slides on the level plane through the point
it was taken by. The frames were drawn on pictures of the real game with every scenery model and two units: they enclose
the models (a temporary test, not kept). Without a disc, `fe10_editor_tests` checks a box against the ground and the UI test
drags a unit and a tree by their upper part. `--ford` and `--rd-smoke` pass.

The grid and the Scene view share the pointer code (`press`, `take`, `release` and `edit_tile` in
`port/editor/studio_map.cpp`), so a gesture makes the same change and the same undo step in both. In Scene the tile comes
from `rd::pick` (`Studio::point_at`), and the inspector is the one of **Layout**: the list of deployed units with their
live HP and MOV is gone.

- **Ground held during a stroke.** While the left button is down, picking uses the corner heights as they were at the
  press. Without that, a tile changed by the Height tool moves under a still pointer and the stroke goes on to its
  neighbours.
- **Undo keeps the session** when it stays in the same chapter: it reloads, or restarts only when the reload cannot
  apply it. A session that does restart takes the designer's camera again.
- **UI test** (`fe10_editor_ui_tests`, fake game with a leaning orthographic camera): paint a stroke, right-click to take
  a terrain, drag a unit, place a unit, set the goal, lower one tile (exactly its 4 corners, and it fails if the ground is
  not held), place, turn by the handle and drag a fence, one undo each without a new session; a restart keeps the camera.
- **With the real host** (RFEE01 Rev 0): `--rd-smoke` displays 180 frames; `fe10_editor_engine_tests` (borrowed scene) and
  `--pick` pass.

Not checked: the tools and their marks by hand on the game's picture; a reload of scenery or of the goal in edit mode on
the real host;
Windows x64 and Rev 1.

### Picking (M4.2e step 4), macOS ARM64, RFEE01 Rev 0, 2026-12-21

Protocol `0x52440006`: each frame also carries `ground`, the four corner heights of every tile on the base layer, as
`mapGridCornerHeightChecked` returns them (in tiles, down is positive; corner i at `x + i%2`, `y + i/2`). `rd::pick` (`port/editor/pick.cpp`)
turns a point of the picture, 0 to 1 from the top left, into a line in the world. That line is where clip x and clip y
equal the normalized position times w, through `projection × view`. It starts at the camera and meets each tile as two
triangles, corners 0 1 3 and 0 3 2, as the game's mouse code (`port/rvl-extra/mouse.cpp`) splits them. The nearest hit wins.
The viewport (608 × 448) is not used: the projection fills the 1280 × 733 picture.

- **No disc** (`fe10_editor_tests`): a camera built like `C_MTXLookAt` with a GX perspective, over a 6 × 5 map with a block
  two tiles high. Of a point on each tile, 20 come back to the same tile and point within 0.001. The other 10 hit something
  nearer to the camera: the block or the slope of the same tile. A point off the map and a pointer off the picture pick nothing.
- **In the game** (`fe10_editor_engine_tests --pick`, the valley of `--hills` in edit mode, the whole map from the south): a
  point at (0.7, 0.3) of a tile goes to the picture through the frame's matrices, then back through `rd::pick`. That works
  for the four corners of the chapter and of its margin, the hill, its cliff and the ford, each within 0.001 of the
  point. After a reload that moves the ford, the old ford tile reads the river's height. The test takes about 10 seconds.
- **Against `tools/formats/mapdata.py`** (`corner_heights(x, y, 'base')` of the `valley.cmp` the test writes): the corners of
  (0,0), (17,0), (0,13), (17,13), the hill (13,4), the cliff (13,5) and the ford (9,6) are the game's, with the sign changed.
  Values: −1 at ground level, −2.5 on the hill, −2.5 to −1 on the cliff, −0.7 to −0.4 on the ford.
- **Seen on the picture** (`pick.ppm`, crosses drawn at the computed pixels): the crosses fall on the corner tiles of the
  ground, the hill, the cliff face and the ford. Those of the margin fall a tile outside the ground. A flat map's margin
  has heights in the game but no ground model, so the Scene view outlines only tiles of the chapter.
- **Campaign Studio:** in edit mode, the tile under the pointer is outlined in gold. The header shows its place in the
  chapter and the height there, in tenths of a tile as the Height tool counts them.
- Regression on the same build: `--camera`, `--edit`, `--reload` and `ctest` in `build/ci-gfx/editor` (3 of 3) pass.

Not checked: the outline by hand in the editor window, a disc scene (format 1, `bmap0101`), scenery (picking finds the
ground under a house, not the house), Windows x64 and Rev 1.

### Units of the disc in the scene, macOS ARM64, RFEE01 Rev 0, 2026-12-22

A panel beside **Scene** lists persons and classes read from the player's disc (`rd::read_catalog`, `records.cpp`: 171
classes, 460 persons, 296 items); they are dragged onto the map, and a click opens a window for that unit
([use](EDITOR.md#units-of-the-disc)). Format 1 gained an optional `base` for classes, characters and items.

What the game does, seen on the running host:

- A unit spawned by `units->spawn` has no items, except a laguz or a dragon, which already holds its natural weapon.
  Giving it again doubled it, so the editor gives nothing to a class with a natural weapon.
- The basic weapon is the cheapest of the lowest rank (E, D, then C: no dark tome is below C) of the class's best weapon
  type, staves last. 114 classes of 171 get one; 25 more have a natural weapon.
- A person of the story is recognised by a name label of its own (`M` + its ID) and a portrait fewer than 10 persons
  share. The others wear the face of an army and are reached through **Classes**, where the game names them after that army.

`fe10_editor_engine_tests --units` (new): Ike takes the player's place and a soldier, a lion, a red dragon and a hawk come
in as enemies, live in edit mode and in the same process, each on its tile with its HP and movement. In play, Ike attacks
the soldier with a Bronze Sword and kills it, then the enemy phase runs: the lion and the hawk close in.

A temporary harness drew Campaign Studio in software over the running game and drove it with synthetic mouse events: a
character and a class were dragged onto the map and came into the scene, a click opened the window, and a Silver Bow added
there remade the unit. It found a real defect (the drop was read after `EndDragDropTarget` had cleared it), since covered
by the UI test with a hand-made catalogue. Also passing: `--edit`, `--reload`, `--ford`, `--pick`, the borrowed-scene test,
`--rd-smoke`, `ctest` in `build/ci-gfx/editor` (3 of 3) and in `port/campaign` (5 of 5).

Not checked: the panel by hand with a real mouse, saves, Windows x64 and Rev 1, and classes or persons beyond those above
in play. Adding units printed null-page reads in `gModelLayerDraw` for one of them; nothing crashed and the unit at fault is
not identified.

### Free camera and matrices (M4.2e step 3), macOS ARM64, RFEE01 Rev 0, 2026-12-21

`fe10_editor_engine_tests --camera` (new), in edit mode. Protocol `0x52440005`: each frame carries the map camera (target,
yaw, pitch, distance), the view matrix (3 × 4), the projection (4 × 4) and the viewport, read when the picture is captured.
The editor asks for a camera with `Session::look`, behind a sequence counter (`look`, odd while it writes). In edit mode the
host then writes it into the map camera each frame and sets bit 8 of `lbl_804CB838`, so the target stops following the
cursor.

Where the camera lives (PC layout, read in `src/game/rH_80112B48/fn_8012F800.cpp` and `fn_8000F48C.cpp`):

| Object | Offset | Field |
|---|---|---|
| map camera (`cameraGetActive()`) | `0x00` | 32-bit window pointer to its `GCamera` |
| | `0x04` | wanted yaw, pitch, distance (degrees, degrees, world units) |
| | `0x10` | shown yaw, pitch, distance; eased towards `0x04` |
| | `0x38` / `0x44` | shown / wanted target; the shown one eases towards the wanted one |
| `GCamera` | `0x04` | viewport x, y, width, height |
| | `0x24` | projection (4 × 4) |
| | `0xA4` | view (3 × 4) |

The eye stands at `at + R_z(yaw) R_x(pitch) (0, 0, -distance)`. The map lies in x and y, one world unit per tile, and z
points down. `at` is the target plus a small offset of the game.

- **Default view of Across the ford:** target (7.5, 6.5, −1), yaw 0, pitch 40, distance 16. The viewport is 608 × 448;
  the picture is 1280 × 733.
- **Checked on each frame:** three cameras were asked for in turn: yaw +40 and pitch +10; then the target moved by
  (20, 10); then yaw −100 and distance × 1.6. Each time the game reports the camera asked within 0.01, and the third row
  of the view matrix is the direction `R_z R_x (0, 0, −1)` within 0.01. The look-at point, projected through the frame's
  matrices, falls at (640.0, 366.5), the middle of the picture. Pitch 0 looks straight down, and the target may leave
  the map. The camera stays put for 120 more frames.
- **Seen on pictures** (`camera0` to `camera3`): the default view, then the map turned with the river running across it,
  then the same view moved, then the whole map small in a corner from the other side. Models, water and ground are
  whole in each.
- **Campaign Studio:** a right drag on the Scene image turns the view (0.3° per pixel; pitch is kept between 0 and 85).
  A middle drag moves the target so the ground follows the pointer, and the wheel zooms (× 0.9 per notch, distance 4
  to 80). **Reset view** returns to the game's camera. The UI test checks the three gestures on a fake preview.
- Regression on the same build: the borrowed-scene test, `--ford`, `--reload`, `--edit` and `ctest` in
  `build/ci-gfx/editor` (3 of 3) pass.

- **By hand in Campaign Studio** (user, same day, same build): the Scene page shows the map standing still; the three gestures
  work and **Reset view** returns to the game's camera. The user finds the directions and speeds right. The user could not
  see a ford edit made on **Layout** in **Scene**, so a change made on the grid is not confirmed in the scene.

Not checked: whether the camera holds through a reload, how close the camera can
come without clipping into the ground, Windows x64 and Rev 1. The fields at `0x20` and `0x2C` (`mn`, `mx` in the
decompilation) may be the game's limits; writing the shown camera directly passes over them.

### Edit mode (M4.2e step 2), macOS ARM64, RFEE01 Rev 0, 2026-12-21

`fe10_editor_engine_tests --edit` (new). `Session::edit` sets `edit` in the mailbox (protocol `0x52440004`) before the host
starts. The host then compiles another `C0101.cmb`: `MapLoad`, both `InstantDisposRank`, `UnitFocusByPID_Wait`, `FadeIn`,
`FadeWait`, then `yield` and a jump back to it, for ever. `tools/formats/cmb.py` reads the loop as `yield; jmp` to the
yield. The session counts as started once the chapter has a map model; the host passes no key to the game. A reload
does not wait for the player phase and moves the units as the event command `UnitSetPos` does (`unitSetTilePosition` for each,
then `mapUnitsAndFogRefresh`, `unitsRefreshMapPositionsActiveArmies`, `fogBufferRebuild`).

- **Runs:** Across the ford with its seven pieces of scenery. The game reports turn 1, phase 0 during the opening. Five taps
  (Right, Down, Confirm, Plus, Confirm), Left held for 240 frames, then 600 frames: turn, phase, cursor, tiles and HP do
  not change. A reload then moves the ford to row 10 and swaps Nell and the sentry; both stand on their new tiles, and
  600 more frames change nothing.
- **Cost:** 35 ms to rebuild, 22 ms to free and load, 57 ms in all.
- **Seen on pictures** (`edit0.ppm`, `edit1.ppm`): no HUD, no cursor, no goal marker. Nell and the sentry stand in their map
  idle pose, and the houses, well, tree, fence and cart are in place. After the reload Nell stands on the hill and the
  sentry on her old tile.
- Regression on the same build: the borrowed-scene test, `--ford`, `--reload` and `ctest` in `build/ci-gfx/editor` (3 of 3,
  with a new check of the edit script) pass.

Not checked: a long session, Windows x64 and Rev 1. The camera still follows `UnitFocusByPID_Wait` and the map's own
camera rules. Campaign Studio does not use edit mode yet.

### Reload without a restart (M4.2e step 1), macOS ARM64, RFEE01 Rev 0, 2026-12-21

`fe10_editor_engine_tests --reload` (new). The editor writes a second snapshot to the session's `next` folder and raises
`reload` in the mailbox (protocol `0x52440003`). In the player phase, `host.cpp` builds the new `map.cmp`, puts it in
the VFS buffer of the slot, then calls the game's own sequence: `mapViewSettingsSaveToBuffer` (keeps the map objects' state),
`sceneryRootReleaseOrSpawn` with no parent (MapFree, at once), `mapLoadChapterData` (MapLoad: scene, then `mapGridInitFromScenery` and `mapUnitsAndFogRefresh`
for the tactical map), `mapViewSettingsLoadFromBuffer`, `hudPresetPlain`, `cameraSnapFocusAndEye`. The battle scene does the same before and after each
battle (`mapBattleExitStep`, `mapBattleExitRestore`). Each unit then goes to its new tile through `fe10.units.move` (service 1.5).

- **Runs:** the chapter starts with the ford in row 10, out of Nell's reach, and a house. Three reloads follow: ford in row 5
  without the house and the sentry one tile further on the hill, then back, then row 5 again. After each one the game's
  terrain, heights (`check_terrain()`) and unit tiles match the new snapshot. Then Nell crosses the new ford and
  reaches the goal: the game's movement rules use the new map.
- **Cost, three reloads:** 25 to 28 ms to rebuild the archive, 21 to 23 ms to free and load, 46 to 51 ms in all. The editor
  sees the result after 205 to 222 ms, including the wait for the next pictures. A new session took 2,070 ms to its first
  picture, before the turn banner.
- **Seen on pictures** (`reload0` to `reload3.ppm`): the ford, the house and the sentry change place between two pictures
  of the same process; ground, river, cliff and HUD stay right.
- Regression on the same build: the borrowed-scene test, `--ford`, and `ctest` in `build/ci-gfx/editor` (3 of 3) pass.

Not checked: a change of map size or of map slot, a reload during the enemy phase or with a menu open (the host waits for
the player phase; `move` refuses without the free cursor), memory over many reloads, Windows x64 and Rev 1. The goal and
the script do not reload.

### Across the ford on a map of our own (M4.2d) and the map tests, macOS ARM64, RFEE01 Rev 0, 2026-12-21

`fe10_editor_engine_tests --ford` (new). The chapter is built in code as a designer would build it with the tools: the
valley of `--hills` (river bed, ford in row 5, hill with a cliff), seven pieces of scenery (house, low house, well, fence,
tree, tall tree, cart), Nell west of the river, the sentry on the hill, the goal at (12, 5), two turns away. Each piece
passes `fits()`. The project is saved to a new folder, read again and compared document by document, then opened
in Campaign Studio, which plays it with **F5** as a person would, with the same keys.

- **Crossing, two runs, same result:** opening dialogue, Nell crosses the ford in turn 1. In the enemy phase the sentry comes
  down and attacks; Nell's counter kills it (Nell 12 of 18 HP). In turn 2 she reaches the goal, the victory dialogue plays,
  Enter starts The Beacon on the disc's own `bmap0101` (32 × 30, units where the borrowed-scene test expects them),
  Esc goes back to editing with the document unchanged.
- **Moved ford** (row 10, saved as another project, opened fresh): the same keys leave Nell on her bank.
- **Defeat** (Nell 1 HP, sentry 30 HP, a defeat line added): Nell waits, the sentry kills her in the enemy phase of turn 1,
  the defeat dialogue plays and the preview reports Defeat.
- **Seen on pictures** (`crossing.ppm`, `crossing-turn2.ppm`): ground, river, ford, cliff face, houses, well, tree, fence and cart
  at their places; the HUD shows "Reach 13,6" and Nell with an Iron Sword.
- **First macOS and Rev 0 runs of the other map tests:** `--flat`, `--hills`, `--chase`, `--props`, the borrowed-scene test and
  `--rd-smoke` pass. `ctest` in `build/ci-gfx`: 11 of 11 (`fe10_editor_tests` and `fe10_editor_ui_tests` must run from the
  sample folder, as `ctest` does).

Not run: Windows x64, Rev 1, a person building the chapter with the tools in the editor window. The edit between two runs is
a second saved project, not a change made through the UI of the open one. A normal game boot after the test was not checked.
Seen in passing: the full `build/ci-gfx` build stops at `fe10data_dump` (`_fe10_bm_heap_reset` undefined at link); the file
this work touches is not involved.

### Scenery (M4.2c), Windows x64, RFEE01 Rev 1, 2026-12-20

Format: `props`, optional, in formats 1 and 2. 21 models in a fixed list, **Scenery** tool in Campaign Studio.

- Inventory of the 43 `bmap*` packs: 6,944 placements, 431 models, 309 of them without animation (257 was a miscount: 122 have flag 0x200, the same 122 have a `.ga`). Models are identical from pack to pack but for
  their texture indices. The disc itself puts plain houses in the main layer with a closed terrain at roof height, so no roof layer is needed.
- Unit tests, without the disc: texture indices of a copied model lead to the same pictures, placement and footprint for the four turns, rules and base
  height under each piece, refusals. The UI test places, moves and undoes a fence.
- In the game, `fe10_editor_engine_tests --props`: all 21 models stand on one map. A row of scenery with one gap closes
  the way east. With the gap in front of her Nell reaches the goal; with the gap moved, the same buttons leave her in place.
- Seen on pictures: textures, turns and places are right for houses, stable, tent, stalls, well, wagon, trees, fences. `mapdata.py` gives 30 footprints of 30 in their tiles.
- The River Post in format 2 with a river bed, a barrel and a fence passes `STORY=... script_checks/campaign/check.sh` to the ending, with save and resume.

A crash of the Height tool was found by hand: the footer had one line of text too few. The UI test could not see it, hidden by a notice. It now goes through
every tool, and the tables indexed by tool are checked at compile time. The same test passes under AddressSanitizer.

Not run: a person using the Scenery tool, macOS, Rev 0. Not done: thumbnails, a search, animated models, roofs that open, bridges, a shared house from two packs
with different indices in one map.

### Asset browser, macOS ARM64, RFEE01 Rev 0, 2026-12-22

Units and scenery are cards with pictures, and 365 of the 431 models of the disc's maps can be placed, animated ones, bridges and stairs included.
Results, checks and limits: [ASSET_BROWSER_PLAN.md](ASSET_BROWSER_PLAN.md#results). Not built on Windows yet.

### Heights, river and ford (M4.2b), Windows x64, RFEE01 Rev 1, 2026-12-20

Format: `heights`, optional, in formats 1 and 2. Terrain presets `deep` (池) and `cliff` (崖). **Height** tool in Campaign Studio.

- Compiles and unit tests: the 11 graphics suites and the 5 of `port/campaign` pass. The tests decode the panels, the base layer and the ground
  model on their own, and compare each corner, centre and light direction with the project. The UI test paints a height stroke and undoes it.
- In the game, `fe10_editor_engine_tests --hills`: a river in its bed, a ford, a hill with a cliff. The host compares the base height of every
  corner and the terrain of every tile with the running game. With the ford in row 6, Nell reaches the goal across the river. With the ford in
  row 11 and the same buttons, she stays where she was.
- `--chase`: the bandit comes down the hill and crosses at the ford, in row 2 and in row 11 (11,2 → 10,5 → 10,9 → 9,11).
- Seen on pictures of the game: slopes, water in its bed, cliff, and the tile grid lying on the ground.
- `--flat`, the normal engine test and `script_checks/campaign/check.sh` still pass.

A first version used 水路 for `deep`: a bandit walked through it and the test did not notice. The terrain was changed and the test now counts
the enemy's movement.

Not run: a person using the Height tool after its crash was fixed, The River Post rebuilt with a river, macOS. The tool does not warn
when a river cuts every route to the goal.

### Windows x64, RFEE01 Rev 1, 2026-12-19

After the merge of `feature/modding` (`d23acde2`) into `feature/editor`, LLVM-MinGW build:

- The 10 graphics suites pass, `fe10_editor_core` and `fe10_editor_ui` included. `ppcheck` has no edited
  game file to check: `src/` is the one of `feature/modding`.
- `fe10_editor_engine_tests` passed three times out of three (about 70 seconds each): edited deployment, reach,
  next chapter, battle, enemy phase, rout. The fixed boot frames of `host.cpp` also work on Rev 1.
- `fe10_editor --rd-smoke` showed 180 game frames in its real window and `--smoke` four editor frames.
- A normal session without the editor, on a copy of a real profile, reached the file menu and quit cleanly. The
  save files kept the same bytes.
- `script_checks/formats/check.sh` passes 6 of 6 after the text alignment fix in `mess.py`.

Not run: a person playing through the editor window, a full chapter of the normal game, macOS after the merge.

### Campaign session and launcher, Windows x64, RFEE01 Rev 1, 2026-12-20

`fe10_host --campaign`, the profile of a campaign and the **Campaigns** screen ([how it works](../formats/campaign.md#install-and-play)).

- **In the game** (`script_checks/campaign/check.sh`, which now uses `--campaign`): The River Post from its ZIP, from New Game to the ending, then its save in a second
  process; the signal lamp, a new item, heals 10 HP; the module runs. The save and the settings of the normal profile keep the same bytes.
- **Refused** with code 3 and nothing written: no package, no disc, format 1, an undeclared file, saves under the name of another version.
- **By hand, not in a script:** an original overlay is mounted; settings follow the newer side; an ordinary session starts with no trace of campaigns.
- **Launcher, without a GPU** (`fe10_launcher_session`, `fe10_mod_install`): drop, install, play, return, refusal, crash, remove, with a fake game process. Installing from a folder and from a
  compressed ZIP, replacing, and refusing a damaged ZIP. Saves beside the package are never touched.
- **Launcher, real window** driven with posted keys, user folder with a space and an accent: Campaigns, Play, the real game opens under the campaign's name, closes, and the launcher closes. With a damaged package: a message with the reason, then back to the list.

- **By a person** (user, 2026-12-20, normal profile): the ZIP dropped from Explorer and installed, chapter 1 played and saved, the game closed, the launcher
  opened again, the campaign resumed and finished. The save then holds a clear record (`savegame.py`), which no script had tested. The user saw no problem.

Not run: macOS and Linux, Rev 0, a new game from the clear data, a game that returns to the real launcher from a campaign (fake process only), a
staff or a promotion item copied as a new one.

### Campaign package, Windows x64, RFEE01 Rev 1, 2026-12-20

[Package](../formats/campaign.md#package) of a format 2 project, written by `fe10_campaign_pack`.

- **Without a disc** (`campaign_package`, 10 tests, one skipped on Windows): the ZIP read by Python's `zipfile`, the hash computed again with `hashlib`, the folder and the ZIP with
  the same files, the same ZIP from a project with another JSON layout. Refused: undeclared files, links and junctions, bytecode, paths that
  leave the project, format 1, an output that exists. `fe10_editor_core` checks the search for copies on a made-up disc.
- **With the disc:** refused as expected, a disc file under another name, a message file with one byte changed, a `map.cmp` unpacked, changed and packed again,
  and an overlay named `fe10data.cms`. An original overlay passes.
- **Played from the unzipped package:** `script_checks/campaign/check.sh` now goes project, ZIP, folder, game, and passes. The built files are
  the same as without the package, also for the 54 chapters, which were not played again.

Not run: macOS and Linux, a package near the 1 GiB limit. The skipped test is about folders that
differ by capitals only.

### Campaign builder, in memory, Windows x64, RFEE01 Rev 1, 2026-12-19

A format 2 project becomes files of the game, made from the player's disc ([what it makes](../formats/campaign.md#what-the-builder-makes)).
Check: `tools/port/script_checks/campaign/check.sh NEW_FOLDER [all]`. It mounted the files as a local mod
at that time.

- **Compared with the Python readers** (`verify.py`): the records of the disc are unchanged and ours are added; messages, flags, chapter records,
  titles, maps, placements, scripts and the ending hold what the project says. 31 comparisons on The River Post, 448 on a made-up
  campaign of 54 chapters (`wide.py`). Two builds give the same bytes.
- **The River Post (format 2) played from New Game to the end:** Arrive, the save screen, the line that depends on a flag, Ivo on the free
  place, Seize, the ending. Own names, HP, movement and items in both chapters. After a quit, the save resumes
  with the same army and items. When Nell dies, the defeat line, then Game Over.
- **54 chapters in one session** up to the ending, all four sides on every map, wins forced by the bot. A rout by a real kill was played apart.
- **Two defects found and fixed.** The ending crashed for an army without any disc character (no line for it in
  `FE10Epilogue.bin`). The checker allowed 101 flags, which left no place for the game's `gf_complete`: the limit is now 96.

Not run: saving the clear data and starting again from it, a usable item (its effect must be registered by the host), Hard and the third difficulty in the game (their placements are only compared),
a person at the controls, Rev 0, macOS. Not explained: the current maximum HP is shown in green.

### Chapters in a row (spike 2b), Windows x64, RFEE01 Rev 1, 2026-12-19

**Question:** can our chapters follow each other in one session? **Yes**, by the game's own flow. Details:
[maps_events.md](../formats/maps_events.md#44-how-chapters-follow-each-other).

- **In the running game** (`tools/port/script_checks/chapters/check.sh OUT flat.cmp`, 9 of 9 checks): New Game, our `C0101`, the save
  screen, our `C0102` on a flat map of the editor, a jump to our `C0105` with its base, then the ending. The save made after
  the first chapter resumes in the second. The EXP and the weapon uses of Edward stay.
- **Real wins:** each bandit was killed in battle and our own after_action event saw it. The bandits were first brought to 1 HP by a test shortcut.
- **For format v2:** chapter order is a list. Each chapter takes a slot of the disc (54 numbers before `CFINAL`) and ends with
  `BMSetChapter` when the next slot is not the following one. The base and the preparations are options of a chapter.
- **For the builder:** one script, `dispos`, map and message set per slot. `compile.cpp` still writes `C0101.cmb` only. The labels of `map.bin`
  must carry the slot's name.
- **To replace per campaign:** the title pictures, the epitaphs of the ending, and the conditions and party in `ChapterData`.

Not run: the preparations, a jump between parts (other party), a real defeat, saving the clear data, Rev 0, macOS. In one side
run the bandit did not attack a neighbour with 1 HP in the enemy phase; the cause was not looked for (his AI settings are the disc's).

### Format v2 (after spikes 2a to 2d)

Decided by the user on 2026-12-19. The source format is written
and checked since the same day ([campaign.md](../formats/campaign.md#format-2)); playing it is step 3. Format 1 projects keep working.

| Subject | Decision | Evidence |
|---|---|---|
| Lasting army | The campaign lists its characters once. In a chapter a character *joins*, is *forced*, or the place is *free*. The game keeps the rest | 2d |
| Chapter order | A list. The builder gives each chapter a slot of the disc, 54 at most | 2b |
| Objectives | *rout*, *seize* and *arrive* first; the last two with a tile and a unit | 2b, 2c |
| Records | Own characters, classes and weapons, each made from a disc record, with stable IDs | 2a |
| Story flags | Named flags of the campaign, in a fixed order that only grows | 2d |

### Saves and progress (spike 2d), Windows x64, RFEE01 Rev 1, 2026-12-19

**Question:** do army, items and progress survive? **Yes**, in the game's own saves. Nothing has to go into `fe10.save` data.

- **In the running game** (`tools/port/script_checks/progress/check.sh OUT flat.cmp`, 13 of 13 checks, a minute and a quarter): chapter 1, Save in
  the base, quit; resume, chapter 2, Battle Save in the middle of turn 2, quit; resume, last enemy, end of the chapter. Two chapters
  of ours, the second on a flat map of the editor.
- **Kept:** level, EXP, weapon uses, a given item, a given skill, the convoy, the gold, the flags of the story and of the chapter,
  the position of each unit and who has moved. Nolan, killed in battle, stays dead; Laura, left out of chapter 2, comes back with a
  later group.
- **Whole saves compared:** each one was resumed and saved again at once. `savegame.py` reads the two as equal, except times, save
  counter and CRC.
- **Found on the way:** the flags of a placement record decide who joins, who is forced and which places are free
  ([maps_events.md](../formats/maps_events.md), 3.2); script flags are saved by position.

Test shortcuts: the enemy brought to 1 HP, Nolan to 1 HP, Edward to 99 EXP, lucky rolls. Not run: bonus EXP, support points and forged
weapons with a value, purchases in the base, a change of party between parts, a save resumed with a newer version of the campaign,
Rev 0, macOS.

### Seize (spike 2c), Windows x64, RFEE01 Rev 1, 2026-12-19

**Question:** is command 13 Seize? **Yes.** Only a unit with the skill `SID_HERO` gets it. All commands:
[maps_events.md](../formats/maps_events.md#42-trigger-kinds).

- **In the running game** (`tools/port/script_checks/seize/check.sh OUT`, 9 of 9 checks, half a minute): on the tile Micaiah has Seize and
  Edward does not. Wait on the tile ends nothing. The turn after, Micaiah seizes without moving, and the chapter ends.
- **Another hero:** once our script gives `SID_HERO` to Edward and takes it from Micaiah, he seizes and she cannot.
- **Arrive (42)** is more open: our script chose the unit, Edward, and he ended the chapter. **Escape (14)** shows for Edward; it was not used.
- **For format v2:** the objectives *seize* and *arrive* are a tile and a unit, with no engine change and no hook. Use Seize for the heroes of
  a chapter, Arrive for one named unit or any unit. The goal text is `BMSetWinTerm`.
- **Today's "Reach a tile" goal** ends the chapter as soon as the unit waits on the tile. Seize asks the player first.

The test uses the disc's prologue map, as The River Post does, with its own script and another tile, not the sample project itself: the
editor cannot write this event yet. Not run: an enemy on a Seize tile, several heroes at once, Escape to its end, Rev 0, macOS.

### Added records (spike 2a), Windows x64, RFEE01 Rev 1, 2026-12-19

**Question:** can a campaign add persons, classes and items? **Yes**, at the end of the tables of `FE10Data.cms`. Details
and limits: [fe10data.md](../formats/fe10data.md#adding-records).

- **In the running game** (`tools/port/script_checks/records/check.sh OUT base`, 16 of 16 checks): deployed, fought, Battle Save and
  resume, four chapters, base save and reload, map of 1-4; with 1 and with 301 new records per table.
- **Seen in the pictures:** name, class and weapon on the status screen, the battle scene with its model, the
  unit lists of Items, Manage and Support.
- **For format v2:** a campaign can have its own characters, classes and weapons, each made from a disc record. IDs must stay stable
  between versions of a campaign; numbers may move. Files are built on the player's machine.
- **Needs the host:** usable items (effect found by `<IID>_UFX`), done on 2026-12-20. **Avoid:** a new item on a map tile.

Four chapters were ended with a test shortcut, not played. Not run: Rev 0, macOS, the cases listed in `fe10data.md`.

### Flat ground (step 1c), Windows x64, RFEE01 Rev 1, 2026-12-19

Since 2026-12-26 the textures come from the disc (above). `port/editor/ground.cpp` writes the ground of a flat map from nothing: a `.g` with one node, a `.gs` with one lit, one-layer
material and one opaque mesh per terrain in use, and a TPL of seven 128 × 128 RGB565 textures with mipmaps. The pictures are
computed with integers; nothing is copied from the disc. The pack holds these three files and `map.bin`. The ground
goes 28 tiles past the map on each side.

- **Read by the Python readers:** `gmodel.py` finds quads over exactly 74 × 70 tiles for an 18 × 14 map, `tpl.py` the seven
  textures, `mapdata.py` the size and terrain. Two runs gave the same bytes.
- **Unit test:** decodes the display lists on its own. Each tile is drawn once, at height 0, with the texture of its terrain.
- **In the running game** (`fe10_editor_engine_tests --flat`, twice in a row): an 18 × 14 map with all six presets and a
  64 × 64 map load, and all terrain IDs are right. The cursor stops at the four corners. In an enemy phase two enemies
  cross the field and a third one fights. The goal in the far corner of the 64 × 64 map ends the chapter. A new project starts as it is.
- **Seen in the game's pictures:** the ground lines up with the tile grid, the cursor and the move range on all four sides. No edge
  of the ground shows in the default view. The margin is dark.
- River Post test passes (twice), graphics suites 11 of 11, `ppcheck` with no edited file.

Not run: the editor window by hand, other zooms or angles of the map camera, the ground inside a battle scene (not looked at), Rev 0, macOS.

### Flat map (step 1b), Windows x64, RFEE01 Rev 1, 2026-12-19

`map.bin` written from nothing by `port/editor/map.cpp` for a 16 × 12 grid with a margin of 1. Ten sections, one model, one
placement, no roof layer. Light, fog, shader settings and the ground model are read from the player's `bmap0101`.

- **Read by `mapdata.py`:** 18 × 14, the terrain that was asked for, 進入禁止 in the margin. Three separate runs gave the same bytes.
- **In the running game** (`fe10_editor_engine_tests --flat`, 3 of 3, 41 seconds): size and all 252 terrain IDs are right; units
  stand in three corners; the cursor stops at the four corners (1,1), (16,1), (16,12) and (1,12); Nell walks to the goal in the
  corner (16,12), and the chapter ends only after Wait.
- **Seen in the game's pictures:** the ground of the yard lines up with the tiles. Outside its 14 × 10 tiles the walls and
  raised ground of `bmap0101` show, and can hide units. The move range stops at the margin.
- The River Post test still passes (2 of 2), graphics suites 11 of 11.

Not run: the new buttons in the editor window, Rev 0, macOS. Larger maps and an enemy phase: see step 1c.

### Map rules (step 1a), Windows x64, RFEE01 Rev 1, 2026-12-19

C++ readers and writers for LZ10, pack and IS containers (`port/editor/formats.cpp`), and terrain
panels of `map.bin` (`port/editor/map.cpp`).

- **On the disc's files, outside the game:** all 2,796 LZ10 files survive a rewrite (0.9995 of the original size);
  2,444 of 2,444 packs and 722 of 722 IS containers are rewritten byte-identical. Run with a throwaway driver,
  which is not in the repository. The unit tests use made-up data only.
- **Same map:** with no terrain preset, the rebuilt `bmap0101` pack equals the disc's once unpacked. The game loads it and the
  River Post test passes on it.
- **Changed ford, read by `mapdata.py`:** only `map.bin` changes in the pack, and in it only tiles (17,17), (17,18) and
  (17,19), from 石畳 to 浅瀬１ in the main and roof layers. All heights are the same. Builds in separate runs gave the same bytes.
- **Changed ford, read in the running game:** `fe10.map` gives 21 for these three tiles before and 55 after. The
  other 957 tiles have the same terrain in both sessions.
- `fe10_editor_engine_tests` passed three times out of three (70 seconds), graphics suites 11 of 11, campaign tests 3 of 3.

Not run: the terrain preset list in the editor window, a unit walking through the changed ford, Rev 0, macOS.

### Map exploration, RFEE01 Rev 0, 2026-12-16 to 2026-12-17

The [map study](../formats/maps_events.md#211-what-can-be-reused-when-building-a-map-rfee01-rev0-spot-checks)
found repeated pavement within the ground mesh and 204 additional scenery placements
on `bmap0101`. A local WebGL experiment displayed the models, painted nine manually
selected atlas regions on a 16 × 12 board and placed rotated objects. These regions
are prototype brush choices. The experiment used simplified materials, held edits in
memory and produced no FE10 map. Its disc-derived page lives outside version control.
The native editor and the checks above must work without that page.

### Live editor, 2026-12-16, macOS ARM64

Windows and Rev 1, open in this entry, were run on 2026-12-19 (above).

- [Engine integration](../../port/editor/engine_tests.cpp) passed with the local
  RFEE01 rev 0 extract. The test read back 22 HP, 6 item uses and a changed unit position
  from an unsaved snapshot. It then ran the unmodified example through the native
  reach dialogue, second deployment, battle, enemy phase and final rout.
- The window smoke test displayed 180 frames. Visual checks covered the editor's
  embedded scene, the native objective HUD, the item menu, dialogue, attack forecast,
  battle animation and EXP. A separate low-HP variant triggered the defeat line
  and result 2. This is a scripted run with real game data, without a Dolphin comparison.
- A normal offscreen boot with a fresh NAND reached frame 450 without mounting
  the editor. No files under `src/game` changed. This check covers startup only.
  The desktop host must pass both `fe10_radiant` and `fe10_campaign` to
  `host_link.py --extern-libs` as well as linking them. Otherwise generated
  stubs shadow the static libraries and abort at `Channel::open`.
- All nine graphics tests passed including ImGui gestures and project persistence.
  The editor core also passed ASan/UBSan. LLVM-MinGW cross-compiled and linked the
  editor core tests and syntax-checked the UI, host bridge and session tests.
  Native Windows testing and RFEE01 rev 1 testing remain open.

### Initial source checks, 2026-12-16, macOS ARM64

- All three standalone tests passed with warnings as errors, exceptions and RTTI disabled,
  and again under AddressSanitizer and UndefinedBehaviorSanitizer. They cover the returned
  model, the example with target checks and the command-line validation cases.
- The four example documents passed local Draft 7 schema validation. The local Luau
  compiler accepted the example entry point in a separate syntax check. No script ran.
- After adding opt-in integer syntax to the shared JSON reader, `fe10_host` (RFEE01 Rev 0)
  and `fe10_launcher` linked and all seven graphics suites passed. The host build still
  reports warnings, including duplicate libraries and SDK symbol size mismatches.
  `ppcheck` found no edited game units. No gameplay or Dolphin comparison was run.
- LLVM-MinGW 20261202 cross-compiled and linked the checker and model test for Windows
  x64. Native Windows execution is pending. The [shared CI workflow](../../.github/workflows/host-objects.yml)
  now runs the disc-independent campaign tests before the graphics dependency checkout.
