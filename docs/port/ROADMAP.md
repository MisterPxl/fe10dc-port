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
- [~] **Settings → Tools → Appearance** imports a background, title logo and running app icon independently. [Profile copies and defaults](MAC_APP.md#custom-artwork) work before disc setup. macOS tests covered PNG validation, persistence and restore. Verify the native picker through to import and the running icon in both processes.

### M2.3 — Polished Mod Manager UI & Crash UX

- [~] [Mods](MODS.md#launcher-mod-manager) supports toggles, drag priority, variants, conflict counts and confirmed ZIP or folder drops. [Finder installs](MAC_APP.md#finder-and-save-dialogs-2026-12-14), reordering and runtime priority passed on macOS.
- [~] [Settings → Tools → Saves](SAVE_TRANSFER.md#desktop-launcher) and [in-game Saves](SAVE_TRANSFER.md#in-game-menus) share slot selection, native pickers and transfer code. macOS imports and exports passed with synthetic saves. Legacy fallback and Advanced View retain their own dialogs.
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
- [ ] **Audio & Data Overlays**:
  - [x] `sound_us.brsar` and its external `.brstm` streams are opened through the VFS (`snd_archive.cpp`, `snd_engine.cpp`).
  - [ ] Mod creation guides for FE10 formats ([MODDING_GUIDE.md](MODDING_GUIDE.md) is the first pass; most formats in `docs/formats/` have readers but no writers yet).

**Checks (2026-12-14, macOS ARM64, RFEE01 Rev 0)** — The six graphics suites pass (`fe10_json` is new). `FE10_VFS_SELFTEST=1` passes against the real FST: buffer over a disc file, new file found by the game's lookup in any letter case, removal, re-use of the entry. A 50-second fast-forward session with three test mods loaded a `mod.json` mod (one replaced stream, one replaced data file, one new file under `overlay/`), a legacy `mod.ini` mod (one new file under `files/`), skipped the mod with a missing dependency, opened the sound archive and prepared the title stream through the VFS. Still open: a session where the game itself opens a mod-added file or plays a replaced stream, the launcher Mods screen with real packages, and the whole of M3.1 on Windows x64.

**Immediate payoff**: Balance mods, translation patches, HD texture/UI packs, custom music, custom maps, and script mods become one-click drag & drop `.zip` packages.

### M3.2 — Modding v2: Versioned Service Registry & Luau Scripting Runtime
Rather than exposing raw 32-bit Wii memory offsets or platform-dependent C++ DLLs first, build a **stable, versioned service architecture** inspired by `TwilitRealm/dusklight/src/dusk/mods/svc/` + `mods/luau_runtime`:

- [ ] **Core Generic Services** (reusable CC0 patterns from Dusklight):
  - `registry` (versioned service lookup), `config` (typed mod settings persisted in `settings.ini`), `vfs`/`overlay`, `texture`, `ui` (mods can register panels/controls in RmlUi), `save` (mod-scoped persistent data), `log`.
- [ ] **Fire Emblem Domain Services** (clean abstraction over FE10 engine internals):
  - `data`: read/modify `PersonData`, `JobData`, `ItemData`, `SkillData`, `RelianceData`, `KiznaData`, `BioData`, `TerrainData`.
  - `units`: inspect/spawn/modify live `Unit` records (stats, growth rates, inventory, skills, flags, supports, position, allegiance).
  - `map`: inspect/edit 64×64 map layers, terrain, danger zone, deployment (`dispos`), fog, chests/doors, turn & phase hooks.
  - `battle`: hooks for battle forecast, damage/hit/crit/skill activation formulas, EXP gain, level-up rolls, weapon triangle, affinity/biorhythm.
  - `events`: hook `.cmb` event script execution, dialogue messages, chapter transitions, base/prep/shop hooks.
  - `rng`: inspect/hook RNG stream cleanly (respecting rewind snapshots).
- [ ] **Embedded Luau Runtime + Type Definitions (`fe10.d.luau`)**:
  - Sandboxed, fast, strict-typed Luau scripts inside any `mod.json` package.
  - Ship `sdk/luau/fe10.d.luau` + `mods/template_mod/` so modders get full IDE autocompletion in VS Code.
  - **100% cross-platform**: a Luau randomizer, custom skill pack, difficulty overhaul, or custom chapter mod runs identically on Windows, macOS, and Linux without compiling native code.

### M3.3 — Mod Ecosystem Tooling & Optional Native Code Mods
- [ ] In-app **Mod Browser & Auto-Updater** (optional curated JSON catalog, reusing Dusklight's `mod_browser.cpp` / `updates.cpp`).
- [ ] Reference showcase mods validating the API:
  - `template_mod` (Luau starter with UI control + data hook)
  - `randomizer` (in-memory `FE10Data` + `dispos` overlay + battle/recruitment hooks)
  - `custom_skill_demo` (new skill wired through `battle` service without touching C++)
- [ ] *(Optional, only if needed)* Native C++ mod SDK (`funchook` + symbol manifest) for deep graphics/rendering hooks that exceed Luau's scope.

**Exit criterion**: External modders can author and distribute cross-platform `.zip` mods (assets + data + Luau gameplay logic + UI settings) using only `fe10.d.luau` and `mod.json`, without touching C++ or recompiling the port.

---

## Phase 4 — Fire Emblem Campaign & Multi-Game Editor (Engine Reuse)

**Goal**: Build the **editor** (Project Phase 2 in `AGENTS.md`) capable of creating new campaigns and porting other Fire Emblem games onto the FE10 PC engine, directly leveraging the Phase 3 VFS + versioned service layer.

### M4.1 — Campaign Package Format & Engine Decoupling
- [ ] Define a versioned **Campaign Package Format** (`campaign.json` + VFS root + data tables + map/event definitions + Luau rule modules) selectable from the Prelaunch screen alongside *Radiant Dawn*.
- [ ] Audit and lift hard-coded FE10 engine limits (chapter count/table sizes, fixed unit/class/item/skill ID caps, army/faction limits, map dimensions, save slot schema via extensible sidecar data).
- [ ] Establish explicit engine extension points (rule hooks via Phase 3 services) for mechanics from other Fire Emblem entries (e.g., pair-up, battalions/gambits, weapon durability vs. infinite uses, combat arts, world map / skirmishes, GBA/DS/3DS/Switch stat & growth formulas, support systems, reclassing).

### M4.2 — Core Editor Application
- [ ] Standalone desktop editor (cross-platform Windows/macOS, live-preview launch into `fe10_host --campaign <path>`):
  - **Database Editors**: Characters, Classes, Items/Weapons, Skills, Supports/Bonds, Terrain, Growths/Caps (import/export human-readable JSON/YAML ↔ compiled FE10 runtime tables or VFS buffers).
  - **Map & Deployment Editor**: Visual tile/terrain painting, 3D map preview, unit placement (`dispos`), AI profiles, chests/doors/reinforcements, victory/defeat conditions.
  - **Dialogue & Event Script Editor**: Text/message table editor (`Mess`), portrait/expression preview, structured event & cutscene scripting (`.cmb` or Luau event bridge).
  - **Asset Pipeline**: Import custom portraits, 2D icons, textures, audio (`.wav`/`.ogg` → `.brstm`), and 3D map/battle models into campaign packages.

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
