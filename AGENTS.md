# Project direction

This file sets the goals and priorities that agents working in this repository must follow.
The detailed plan is [docs/port/ROADMAP.md](docs/port/ROADMAP.md); this file says how to apply it.
Later explicit instructions from the user take precedence over both.

## What this repository is

[MisterPxl/fe10dc-port](https://github.com/MisterPxl/fe10dc-port) is a fork of
[Cenzo239/fe10dc-port](https://github.com/Cenzo239/fe10dc-port), the native PC port of
*Fire Emblem: Radiant Dawn* (Wii, `RFEE01`, revision 0 or 1). The game code comes from the
[Radiant Dawn decompilation](https://github.com/Cenzo239/radiant-dawn-decomp), is compiled with
clang and linked into one native program (`fe10_host`), on top of Aurora (GX on WebGPU) and SDL3.

- **Branches:** `win64` is the working branch (Windows x64 port, roadmap). `main` mirrors the
  fork's import of upstream. Upstream work arrives through `upstream/main`.
- **Remotes:** `origin` is MisterPxl/fe10dc-port, `upstream` is Cenzo239/fe10dc-port.
- **Platforms:** upstream ships macOS on Apple Silicon. Our priority is **Windows x64** (see
  [docs/port/WINDOWS.md](docs/port/WINDOWS.md)); macOS must not regress; Linux comes later.

### Superseded work

Before 11 December 2026 the project lived in MisterPxl/FE10-Recompiled and, before that,
MisterPxl/FE10-Recompiled-archive (decompdecomp workshop, `public-base/` on top of
radiant-dawn-decomp, a separate `native-port/`, a bit-field overlay, WiiCompiled as an
alternative track). That work is **obsolete**: do not restore its layout, tools or decisions
here. Both repositories stay on GitHub as history only. If a finding from them is still useful,
re-verify it against this tree before using it.

## Roadmap phases

Work follows the phases of [docs/port/ROADMAP.md](docs/port/ROADMAP.md), in order. A phase is
done when its exit criterion is met and verified, not when its code compiles.

1. **Cross-platform native port parity.** Windows x64 reaches full parity with macOS ARM64:
   gameplay verification against Dolphin (`oracle.py`, `ppcdiff.py`) across Parts I–IV, full
   interactive playthrough including saves, self-contained packaging, CI for both platforms.
   **This is the current priority.** Linux x64 is an optional fast follow.
2. **Launcher and desktop UX (RmlUi).** In-app disc picker and validation, controller setup,
   shader precompilation, unified settings, mod and save managers.
3. **Modding platform.** `mod.json` packages, prioritized VFS with in-memory overlays,
   versioned service registry, Luau scripting with `fe10.d.luau`.
4. **Fire Emblem editor.** Campaign package format, database/map/event editors, then a first
   non-FE10 vertical slice played on the FE10 engine. The ambition covers the whole series;
   do not assume other games fit FE10's formats or mechanics, or that conversion is automatic.

Do not start a later phase's work while the current one's exit criterion is open, unless the
user asks for it. Keep the engine / platform / content separation of the roadmap in mind so
later phases can reuse the engine, but do not build general-purpose editor or modding
infrastructure ahead of time.

## Standing decisions

- **Bring your own game.** The repository carries source code only: no disc image, `main.dol`,
  extracted files, generated tables, saves or prebuilt app. The build checks the user's own
  `RFEE01` revision 0 or 1 against the [expected executable hashes](docs/port/DISC_REVISIONS.md).
  The local disc extract goes in `orig/RFEE01/`, which is ignored.
- **Console-compatible saves.** Save files keep the console's bytes, order and endianness, and
  the port imports existing saves from Dolphin and the Wii (see `docs/port/SAVE.md`,
  `docs/port/SAVE_TRANSFER.md`).
- **Licence and publication.** The code is under CC0 1.0 (`LICENSE`). Before reusing code
  from another project, check its licence: Dusklight and Aurora patterns under CC0 or
  compatible licences are fine; GPL code (WiiCompiled, Nebula) is not. The repository is in
  English and must not carry the user's real name or home-directory paths.
- **Upstream.** Keep changes that are not Windows-specific suitable for upstream PRs to
  Cenzo239/fe10dc-port, and keep `tools/port/ppcheck.py` and the macOS build green.

## Working rules

- Distinguish what compiles, what runs, what matches the original (`ppcdiff`, `oracle`) and
  what is actually playable. Check the current state before announcing progress.
- The original game files are not in the repository. Without them, do not claim to have
  validated a build or a gameplay path.
- Record findings about FE10's formats, systems and platform behaviour with their evidence
  and limits, in `docs/` (formats in `docs/formats/`, port notes in `docs/port/`). They will
  also serve phases 3 and 4.
- Do not treat a hypothesis or a tool mentioned in conversation as a final decision.

### Runtime debugging and token budget

- **Cap at 1–2 distinct crashes per session.** When advancing past a crash or blocker, fix and
  verify at most 1–2 root causes, then stop with a short handoff: root causes fixed, files
  touched, verification state, next faulting function or top of stack.
- **Keep context lean.** Filter build and crash logs to the actual error and the top stack
  frames; read targeted line ranges instead of whole generated files.
- Functions have names: `python3 tools/names.py find 8012A0F4` gives the name of an address and the
  reverse. New code calls functions by name ([docs/port/NAMES.md](docs/port/NAMES.md)).
- Start from the existing references: [docs/port/WINDOWS.md](docs/port/WINDOWS.md) (Win64 ABI
  fixes, `win64_abi.py`, diagnostic variables), [docs/port/PATTERNS.md](docs/port/PATTERNS.md)
  (Wii → host bug patterns), [docs/port/CRASH.md](docs/port/CRASH.md) (crash reports) and
  [docs/port/GAMEPLAY_VERIFY.md](docs/port/GAMEPLAY_VERIFY.md).
