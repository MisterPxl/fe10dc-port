# Phase 3 handoff (modding platform)

State on 2026-12-15, for whoever continues Phase 3 of [ROADMAP.md](ROADMAP.md). Read
`AGENTS.md` first. The checkboxes and the two "Checks" paragraphs in ROADMAP.md are the
record of what is done and what was verified; this file is how to pick the work up.

## Where things are

- Branch `feature/modding`, three commits rebased on `origin/feature/launcher` `a474a38` (which
  merged `win64` and brought Windows fixes): M3.1 `mod.json` and VFS, M3.2 service registry, Luau
  runtime and first game services, then the battle forecast hook and reference mod. Not pushed.
- Phase 2 is not closed (its Windows validation is open). Phase 3 was started on the user's
  explicit request.
- **Update, 2026-12-19.** Windows x64 builds and runs everything (Rev 1); the domain services are
  complete and the example mods exist: ROADMAP.md, "Windows x64 checks". What this file lists as
  open below was true on 2026-12-15; the mod browser and updater are what is left of Phase 3,
  with the optional C++ SDK.

## Map of the code

| Area | Files |
|---|---|
| Mod catalog, `mod.json`, settings, order, issues | `port/include/fe10/mod_catalog.hpp`, `port/rvl-extra/settings.cpp`, `port/include/fe10/json.hpp` |
| Virtual file system | `port/include/fe10/vfs.hpp`, `port/rvl-extra/dvd_rvl.cpp`; sound through it: `snd_archive.cpp`, `snd_engine.cpp` |
| Service registry and generic services | `port/include/fe10/svc.h`, `port/mods/registry.cpp`, `port/mods/services.cpp`, `port/mods/script_mod.hpp` |
| Game services | `port/include/fe10/svc_fe.h`, `port/mods/fe_*.cpp` (split 2026-12-17, see SERVICES.md) |
| Script runtime and all Luau bindings | `port/mods/luau_runtime.cpp` and `luau_fe_*.cpp` (`script_stub.cpp` when `FE10_LUAU=OFF`), entry points in `port/include/fe10/scripts.h` |
| Calls into the runtime | `dvd_rvl.cpp` (`fe10_scripts_init`, end of `loadFst`), `mods.cpp` (`fe10_scripts_frame`), `os_rvl.cpp` `quitClean` (`fe10_scripts_shutdown`), `gameplay.cpp` (`fe10_levelup_gain`, `fe10_talk_begin`), `src/game/rB_8002E1C4/fn_80027AE0.cpp` (`fe10_scripts_forecast`) |
| Launcher | `port/ui/mod_install.cpp` (package checks), `port/ui/mod_manager.cpp` (Mods screen, setting controls) |
| SDK and examples | `sdk/luau/fe10.d.luau`, `sdk/examples/template_mod/`, `sdk/examples/growth_randomizer/` |
| Docs | [MOD_FORMAT.md](MOD_FORMAT.md), [VFS.md](VFS.md), [SCRIPTING.md](SCRIPTING.md), [SERVICES.md](SERVICES.md), [MODDING_GUIDE.md](MODDING_GUIDE.md) |

Script modules today: `fe10.log`, `host`, `config`, `vfs`, `storage`, `save`, `texture`, `ui` (generic); `data` 1.1,
`game`, `units` 1.3, `map`, `rng`, `battle`, `events` (game). SCRIPTING.md lists every
function with its limits.

## Build, test, run

`cmake`, `ninja` and `ctest` are not on PATH. The shell is zsh: quote globs.

```bash
export PATH="$PWD/build/ui-tools/bin:$PATH"
cmake --build build/ci-gfx --target fe10_host fe10_launcher fe10_graphics_tests
ctest --test-dir build/ci-gfx -L '^graphics$' --no-tests=error     # seven suites
python3 tools/port/ppcheck.py                                      # after any src/game edit
```

Do not filter build output down to `error` lines only: a missing tool then looks like a
clean build. Keep the `ninja:` and `Linking` lines or check the exit status.

A game session without a window, with its own profile and mods folder (`$S` is any scratch
directory outside the repository; the disc extract is `orig/RFEE01/files`):

```bash
FE10_USER_DIR=$S/user FE10_NAND_DIR=$S/nand FE10_MODS_DIR=$S/mods FE10_FAST=1 FE10_OFFSCREEN=1 \
  build/ci-gfx/fe10_host --fe10-game-session "$PWD/orig/RFEE01/files" > $S/game.log 2>&1
```

