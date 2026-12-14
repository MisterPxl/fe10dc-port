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

**Goal**: Clicking `Radiant Dawn.exe` / `Radiant Dawn.app` opens a polished, controller-first native GPU launcher (no OS popups, no terminal required) matching Dusklight's UX quality.

### M2.1 — Enable Aurora's `RmlUi` & Core UI Framework
- [x] Enable `AURORA_ENABLE_RMLUI` for desktop Aurora builds in `port/CMakeLists.txt`. The iOS build keeps it off.
  The Windows and macOS launcher shares the same document, input layer and disc checks. See [the launch flow and preview](MAC_APP.md#desktop-prelaunch).
- [~] Port the CC0 UI shell foundation from `TwilitRealm/dusklight` (`src/dusk/ui/`: `Document`, `NavGroup`, `Button`, `List`, `Modal`, `TabBar`, `Popover`, `Tooltip`, `.rcss` theme engine) into `port/ui/`.
- [~] Design a dedicated *Radiant Dawn* visual theme (`.rcss`, fonts, background artwork hook, full gamepad + keyboard + mouse focus navigation).
- [~] **Return to Prelaunch** keeps the launcher alive while a child process runs the game. A confirmed F1 return restores the launcher. Verified with a macOS test driver and Rev 0 game process. Check the Windows window lifecycle and fullscreen transitions.

### M2.2 — Prelaunch Home Screen
- [~] **Disc Image Selector & Validator**:
  - The SDL3 file and folder dialogs validate RFEE01 Rev 0 or 1. The launcher shows extraction progress based on bytes written. macOS ARM64 checks cover an invalid folder, interactive Rev 0 ISO import in the preview, and Play in the packaged app using the resulting files. Repeat on Windows and with Rev 1.
- [~] **Controller Assignment & Port Status**:
  - The launcher shows the active Port 1 device and supports automatic or explicit assignment. Each controller can override its game bindings with buttons, sticks and triggers. Launcher prompts and mapping rows use SDL's Xbox, PlayStation and Switch labels, with keyboard prompts when using the keyboard or mouse. See [desktop controller setup](INPUT.md#desktop-controller-setup) and [Windows validation](WINDOWS.md#phase-2-launcher-validation-still-required).
- [~] **Background Shader Precompilation**:
  - Aurora queues cached or bundled descriptors at startup and the launcher shows the remaining job count without delaying Play. The packaged Windows launch uses a per-profile cache and can be rebuilt with or without a descriptor seed. The [packaged Metal comparison](MAC_APP.md#cold-pipeline-precompilation) covers 15 descriptors. Run the [same comparison on D3D12](WINDOWS.md#phase-2-launcher-validation-still-required).
- [~] **Unified Settings Menu**:
  - [Prelaunch settings](MAC_APP.md#prelaunch-settings) and [in-game RmlUi settings](MOD_MENU.md#desktop-settings-in-rmlui-2026-12-14) use the same `settings.ini`. In-game volume and mute apply live. The desktop overlay passed keyboard and mouse checks on macOS ARM64. Verify the overlay on Windows. The launcher has a separate Saves screen. Controller assignment is available from the launcher. [Cloud saves](MODS.md#cloud-saves-item-16-2026-11-19) share one setting between the launcher and the game. Check a signed iCloud setup with real saves.
  - Keep ImGui available as an optional developer/debug overlay (`F12` / debug flag).

### M2.3 — Polished Mod Manager UI & Crash UX
- [~] [Mods Manager](MODS.md#launcher-mod-manager) supports toggles, drag priority, variants, conflict counts and confirmed ZIP or folder drops. The macOS preview installed a ZIP and a folder dragged from Finder. RmlUi reordering and runtime disc priority also passed. Check Explorer drops on Windows.
- [~] The launcher and [in-game RmlUi Save Manager](SAVE_TRANSFER.md#in-game-menus) share the SDL3 dialogs, slot selection and transfer code. The macOS launcher preview passed native file and folder imports and exports with synthetic saves. Check Windows dialogs. The legacy fallback and Advanced View still have their original dialogs.
- [~] The launcher [Diagnostics viewer](CRASH.md#desktop-diagnostics) opens new crash reports after a failed game session and shows the last recorded game log. Verify the crash return and viewer in the Windows package.

**Exit criterion**: Fresh users on Windows and macOS can double-click the app, pick their disc, configure their controller, drop a `.zip` mod onto the window, and launch directly into the game with zero platform-specific hack dialogs.

---

## Phase 3 — Community Modding Platform

**Goal**: Turn `fe10dc-port` from a single-game port with static overrides into an open, cross-platform Fire Emblem modding ecosystem where **one mod package works identically on Windows, macOS, and Linux**.

### M3.1 — Modding v1: Package Manifest & Full Virtual File System (VFS)
Current state: `dvd_rvl.cpp` already supports basic static file replacement (`mods/<mod>/files/<disc path>`) applied once at `DVDInit` in alphabetical order.

Upgrades to build:
- [ ] **`mod.json` Package Format** (adapted from Dusklight, keeping backward compatibility with legacy `mod.ini` and bare Dolphin `tex1_*` packs):
  - Metadata: `id`, `name`, `version`, `author`, `description`, `min_port_version`, `dependencies`, `conflicts`, `load_order`, `variants`, `update_url`.
- [ ] **Prioritized Virtual File System (VFS)** in `port/rvl-extra/dvd_rvl.cpp` / `dvd_folder.cpp`:
  - Explicit user-controlled load order (instead of alphabetical).
  - **In-memory buffer overlays** (`add_buffer(disc_path, bytes)`) so runtime tools/randomizers can patch `FE10Data.cms`, `Mess/*.m`, `Scripts/*.cmb`, or maps without writing modified disc files to disk.
  - **Virtual / new files** beyond the original `fst.bin` entries (critical for custom chapters, extra portraits, custom music `.brstm`, and new scripts).
  - Clean reload on return-to-Prelaunch without restarting the process.
- [ ] **Audio & Data Overlays**:
  - Route `snd_archive.cpp` `.brstm` stream lookups through the VFS so custom music/voice mods work seamlessly.
  - Document mod creation guides for FE10 formats (`docs/formats/` already covers `FE10Data`, `text`, `sound`, `graphics`, `save`, `cmb`).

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
| **Phase 2** | Dusklight-grade `RmlUi` Launcher & UX | Aurora `RmlUi`, Dusklight `src/dusk/ui/` (CC0) | Unified Prelaunch, Controller setup, Shader precompile, Drag & Drop UI |
| **Phase 3** | Modding Platform (VFS + Services + Luau) | Phase 2 UI, Dusklight `mods/svc` + `luau_runtime` (CC0) | Cross-platform `mod.json` + VFS + `fe10.d.luau` modding SDK |
| **Phase 4** | Multi-Game Fire Emblem Editor | Phase 3 VFS + Versioned FE10 Services | Campaign package format, visual editor, first non-FE10 playable slice |
