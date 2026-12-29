# Project Roadmap — FE10 Native PC Port, Modding Platform & Fire Emblem Engine Editor

This roadmap covers the evolution of [MisterPxl/fe10dc-port](https://github.com/MisterPxl/fe10dc-port) (based on [Cenzo239/fe10dc-port](https://github.com/Cenzo239/fe10dc-port)) from a working macOS/Windows native port into a **Dusklight-grade cross-platform desktop application**, a **modern modding platform**, and ultimately the **runtime foundation for a multi-game Fire Emblem editor**.

---

## Guiding Architecture Principles

1. **Cross-platform first**: Every new UI, launcher, VFS, and modding feature lives in shared C++ above **Aurora** + **SDL3** so macOS, Windows, and Linux ship identical experiences.
2. **Reuse proven CC0 foundations**: [TwilitRealm/dusklight](https://github.com/TwilitRealm/dusklight) is **CC0-1.0** (matching `fe10dc-port`) and shares the exact same Aurora + SDL3 stack. Reuse its RmlUi launcher architecture, `mod.json` package catalog, service registry, and Luau runtime patterns instead of reinventing them.
3. **Clean Engine / Platform / Content separation**:
   ```text
   Campaigns, Mods & Future Editor (Phase 4)
        │  mod.json packages + Luau scripts + asset/data overlays
        ▼
   Versioned FE10 Service Layer (Phase 3)
        │  open/closed service registry (config, vfs, texture, ui, units, map, battle, events)
        ▼
   Ported FE10 Engine (Phase 1)
        │  game code (src/game/) in 4 GB Wii window
        ▼
   Cross-Platform Shell & Runtime (Phase 1 & 2)
        │  RmlUi Prelaunch/Overlay + Aurora (Metal/D3D12/Vulkan) + SDL3 + WASAPI/CoreAudio
   ```
4. **Open/closed extensibility**: Prefer typed service registration, asset-driven definitions, and mod-local hooks over central switch/enum edits in shared core code.
5. **Bring your own game**: Never ship copyrighted assets; every build validates the user's own [RFEE01 Rev 0 or 1 disc](DISC_REVISIONS.md).

---

## Phase 1 — Cross-Platform Native Port Parity (macOS + Windows, then Linux)

**Goal**: Make Windows x64 (`win64`) reach full release parity with macOS ARM64, eliminate platform regressions, and establish automated builds and verification.

### M1.1 — Windows x64 Full Gameplay Verification
- [~] Run extended automated bot + `oracle.py` comparisons against Dolphin across Parts I–IV (1-1, 1-2 chests, 1-5 enemy phase, Part II–IV base/prep/combat, Endgame). First enemy phase of 28 chapters identical, 15 of them through turn 4 (2026-12-13, ORACLE.md); player moves and attacks replayed on 26 chapters, same random state everywhere; staves, items, trade, shops, a chest, shifting and one recruit too. Forge, Revert and all other staves but Unlock too (needs a save of 1-3).
- [x] Run full `ppcdiff.py` sweeps to confirm `0` remaining Win64 ABI (`float/int`, narrow-to-wide, `r3/x0` → `rax/rcx`) regressions. 2026-12-13: 196 dumps from 31 chapters, 6.2 million calls, 0 differences, for the functions the tool covers (battle, stats, level-up; limits in WINDOWS.md §5).
- [ ] Full interactive playthrough check on Windows: menus, battle animations, THP movies + audio sync, base conversations, shops/convoy, saves & save transfer, rewind, danger zone, mouse + Xbox/PlayStation/Switch controllers.
- [x] Fix window-close shutdown stability during active maps (D3D12 / WASAPI teardown). 116 offscreen closes, 0 failure (WINDOWS.md §5); a real window close on a map is part of the playthrough.

**Exit criterion**: Windows x64 completes the full `GAMEPLAY_VERIFY` suite with `0` diffs against Dolphin and no interactive blockers.

### M1.2 — Packaging, Mod Scripts & CI
- [ ] Port/verify enhancement mod generators (`tools/mods/` — `sharp-font`, `button-icons`, `refined-props`, `battle-models`) on Windows (Windows font discovery / TeX Gyre Pagella fallback).
- [~] Self-contained Windows distribution (`dist/Radiant Dawn/`): verify on a clean Windows machine without LLVM-MinGW installed (`fe10_host.exe`, DLLs, bundled `dtk.exe` for first-start extraction).
- [x] Add GitHub Actions CI building both macOS ARM64 and Windows x64 + running `tools/port/ppcheck.py` (ensuring `main.dol` MWCC token streams stay untouched).
- [ ] Verify macOS `tools/macos/build.sh` stays green and prepare clean upstream PRs to `Cenzo239/fe10dc-port` where appropriate.

### M1.3 — Linux x64 Support (Optional / Fast Follow)
- [ ] Reuse the ELF/POSIX layer (`os_min.cpp`, `os_rvl.cpp`) + Aurora Vulkan + SDL3 Audio/Dialogs to bring up Linux x64 (including Steam Deck).

---

## Phase 2 — Dusklight-Grade Launcher & Desktop UX (`RmlUi`)

**Goal** — Open the packaged app directly into a native, controller-friendly launcher. Keep the home screen to four actions: **Play** (or **Set up game**), **Settings**, **Mods** and **Quit**. Use native pickers for files and folders and RmlUi for the rest of the flow.

**Status (2026-12-14)** — Phase 2 remains open. M2.1–M2.7 are implemented with the verification limits below. See the [release checks](RELEASE_CHECKS.md) for the current macOS results. Track Windows and physical controllers separately in the [release checklist](#phase-2-release-checklist). A partial mark (`[~]`) means implementation or verification is still outstanding.

### M2.1 — Enable Aurora's `RmlUi` & Core UI Framework

- [x] Enable `AURORA_ENABLE_RMLUI` for desktop Aurora builds in `port/CMakeLists.txt`. The iOS build keeps it off. Windows and macOS share the [launcher document, input layer and disc checks](MAC_APP.md#desktop-prelaunch).
- [x] Adapt Dusklight's CC0 shell patterns in `port/ui/`. M2.7 extracted common controls and markup into [rml_controls.hpp](../../port/ui/rml_controls.hpp) and [ui_markup.hpp](../../port/ui/ui_markup.hpp).
- [~] The [Radiant Dawn theme](MAC_APP.md#launcher-appearance) uses a left-aligned menu, disc font, cursor and ornaments, with panoramic settings and contextual help. The macOS preview rendered these assets. M2.6 extends these styles to the secondary screens.
- [~] **Return to launcher** keeps the launcher alive during a child game session. A confirmed F1 return restored the launcher in [macOS Rev 0 tests](MAC_APP.md#session-lifecycle-checks-2026-12-14). Native fullscreen transitions remain open.

### M2.2 — Prelaunch Home Screen

- [~] **Set up game** accepts an RFEE01 Rev 0 or 1 image or extracted folder. The macOS preview rejected an invalid folder, imported a Rev 0 ISO and displayed extraction progress. The packaged app launched with the resulting files. Repeat with [Rev 1](DISC_REVISIONS.md).
- [~] **Port 1** shows the active device and supports automatic assignment, explicit selection and per-device mappings. See [desktop controller setup](INPUT.md#desktop-controller-setup).
- [~] **Shader precompilation** queues cached or bundled descriptors in the background. The launcher shows pending jobs and keeps Play available. The [Metal comparison](MAC_APP.md#cold-pipeline-precompilation) covered 15 descriptors. Repeat on D3D12.
- [~] [Launcher settings](MAC_APP.md#prelaunch-settings) and the [F1 overlay](MOD_MENU.md#desktop-settings-in-rmlui-2026-12-14) share `settings.ini`. Live volume and mute passed keyboard and mouse checks on macOS. Keep ImGui accessible through **Advanced View** for debugging.
- [~] **Settings → General → Appearance** imports a background, title logo and running app icon independently. [Profile copies and defaults](MAC_APP.md#custom-artwork) work before disc setup. macOS tests covered PNG validation, persistence and restore. Verify the native picker through to import and the running icon in both processes.

### M2.3 — Polished Mod Manager UI & Crash UX

- [~] [Mods](MODS.md#launcher-mod-manager) supports toggles, drag priority, variants, conflict counts and confirmed ZIP or folder drops. [Finder installs](MAC_APP.md#finder-and-save-dialogs-2026-12-14), reordering and runtime priority passed on macOS.
- [~] [Launcher Saves](SAVE_TRANSFER.md#desktop-launcher) and [in-game Saves](SAVE_TRANSFER.md#in-game-menus) share slot selection, native pickers and transfer code. macOS imports and exports passed with synthetic saves. Legacy fallback and Advanced View retain their own dialogs.
- [~] [Diagnostics](CRASH.md#desktop-diagnostics) is available from Session recovery and shows a matching crash report and game log when present. The [session test](CRASH.md#automated-launcher-session-test) covers failures with and without a new report.

### M2.4 — Desktop essentials

- [~] [Settings → General](MAC_APP.md#general-and-direct-launch) displays the installed revision and location. Change the image or folder, recheck the installation and review the validator's scope. Repeat the new image replacement flow with a real disc image.
- [~] Open game files, mods, saves and profile folders. Missing paths and permissions have dedicated feedback. Verify Finder and Explorer behavior on packaged builds.
- [x] Show the shader cache size and confirm a clear before the next app startup. Scratch tests verified the file list and unchanged settings and save bytes.
- [~] Direct launch is opt-in. Hold **Shift** during startup to bypass it. The session test covered bypass, invalid setup and recovery after failure. Verify the physical key on both platforms.

**Checks** — [macOS Rev 0 results](MAC_APP.md#desktop-and-recovery-checks-2026-12-14) include cancelled, rejected and successful folder replacements, settings rollback and packaged direct launch. Run `fe10_desktop_tests` with an optional extracted root to repeat the folder checks.

### M2.5 — Recovery

- [x] [Session recovery](CRASH.md#desktop-diagnostics) offers normal retry, one session without mods, confirmed graphics reset, save backups and Diagnostics. The next normal Rev 0 session loaded the test overlay again.
- [x] [Automatic backup restore](SAVE_TRANSFER.md#restore-an-automatic-backup) shows dates, save details and the destination, then verifies a safety backup before replacement. Synthetic saves and banners matched byte for byte.
- [x] [Local bug reports](CRASH.md#desktop-diagnostics) preview the redacted build information, relevant log and matching report. Save data, game files and dumps are excluded.

**Checks** — macOS scratch suites covered failures with and without a fresh report, mod order, graphics reset and cancellation, restore refusal, path redaction and the exported text. Repeat on Windows in the release checklist.

### M2.6 — Visual and audio polish

- [~] Setup, Mods, Saves, Controllers, Diagnostics, Appearance and the F1 overlay share typography, selection, spacing, help and Back behavior. Review visual readability and controller focus on both platforms.
- [x] Cursor and highlight motion, short transitions, temporary notifications, a Play transition and **Reduce motion** are available.
- [x] [Launcher audio](MAC_APP.md#launcher-appearance) has navigation cues, independent music volume and mute, with device teardown before game startup. SDL recordings checked mute and volume independently.
- [x] The local panorama loops behind a scalable title. First launch, missing media, reduced motion and custom PNGs have static fallbacks.

**Checks** — [Metal layout and session checks](MAC_APP.md#desktop-and-recovery-checks-2026-12-14) covered Play → F1 → launcher in a small window and fullscreen with macOS Spaces disabled. Native Spaces transitions, physical devices and Windows remain open.

### M2.7 — Release readiness

- [x] Extract repeated RmlUi navigation, button, list, tab, confirmation and help behavior into shared components. Preserve focus and pending settings when returning from a tool.
- [x] Run `fe10_launcher_tests`, `fe10_launcher_session_tests`, `fe10_mod_install_tests` and `fe10_save_manager_tests` in graphics CI. Extend coverage for direct launch, recovery and appearance changes.
- [x] Refresh setup, controls, customization, recovery and packaging instructions. Record the build, platform, disc revision, results and remaining limitations for each release check.

**Checks** — [Five local suites and the packaged Rev 0 session](RELEASE_CHECKS.md) passed on macOS ARM64. The app ran with a fresh profile and developer paths blocked. The game returned to Play with exit status 42. A clean-machine test and Windows validation remain open.

### Phase 2 release checklist

**macOS and shared flows**

- [ ] Repeat the complete first-run path with [RFEE01 Rev 1](DISC_REVISIONS.md). Recheck Rev 0 after the final UI changes.
- [ ] Exercise native fullscreen, minimize, restore, return, relaunch and quit. Import each PNG through the native picker, restart, verify the running icon and restore defaults.
- [ ] Verify [signed iCloud sync](MODS.md#cloud-saves-item-16-2026-11-19) using backed-up copies of real saves. The local provider override only tests the transfer logic.

**Windows x64**

- [ ] Run the [packaged Windows checklist](WINDOWS.md#phase-2-launcher-validation-still-required) with a fresh profile. Cover disc import, Explorer drops, mod order, appearance, save transfer, F1 settings, fullscreen, session return and crash recovery.
- [ ] Compare cold D3D12 startup with and without a descriptor seed. Record queued jobs and confirm Play remains available.

**Physical controllers on both platforms**

- [ ] Test two devices, automatic and explicit Port 1 selection, button and axis remapping, disconnect and reconnect. Verify Xbox, PlayStation and Switch prompts, keyboard handoff and focus through setup, launch and return.

**Exit criterion** — On both Windows and macOS, a new user can double-click the packaged app, select a disc, configure a controller, install a ZIP mod and enter the game without a terminal or platform-specific workarounds. Record the results before closing Phase 2.

**Optional follow-up** — Configuration profiles, launcher localization, update notifications, a changelog, play statistics, extra theme presets and a credits screen can follow independently. Advanced mod profiles and automatic mod updates belong with Phase 3.

---

## Phase 3 — Community Modding Platform

**Goal**: Turn `fe10dc-port` from a single-game port with static overrides into an open, cross-platform Fire Emblem modding ecosystem where **one mod package works identically on Windows, macOS, and Linux**.

### M3.1 — Modding v1: Package Manifest & Full Virtual File System (VFS)
- [x] **`mod.json` Package Format** ([MOD_FORMAT.md](MOD_FORMAT.md); adapted from Dusklight, keeping backward compatibility with legacy `mod.ini` and bare Dolphin `tex1_*` packs):
  - Metadata: `id`, `name`, `version`, `author`, `description`, `min_port_version`, `dependencies`, `conflicts`, `load_order`, `variants`, `update_url`.
  - A mod with a missing, outdated or switched-off required dependency, or a `min_port_version` above the port's, does not load. Conflicts are warnings. `update_url` and `runtime` are stored for M3.3 and M3.2.
- [x] **Prioritized Virtual File System (VFS)** in `port/rvl-extra/dvd_rvl.cpp` ([VFS.md](VFS.md), `port/include/fe10/vfs.hpp`):
  - Explicit user-controlled load order (launcher Mods screen), with manifest hints for mods the user has not placed.
  - **In-memory buffer overlays** (`fe10::vfs::add_buffer(disc_path, bytes)`) so runtime tools/randomizers can patch `FE10Data.cms`, `Mess/*.m`, `Scripts/*.cmb`, or maps without writing modified disc files to disk. C++ only until the M3.2 services expose it.
  - **Virtual / new files** beyond the original `fst.bin` entries, from a mod's `files/` or `overlay/` folder or from a buffer. New folders are not directory entries.
  - Clean reload on return-to-Prelaunch: every game session is a child process of the launcher, so the mod set is read again at each Play.
- [x] **Audio & Data Overlays**:
  - [x] `sound_us.brsar` and its external `.brstm` streams are opened through the VFS (`snd_archive.cpp`, `snd_engine.cpp`).
  - [x] Mod creation guides for FE10 formats ([MODDING_GUIDE.md](MODDING_GUIDE.md) is the first pass; recipes with writers for the data tables, messages, unit placement, map packs, pictures and music streams, tested in game on 2026-12-19). Still without a writer: `.cmb` scripts (only small patches), the grid of `map.bin`, the sound archive and label tables, UI layouts, models.

**Checks (2026-12-14, macOS ARM64, RFEE01 Rev 0)** — The six graphics suites pass (`fe10_json` is new). `FE10_VFS_SELFTEST=1` passes against the real FST: buffer over a disc file, new file found by the game's lookup in any letter case, removal, re-use of the entry. A 50-second fast-forward session with three test mods loaded a `mod.json` mod (one replaced stream, one replaced data file, one new file under `overlay/`), a legacy `mod.ini` mod (one new file under `files/`), skipped the mod with a missing dependency, opened the sound archive and prepared the title stream through the VFS. Still open: a session where the game itself opens a mod-added file or plays a replaced stream, the launcher Mods screen with real packages, and the whole of M3.1 on Windows x64.

**Immediate payoff**: Balance mods, translation patches, HD texture/UI packs, custom music, custom maps, and script mods become one-click drag & drop `.zip` packages.

### M3.2 — Modding v2: Versioned Service Registry & Luau Scripting Runtime
Rather than exposing raw 32-bit Wii memory offsets or platform-dependent C++ DLLs first, build a **stable, versioned service architecture** inspired by `TwilitRealm/dusklight/src/dusk/mods/svc/` + `mods/luau_runtime` ([SERVICES.md](SERVICES.md), [SCRIPTING.md](SCRIPTING.md)):

- [x] **Core Generic Services** (reusable CC0 patterns from Dusklight; `port/include/fe10/svc.h`, `port/mods/`):
  - [x] `registry` (versioned service lookup: ID, major, minor), `config` (typed mod settings persisted in `settings.ini`), `vfs` (files, in-memory buffers, the mod's `res/`), `storage` (mod-scoped persistent files), `log`, `host`.
  - [x] Mod settings in the launcher: a manifest's `settings` list becomes controls on the Mods screen and is readable by the script through `config` ([MOD_FORMAT.md](MOD_FORMAT.md)). Free-text settings are read-only there.
  - [x] `texture` (a script replaces textures through Aurora), `ui` (a mod's own panel in the launcher's Mods screen, declared in `mod.json`, with status values a script stores), `save` (data tied to a save slot, host files only, [MOD_SAVES.md](MOD_SAVES.md)).
- [x] **Fire Emblem Domain Services** (clean abstraction over FE10 engine internals; `port/include/fe10/svc_fe.h`):
  - [x] `data`: read `PersonData`, `JobData`, `ItemData` by index or ID string, and write a whitelist of their plain numeric fields in the runtime tables (done). Read-only tables `SkillData`, `TerrainData`, `RelianceData` (+ partners, `RelianceParam`), `KiznaData`, `3SukumiData`, `BioData` (+ `BioParam`) read by byte swaps: 142 skills, 199 terrain, 71 supports / 5,041 partners, 46 bonds, 27 triangle, 10 + 5 biorhythm records, 0 mismatches against `fe10data.py` in Rev 0 (2026-12-17; one bond whose IDs name no person is kept, `docs/port/SCRIPTING.md`); Since 1.3 (lot A2, 2026-12-18, Rev 0): flag writes with bit-mask whitelists (item `flags_hi`/`flags_lo`/`effective_vs_rt`, job `class_types_rt`), reference writes storing the game's own pointer (job `prev_job`/`next_job`/`alt_job`, person and job skill slots) and new message-ID texts at stable window addresses (`name_msg`/`help_msg`). In game: a job flag written mid-battle tripled the next forecast's weapon might (10 -> 20) through the game's effectiveness check, a new `name_msg` text showed as the unit name in the game's unit window, and the written records differ from `fe10data.py` in exactly the written fields (`tools/port/script_checks/a2`). Explicitly deferred: writes to the read-only tables, `natural_weapon`/person `job`/`extra_skill` (no reader traced), and new records (no-go for reallocation, [SERVICES.md](SERVICES.md#new-records-spike-no-go)).
  - [x] `game`: tables loaded, chapter, phase, turn, and `on_chapter` / `on_turn` / `on_phase` callbacks (polled each frame).
  - [x] `units`: read live units (IDs, side, level, EXP, HP, position, flags, stat gains, inventory) and unit by tile; write HP, EXP, stat gains and an item's uses; `units.stats` gives max HP and the current stats through the game's own getters, which only read (done). Items (give through `unitAddItemAndEquip`, take through `unitRemoveItemSlot`, equip through `unitEquipItem` after `unitCanUseItem`), skills (list, capacity, add `skillTableAddRecord` / remove `skillTableRemoveKey` with our own slot, six-shown and capacity checks) and support points (read, level, write) in 1.4, verified in game in the prologue (status screen, forecast, Battle Save read by `savegame.py`, resume; `tools/port/script_checks/b1/check.sh`) (done). Move (the event command UnitSetPos: `unitSetTilePosition` + the game's layer rebuild `mapUnitsAndFogRefresh`), spawn (the dispos loader's reinforcement path: free-pool unit, `unitMoveToStateList`, constructor `unitInitFromSpawnRecord`, model `unitModelStart`) and remove (UnitEscape: `unitLeaveField`) in 1.5, inside the playable area only, verified in game in the prologue (screenshot, `map.unit` / `units.at`, the spawned enemy struck in the enemy phase, two rewinds, Battle Save read by `savegame.py`, resume; `tools/port/script_checks/b2/check.sh`) (done; limits in SCRIPTING.md "Open points").
  - [x] `map`: size, terrain id and unit per tile; 1.1 (2026-12-17, prologue, Rev 0, verified in game by `tools/port/script_checks/c/check.sh`): terrain overrides through the game's own list (a blocked tile left a unit's range and the screen's blue range), the game's range and danger zone, fog mode, visibility and `SetSight`, the map object list, dispos groups (equal to `dispos.py`); no extra turn/phase hook (`game.on_phase` runs before the AI). Since 2026-12-19 `on_deploy` reads and changes each unit record the game takes from a placement file (person, class, level, items, skills, AI, stat changes, position; hook in `rP chapterDataFind`), and doors and chests of a real map were opened (`script_checks/g`, `h`).
  - [x] `battle`: `on_levelup_gain` rule hook over the existing level-up hook, and `on_forecast` to read and replace a strike's attack, defence, speed, hit, avoid, crit and the two rolled rates (done; one `TARGET_PC` line in `rB fn_80027AE0.cpp`, `ppcheck` identical). `on_damage` replaces the damage of a strike that hit (`rB skillsResolveAndAmendDamage`) and `on_exp` the EXP of a battle (`rO menuDescInitPlateTable`, `CalcExp`) (done). Lot D1 (done, verified in game on Rev 0 with `tools/port/script_checks/d1/run.sh`): `on_strikes` and `on_follow_up` for the preview and the resolved battle (`blowCountDecide`, `battleExchangeRun`, `battleBlowCountForSide`; the dump's battle log showed the handler's strike counts), `on_triangle` (`weaponTriangleBonus`), `on_affinity` (`unitSupportBonusApply`, `battleStatsAffinityBonusFill`) and `on_biorhythm` (`unitBiorhythmBonus`). `on_strike` (final damage of every strike, misses included, `rB battleBlowResolve`) and `on_skill` (skills a strike logs, observation) (done, verified in game 2026-12-17: Wrath, miss damage 1 changed the HP); `on_counter` (`rB battleCounterBlowResolve`) and `on_staff_exp` (`rO battleStaffExpAward`) followed. Since 2026-12-19 `on_proc` decides a skill roll (`rB skillsResolveAndAmendDamage`, `wip/fn_80027D9C`; the game's random draw is made either way) and `on_action_exp` the EXP of Sacrifice and other actions; Counter, staff EXP, Sacrifice and a nullified strike were reached in game (`script_checks/g`, `h`). Limits in SCRIPTING.md, Open points.
  - [x] `events`: `on_talk` observes a conversation's text, `on_event` the start and end of `.cmb` event functions (kind, index, script) (done, read-only; hooks in the `TARGET_PC` blocks of `scriptVmPushFrame` and `scriptVmRun`). Lot E1 (verified in game, prologue, Rev 0, `script_checks/e1`): `on_trigger` skips an event that is not mandatory (hook in `eventCallerStep`; mandatory = flag, after_action, retreat/defeat kinds or code naming a `gf_` flag; skipped flag-guarded events fire again), `get` / `set_param` read and change plain trigger parameters, `on_chapter_start` / `on_chapter_end` around the chapter script load and unload (`chapterScriptAndMessageLoad`, `displayCloseReleaseResources`). Lot E2 (verified in game, prologue start, Rev 0, `script_checks/e2`): `register_builtin` adds a `Mod_*` builtin that `.cmb` scripts call by name (sentinel handle `0xFE10xxxx` in the game's builtin table, inserted at the end of `scriptPoolsCreate`; branch in `scriptVmCallNative`); arguments, results and an unregistered name checked against a C0101 patched with `cmb.py`'s writer. Lot E3 (verified in game, New Game to the first base before Part 1 chapter 4, Rev 0, `script_checks/e3`): `message` / `set_message` read and change a loaded message in the game's name registry, `patch_messages` patches a `Mess/*.m` file through a VFS buffer before it loads, `on_base` / `on_preparations` / `on_shop` (hooks in rR `fn_801D0A40.cpp`, `fn_801D35A0.c`, `fn_801D3674.c`, rC2 `fn_80058604.cpp`, `fn_80059704.cpp`), `shop_stock` / `set_shop_stock` for the base Armory and Shop (equal to `fe10data.py` for C0105). Deferred: forge, second-hand and preparations shops; showing a message box from a script.
  - [x] `rng` 1.1: read the state; per-mod seeded stream kept in `fe10.save` data and rewind snapshots, `advance` on the game stream (warns that the Dolphin comparison no longer holds), observe-only `on_draw` (not the AI thread's draws). Verified in the prologue (Rev 0, macOS, `tools/port/script_checks/f/check.sh`).
- [x] **Embedded Luau Runtime + Type Definitions (`fe10.d.luau`)**:
  - [x] Sandboxed Luau 0.750 (MIT, fetched at configure time by pinned archive hash; `FE10_LUAU`), one VM per mod, `"runtime": "fe10.luau@1"` and `res/main.luau`, 64 MiB memory cap, time budget per call, `require` for `fe10.*` modules and for files below `res/`.
  - [x] `sdk/luau/fe10.d.luau` + `sdk/examples/template_mod/`. Checked on 2026-12-18 with `luau-analyze` built from the pinned Luau 0.750 sources and patched locally to load the definitions file (luau-lsp was not available): every example and check mod typechecks against it with no unknown field and no arity mismatch (the remaining reports are nil handling in the check mods' own code). Not checked in luau-lsp itself.
  - [x] **Cross-platform**: macOS ARM64 and Windows x64 build and run it ("Windows x64 checks" below). The code of 2026-12-19 was not run on macOS.

**Checks (2026-12-14 and 2026-12-15, macOS ARM64, RFEE01 Rev 0)** — Seven graphics suites pass (`fe10_services` is new: registry, generic services, settings injection, path escapes; the launcher and installer suites cover manifest settings). Runtime, one fast-forward session with script test mods: 47 script-side checks passed and none failed (modules, read-only sandbox, `require` rules and cycles, config and manifest settings, buffers and new files, `res/` and storage escapes); a mod looping forever inside `pcall` was stopped by the 5-second start budget, one allocating without end by the memory cap, one raising in `on_update` was stopped while the others kept running, each stopped mod lost its buffers, a mod naming another runtime did not load, and `sdk/examples/template_mod` and the four examples of SCRIPTING.md ran. `fe10.data`: every record read by a script matched the Python reader `tools/formats/fe10data.py` (461 persons, 171 jobs, 296 items, 61,762 field values, 0 mismatches). `fe10.units`, `fe10.map`, `fe10.game`, `fe10.rng`, in the prologue map reached by scripted input: 7 units (133 field values, 3 items), the 32x30 terrain and unit layers and the random state matched the port's own state dump of the same frame, chapter 1 / phase 0 / turn 1 were read, and `units.set` of HP and EXP showed in a later dump with the game still running. `battle.on_levelup_gain`: dispatch, chaining, clamping and failure handling through `FE10_SCRIPT_SELFTEST=1`. Second prologue run: `on_chapter(1)` and `on_turn(1)` fired once each at the update where the script's own polling saw the change; three `on_talk` texts arrived; a negative stat gain and an item's uses written by a script showed in the state dump; after `data.set` on one field per table, the full comparison with `fe10data.py` differed in exactly those three values and the game kept running with them. Battles reached by scripted input: 13 `on_forecast` calls; for one battle the 20 values a script saw equalled the state dump; a handler forcing the two rates showed in the dump and the battle ran to its end (the outcome was the same as without it, so an effect on an outcome is not shown); enemy units (`side` 1) were read. Reference mod `sdk/examples/growth_randomizer`, written from the docs alone: 187 characters changed within its bounds, sums kept, every other person field equal to `fe10data.py`, same seed reproducible. Still open after the in-game checks below: a handler failing mid-battle, the Mods-screen controls seen in the window, a script mod installed through the launcher, luau-lsp with the definitions file, Rev 1, and running on Windows x64.

**In-game checks (2026-12-15, macOS ARM64, Rev 0)** — `tools/port/script_checks/run.sh` plays scripted input (New Game, the prologue and its tutorial maps, Wait, map menu > End, then the enemy phase) with a check mod logging `PASS`/`FAIL`, and closes through `FE10_CLOSE_FRAME` (the window-close path): 6 of 6 checks pass in mode 0 (observe only), 9 of 9 in mode 1 (with changes). `host.on_shutdown` ran at the clean quit. `game.on_phase` fired at the end of turn 1 with 3, 1, 2, then 0 with `on_turn(2)`, each equal to `game.state().phase`. `units.set(exp = 99)` on Micaiah made her next fight a real level-up: 8 `on_levelup_gain` calls (level 2, her growths), and her `gain_*` afterwards equalled the logged gains without a handler and 2 for every stat with a handler returning 2. `data.set` adding 5 to every item `might` raised the forecast attack of both sides from 10 to 15. An `on_forecast` handler forcing the rates changed the outcome: the bandit fell (25 -> 0 HP) and Micaiah took no damage, against 25 -> 15 and 15 -> 7 without it. Second pass (same day, same runner, after `units.stats`, `on_damage`, `on_exp` and `on_event`): 10 of 10 checks pass in mode 0 and 13 of 13 in mode 1. `units.stats` of 11 units equalled person base + job base + gains, capped at the job cap, computed by `tools/formats/fe10data.py` (110 of 110 values; no unit had item, aura or biorhythm bonuses). `on_damage`: for 5 strikes the defender's HP after the animation equalled the hook's `defender_hp` minus the damage (the whole battle is computed before its animation); replacing a 45-point crit with 3 left the bandit at 22 of 25. `on_exp`: 4 battles, the EXP gained (a level-up counted as 100) equalled the hook's value; returning 50 gave 50. `on_event` in C0101.cmb: turn (kind 3), after_action (7), unit_action (15) and battle_talk (9, ended 630 frames later with its dialogue), 8 begins and 8 ends; none seen in the tutorial maps. `ppcheck`: the four edited game files are identical. Seen on the way: the same changes applied during the tutorial maps (chapter 80) broke the tutorial (an enemy it expects to survive died) and the session stalled there; two control runs with the same input rolled different gains for two stats (not investigated).

**Generic services checks (2026-12-15, macOS ARM64, Rev 0)** — `fe10.save`, `fe10.texture`, `fe10.ui`: the seven graphics suites pass (`fe10_services` gained texture, save and ui cases with a fake renderer backend and a simulated NAND; `fe10_launcher` and `fe10_mod_install` gained the panel parser, the status file reader and the panel page). NAND trace of a New Game and a Battle Save: the file menu reads all 12 slot blocks whole, a real load reads into `lbl_804CBFD0`, a save writes the whole 0x18000 block in one safe open ([MOD_SAVES.md](MOD_SAVES.md)). Game session 1 (New Game, prologue, Battle Save) with a check mod: `save1.bin` and `suspend1.bin` written, the game's reload of slot 1 gave the value back through `on_load`, `FE10_US.dat` CRCs valid with `savegame.py`; the panel value file written. Session 2 (that NAND as template, the sidecars copied, Resume Chapter): `on_load suspend 1` and the value of session 1 read back without being set again. `texture.replace` with `tex1_128x128_$_14.png` (a red 64x64 PNG from the mod's `res/`) turned the 128x128 CMPR textures of the resumed prologue map red (awnings, barrels, a unit) in the screenshot; a name with a non-hex hash was refused by Aurora's parser. Not checked: the launcher panel in the real window, the file menu's copy and erase, Rev 1, Windows.

**Rewind and save checks (2026-12-15, macOS ARM64, Rev 0)** — `tools/port/script_checks/rewind_save.sh` (New Game by scripted input, then `FE10_BOT`; the bot signals the check mod by setting the RNG to a marker value). Rewind on, unlimited uses. A script write on the free cursor (`units.set` HP and EXP, `data.set` might) became its own rewind step; rewinding to it kept the writes, one step further back undid `units.set` (HP 15 -> 19, EXP 42 -> 0) and kept `data.set` (might 13; the tables are not in the snapshot). A Battle Save after a second write held the written HP and EXP in the suspend slot (`savegame.py`, CRCs valid), and a second session that resumed it read them back, with the might back at the disc value. No soft reset to test: the Wii's (`OSRestart`) is a stub in the port and "Return to launcher" ends the process. Not run: writes outside the free cursor, Rev 1, Windows.

**Windows cross compile check (2026-12-15, from macOS)** — After rebasing on `feature/launcher` `a474a38`, the 20 C/C++ files the M3 commits touch (all of `port/mods/`, the VFS and sound files, `settings.cpp`, `mods.cpp`, `gameplay.cpp`, `os_rvl.cpp`, the launcher mod files and their tests, `rB fn_80027AE0.cpp`) pass `-fsyntax-only` with LLVM-MinGW 20261202 `x86_64-w64-mingw32-clang++` and the flags of `build/ci-gfx`, so the `_WIN32` branches parse and type-check; no new warning. Not covered: the Luau library itself, the Windows link (`host_link.py`, `FE10_EXTERN_LIBS`), the suites and any run. The macOS build, the seven suites, `ppcheck` against `a474a38` (1 unit identical) and a fast-forward session with `growth_randomizer` and both self-tests passed after the rebase.

**M3.2 domain services checks (2026-12-17 and 2026-12-18, macOS ARM64, RFEE01 Rev 0)** — The lots of [DOMAIN_SERVICES_PLAN.md](DOMAIN_SERVICES_PLAN.md) were built in separate worktrees and merged one at a time into `feature/domain-services` (A1, C, B1, D1, D2, A2, E1, B2, F, E2, E3). After every merge: the build, the graphics suites (10 on `feature/editor`, with `fe10_fe_logic`), `ppcheck` on the merged game files (every edited unit identical), `run.sh` in both modes, `rewind_save.sh` (equal to the 2026-12-15 values) and every check mod merged so far in both modes. Final pass after the branch was rebuilt on `feature/modding` (2026-12-18, without the Phase 4 editor it was first built on): build, 8 of 8 suites (the other two were the editor's), `ppcheck` against `feature/modding` (19 edited game units, identical), `run.sh` 10/10 (rerun once, see below) and 13/13, `rewind_save.sh` equal, and every check mod in both modes: a1 22/22, a2 24/33, b1 17/33, b2 20/49, c 13/26, d1 12/14, d2 7/8, e1 6/8, e2 9/16, e3 26/41, f 35/35, z 72 (both modes), no FAIL (z after the change below). Each lot's own check compares with an independent reader or with what the game shows: `fe10data.py` (data tables, flags and references, shop lists), `dispos.py` and `mapdata.py` (map and units), `savegame.py` (Battle Save and resume), `cmb.py` (event headers, the patched `.cmb` of E2), `mess.py` (messages), the state dump and screenshots. Runs that printed nothing were rerun once and passed (seen for a1, d1, d2 and `run.sh` mode 0). `run.sh` prints its checks from `host.on_shutdown`, which runs only when `quitClean` parks the game thread; under `FE10_FAST` it often does not (every close during the tutorial map load at the old end frame 32000, about 1 in 8 at the new default 31450; also with a binary without the merges; SERVICES.md, "Threading and shutdown"). Lot Z (`tools/port/script_checks/z/check.sh`): a handler failing mid-battle stops its mod once, nothing of that mod runs afterwards and the battle ends as without the failure (who is alive, tiles, levels, EXP and items at turn 2; HP there is not compared, because an enemy hit in the enemy phase varied between runs of the same mode: Edward 11 or 15); the four `side = 1` units agree across the services and with `dispos.py` and `fe10data.py` (SCRIPTING.md Open points). `-fsyntax-only` with LLVM-MinGW 20261202 `x86_64-w64-mingw32-clang++` on the 52 C/C++ files these lots touch (game files with `-fgnuc-version=4.2.1` as `host_sources.py` adds on Windows): all pass; the one new warning (a `/*` in a comment of `svc_fe.h`) was fixed. This is not a Windows build or run. `fe10.d.luau`: see the runtime line above. Not run: Rev 1 (no Rev 1 extract on this machine), Windows, and each lot's "Not run" list in SCRIPTING.md Open points.

**Windows x64 checks (2026-12-19, RFEE01 Rev 1, LLVM-MinGW)** — The branch builds with the Luau runtime and the 8 graphics suites pass. The check scripts (now bash, with `lib.sh`) run on Windows; the bots wait for menus instead of frames where Rev 1's timing differs. Every check mod in both modes, no failed check left: a1 22/22, a2 24/33, b1 17/33, b2 20/49, c 14/26, d1 12/14, d2 7/8, e1 6/8, e2 9/16, e3 26/41, f 35/35, z 72, `rewind_save.sh` equal to the macOS values. Some checks needed a correction, not the port: a2, d1 and d2 printed their results only at a clean quit, which `FE10_FAST` does not always give; f compared with one session without the mod, while a session makes the prologue's bandits at one of two points of the random stream with or without a mod. New hooks `map.on_deploy`, `units.on_side`, `battle.on_proc`, `battle.on_action_exp` (seven game files, `ppcheck` identical): `script_checks/g` on the prologue (12 and 14 checks: every deployed record equal to `dispos.py`, changed enemies, Counter, a nullified strike, Sacrifice's EXP) and `script_checks/h` on a resumed 1-4 (4 and 13: doors and chests of the map file opened and closed, fog, staff EXP). Example mods: `script_checks/examples`, 34 checks in eight sessions on the prologue and 1-5 (SCRIPTING.md, "Example mods"). File writers: `script_checks/formats` builds a package from the disc with `tools/formats/*.py` and the game plays it: unit placement, `FE10Data.cms`, a message, a repacked `map.cmp`, the file menu's pictures, a looping music stream. One session in about a hundred crashed, 9 seconds in, in the D3D12 renderer: a race in Dawn, fixed the same day by `0009-d3d12-device-lock.patch` ([WINDOWS.md](WINDOWS.md)); the counts above are from before that patch. Not run: the new code on macOS, Rev 0 on Windows, a mod installed through the launcher's window, `h` without a save made by playing.

### M3.3 — Mod Ecosystem Tooling & Optional Native Code Mods
- [ ] In-app **Mod Browser & Auto-Updater** (postponed on 2026-12-19, design not started; optional curated JSON catalog, reusing Dusklight's `mod_browser.cpp` / `updates.cpp`).
- [x] Reference showcase mods validating the API:
  - [x] `template_mod` (Luau starter with a setting and an update callback)
  - [x] `randomizer`: `sdk/examples/growth_randomizer` (character growths in the runtime tables) and `sdk/examples/randomizer` (enemies of every map through `map.on_deploy`, weapon triangle, stats of characters who join; no game file in the package).
  - [x] `custom_skill_demo`: a new skill in Luau only, on a skill record the game does not use.
- [ ] *(Optional, only if needed)* Native C++ mod SDK (`funchook` + symbol manifest) for deep graphics/rendering hooks that exceed Luau's scope.

**Exit criterion**: External modders can author and distribute cross-platform `.zip` mods (assets + data + Luau gameplay logic + UI settings) using only `fe10.d.luau` and `mod.json`, without touching C++ or recompiling the port.

---

## Phase 4 — Fire Emblem Campaign & Multi-Game Editor (Engine Reuse)

**Goal** — Design and port tactical RPGs inside the native Radiant Dawn engine. The editor must let designers work with real 3D scenes, units, battle rules, events, UI and progression. A campaign is the portable source for a game. Manual authoring comes first, then game-specific importers.

**Status (2026-12-22)** — Detailed state: [PHASE4_NEXT.md](PHASE4_NEXT.md) and [M4_HANDOFF.md](M4_HANDOFF.md). A blank project now builds a flat, playable map of its own (M4.2a), with heights, deep water, cliffs and scenery from the player's disc (M4.2b, M4.2c, tests on Windows x64, Rev 1). The four engine spikes answered yes: added records, chapters in a row, Seize, lasting army and saves. Campaigns in format 2 are packaged, installed from the launcher and played with their own saves; a person played The River Post this way on Windows (2026-12-20). Editing in the 3D view (M4.2e) is met on macOS, and Campaign Studio makes, edits, plays and packages format 2 campaigns. Open: macOS runs of the installed campaign, M4.2d, the database and event editors, and the first imported title.

**Resume at M4.2d** on `feature/editor`: Across the ford rebuilt on a blank map and played into The Beacon. Then [M4.2e](EDITOR_PLAN.md#m42e-editing-in-the-3d-view): its spike answered yes (2026-12-21, macOS): the running host reloads a rebuilt map and unit tiles in about 50 ms. Edit mode followed (no turn, no input, units standing still), used by Campaign Studio's Scene view, then the free camera with the host's matrices on each frame, picking, the pointer tools in the Scene view and the grid under it. All six steps are done and the user edited, saved, reopened and played a new campaign with the mouse on macOS (2026-12-22).

### M4.1 — Campaign Package Format & Engine Decoupling
- [~] Define a versioned **Campaign Package Format**. The [example project](../../sdk/campaigns/river-post/) covers `campaign.json`, data, maps, placements, dialogue, objectives, overlays and optional Luau modules. The reader, writer and first preview adapter work. The release builder and Prelaunch selection alongside *Radiant Dawn* remain open.
- [~] Audit and lift hard-coded FE10 engine limits. [Initial constraints](EDITOR_PLAN.md#engine-constraints) and optional projection checks cover the grid, chapter history, terrain IDs, live slots, inventory and selected numeric fields. Table consumers, factions, save extensions and lifting limits remain open.
- [ ] Establish explicit engine extension points (rule hooks via Phase 3 services) for mechanics from other Fire Emblem entries (e.g., pair-up, battalions/gambits, weapon durability vs. infinite uses, combat arts, world map / skirmishes, GBA/DS/3DS/Switch stat & growth formulas, support systems, reclassing).

### M4.2 — Core Editor Application
- [~] Standalone desktop editor (Windows/macOS). A private child process supplies live frames for editing and play. The packaged `fe10_host --campaign <path>` path remains open.
  - **Database Editors**: Characters, Classes, Items/Weapons, Skills, Supports/Bonds, Terrain, Growths/Caps (import/export human-readable JSON/YAML ↔ compiled FE10 runtime tables or VFS buffers).
  - **Map & Deployment Editor**: Visual tile/terrain painting, 3D map preview, unit placement (`dispos`), AI profiles, chests/doors/reinforcements, victory/defeat conditions.
  - **Dialogue & Event Script Editor**: Text/message table editor (`Mess`), portrait/expression preview, structured event & cutscene scripting (`.cmb` or Luau event bridge).
  - **Asset Pipeline**: Import custom portraits, 2D icons, textures, audio (`.wav`/`.ogg` → `.brstm`), and 3D map/battle models into campaign packages.

#### Native 3D map editor — increments

The [implementation plan](EDITOR_PLAN.md#native-map-editor) tracks the work in order. The existing **Layout** grid records design intent. The **Scene** viewport shows what the engine actually loads.

- [x] **M4.2a · Native map generation.** *(2026-12-19: flat 16 × 12 map from a blank project, ground written from nothing, two builds identical; Windows x64, Rev 1.)* Build `map.bin` and its `map.cmp` archive locally, mount the result through the preview VFS and load a new, bounded flat map in `fe10_host`. Check the rendered ground, terrain, cursor and deployment against the source.
- [~] **M4.2b · Terrain and elevation.** *(2026-12-20: works in tests on Windows x64, Rev 1; 2026-12-21: also on macOS ARM64, Rev 0. Not used by a person yet.)* Paint surfaces, adjust heights and build cliffs, a river and a ford. Update visual geometry and tactical panels together. Verify the crossing with native movement and pathfinding.
- [~] **M4.2c · 3D scenery.** *(2026-12-20: 21 models, works in tests on Windows x64, Rev 1; 2026-12-21: also on macOS ARM64, Rev 0. No thumbnails.)* Browse models from the verified local installation. Place, rotate, move and delete objects with their footprints and terrain effects. Check the result after undo, save, reopen and play.
- [~] **M4.2d · Playtest an original map.** *(2026-12-21: `--ford` engine test passes on macOS ARM64, Rev 0: crossing, battle, goal, The Beacon, moved ford, defeat. Not yet Windows, not yet built by a person.)* Build [Across the ford](../../sdk/campaigns/river-post/chapters/crossing.json) from a blank map in Campaign Studio. Play through the crossing and into The Beacon. Check victory, defeat, AI, battle and return to editing on Windows x64 and macOS ARM64.

- [x] **M4.2e · Editing in the 3D view.** *(Decided by the user, 2026-12-21; met on macOS 2026-12-22, Windows not checked.)* The Layout tools (select, paint, place, goal, height, scenery) become pointer modes in the engine's own 3D view, as move, rotate and scale are in a game engine. Real models instead of icons, a free camera, picking from the host's matrices and updates without a restart. The grid stays as a secondary view. [Plan](EDITOR_PLAN.md#m42e-editing-in-the-3d-view).

**Map milestone** — A designer can change the ford with the mouse in the 3D view, save, reopen and play the changed route in RD without editing a binary or changing the disc extract. The River Post is the original test campaign. The imported game and its save/load checks remain a separate M4.3 deliverable.

### M4.3 — First Non-FE10 Prototype Campaign (Validation)
- [ ] Port a vertical slice (Prologue + Chapter 1: units, classes, items, map, dialogues, battle rules, save/load) of another Fire Emblem title onto the FE10 engine using **only the editor + campaign package + Luau rule modules**.
- [ ] Document every engine gap discovered and feed it back into the versioned service layer before scaling to full-game conversions.

**Exit criterion**: A non-FE10 Fire Emblem chapter can be authored in the editor, packaged cleanly without copyrighted FE10 assets, selected from the Prelaunch screen, and played end-to-end with saves on both Windows and macOS.

---

## Summary Timeline & Dependencies

| Phase | Focus | Primary Dependencies | Key Milestone Output |
|---|---|---|---|
| **Phase 1** | Windows x64 parity, CI & packaging | Current `win64` branch | Feature-complete, verified macOS + Windows builds |
| **Phase 2** | Dusklight-grade `RmlUi` Launcher & UX | Aurora `RmlUi`, Dusklight `src/dusk/ui/` (CC0) | Packaged launcher, setup, customization, mod and save management, recovery |
| **Phase 3** | Modding Platform (VFS + Services + Luau) | Phase 2 UI, Dusklight `mods/svc` + `luau_runtime` (CC0) | Cross-platform `mod.json` + VFS + `fe10.d.luau` modding SDK |
| **Phase 4** | Multi-Game Fire Emblem Editor | Phase 3 VFS + Versioned FE10 Services | Campaign package format, visual editor, first non-FE10 playable slice |