- It never exits by itself: run it in the background, wait for a marker line in the log,
  then kill it, or set `FE10_CLOSE_FRAME=N` (acts as a window close: clean quit, runs
  `on_shutdown`) with `FE10_QUIT_FRAME` a little later as a backstop. A session ended by a
  signal does not run `on_shutdown`.
- A script mod's log lines look like `fe10: mod '<folder>' info: ...`. A mod that is off by
  default needs `[mods] <folder> = on` in `$S/user/settings.ini`.
- The game's data tables load between about 3,900 and 11,400 frames after boot.
- Reaching a map: `tools/port/playtest/` drives input with `FE10_AUTOPRESS`. The
  `prologue_attack` scenario needs a save template that is not on this machine. Pressing `2`
  every 70 frames after New Game goes through the prologue, two tutorial maps (chapter 80)
  and back to the prologue map (player control near frame 29,100), but never ends a turn.
  `tools/port/script_checks/run.sh` adds Wait, map menu > End and the enemy phase. The
  d-pad bits are raw (remote held sideways): screen down is `LEFT` 0x1, screen up `RIGHT` 0x2.
  `FE10_SHOT=f1,f2` with `FE10_SHOT_DIR` saves frames; `sips -s format png -Z 480` shrinks them.
- Independent reference for unit, map, RNG and battle state: `FE10_STATEDUMP_AT=<frame>`
  (`statedump.cpp`) writes a raw memory dump of that frame; compare it with what a script
  logged at the same update. For the data tables, compare with
  `python3 -I tools/formats/fe10data.py orig/RFEE01/files/FE10Data.cms --table <name>`.
- Self-tests: `FE10_VFS_SELFTEST=1` (or a `:`-separated path list), `FE10_SCRIPT_SELFTEST=1`
  (level-up hook dispatch).

In-game acceptance: `tools/port/script_checks/run.sh OUT_DIR MODE` (about one minute) plays
that input with the check mod `tools/port/script_checks/accept/` and prints its `PASS`/`FAIL`
lines: 10 in mode 0 (observe), 13 in mode 1 (data.set, forced rates, level-up gains, damage, EXP). Add
new checks there.

## Rules that cost time when broken

1. **`tools/port/host_link.py` replaces every symbol it cannot find with a stub that aborts
   at run time** ("unimplemented function ... called"). A new library must be added to
   `FE10_EXTERN_LIBS` in `port/CMakeLists.txt`; after adding any C entry point, check
   `nm build/ci-gfx/fe10_host` for a real `T` definition.
2. **Only `luau_runtime.cpp` is built with exceptions.** The VM raises script errors as C++
   exceptions. Never call a VM function that can raise from inside a service callback
   (services are built with `-fno-exceptions`): collect into C++ containers, return, then
   build the Luau value. Every entry into a VM goes through `call()` inside `guarded()`.
3. **Scripts are untrusted.** Names, paths, sizes and text are validated in the services, not
   in the bindings. Anything a script can grow outside its VM (a host-side set, a log) needs
   a bound. Game pointers read for a script are checked against MEM1/MEM2 (`room_at`) and
   against table and record boundaries.
4. **Game memory comes in three forms** (details in SERVICES.md and PATTERNS.md): runtime
   structs are native little-endian with 32-bit pointer slots; several tables stay big-endian
   in file form (skills, terrain, supports, biorhythm); 64-bit flag fields are stored high
   word first. Read signed bytes as signed: a mixed-type ternary once turned every negative
   `s8` into 4294967xxx.
5. **`src/game` edits** go inside `#if TARGET_PC`, one call site per hook, and `ppcheck.py`
   must report the unit identical with no WARN-CHUNKS. Hooks so far: forecast (`rB battleCounterBlowResolve`),
   damage (`rB skillsResolveAndAmendDamage`), EXP (`rO menuDescInitPlateTable`), event begin/end (inside the existing
   `TARGET_PC` blocks of `scriptVmPushFrame` and `scriptVmRun`). Several files hold a PC version and
   the original of the same function: edit the PC one.
6. **Service versions:** a new function is appended at the end of its struct with a minor
   bump, and its binding is installed only behind `FE10_SERVICE_HAS`.
7. **Evidence before API.** Expose only fields backed by existing host code or a comparison
   run, and write the numbers and the limits into ROADMAP.md. "Compiles" and "matches a
   reference" are different claims.
8. Two `ninja` runs in the same build directory at once corrupt each other. With parallel
   agents, one builds; the others compile standalone or with `-fsyntax-only` using the flags
   from `build/ci-gfx/compile_commands.json`.

## Open checks on what exists

Cheapest first:

