# M3.2 Fire Emblem domain services: completion plan

This plan is a brief for an orchestrating agent. That agent runs several subagents to
finish the open items of the **Fire Emblem Domain Services** in
[ROADMAP.md](ROADMAP.md#m32--modding-v2-versioned-service-registry--luau-scripting-runtime).
It covers `fe10.data`, `fe10.units`, `fe10.map`, `fe10.battle`, `fe10.events` and
`fe10.rng`. It does not cover M3.3 (mod browser, showcase mods), the launcher, or the
Windows build of the Luau runtime. Those are listed at the end as follow-ons.

Read first: [AGENTS.md](../../AGENTS.md), [SERVICES.md](SERVICES.md) (contract, memory
rules, security rules, "Adding a service", minor-version bumps, hook rules),
[SCRIPTING.md](SCRIPTING.md) (Luau API, "Open points"), [PATTERNS.md](PATTERNS.md).

## State at the start (2026-12-17, macOS ARM64, RFEE01 Rev 0)

| Service | Done | Open |
|---|---|---|
| `fe10.data` 1.1 | Read person/job/item numbers and strings; `set` on a whitelist of plain numeric fields | Strings, flags and pointer fields; new records; `SkillData`, `RelianceData`, `KiznaData`, `BioData`, `TerrainData` |
| `fe10.units` 1.3 | Read units, items, unit by tile; `set` hp/exp/gain_*; `set_item_uses`; `stats` | Spawn, remove, move; items (give, take, equip); skills; supports |
| `fe10.map` 1.0 | Size, terrain id, unit per tile (read-only) | Edits, danger zone, deployment (`dispos`), fog, chests/doors, turn and phase hooks |
| `fe10.battle` (hooks) | `on_levelup_gain`, `on_forecast`, `on_damage`, `on_exp` | Number of strikes, miss/nullify/counter damage, staff EXP, skill activation, weapon triangle, affinity/biorhythm |
| `fe10.events` (hooks) | `on_talk`, `on_event` (observe only) | Skip or change events, host builtins callable from `.cmb`, change or show messages, chapter transitions, base/prep/shop hooks |
| `fe10.rng` 1.0 | Read the state | Draws and hooks that respect rewind snapshots and the Dolphin comparison |

Known leads, unverified: `unitSetTilePosition` moves a unit but not the map's unit layer;
`skillTableAddByName` / `skillTableRemoveByName` add and remove a skill without a free-slot check;
`unitRemoveItemSlot` removes an inventory slot; `blowCountDecide` is an inexact unit for the strike
count, follow-ups are in `battleExchangeRun`; event skip is in `eventCallerStep`; `.cmb` builtins are
dispatched by `scriptVmCallNative` from a table of 32-bit slots.

Independent readers for cross-checks: `tools/formats/fe10data.py` (already parses skills,
terrain, reliance, kizna, bio, sukumi, chapters, shop), `mapdata.py`, `dispos.py`,
`cmb.py`, `mess.py`, `savegame.py`.

## Files every lot touches, and how to avoid conflicts

| File | Role | Conflict rule |
|---|---|---|
| `port/include/fe10/svc_fe.h` | Service structs | One struct per lot. Append fields only. The orchestrator assigns minor versions (table below). |
| `port/mods/fe_services.cpp` (666 lines) | All domain service code | Split in **stage 0**, then one file per lot |
| `port/mods/luau_runtime.cpp` (1490 lines) | Luau bindings and hook dispatch | Split the domain bindings in **stage 0**, then one file per lot |
| `port/include/fe10/scripts.h` | Host → script hook entry points | Append-only. One block per lot. |
| `port/mods/script_stub.cpp` | No-op versions of the hooks | Append-only |
| `src/game/**/fn_*.cpp` | `#if TARGET_PC` hook lines in game code | One lot owns each game file. `tools/port/ppcheck.py` must report every edited unit identical. |
| `sdk/luau/fe10.d.luau`, `docs/port/SCRIPTING.md` | API types and docs | One section per module. Each lot edits only its own module's section. |
| `tools/port/script_checks/` | In-game checks | One check mod directory per lot |
| `port/CMakeLists.txt` | Source lists | Stage 0 adds every new file, so lots don't edit it. |

### Minor versions reserved up front

Each lot appends to its struct in the order below. The orchestrator merges in this order,
so the field order matches the minor version.

| Struct | Lot | New minor |
|---|---|---|
| `Fe10DataService` | A1 (tables) | 1.2 |
| `Fe10DataService` | A2 (flags and strings) | 1.3 |
| `Fe10UnitsService` | B1 (items, skills, supports) | 1.4 |
| `Fe10UnitsService` | B2 (move, spawn, remove) | 1.5 |
| `Fe10MapService` | C | 1.1 (more if C needs them, in C's own order) |
| `Fe10RngService` | F | 1.1 |

Battle and events are hooks, not service structs. They add `fe10_scripts_*` entry points
and `fe10_fe_*` helpers. These need no version, but each Luau addition must be guarded the
way `install_modules` already guards its additions.

## Stage 0: preparation (orchestrator alone, before any lot starts)

1. Create branch `feature/domain-services` from `feature/modding` at `43dae4f` (or the base
   the user names). The branch was first built on `feature/editor` (`d8f39af`) and rebuilt on
   `feature/modding` on 2026-12-18: M3.2 is Phase 3 and must not carry the Phase 4 editor. Commit as described in the user's memory (MisterPxl noreply identity).
2. Split `port/mods/fe_services.cpp` with no change in behaviour:
   - `fe_common.hpp`: the `lbl_*` externs, `record`, `unit_rec`, `id_of`, `text_at`,
     `map_cell` and the range helpers;
   - one file each: `fe_data.cpp`, `fe_game.cpp`, `fe_units.cpp`, `fe_map.cpp`,
     `fe_battle.cpp` (forecast and BU helpers), `fe_events.cpp`, `fe_rng.cpp`;
   - keep `fe10_fe_services_init` in `fe_services.cpp`, which registers them all.
3. Split the domain bindings of `luau_runtime.cpp` the same way:
   - `luau_internal.hpp`: `Vm`, `guarded`, `raise`, `check_text`, `add_function`,
     `end_module`, the callback budget, `gThread`;
   - move the `l_data_*`, `l_units_*`, `l_map_*`, `l_rng_*`, battle and events bindings and
     their dispatchers into `luau_fe_<module>.cpp`;
   - give every new `luau_*.cpp` file `-fexceptions;-frtti` in `port/CMakeLists.txt`;
   - `install_modules` calls one `install_<module>(vm)` per module.
4. Add placeholder files for code that lots create later. Register them in CMake now, so
   no lot needs to edit CMake.
5. Add a per-lot runner to `tools/port/script_checks/run.sh`, or a sibling `run_lot.sh`,
   that takes a check mod directory. Keep the existing `accept` and `rewind_save` checks.
6. **Verify before any lot starts.** Stage 0 is a refactor only; any difference here is a
   bug to fix, not a change to accept.
   - Build `fe10_host` and run the graphics suites, including `fe10_services`.
   - `run.sh` gives the same result as recorded: 10/10 in mode 0 and 13/13 in mode 1.
   - `rewind_save.sh` passes.
   - `ppcheck` reports no game unit changed.
7. Commit stage 0 alone.

**Stage 0 result (2026-12-17, macOS ARM64, Rev 0).** Done as above; the file layout is in
[SERVICES.md](SERVICES.md#fire-emblem-service-files). Extension points for lots that share a
module: `fe_data_tables.cpp` (`extra_*`, A1), `*_battle_resolve.cpp` (D2),
`*_events_base.cpp` (E3), `*_events_cmb.cpp` (E2); hook lists of new hooks go through
`hook_list(vm, &key)`; pure-logic tests in `port/mods/tests/fe_<module>_tests.cpp`
(`fe10_fe_logic_tests`). Per-lot runner: `tools/port/script_checks/run_lot.sh MOD_DIR OUT MODE`.
Checks: graphics suites 10/10 (with the new `fe10_fe_logic`); `run.sh` 10/10 in mode 0 and
13/13 in mode 1, line for line equal to a run of `d8f39af`; `rewind_save.sh` equal to it except
the frame of the first `start` line (15925, 15930, 15933 over three runs: load timing);
`ppcheck` 0 game units edited. Timing is not fully deterministic: one of three mode 0 runs
removed the tutorial units 10 frames later, the enemy phase then took another path and the
check printed nothing; the two reruns were equal to `d8f39af`. A lot that sees an empty or
shifted run should rerun once before debugging.

## Lots

Run each lot in its own git worktree, on a branch named `ds/<lot>`, created from the
stage 0 commit.

**Worktree setup.**
- `orig/RFEE01/` is ignored, so symlink it into the worktree.
- Configure a separate build dir. Use `-DFETCHCONTENT_SOURCE_DIR_LUAU` to avoid a second
  download.
- `cmake`, `ninja` and `ctest` are in `build/ui-tools/bin`.

**Contract common to all lots.** The orchestrator puts this list in every subagent prompt.

- Find each offset and function from the decompiled source (`src/game/`) or from data
  readers. Record the evidence in `docs/port/SERVICES.md` or `docs/formats/`, with its
  limits.
- **Writes.** One named field and a range at a time. State clearly what the game does not
  refresh after the write.
- **Calling game functions.** Only on the game thread. Only when the game state allows it,
  for example not during a battle animation. Document every precondition.
- **Hooks in game code.**
  - One `#if TARGET_PC` call per site, with one branch when no handler is registered.
  - The hook does nothing when called from any thread but the script thread.
  - `ppcheck` reports the unit identical.
- **Security.** Follow the security rules of SERVICES.md. Never call into the VM from a
  service. Never throw out of the host.
- **Unit tests.** Pure logic (validation, clamping, tables) goes in `services_tests.cpp` or
  a test next to it, when it does not need game globals.
- **In-game check.**
  - The check is a mod under `tools/port/script_checks/<lot>/` that prints `PASS`/`FAIL`
    lines, run against Rev 0.
  - Compare each value with an independent reader, or with a value the game itself shows
    (its state dump, a screenshot, a later forecast).
  - Mode 0 (observe only) and mode 1 (with changes) both pass.
- **Docs.** In the same commit, update:
  - `fe10.d.luau` and the module's SCRIPTING.md section, with a short example;
  - SCRIPTING.md "Open points";
  - the module's ROADMAP line (`[x]` only when verified in game).
- **Crash budget.** Fix 1 or 2 distinct crashes at most, then stop with a handoff: root
  causes, files, verification state, next faulting function.
- **Report.** End with what compiles, what ran, what matched, what remains, and any game
  function tried that failed.

### A1 · `fe10.data` new tables (low risk, start first)

Read `SkillData`, `TerrainData`, `RelianceData` (+ `RelianceParam`), `KiznaData`, `BioData`
(+ `BioParam`) and `sukumi` through `number`/`string`/`count`/`find` with new table IDs.

These tables stay big-endian in file form, so read them with explicit byte swaps.
Locate them from the game's loaders: `skillRecordAt`, `terrainRecordById`, `supportResolvePartners`, and
the kizna and bio loaders.

**Pass when** every record and field equals `fe10data.py` (report counts and mismatches).
Writes only if they need nothing beyond the existing `set` pattern; otherwise leave them to A2.

### A2 · `fe10.data` flags, strings and pointers (medium)

- **Flag writes.** Person, job and item attribute flags (`flags_hi`/`flags_lo` and the
  others), each with a bit-mask whitelist.
- **Reference writes.** Writes to fields that point at another record (`prev_job`, skill
  slots, weapon refs). Accept only the ID of an existing record, and store the game's own
  pointer to that record.
- **New strings.** The game reads these through 32-bit Wii addresses. First find whether
  the port can map host memory at a stable Wii address (look at the arena and heap
  allocators, and at how `text_at` resolves addresses). If it cannot, document it as
  blocked; do not fake it.
- **New records: spike only.** Find out whether the tables can be reallocated, and who
  caches pointers into them. Write the findings and a go/no-go into SERVICES.md. Implement
  nothing.

**Pass when** a written flag changes the game's own behaviour in a session: for example a
job flag that the forecast or the unit menu reads. After that, `fe10data.py` reports
exactly the changed fields.

### B1 · `fe10.units` items, skills, supports (medium)

- **Items.**
  - `give_item(unit, iid, uses)`, `take_item(unit, slot)`, `equip(unit, slot)`.
  - Use the game's own functions where they exist (`unitRemoveItemSlot`, and the add and equip
    paths found from the trade and convoy code), so compaction and equipped flags stay
    correct.
- **Skills.**
  - Read the unit's skill list.
  - `add_skill`/`remove_skill` through `skillTableAddByName`/`skillTableRemoveByName`, with our own free-slot
    and capacity check (`skill_capacity` of the job).
- **Supports.** Read support levels and points, and write the points (RelianceData layout
  from A1; read A1's notes, do not wait for A1 to merge).

**Pass when** in the prologue:
- a given weapon shows in the forecast;
- a removed item is gone after a trade or menu refresh;
- an added skill appears in the status screen (screenshot) and is in the unit's list after
  a Battle Save and resume (`savegame.py`).

### B2 · `fe10.units` move, spawn, remove (high risk)

- **`move(unit, x, y)`.** Must update both the unit record and the map's unit layer
  (`unitSetTilePosition` does not update the layer). Find the game's own path from the
  reinforcement and warp code, or update the layer in the same call. Refuse an occupied or
  impassable tile.
- **`spawn` / `remove`.** Find how `dispos` units and reinforcements are created and
  destroyed. Spawn takes a PID, a JID, a side and a tile. No raw memory writes for these
  two: only the game's own functions.
- **Allowed state.** Only on the free cursor of the player phase (the same rule rewind
  uses), until proven safe elsewhere.

**Pass when** a moved, spawned or removed unit:
- renders where expected (screenshot);
- is found by `map.unit` and `units.at`;
- acts in the enemy phase (spawned enemy) or is ignored (removed unit);
- survives rewind and a Battle Save/resume.

### C · `fe10.map` writes and state (medium)

- **Edits.** Terrain id per tile, with a stated scope: tactical layer only, no visual
  change. Share findings with `tools/formats/mapdata.py` and the M4.2b plan in
  [EDITOR_PLAN.md](EDITOR_PLAN.md).
- **Danger zone.** Read it through the game's own range computation, not a reimplementation.
- **Deployment.** Read the chapter's `dispos` (cross-check `dispos.py`). Writes come later.
- **Fog.** Read whether fog is on and the visibility per tile, and set it when the game
  allows.
- **Chests and doors.** Read and set opened/closed state.
- **Turn and phase hooks.** `fe10.game` already has `on_turn` and `on_phase`. Decide whether
  the map needs anything more (for example a hook at the start of a phase, before the AI),
  and document the decision. Do not duplicate.

**Pass when** a terrain edit changes a unit's movement range in game (screenshot of the
blue range, or a later `units` position), and each read matches its independent reader or
the screen.

### D1 · `fe10.battle` forecast side (medium; owns `blowCountDecide`, `battleExchangeRun` and the triangle/affinity sites)

- Number of strikes: brave double and follow-up. The rule must hold for the forecast and
  for the battle the game actually resolves.
- Weapon triangle: a hook or a writable table (sukumi).
- Affinity and biorhythm bonuses.

**Pass when** a handler changing the strike count makes the battle log in the state dump
show that number of strikes. Then `ppcheck` reports identical.

### D2 · `fe10.battle` resolution side (medium; owns the damage, miss and staff EXP sites other than `skillsResolveAndAmendDamage` and `menuDescInitPlateTable`)

- Damage on miss, nullify and counter.
- Staff EXP.
- Skill activation hooks: observe first; allow replacing the proc decision only where one
  site decides it.

**Pass when** each hook fires in a scripted battle with the values the state dump shows,
and one changed value changes the outcome.

### E1 · `fe10.events` skip and change, chapter transitions (high risk; owns `eventCallerStep`)

- Skip an event function. Refuse events marked mandatory, and document the ones that
  re-fire.
- Change an event's arguments where they are plain values.
- `on_chapter_end` / `on_chapter_start` around transitions.

**Pass when** a skipped talk in C0101 does not play and the chapter still completes.
The transition hooks fire once each, in order.

### E2 · `.cmb` host builtins (high risk; owns `scriptVmCallNative` and the builtin table)

Host function pointers do not fit the table's 32-bit slots, so use a sentinel handle there
and a `TARGET_PC` branch in the dispatcher. A mod registers a named builtin. The event
compiler (`cmb.py`, the editor's `compile.cpp`) can then emit calls to it.

**Pass when** a `.cmb` built by our own tooling calls a registered Luau builtin in game,
with its arguments and return value checked. An unregistered name fails cleanly, without
a crash.

### E3 · Messages, base/prep/shop hooks (medium)

- Change or show message text. A replacement text has to live where the game reads it
  (see A2's finding on host memory); use the VFS buffer of `Mess/*.m` where the change can
  happen before the file loads.
- Hooks for entering and leaving the base, preparations and shop. Shop stock read and
  write (cross-check the shop parser in `fe10data.py`).

**Requirement.** Prologue scripted input does not reach the base. Before writing any
code, decide how to reach it reproducibly:
- an imported save (`docs/port/SAVE_TRANSFER.md`);
- or a bot path.

Report the decision.

### F · `fe10.rng` draws (design first, then medium)

Write a one-page design in SCRIPTING.md first, and get it approved by the orchestrator.

- **Default draw.** A mod-scoped stream that never touches the game's three words. Its
  state is saved in rewind snapshots and in the mod's save data (`fe10.save`).
- **Explicit `advance`.** Draws on the game stream, for mods that want console-like
  behaviour. It must say that it breaks the comparison with Dolphin (`oracle.py`).
- **Draw hooks.** A hook on the game's draws (observe first), so `on_forecast` users can
  see the rolls.

**Pass when** rewinding restores the mod stream and two sessions with the same seed give
the same draws. A session with only mod-stream draws keeps the game stream equal to a
session without the mod (state dump comparison).

## Order and parallelism

```
stage 0 (alone)
  ├─ A1 ─────────────┐
  ├─ A2 ─────────────┤
  ├─ B1 ─────────────┤
  ├─ C  ─────────────┤   in parallel, one worktree each
  ├─ D1 ─────────────┤
  ├─ D2 ─────────────┤
  ├─ F (design → code)┤
  ├─ B2  (after B1 merged: same struct and file area)
  ├─ E1 ─────────────┤
  ├─ E3 (after A2's host-memory finding)
  └─ E2 (after E1 merged: both live in the event VM)
merge in minor-version order, re-verify after each merge
closing lot Z
```

How many at once: the runtime checks share one disc extract, and each worktree needs its
own build. A reasonable start is 4 parallel lots. Start with A1, B1, C and D1, which are
the lowest risk. Then D2, A2, F and E1, then B2, E3 and E2.

### Merging (orchestrator)

1. Merge one `ds/<lot>` branch at a time into `feature/domain-services`.
2. After each merge:
   - build;
   - run the suites;
   - run `run.sh` in modes 0 and 1, plus every check mod merged so far;
   - run `rewind_save.sh`;
   - run `ppcheck`.
3. If a merge breaks an earlier lot's check, send the fix back to that lot's subagent. Do
   not patch it from the orchestrator.
4. Do not merge a lot whose report says "compiles" without an in-game run, unless the user
   accepts that explicitly.

## Closing lot Z (orchestrator, after all merges)

- A script handler that fails mid-battle: the battle ends normally and the mod stops.
- A check with an enemy unit (`side = 1`), which is still untested.
- One full pass of all check mods on **Rev 1**, if a Rev 1 extract is available. Otherwise
  record it as not run.
- `-fsyntax-only` with LLVM-MinGW `x86_64-w64-mingw32-clang++` on every touched file, as
  done on 2026-12-15. This is not a Windows run; say so.
- Check `sdk/luau/fe10.d.luau` with luau-lsp against the examples and the check mods.
- Docs:
  - SERVICES.md "Compared with Dusklight" and "Reading the game's memory";
  - SCRIPTING.md "Open points";
  - the ROADMAP M3.2 domain lines and a dated "Checks" paragraph in the style of the
    existing ones.
- Open the PR against the branch the user names. Keep the changes upstreamable: no
  Windows-only code in the services.

## Out of scope, unblocked by this plan

The first three were done on 2026-12-19 (ROADMAP.md, "Windows x64 checks").

- M3.3 `custom_skill_demo` needs B1 (skills) and D2 (skill activation).
- The `randomizer` `dispos` overlay needs C (deployment).
- The Windows x64 build of the Luau runtime and an M3.1/M3.2 run on Windows. This is the
  Phase 1 overlap and has the highest priority under AGENTS.md.
- The launcher Mods screen with real packages and a script mod installed through it.

## Prompt for the orchestrating agent

> You orchestrate the completion of the M3.2 Fire Emblem domain services in this
> repository. Follow `docs/port/DOMAIN_SERVICES_PLAN.md` exactly. Do stage 0 yourself,
> verify it, and commit it.
>
> Then run the lots as subagents. Each subagent works in its own worktree, on a branch
> `ds/<lot>`, and gets in its prompt:
> - the lot's section;
> - the "Contract common to all lots";
> - its reserved minor version;
> - the files it owns.
>
> Respect the order and parallelism section. Merge in minor-version order and re-run the
> full check set after each merge.
>
> Never claim a lot is verified unless its in-game check passed against the local
> RFEE01 extract. Report each lot as compiled, ran, matched, or open.
>
> Stop and ask the user before:
> - choosing a base branch other than `feature/modding`;
> - pushing;
> - opening a PR;
> - spending a lot's budget on a third crash.
