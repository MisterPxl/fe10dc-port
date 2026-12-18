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
adapter reuses existing scene and model slots. New models, campaign packaging,
Prelaunch selection, persistent saves, `--campaign` and donor importers remain open.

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
The game rebuilds its tactical terrain layer (`Map + 0x100D`) in `fn_801379F8`: main panels,
then the roof panels of closed roof objects, then each type 0x11 entry of the map object list
(`SetTerrData`), then the derived stop and wall flags. So the runtime grid equals the
`mapdata.py` roof layer, not the main layer (28 house tiles differ in `bmap0101`), and a
terrain-only change can live in the object list without touching `map.bin`: a blocked tile left
a unit's range and the blue range on screen. The range flood fill (`fn_80115AC8`) reads terrain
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

### 5. M4.3 choose a donor and validate the first slice

The [candidate comparison](EDITOR_POC_COMPARISON.md) recommends FE7 US in Lyn Hard Mode,
pending the reference and objective checks. No donor has been selected. For each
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

### Map exploration, RFEE01 Rev 0, 2026-12-16 to 2026-12-17

The [map study](../formats/maps_events.md#211-what-can-be-reused-when-building-a-map-rfee01-rev0-spot-checks)
found repeated pavement within the ground mesh and 204 additional scenery placements
on `bmap0101`. A local WebGL experiment displayed the models, painted nine manually
selected atlas regions on a 16 × 12 board and placed rotated objects. These regions
are prototype brush choices. The experiment used simplified materials, held edits in
memory and produced no FE10 map. Its disc-derived page lives outside version control.
The native editor and the checks above must work without that page.

### Live editor, 2026-12-16, macOS ARM64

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