- Settled on 2026-12-15 (ROADMAP.md, "In-game checks"): `on_phase`, a real level-up through
  `on_levelup_gain`, an outcome changed by `on_forecast`, `data.set` used by the game's
  attack, `on_shutdown` at a clean quit.
- `battle.on_forecast`: a handler failing in the middle of a battle was not run. `speed`
  rests on its formula only.
- Two control runs with the same input rolled different level-up gains for two stats: the
  runs are not bit-reproducible there. Not investigated.
- Settled on 2026-12-15 (ROADMAP.md, "Rewind and save checks"): rewind and Battle Save after
  `units.set` / `data.set`; the port has no soft reset. Open: writes outside the free cursor.
- The launcher's setting controls seen in the real window; a script mod installed through the
  launcher; `fe10.d.luau` in luau-lsp.

## What to do next

In roadmap order. Each item names what is known and what must be found first.

1. **Windows x64.** CI builds and passes the suites on Windows (`27fae32`); nothing has run
   the game there with script mods. `tools/port/script_checks/run.sh` on a Windows machine
   with the disc is the next check (the script is zsh; a PowerShell twin may be needed).
2. **Battle (M3.2):** `on_damage` and `on_exp` exist. `battleResolveHit` applies damage (HP
   subtraction and log); it is not the EXP function. Open: number of strikes (`blowCountDecide`
   is compiled from an inexact `wip/` unit, so a hook there is riskier; follow-ups are decided
   in `battleExchangeRun` and already move with `on_forecast` speed), damage of misses, nullified
   strikes and counters, staff EXP (`battleExpPushEventForDuel`, `unitExperienceAwardWithGrowth`), the weapon triangle reader
   for `3SukumiData` (not found).
3. **Units (M3.2):** `units.stats` uses the game's getters (pure reads; the old note that they
   write into the unit was wrong: only `unitTeamRefreshFromBlock`, a set-team helper in the same file,
   calls `unitEffectiveTeam`). Writes are next: `unitSetTilePosition` (move; the map unit layer at
   `lbl_803EC898`, cell `x + y*64`, is separate), `skillTableAddByName` / `skillTableRemoveByName` (skills;
   add writes through null when the 18 slots are full), `unitRemoveItemSlot` (remove an item). No
   "give item" function found yet; `unitInitFromSpawnRecord` was not located.
4. **Events (M3.2):** `on_event` observes. Skipping belongs in `eventCallerStep` (and
   `eventStartFromResident`), not in the VM. Host builtins need a sentinel handle (e.g. `0xFE10xxxx`) in
   the builtin table and a `TARGET_PC` branch in `scriptVmCallNative`: `fe10_c32` of a host function
   aborts on macOS. Builtin names share one hash table with script functions, compared by
   hash only: use a prefix such as `Mod_`.
5. **Generic services `texture`, `save`, `ui`: done** (ROADMAP.md "Generic services checks",
   [MOD_SAVES.md](MOD_SAVES.md)). Open: the launcher panel seen in the real window; the file
   menu's copy and erase with sidecars in a real session; rewind does not carry save data;
   the launcher parses `panel` itself (`ModManager::rebuild` reads `mod.json` a second time)
   instead of `read_manifest` in `settings.cpp`.
6. **M3.3:** a `dispos` overlay for the randomizer (the VFS can already replace
   `dispos_*.bin` before load; `tools/formats/dispos.py` reads the format), a custom skill
   demo (`on_damage` exists now; skill activation does not), the mod browser.

## Known problems outside this work

- `fe10data_dump` does not link in `build/ci-gfx` (13 undefined host symbols, none from the
  mod platform).
- `tools/port/m1_compare.py` reads its string tables at a Revision 1 address and fails at
  import on a Revision 0 disc.
- `docs/port/MOD_HOOKS.md` is stale (says nothing is patched; gives level at +0x114, which
  is HP). `rO unit.h` names +0xFE "gauge" where save and rewind code use it as the level.
- Streams opened by the sound engine are never unmapped. `loadFst()` has no lock on its
  first call.
- `portVersion` in `mod_catalog.hpp` is a literal `"1.0.0"`; nothing ties it to the packaged
  app's version.

## Working with subagents

What worked: one agent per disjoint set of files; a brief that names the allowed files, the
evidence to start from, the acceptance test with real numbers, and a report length; resuming
the same agent for the next slice of the same area instead of starting a new one. A docs
pass by an agent that was told to criticise the code found real defects each time (a
truncated setting value, an unbounded host-side set, a whitelist that matched too much), and
so did a reference mod written from the docs alone. Check an agent's claim before repeating
it: rerun `ppcheck`, the suites and the in-game regression yourself.
