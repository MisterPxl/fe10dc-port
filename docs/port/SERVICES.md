# Service registry and generic services

For port developers. Source: `port/include/fe10/svc.h` (contract and the five service
structs), `port/mods/registry.cpp` (registry), `port/mods/services.cpp` (implementation and
validation), `port/include/fe10/svc_fe.h` and `port/mods/fe_*.cpp` (the Fire Emblem services),
`port/mods/script_mod.hpp` (`Fe10Mod`), `port/mods/luau_runtime.cpp` and `port/mods/luau_fe_*.cpp` (Luau
bindings), `port/mods/services_tests.cpp` (unit tests). The file layout of the Fire Emblem
services is under [Fire Emblem service files](#fire-emblem-service-files). Mod authors: [SCRIPTING.md](SCRIPTING.md).

Status: the registry, the eight generic services, the Fire Emblem services
(`fe10.data`, `fe10.game`, `fe10.units`, `fe10.map`, `fe10.rng`; `fe10.battle` is a Luau module
with host hooks (level-up gain, forecast), not a service) and the Luau bindings are implemented and compile and link into
`fe10_host` on macOS ARM64 and Windows x64. The generic service layer has a unit-test suite
(`fe10_services_tests`, built with the graphics tests); the `fe_*.cpp` files are not in it,
because they read the game's memory (see below). The verification record is in
[ROADMAP.md](ROADMAP.md). The lots below were first checked on macOS with Rev 0; on 2026-12-19 all
their check mods also passed on Windows x64 with Rev 1.

## The contract

A service is a C struct of function pointers that starts with a header:

```c
typedef struct Fe10ServiceHeader { uint32_t size; uint16_t major, minor; } Fe10ServiceHeader;
```

It is registered under a string ID with `fe10_service_register(id, &service.header)` and
found with `fe10_service_find(id, major, minMinor)`. `fe10_services_init()` registers the
eight generic services, once. Rules:

- **ID:** 1 to 63 of `a-z 0-9 . _ -` (`fe10.log`). A bad ID, or a header smaller than the
  header itself, gives `FE10_INVALID_ARGUMENT`. The same ID and major version twice gives
  `FE10_ERROR`.
- **Major version:** a new major version is a different service. Two majors of one ID can be
  registered side by side. `fe10_service_find` returns the one with exactly the major asked
  for.
- **Minor version:** a new minor version only appends fields at the end of the struct and
  never changes or removes an older field. A user that asked for minor N (`minMinor`) may
  call every field of minor N and below. A user that wants a newer field must check it with
  `FE10_SERVICE_HAS(service, Type, field)`, which compares the field's end offset with the
  `size` the provider stored. `fe10_service_find` returns `NULL` when the minor is too old.
- **Lifetime:** the registered struct must stay valid for the life of the process (the
  generic services are `const` globals in `services.cpp`).
- **Thread:** the registry is guarded by a mutex. Service calls are made on the game thread
  only (see [Threading](#threading-and-shutdown)).
- **Results:** `Fe10Result` is `FE10_OK`, `FE10_ERROR` (I/O, full table), `FE10_UNAVAILABLE`,
  `FE10_INVALID_ARGUMENT` or `FE10_NOT_FOUND`. Every call that acts for a mod takes the
  `Fe10Mod*` of that mod as its first argument.
- **Byte results:** reads give their bytes to an `Fe10ByteSink` callback. The data is valid
  only during the call, so the caller copies it.

## The services

| ID | Functions | Limits and rules enforced in `services.cpp` |
|---|---|---|
| `fe10.log` | `write(mod, level, text)` | Level clamped to debug..error. Text cut at 4096 bytes; control characters become spaces (one call is one line). Output on stderr with the mod's folder name. |
| `fe10.host` | `port_version`, `mod_folder`, `mod_id`, `mod_name`, `mod_version`, `fail(mod, message)` | `fail` marks the mod failed, logs, and removes its buffers. It does not touch a VM. Idempotent: the first message wins. |
| `fe10.config` | `declare`, `get`, `set` | Name: 1 to 64 of `A-Z a-z 0-9 _ -`. Stored as `mod-config.<folder>.<name>` in `settings.ini`; a folder name with control characters, leading or trailing space, or any of `= [ ] ; #` gives `FE10_UNAVAILABLE`. Strings: at most 1024 bytes, no control characters, no space at either end, no ` ;`. Floats finite. A name keeps its declared type (`set` and a second `declare` with another type give `FE10_INVALID_ARGUMENT`). `get` falls back to the default when the stored text does not parse. A string from `get` is valid until the next call on the thread. Writes set a dirty flag; `fe10::script::flush_settings` saves. |
| `fe10.vfs` | `exists`, `read`, `add_buffer`, `remove_buffer`, `read_resource` | Disc path: 1 to 512 bytes, no control characters. Reads refuse files over 256 MiB. `add_buffer`: at most 256 MiB, refused for a stopped mod, copies the data, tracks the owner of each path (the latest buffer wins and the earlier owner is told by a log line). `remove_buffer` only removes the calling mod's own buffer. `read_resource`: path below the mod's `res/`, `/` separators, no empty, `.` or `..` part, no `\` or `:`; the real path (links resolved) must stay inside `res/`; at most 64 MiB. |
| `fe10.storage` | `read`, `write`, `remove` | `<user dir>/mod-data/<folder>/<name>`; name 1 to 64 of `A-Z a-z 0-9 . _ -`, not starting with `.`. At most 16 MiB per file and 64 files per mod. Not ending with `.`, and not a Windows device name (`NUL`, `CON`, `PRN`, `AUX`, `COM1-9`, `LPT1-9`, judged on the part before the first dot, any case). `write` gives `FE10_UNAVAILABLE` for a stopped mod and goes through `.<name>.tmp` and a rename; names starting with `.` are not counted in the 64 files. `remove` gives `FE10_ERROR` on an I/O error, `FE10_NOT_FOUND` when there was no file. |
| `fe10.save` | `current`, `get`, `set`, `remove`, `clear`, `next_event` | `save_service.cpp`; details in [MOD_SAVES.md](MOD_SAVES.md). Values in memory per mod folder, written to `<user dir>/mod-saves/<folder>/<save\|suspend><1-6>.bin` when the game's save commits, replaced from those files when the game loads a slot (stamp = slot playthrough ID and CRC). Names as `fe10.storage`; 64 names and 1 MiB per mod (`FE10_ERROR` past them). `set`/`remove`/`clear` give `FE10_UNAVAILABLE` for a stopped mod. One mutex: the NAND observer runs on the game's save thread. 16 events kept; each mod reads its own with `next_event`. |
| `fe10.texture` | `replace`, `remove`, `clear` | `texture_service.cpp` checks and counts; the renderer backend (`fe10/texture_backend.h`) is Aurora's `register_virtual_replacement`, installed by `mods.cpp` at priority 2^24 (above every pack). Name: `tex1_`, 1 to 128 of `A-Z a-z 0-9 _ $ .`, one dot, `.png` or `.dds`, then parsed by Aurora; data must start with the PNG signature, or `DDS ` and be 128 bytes or more. 32 MiB per texture, 512 textures and 256 MiB per mod. `FE10_UNAVAILABLE` for a stopped mod or without a backend. `release()` (mod stopped, session end) unregisters them. |
| `fe10.ui` | `set_status`, `clear_status` | `ui_service.cpp`. `<user dir>/mod-ui/<folder>.json` (`{"version":1,"values":{...}}`), read at first use (bad entries dropped), written by `flush_settings` when changed. Key 1 to 64 of `A-Z a-z 0-9 _ -`; text valid UTF-8, at most 256 bytes, no control characters; 32 keys per mod (`FE10_ERROR`). The launcher reads the file with the same limits for the panel's `status` items ([MOD_FORMAT.md](MOD_FORMAT.md)). |
| `fe10.data` **1.4** | `count`, `find`, `fields`, `string_fields`, `number`, `string`, since 1.1 `set`, and since 1.3 `flag_mask`, `set_flags`, `set_ref`, `set_text` (lot A2, see below) | Tables `person`, `job`, `item`, and since 1.2 the read-only tables (lot A1; no field appended: 1.2 only tells a client that asks for it that these table numbers exist) `skill`, `terrain`, `reliance`, `reliance_partner`, `reliance_param`, `kizna`, `triangle`, `bio`, `bio_param` (`fe_data_tables.cpp`). `set` writes one plain numeric field of the runtime table (`writable()` whitelist in `fe_data.cpp`; integer within the field's width and sign; not the file). `count` is 0 and every lookup fails until the game has built the tables. Records from 1. `number` and `string` give `FE10_INVALID_ARGUMENT` for an unknown table or field and `FE10_NOT_FOUND` for no such record, tables not loaded, or (strings) an empty slot. IDs for `find`: 1 to 64 printable ASCII characters. Field names are fixed lists (see `fe_data.cpp`). |
| `fe10.units` **1.5** | `count`, `fields`, `string_fields`, `number`, `string`, `item`, `at`; since 1.1 `set`; since 1.2 `set_item_uses`; since 1.3 `stats`; since 1.4 the item, skill and support functions (lot B1); since 1.5 `move`, `spawn`, `remove` (lot B2) | Units 1 to 254 of the game's unit array; an empty slot (no person) is `FE10_NOT_FOUND`. `set` writes one byte: `hp` (whole number 0 to 127), `exp` (0 to 99) or, since 1.2, `gain_*` (-128 to 127) of an occupied slot; `set_item_uses` sets the uses (0 to 255) of a stored slot 1 to 7 that holds an item; anything else gives `FE10_INVALID_ARGUMENT`. No game function is called. `stats(unit, int out[10])` fills the current stats in the order of the `FE10_UNIT_STAT_*` enum (`HP_MAX`, `STR`, `MAG`, `SKL`, `SPD`, `LCK`, `DEF`, `RES`, `MOV`, `CON`; `FE10_UNIT_STAT_COUNT` = 10) by calling the game's getters (rH `unitEffectiveMaxHp` to `unitEffectiveMovement`: bases, gains, job caps, laguz doubling, item bonuses, auras, biorhythm, difficulty bonus); a pure read, game thread only; `FE10_NOT_FOUND` for an empty slot or a unit whose person or job is not a table record. `item` slots 1 to 7. IDs come from `id_of`, which accepts only an address on a record boundary of the table. |
| `fe10.map` **1.1** | `size`, `terrain`, `unit`; since 1.1 `set_terrain`, `range`, `danger`, `fog`, `visible`, `set_fog`, `object_count`, `object`, `door`, `set_door`, `chest`, `set_chest`, `dispos` (lot C) | Size 0 x 0 unless the battle map holds a size of 1 to 64 in both directions. Tiles outside it: terrain -1, unit 0. The 1.1 writes call game functions on the game thread with a loaded battle map; see "Reading the game's memory" and [SCRIPTING.md](SCRIPTING.md#fe10map). |
| `fe10.rng` **1.1** | `state(out)`; since 1.1 `attach`, `seed`, `next`, `advance` | `state`: the three 16-bit words. The mod stream (SplitMix64) lives in the mod's `fe10.save` value `fe10.rng` (8 bytes LE), read and written through the save service at each `next`/`seed`; its errors pass through (`FE10_UNAVAILABLE` for a stopped mod, `FE10_ERROR` when its save data is full). `advance(mod, n, out)`: n 1 to 32767 else `FE10_INVALID_ARGUMENT`, calls the game's `scriptGetRnd(n)`, logs a Dolphin-comparison warning once per mod. Game thread only. See "fe10.rng draws (lot F)". |
| `fe10.game` | `state(out)` | Fills `tablesLoaded`, `chapter`, `phase`, `turn`. No arguments to check beyond a null pointer. |

`fe10::vfs` (see [VFS.md](VFS.md)) does the file work for `fe10.vfs`; `services.cpp` adds
the checks and the ownership of buffers.

The services of `fe_*.cpp` take no `Fe10Mod*` (their calls do not act for a mod), so
they cannot tell a stopped mod from a running one. A stopped mod's VM is closed, so a script
cannot reach them; a native caller could.

Changed error codes: a stopped mod gets `FE10_UNAVAILABLE` (not `FE10_INVALID_ARGUMENT`)
from `add_buffer` and `storage.write`, which a script sees as "not available for this mod".
`read_resource` is limited to 64 MiB (stated in `svc.h`). `storage.remove` no longer hides an
I/O error as "not found".

## Reading the game's memory (`fe_*.cpp`)

The Fire Emblem services read host memory that the game's own code fills, so the `fe_*.cpp`
files treat every address as possibly not ready or not valid:

- The three tables are the globals `lbl_804CB790` to `lbl_804CB7A4` (count and array pointer
  per table). They are zero until the game has built the tables. `live()` returns "nothing"
  for a null pointer or a count of 0, so `count` is 0 and lookups return not found.
- A record is reached only through `record()`, which checks `1 <= index <= count` and
  multiplies by the table's stride (person 0xFC, job 0x11C, item 0x50). Numeric fields are
  read with `memcpy` at fixed offsets and widths (the offsets of `tools/fe10data_dump.cpp`,
  which was compared with `tools/formats/fe10data.py`).
- A string field is a 32-bit Wii address stored in the record. A zero slot means "no string"
  (`FE10_NOT_FOUND`). A text is only used when it ends within 256 bytes. A job reference
  (`prev_job` and the like) must point at a record boundary inside the job array. A skill
  slot points at a skill record whose first word is a big-endian address of its ID (skill
  files keep their file form).
- `find` compares the ID string in the first field of each record. It does not call the
  game's name hash or registry, which holds records of every table and can be in an
  unspecified state while the game builds it.
- Units are `lbl_804CB810` (254 records of 0x3F0 bytes); a slot is occupied when its person
  word is non-zero. The `side` is read through the unit's team pointer after a size check.
  Person and job IDs are only given for an address that is a record boundary of the data
  table (`id_of`). The map is `lbl_803EC898`: size words, then layers of 0x1000 bytes with a
  row stride of 64. `map_cell` checks the size (1 to 64) and the tile before reading.
- The only write is `units_set`: it checks field, range, integer and an occupied slot, then
  stores one byte, as `bot.cpp` does for test setups. It does not call the game, so values the
  game derives from it are not refreshed. Treat any new write the same way: one named field,
  a range, and a stated limit.
- `fe10.map` 1.1 (`fe_map.cpp`, pure logic in `fe_map_logic.hpp`) is the first service that
  calls game functions that write. Each is a function the game's own event commands or
  displays call, on the game thread, and each call first checks a battle map is loaded (valid
  size, `sceneryRootGet` non-null) and the tile is inside it:
  - terrain override: type 0x11 entry of the map object list `lbl_803CB770` (128 entries of 8
    bytes, `mapObjFindOrInsert` adds without a bound check, so the service refuses at 112), then
    `sceneryRefreshTerrainAfterChange(model, 0)`, as `SetTerrData` (rK `scriptSetTerrData`); IDs 0..198 (cost table
    `Map + 0x15294`, 199 entries);
  - range: `unitMoveRangeComputeWithExtras(unit)` for a unit on the unit layer whose person and job are records;
    the bytes it writes (`Map + 0x0C`, `+0x708E..+0xF18E`, `+0x15190`, `+0x15294`,
    `+0x2562C..+0x2623E`, rH `map.h`) are saved before and put back after;
  - fog: `lbl_804CB830` (read), `SetSight` `scriptSetSight` (write), layer 2 `Map + 0x200D`;
  - doors and chests: `sceneryFindEntryByFlags` finds the model object, types 0x21/0x23 of the object list
    say open, `scriptInstantDoorOpen`/`scriptInstantDoorClose`/`scriptTBoxOpen` write, closing a chest is the rewind's
    `mapObjRemoveAt` + `sceneryEntryApplyAction(obj, 0, 3)`;
  - dispos: `residentDataFindByName(label)` (the name registry), with a host copy of the label, then
    `room_at` and the dispos.py layout (version 7 only).
  Not refreshed after a write: `set_terrain` changes no model or terrain name; `set_chest`
  gives no item; `set_fog` changes the hidden-unit flags (0x40) itself. The evidence is in
  [SCRIPTING.md](SCRIPTING.md#fe10map).
- Since the M3.2 lots (2026-12-18) more calls write or call the game. Each follows a path the
  game's own code takes, checks its preconditions first and states what it does not refresh;
  the evidence is in the lot sections below:
  - `fe10.data` 1.3 writes flag bits under a mask, references as the game's own record
    addresses, and message IDs that point at host copies (see "fe10.data writes (lot A2)"; it
    also records why new records are a no-go);
  - `fe10.units` 1.4 gives, takes and equips items and adds and removes skills through the
    game's functions, and writes support points; 1.5 moves, spawns and removes units through
    the UnitSetPos, reinforcement and UnitEscape paths. Both need the free cursor of the player
    phase (`free_cursor()`);
  - `fe10.rng` 1.1 keeps the mod's own stream in its `fe10.save` value and calls the game's
    `scriptGetRnd` for `advance`;
  - the `fe10.events` helpers read `.cmb` headers inside MEM1/MEM2 with bounds checks, write one
    trigger parameter, insert mod builtins through the game's own registrar, and read and
    replace message entries and base shop lists in the game's name registry.
- **Host memory as game memory.** HOSTMEM addresses from `fe10_alloc` round-trip through game
  code like MEM1 ones (zeroed, never moved or freed; game thread only), so new texts, spawn
  records, builtin names and shop lists live there. `text_at` and the other readers accept
  MEM1/MEM2 only, so each service accepts the addresses it allocated itself. Code that tests
  a pointer's range or uses the uncached mirror would refuse such an address (not seen on the
  paths used). Details in "New texts and host memory at a stable Wii address".
- **Hooks in game code.** Every hook is one `#if TARGET_PC` call in a game unit that
  `tools/port/ppcheck.py` reports identical; with no handler it is one branch, and off the
  script thread it returns its argument unchanged. The sites are listed in the hook sections.
- The field lists are built once, by `fe10_fe_services_init`, and are never changed.
- `fe10_fe_services_init` is called from `fe10_scripts_init` in `luau_runtime.cpp`, not from
  `fe10_services_init` in `services.cpp`, because the `fe_*.cpp` files reference the game's
  globals (`lbl_*`, `fe10_win`). The `fe10_services_tests` target links `services.cpp`
  without the game, and would not link if `services.cpp` called it.

## Security rules

The script runtime validates nothing itself except what Luau needs to type its arguments
(string or buffer, no NUL byte in a string). A script is untrusted, so the services must:

- check every name, path, size and string they receive, before using it;
- never build a host path from script text without the checks above (`res/` links are
  resolved and compared with the real path of `res/`; storage names cannot contain `/`, `\`
  or `:` and cannot start with `.`);
- bound memory and file counts (the limits in the table);
- refuse a stopped mod (`mod->failed`) when it adds buffers or stores files;
- keep a failing mod from leaving state behind (`fail` and `release` remove its buffers);
- return results through the sink or the struct, never a pointer into service-owned memory
  that outlives the call.

A new service must follow the same rules. The unit tests in `services_tests.cpp` are the
place to prove each one.

## Adding a service

1. **Declare the struct** in `fe10/svc.h`: start with `Fe10ServiceHeader header;`, add the
   function pointers (every call that acts for a mod takes `Fe10Mod* mod`), and define the
   ID macro (`#define FE10_FOO_SERVICE "fe10.foo"`). Never reorder or remove fields of a
   released minor version; for a new minor, append.
2. **Implement it** in `services.cpp` (or a new file listed in `port/CMakeLists.txt` next to
   `mods/registry.cpp mods/services.cpp`, and in the `fe10_services_tests` target). Validate
   every input. Define the `const` struct with `FE10_SERVICE_HEADER(Type, 1, 0)` and register
   it in `fe10_services_init`. Keep it free of C++ exceptions: this code is built without
   them.
3. **Add tests** in `services_tests.cpp`: good input, every refusal, limits, a stopped mod.
4. **Bind it in `luau_runtime.cpp`** (a Fire Emblem module: in `luau_fe_<module>.cpp`, see below):
   - add a `const Fe10FooService* foo` pointer to `Vm`, and set it in `start()` with
     `service<Fe10FooService>(FE10_FOO_SERVICE)`;
   - write the `l_foo_*` functions: check arguments with `luaL_check*` (`check_text` for
     strings, `check_bytes` for buffer or string), call the service, then convert the
     `Fe10Result` with `raise(L, result, "foo.name")`, or return `nil`/`false` for the
     "normal absence" cases as the existing ones do (`finish_read`, `remove_buffer`);
   - add the module in `install_modules`: a table, the functions with `add_function`, then
     `end_module(L, "fe10.foo")` (read-only). Do it inside `if (vm.foo)`, so a build without
     the service simply has no module;
   - add the declaration to `sdk/luau/fe10.d.luau` (type and `require` overload) and a
     section to [SCRIPTING.md](SCRIPTING.md).
5. **The rule for callbacks.** No VM call that can raise may be made inside a service
   callback, and a service must never call into the VM. The VM raises script errors as C++
   exceptions, and `services.cpp` is built without exceptions, so an exception that unwinds
   through it would be undefined behaviour. The services only report a result; the binding
   in `luau_runtime.cpp` raises after the service returned. This is also why
   `fe10.host.fail` only marks the mod as failed: the VM is closed later, between calls
   (`guarded` in the runtime), never while it is running.

## The minor-version bumps (`fe10.units`, `fe10.data`)

`fe10.units` is the worked example of `FE10_SERVICE_HAS`. Version 1.0 had `count`, `fields`,
`string_fields`, `number`, `string`, `item` and `at`. Version 1.1 appended `set` at the end of
`Fe10UnitsService`, and `gUnits` is registered with `FE10_SERVICE_HEADER(Fe10UnitsService, 1, 1)`.
A user that asked for minor 0 (`fe10_service_find(id, 1, 0)`, as `luau_runtime.cpp` does) gets
the service, and the provider's `size` says whether `set` is there. `install_modules` adds
`units.set` to the Luau module only when
`FE10_SERVICE_HAS(vm.units, Fe10UnitsService, set)` is true, so a script on a provider older
than 1.1 has no `units.set`, instead of crashing on a missing pointer. Version 1.2 appended `set_item_uses` the same way, 1.3 appended `stats`, 1.4 the item, skill and support functions, 1.5 `move`, `spawn` and `remove` (`gUnits` is now registered as 1.5; each Luau function is bound only under its own `FE10_SERVICE_HAS` check), and `fe10.data` 1.1 appended `set` (1.2 appends nothing: it marks the extra table numbers of lot A1; 1.3 appends `flag_mask`, `set_flags`, `set_ref` and `set_text`, each bound under its own check, lot A2); both
are bound only under their own `FE10_SERVICE_HAS` check. `fe10.map` 1.1 appended thirteen fields
(`set_terrain` to `dispos`), each bound under its own check. Never call a field newer than the
minor you asked for without that check.

## The level-up hook (`fe10_scripts_levelup_gain`)

`fe10.battle` is not a service. The host function `fe10_levelup_gain` (`gameplay.cpp`, called
for each stat roll of a level-up) computes the port's own result and passes it to
`fe10_scripts_levelup_gain(growth, blossom, level, stat, gain)` in `luau_fe_battle.cpp`:

1. Returns `gain` unchanged at once when no handler was ever registered (one branch), or when
   the caller is not the thread that started the scripts (`gThread`).
2. Otherwise, for each running VM with handlers, in start order, `guarded` runs
   `run_levelup`: for each handler in registration order it builds the argument table
   `{growth, blossom, level, stat, gain}` and calls it with the 250 ms callback budget.
3. A number result becomes the gain: rounded, clamped to 0 to 3, NaN ignored. Another result
   keeps the gain.
4. A handler that raises or times out calls `fe10::script::fail` and stops the loop of that
   mod; the gain stays what it was; `guarded` then closes the VM, between calls. The game
   continues.

The hook runs inside the game's level-up code on the game thread, not inside a service
callback, so the rule of not entering the VM from a service does not apply. It must still
not throw out of the host: `guarded` catches everything. `FE10_SCRIPT_SELFTEST=1` makes the
first frame call the host hook with fixed arguments (restoring the game's RNG state after
each call) and log the results; it is a development check, and it was the only check of the
hook so far.

## Watchers and the talk hook

Two more callback paths are Luau-only (the service structs did not change; `fe10.game` stays
1.0):

- **Chapter, turn and phase.** `poll_game` in `luau_fe_game.cpp` runs from
  `fe10_scripts_frame` before the update callbacks, only when some mod registered a watcher.
  It reads `fe10.game` `state`, remembers the first values after the tables load, and on a
  change calls the registered callbacks (chapter, then turn, then phase) through `guarded`
  with the 250 ms budget.
- **Talk text.** `fe10_talk_begin` in `gameplay.cpp` calls `fe10_scripts_talk(text)` after it
  has released its own lock. `fe10_scripts_talk` returns at once without handlers or off the
  script thread, cuts the text at 4096 bytes, and calls each mod's `on_talk` handlers with
  the text as a Lua string. It is observation only: the return value is ignored and the
  game's text is not changed.

- **Forecast.** `fe10_scripts_forecast(battle, attacker, defender)` is called from a line the
  port adds to the game's own source (`#if TARGET_PC`, at the end of the function that
  prepares a strike's numbers; `tools/port/ppcheck.py` reports the unit identical). It is
  one branch with no handler, and a no-op off the script thread. `fe_battle.cpp`
  (`fe10_fe_forecast_unit`, `_get`, `_set`) accepts only the three BU structs of the game's
  Battle (address and stride checked), reads and writes 16-bit stat fields at +0x448 and
  limits writes to integers of -32768 to 32767. The runtime applies a handler's returned
  changes only when the handler returned without error.

- **Damage, EXP and events.** `fe10_scripts_damage(battle, attacker, defender, damage, result)`
  (called from rB `skillsResolveAndAmendDamage` for a strike that hit, result 0x6E, or crit, 0x6F) and
  `fe10_scripts_exp(unit, opponent, exp)` (rO `menuDescInitPlateTable`, CalcExp) run the `on_damage` and
  `on_exp` handlers and return the final value, clamped to 0..127 and 0..100; they return the
  argument unchanged with no handler or off the script thread. `fe10_scripts_event_begin(header)`
  (rR `scriptVmPushFrame`) and `fe10_scripts_event_end(header, result)` (`scriptVmRun`) feed
  `on_event`; observation only, kind 0 functions are not reported. To read the BU structs and
  the event header, `fe_battle.cpp` and `fe_events.cpp` export two extern C helpers that are not services:
  - `int fe10_fe_bu_hp(const void* bu, int* out)`: the current HP byte of a Battle BU (+0x114),
    for `defender_hp` and `killed`; 1 = ok.
  - `int fe10_fe_event_info(const void* header, Fe10EventInfo* out)`: reads a `.cmb` function
    header inside MEM1/MEM2; 1 = ok. `Fe10EventInfo` is `{ int kind; int index; char script[21]; }`:
    `kind` is header +0x0C (0 = plain function), `index` header +0x10, `script` the owning
    script's own file name (`char[20]` at +0x04, `""` when unreadable). See
    docs/formats/maps_events.md 4.1.

## The strike, triangle, affinity and biorhythm hooks

Lot D1 (2026-12-17). Five `fe10_scripts_*` entry points (`fe10/scripts.h`, D1 block) run the
`fe10.battle` handlers of `luau_fe_battle.cpp`; their callbacks are in `hook_list(vm, &key)` and
each keeps its own handler counter, so with no handler every entry point is one branch, and off
the script thread it returns its argument unchanged and writes nothing. Each game site is one
`#if TARGET_PC` block; `tools/port/ppcheck.py` reports all six units identical.

| Hook | Game site (host build selection) | Reads / writes |
|---|---|---|
| `fe10_scripts_strikes(battle, a, d, n, 0)` | rB `wip/fn_80027D9C.cpp` (selected draft, an inexact unit): after the brave check (`n` 1 or 2), before the Astra / Adept / doubling-skill loops | returns 1..4 |
| `fe10_scripts_strikes(..., 1)`, `fe10_scripts_follow_up(..., 1)` | `auto/80020000/fn_8002C774.c`: the preview count (strikes, x2 on a follow-up) that `battleBlowCountOfSide` gives the preview window (`wip/fn_8003DD6C.cpp`: 2 -> `x2`, 4 -> `x4`) and the battle scene (rG `battleSceneNameWindowsStart`) | returns the count / 0..1 |
| `fe10_scripts_follow_up(battle, a, d, rule, 0)` | rB `fn_8002B828.cpp` (one exchange), both sides; `rule` is the speed rule (`+0x44C` at least 4 above, and for side a not `f15ec & 0x200/0x8000`). After it the game still requires `!lbl_803C8DA0.xa2` and that the opponent's `x482` (set by a stopping skill in `skillsResolveAndAmendDamage`) is clear | returns 0..1 |
| `fe10_scripts_triangle(battle, a, d, ta, td)` | rB `fn_8002742C.cpp`, end of `weaponTriangleBonus` (after `weaponTriangleLookup` read `lbl_803EC3AC`, the parsed `3SukumiData`, and reaver negation) | BU `+0x474` damage, `+0x476` hit (s16), -127..127 |
| `fe10_scripts_affinity(bu, bonus, kind)` | rB `fn_8002FA8C.c`: `unitSupportBonusApply` (kind 0, support partner, `unitSupportBonusCollect`) and `battleStatsAffinityBonusFill` (kind 1, unit affinity against `lbl_803CAB38 +0x92`, the 8x8 `DivineParam` table `lbl_80412B18` via `unitAffinityBonusFill`), before the six s8 are added to BU `+0x448/+0x44A/+0x44E/+0x450/+0x454/+0x456` | the six s8 in place |
| `fe10_scripts_biorhythm(unit, value, bonus)` | rH `fn_801209D0.cpp`, `unitBiorhythmBonus` (after `bioParamRowPick` read `BioParam`): every caller (stats in `battleForecastCompute`, skill rolls in `blowCountDecide` / `battleSequenceRunCommand` / `skillsResolveAndAmendDamage`, status windows) | s8 `[2]` hit, `[3]` avoid, `[4]` crit, `[5]` skill activation; `[0]`, `[1]`, `[6]` untouched |

- **Roll slots.** Each strike consumes one slot of `lbl_803C8DA0` (u8 `[0x20]` at +0x00, s16 `[0x20]`
  at +0x20 and +0x60, next slot u8 at +0xA0, advanced by `battleSceneCounterInc` in `battleBlowResolve`; reset
  at the end of `battleSequenceRunCommand`). Past slot 0x1F a strike would read the next arrays as forced
  results (+0x20 flags read 0x3039) and scripted damage (+0x60 != 0x3039). The original stays
  under 32 (at most 10 per round). So a resolved round's increase is fitted:
  `(0x20 - slot) / 5` base strikes (5 = Astra), never below the game's count
  (`fe_battle_rules.hpp`, tested in `fe_battle_tests.cpp`). Limit: rounds the handlers leave alone
  are not limited, so a battle whose earlier rounds were raised can still use more slots if a
  later round procs Astra; not seen.
- **Not refreshed.** The strike count and follow-up change only the rounds; the enemy AI's attack
  choice (rM `aiSimulateDuelOutcome`) keeps its own speed rule. The triangle and affinity values are
  recomputed by the game at every `battleStatsPrepare` call, so a handler must answer every call.
- **Helpers** (`svc_fe.h`, D1 block): `fe10_fe_bu_triangle` / `fe10_fe_bu_set_triangle` (Battle BU
  only, -127..127), `fe10_fe_roll_slot` (`lbl_803C8DA0 +0xA0`), `fe10_fe_unit_number` (a Battle BU
  through its unit pointer, or a unit-table record boundary).
- **Battle log** (Battle `+0xDE0`, rA `eventPushValue`): s16 count, then 4-byte entries `{u8 code,
  u8, s16 value}`; codes below 0x88 are stored as given. One strike: `0x24`, `0x25` (BU a strikes)
  or `0x26` (BU b), `0x29` in a follow-up round, ..., `0x2A`; `0x71` after the header means the
  side cannot attack; `0x28` opens a status strike (`battleCounterBlowResolve`). The enemy phase's attack
  search (`battleSequenceRunWithVantageRoll(..., 0xF)`) reuses the Battle, so a dump must be taken before it.
  `tools/port/script_checks/d1/check_dump.py` reads it from a state dump.
- Evidence: see SCRIPTING.md, `fe10.battle`. Limits: only Edward against one bandit in the
  prologue (no brave weapon, no Astra, no non-zero affinity bonus from the game), Rev 0, macOS.

## The strike resolution, counter and staff EXP hooks

Lot D2 (2026-12-17). Three game lines, each one `#if TARGET_PC` call, one branch with
no handler and a no-op off the script thread (`ppcheck` identical):

- `fe10_scripts_strike(battle, attacker, defender, damage, result)` in rB `battleBlowResolve`, after
  `skillsResolveAndAmendDamage` and the Resolve/Wrath logs (0x46, 0x47, 0x49), before `eventFinishSlot` closes the
  strike's log group and `battleResolveHit` subtracts the HP. `battleResolveHit` applies whatever
  damage BU +0x45A holds whatever the result byte (+0x445) says, so a miss with damage loses
  HP; it also sets BU +0x492 ("dealt damage", read by CalcExp) when the damage is not 0.
- `fe10_scripts_counter(battle, attacker, defender, damage, kind)` in rB `battleCounterBlowResolve`, after
  the clamp of BU +0x488 to 0..0x7F and before Mercy's cap (`lbl_804CA6A0`); `kind` is the
  struck unit's +0x486 (0x64 Counter, 0x69 Aura, 0x57..0x5A Howl/Sonic/Call/Vortex, set in
  `skillsResolveAndAmendDamage`).
- `fe10_scripts_staff_exp(unit, target, exp)` in rO `battleStaffExpAward` (called from the staff
  effect functions in `auto/801C0000`), after `CapExp`; the result is capped again.
- **Helpers** (svc_fe.h, D2 block). `fe_battle_resolve.cpp` exports three read-only helpers:
  `fe10_fe_battle_log_group` reads the open group of the battle log at Battle +0xDE0 (rA
  `eventPushValue` list: s16 count at +0, s16 mark at +2, 4-byte entries `{u8 code; u8; s16
  value}` from +4, at most 0x1FF; `eventBeginSlot` opens a group and sets the mark,
  `eventFinishSlot` closes it; groups do not nest), only for the game's Battle `lbl_803C8E80`
  and only when `1 <= mark <= count <= 0x1FF`. Codes below 0x88 are stored as given
  (`eventTypeResolve`). `fe10_fe_battle_skill` maps a code to a skill ID with the game's own table
  `battleEventSkillRecordForCode` (rF, the battle skill banner; 43 codes, `fe_battle_resolve_logic.hpp`): each
  case names an .sdata slot that holds the host address of the ID string (generated host
  data; the strings were read from it, e.g. `lbl_804CA688` -> `SID_WRATH`); the string must
  start with `SID_`. `fe10_fe_bu_item2` gives the item ID at BU +0x41C (the staff
  `battleStaffExpAward` reads), through `id_of`. Limits: a skill the game does not log is not seen; the
  owner side of a code follows `battleEventCodeFighterSide` (0x47, 0x5E, 0x5F, 0x6A are the defender's).

## Fire Emblem service files

Split on 2026-12-17 so that work on different modules does not touch the same files
([DOMAIN_SERVICES_PLAN.md](DOMAIN_SERVICES_PLAN.md), stage 0). No behaviour changed.

| Part | Service side (no exceptions) | Luau side (`-fexceptions -frtti`) |
|---|---|---|
| Shared | `fe_common.hpp`: game globals, table descriptions, `live`, `room_at`, `text_at`, `record`, `unit_rec`, `id_of`, `map_size`, `map_cell` | `luau_internal.hpp`: `Vm`, `call`, `guarded`, `run_with`, `run_value_hook`, `raise`, `check_text`, `add_function`, `end_module`, `hook_list`, `gThread`, the budgets |
| Registration | `fe_services.cpp` (`fe10_fe_services_init`) | `luau_runtime.cpp` (`install_modules` calls one `install_<module>`) |
| `fe10.data` | `fe_data.cpp`; tables beyond person/job/item: `fe_data_tables.cpp` (`extra_*`) | `luau_fe_data.cpp`; `luau_fe_data_tables.cpp` |
| `fe10.game` | `fe_game.cpp` | `luau_fe_game.cpp` (`poll_game`) |
| `fe10.units` | `fe_units.cpp` | `luau_fe_units.cpp` |
| `fe10.map` | `fe_map.cpp` | `luau_fe_map.cpp` |
| `fe10.rng` | `fe_rng.cpp` | `luau_fe_rng.cpp` |
| `fe10.battle` | `fe_battle.cpp` (forecast, BU); `fe_battle_resolve.cpp` | `luau_fe_battle.cpp`; `luau_fe_battle_resolve.cpp` |
| `fe10.events` | `fe_events.cpp` (pure rules of lot E1: `fe_events_logic.hpp`); `fe_events_base.cpp`; `fe_events_cmb.cpp` | `luau_fe_events.cpp`; `luau_fe_events_base.cpp`; `luau_fe_events_cmb.cpp` |
| Pure-logic tests | `mods/tests/fe_<module>_tests.cpp` (`fe10_fe_logic_tests`, a graphics suite) | |

A hook added after the split keeps its callbacks in `hook_list(vm, &key)`, keyed by an
object of its own file, instead of a new list in `Vm`. The `install_*` functions of the
second files of a module add their functions to that module's table before it is sealed.

## fe10.data extra tables (lot A1)

Tables above `FE10_DATA_TABLES` (ids `FE10_DATA_SKILL` ... `FE10_DATA_BIO_PARAM` in `svc_fe.h`) are
answered by `extra_*` in `fe_data_tables.cpp`; the pure parts (bounds-checked `Space`, big-endian
readers, the support and bond walks, names) are in `fe_data_tables.hpp` and tested in
`tests/fe_data_tests.cpp`. All read-only; `data_set` is untouched and refuses them.

| Table | Where the game keeps it | Evidence |
|---|---|---|
| skill | `lbl_804CB7AC` (count `lbl_804CB7A8`), 0x2C-byte records, file form; list pointers at +0x24/+0x28 point at 8-byte `{flag, pad, BE ptr id}` entries | `skillRecordAt`, loader `gameDatabaseLoad` |
| terrain | `lbl_804CB7B0`, 199 records of 0x10; +8 points at a 0x2C parameter block (bonuses, heal, flags, three strings, 23 move costs from +20) | `terrainRecordById`, `databaseTerrainHashAll` (0xC7 loop) |
| reliance | `lbl_804CB7B4`, count = BE u32 before it; variable records `{ptr pid, u32 k, k x {ptr, s8, u8, u16}}`; partner pointers were replaced by person record addresses | `supportResolvePartners` |
| reliance_param | `lbl_804CB808` = block `RelianceParam`, 16 bytes | `supportResolvePartners` |
| kizna | `lbl_804CB7E4`, count = BE u32 before it, 0xC records; both IDs replaced by person records; the game's loop ends at the first null | `entryListResolveRecords` |
| triangle | native array `lbl_803EC3AC[9][3]` of `{attacker, defender, s8 damage, s8 hit}`, filled from `3SukumiData` (weapon type indices through `weaponTypeFromName`) | `weaponTriangleTableLoad`, `weaponTriangleLookup` |
| bio, bio_param | not stored: the game finds blocks `BioData` (10 x 4 BE floats) and `BioParam` (5 x {BE float, 8 s8}) by name each time | `biorhythmThresholdsScaled`, `rP NOTES.md` |

Limits: the block names resolve through `residentDataFindByName` (a hash lookup under the game's lock), called
from the script thread with a host string whose address is above 4 GiB (the function treats
smaller values as Wii addresses; the code refuses them). Every pointer from game memory is
checked against MEM1/MEM2 and a record bound (`maxRecords`, `maxPartners`). The terrain count (199) and the triangle count
(27) are the game's loop bounds; the others come from the file's header word. Rev 1 was not run.
## Items, skills and supports (`fe10.units` 1.4)

Lot B1 of [DOMAIN_SERVICES_PLAN.md](DOMAIN_SERVICES_PLAN.md), in `fe_units.cpp` (pure checks in
`fe_units_logic.hpp`, tested by `fe_units_tests.cpp`). Evidence is the decompiled source named
below and the in-game check `tools/port/script_checks/b1/check.sh` (prologue, Rev 0, macOS).

**Layout (unit record, 0x3F0 bytes; rH `unit.h`).**
- Inventory: 7 entries of 0x28 bytes at +0x1BC: item (32-bit window offset of an item
  record), uses at +4, a flag byte at +5 whose top bit (0x80) is `equipped` (MWCC allocates
  bit-fields from the top bit; `itemSlotClear` clears every field). Bytes +6..+0x27 hold a forged
  name and bonuses (`fn_801116B8.cpp`), not used here.
- Skills: 18 entries of 8 bytes at +0x12C (`fn_8011ABCC.cpp`, `fn_8011B32C.cpp`; the battle copy
  reads `x12c`): a 32-bit window offset of a SkillData record, a kind byte, a flag byte. Skill
  records stay in file form (big-endian ID pointer at +0) in the array `lbl_804CB7AC`, 0x2C
  bytes each, `lbl_804CB7A8` of them (rP `gameDatabaseLoad`, `skillRecordAt`). +0x1E is the capacity
  cost (`skillTableCapacityUsed` sums it for entries without flag 2), +0x1F non-zero makes it a shown
  skill (`skillTableCountRestricted` counts them; the skill scroll `skillTableStoreIfRoom` and the base menu
  `procBaseSellShopSpawn` allow 6), +0x20 is the length of the first condition list (the slot
  constructor sets flag 1 when it is 0). Capacity: `unitSkillCapacityMax` = job +0xF7 (`skill_capacity`
  of `fe10data.py`), +15 or +50 with the laguz gauge.
- Supports: the person's RelianceData record (person +0xDC, a window offset set by
  `supportResolvePartners`; the record stays big-endian: partner count at +4, then 8-byte entries whose
  first word is the partner's person record). Points: one byte per partner at unit +0x300
  (0x48 bytes, `unitClearSupportBytes`), in the record's order. Level: `unitSupportRankAt` against the three
  thresholds at `lbl_804CB808` (RelianceParam: 50, 100, 150 on the disc).

**Game functions called** (only while `free_cursor()` holds, the rule of `rewind.cpp`
`blockReason`: phase 0, `E_BMapPlph` at its free cursor, no move range, conversation, tutorial
demonstration, `E_BattleSeq`, map menu, move-limit view, command plate or `E_BMainSeq2`;
otherwise `FE10_UNAVAILABLE`):
- give: `itemSlotClearReturnSelf` (temporary entry), `itemSlotInitByName` (item by IID through the name registry,
  maximum uses), then the uses, `unitAddItemAndEquip` (first free slot, auto-equip when nothing is
  equipped; the add of trades `rT actionShoveLandingApply`, the convoy `unitItemAddWithFlags` and `unitGiveTemporaryWeapon`),
  `itemSlotDtor`. The registry's result must be the record `fe10.data` found for the IID.
  `unitAddItemByName`, the event builtin's add (`scriptUnitAddItem`), does the same with maximum uses.
- take: `unitRemoveItemSlot` (the event builtin `scriptUnitDelItem` and the discard path call it): clears
  the slot and compacts (`unitCompactItems`). The equipped flag is not moved to another item.
- equip: `unitEquipItem` (weapon or staff, item flags word +0x3C & 0x11: `unitEquipWeapon`; accessory,
  & 0x60: `unitEquipStaff`). `unitEquipWeapon` with an index clears every weapon's flag before its own
  usability test, and the unit would be left with nothing equipped: the service calls the
  same test, `unitCanUseItem`, first. An equipped weapon is moved to slot 1 by `unitMoveItemToFront`.
- skills: `skillTableAddRecord(list, skill, 2, 0)` (the base menu's add, `rI forgeCardPanelLayout`; 2 and 0
  as the event builtin `scriptUnitAddSkill` passes to `skillTableAddByName`, the by-ID wrapper) and
  `skillTableRemoveKey` (the base menu's remove), each followed by `skillTableCompact` (sort, as the skill
  scroll after an add and the base menu after a remove). The by-ID wrappers `skillTableAddByName` /
  `skillTableRemoveByName` go through the name registry and were not used. Neither function checks for
  a free slot: `skillTableAddRecord` writes through a null pointer when all 18 are taken, hence the
  service's check.
- reads: `unitSkillCapacityMax`, `skillTableCapacityUsed`, `skillTableCountRestricted`, `unitSupportRankAt`, `unitEquippedWeaponIndex`.

**Writes without game code.** `set_support_points` stores one byte. The support conversations
the game records are separate (bit-set objects at +0x2EC and +0x348, +0x358, +0x368 that the
save writes next to the points, `savegame.py` `bits_*`); the status screen's support list did not
show Micaiah after Edward's points with her went to 120.

**Not refreshed.** A move or attack range on screen, an open menu. Nothing else was needed in
the check: the status screen, the forecast and the Battle Save read the new state.

**Checked** (2026-12-17, Rev 0, macOS ARM64, `check.sh` modes 0 and 1, 17 and 33 PASS, 0 FAIL):
capacity equals the job's `skill_capacity` in `fe10.data`; used capacity equals the listed
costs; support levels follow the thresholds; the forecast attack equals Str + might of the
equipped weapon + the triangle bonus of `fe10data.py`'s triangle table (14 with the Iron Sword,
11 with the given Bronze Sword); the status screen (screenshots of check.sh) showed the given
sword equipped with 7/50 uses, the Vulnerary gone and Miracle with capacity 10/15; the Battle
Save read by `savegame.py` and the resumed session matched the script's items, skills and
support points. Limits: see SCRIPTING.md "Open points".

## fe10.data writes (lot A2)

`fe10.data` 1.3 appends `flag_mask`, `set_flags`, `set_ref` and `set_text` to `Fe10DataService`
(see [the minor-version bumps](#the-minor-version-bumps-fe10units-fe10data)). They are in
`fe_data.cpp`; the pure parts (field tables, masks, skill slot bytes, the text pool) are in
`fe_data_write.hpp` and tested in `tests/fe_data_tests.cpp`. Like `set`, each call writes one
field of one live record, checks the field, the bits or the ID first, calls no game function and
refreshes nothing the game derived from the old value. Runs on the game thread (service calls).

`fe10.data` 1.4 has the same functions. `set` also takes the person field `affinity_rt`, 1 (fire) to 8 (earth): the byte
+0xE1 that `affinityIndexFromName` fills and the support bonus reads live (`unitSupportBonusApply`). Any other value is refused.

### Flag fields

| Field | Offset, width | Written by the loader | Writable mask |
|---|---|---|---|
| item `flags_hi`, `flags_lo` | +0x38, +0x3C: one `u64` in Wii word order (`fe10_wii_u64`), host-order words | `itemFlagKeywordParse` from the attribute names (`gameDatabaseItemsLoad`), then `itemSetTypeFlags` from the weapon type | hi `0x07FFFE1F`, lo `0xFFFFF708` |
| item `effective_vs_rt` | +0x0C, `u16` | `classTagsAddByName` -> `classTagBitFromName` (SFXC name -> bit) | `0x1FFF` |
| job `class_types_rt` | +0xEE, `u16` | same, in the job loader `gameDatabaseJobsLoad` | `0x1FFF` |

- **Masks.** Item flags: the bits `itemFlagKeywordParse` can set. Left out: `flags_lo` 0x01 to 0x80, which
  `itemSetTypeFlags` sets from `type_rt` (0x04 is set by both the type and the attribute `blow`), and
  bits no attribute sets. SFXC: MAGE 0x1, FLY 0x2, KNIGHT 0x4, ARMOR 0x8, ALIZE 0x10, HUMAN 0x20,
  BEAST 0x40, DRAGON 0x80, BIRD 0x100, FINAL 0x200, HERO 0x400, BOSS 0x800, DOORBREAK 0x1000
  (names read from the Rev 0 DOL at the Rev 0 address of `lbl_803680E8`; `rfee01.physical`).
  0x8000 is `classTagBitFromName`'s answer for a null or unknown name, not a class: not writable.
- **Item attribute bits** (`itemFlagKeywordParse`, names from the DOL). `flags_lo`: 0x8 magblow, 0x100
  twice, 0x200 magsw, 0x400 revatr, 0x1000 longfar, 0x2000 poison, 0x4000 sh, 0x8000 crit0,
  0x10000 sealcrit, 0x20000 skysfxseal, 0x40000 lycsfxseal, 0x80000 lycdamhalf, 0x100000 sfxseal,
  0x200000 finalonly, 0x400000 blackonly, 0x800000 heroonly, 0x1000000 humanonly, 0x2000000
  beastonly, 0x4000000 shootonly, 0x8000000 eqA ... 0x80000000 eqE. `flags_hi`: 0x1 eqF ... 0x8
  eqI, 0x10 eqrevA, 0x200 (with lo 0x4000) stone, 0x400 movtw, 0x800 breath, 0x1000 resire,
  0x2000 weakA, 0x4000 stormsw, 0x8000 flutter, 0x10000 infinity, 0x20000 valuable, 0x40000
  healing, 0x80000 rest, 0x100000 curesilence, 0x200000 curesleep, 0x400000 powuplv, 0x800000
  expandrange, 0x1000000 sealsteal, 0x2000000 ownerreinforce, 0x4000000 lookschange.
- **Readers seen** (each reads the live record): `unitClassAbilityMaskMatches` (rH `fn_8012BA20.cpp`), the
  effectiveness test: the defender's job `class_types_rt & mask`, where the defender's own weapon
  can clear bits (lo 0x20000 removes FLY, 0x40000 removes BEAST 0x10, 0x100000 cancels it); its
  caller `battleForecastCompute` (rB) triples `might + bonus` when it holds. The mask is the battle unit's
  copy of the attacker weapon's `effective_vs_rt` (BU +0x45E; where it is filled was not traced,
  so write a weapon's mask before the battle, as the check does); the job's bits are read at each
  strike (a write between two strikes of one battle showed at the next one).
  `battleForecastCompute` also skips the Str/Mag bonus when `flags_lo & 0x4000` and ignores the opponent's
  skill `lbl_804CA57C` when `flags_hi & 0x2000`. `unitCanUseItem` (rH `fn_80129CB8.cpp`), "can use
  the item": eqA..eqI and 0x200000/0x800000/0x2000000... need skills, humanonly needs job
  `class_types_rt & 0x20`, blackonly needs one job.
- **Person records have no flag word.** The loader (`gameDatabasePersonsLoad`) keeps `unk_b3` (+0xE0, a mask
  0/3/7/15/31 in the file) whose reader was not found; it stays read-only. A person's "female"
  flag becomes the skill `SID_FEMALE` (a skill slot).

### Reference fields

- **Job `prev_job`, `next_job`, `alt_job`** (+0x10, +0x14, +0x18). The loader stores the file's
  string pointer, then `jobRecordResolvePointers` replaces each with `residentDataFindByName(name)`, the name registry's
  record pointer: the address of the job record. `set_ref` stores that address (window offset of
  `lbl_804CB79C + (n - 1) * 0x11C`) for an ID that `find` resolves. Refused: the record itself,
  and for `prev_job`/`next_job` a target whose chain through the same field reaches the record
  (a loop; `alt_job` pairs point at each other by design). `nil` stores 0, which the file also
  has for "none".
- **Skill slots** (person +0x4C, job +0x24, 18 x 8 bytes). `skillTableAddByName` -> `SlotAdd` (rH
  `fn_8011ABCC.cpp`): `{u32 skill record address, u8 uses, u8 flags, 2 pad}`; the person loader
  passes uses 0, flags 2, the job loader uses 1, flags 0; the `Slot` constructor adds flag 1 when
  byte 0x20 of the skill record is 0. `set_ref` writes the same bytes for a skill ID resolved
  through the skill table (`lbl_804CB7AC`, 0x2C per record). The lists are scanned over all 18
  entries (`SlotFind`, `SlotEmpty`), so an empty slot between used ones is valid. Refused: a skill
  already in another slot (`SlotAdd` never stores one twice). Units keep their own copy (unit
  +0x12C, 18 slots): a changed person or job skill shows in units built after the write.
  Derived values are not refreshed: the job's `max_level_rt` (40 with `SID_ANIMALIZE`, set once by
  the loader).
- **Not writable:** job `natural_weapon` and person `job` (file string pointers whose readers were
  not traced), the `extra_skill` fields, item `effect*`, and the IDs.

### New texts and host memory at a stable Wii address

**Finding: possible.** The port reserves a 4 GiB window at `fe10_win` and a 32-bit game pointer
is the offset into it (`fe10/host.h`, P3 memory model). Besides MEM1 (0x80000000-0x81800000) and
MEM2 (0x90000000-0x94000000) it commits HOSTMEM, 0x10000000-0x30000000, which `fe10_alloc`
(`os_min.cpp`) hands out: zeroed, 32-byte aligned, bump allocated, never freed, never moved. Game
code turns a slot into a host pointer with `fe10_win + slot` and no range check, and `fe10_c32`
turns any host pointer inside the window back into its offset, so a HOSTMEM address round-trips
through game code like a MEM1 one. The port already relies on this: `internString` gives string
literals of host-compiled game code (message IDs, sound names) HOSTMEM copies, and the bot, the
game menu and the rewind UI do the same at run time.

`set_text` copies a text once into `fe10_alloc` memory (pool in `fe_data_write.hpp`: one copy per
distinct text, at most 256 texts and 16 KiB of text per session, then `FE10_ERROR`) and stores
its offset in the record. Evidence (2026-12-18, Rev 0): PID_GOON `name_msg` pointed at a copy of
`MPID_IKE` made the game's unit window show "Ike" over a bandit (mode 0: "Bandit").

Limits for every user of this (lot E3 included):
- `fe10_alloc` has no lock. Call it on the game thread only (the script thread is the game
  thread); the other run-time callers are game-thread code too.
- Nothing is freed: bound what a mod can allocate, and reuse copies.
- `text_at` and the other service readers accept MEM1/MEM2 only; a reader must accept the
  addresses it allocated itself, as `string_of` does for the pool.
- Game code that tests a pointer's range (`>= 0x80000000`) or builds the uncached mirror
  (`p + 0x40000000`, mapped for MEM1/MEM2 only) would not accept a HOSTMEM pointer. Not seen on
  the message-ID path; check each new consumer.
- For message text (E3): this gives a stable address for new bytes. Whether the message tables
  store pointers or offsets into the loaded `Mess/*.m` data decides whether an address helps; if
  they store offsets, the VFS buffer of the message file stays the route.

### New records (spike): no-go

Not implemented. Findings:
- **Allocation.** Each loader runs once at boot and allocates exactly `count` records:
  `heapAllocMain(count * stride + 0x10)` then `fn_8028BE18` (array new with a count header and a
  constructor per record), zeroed and filled (`gameDatabasePersonsLoad` persons, `gameDatabaseJobsLoad` jobs,
  `gameDatabaseItemsLoad` items). No reload path exists.
- **Pointers into the tables.** Units (+0xEC person, +0xF0 job), inventory slots (item record at
  slot +0; units, convoy, shops), battle units during a battle, job `prev/next/alt_job`, support
  and bond records (rewritten to person record addresses, lot A1), skill slots of persons, jobs and
  units (into the skill table), and the name registry: `residentSymbolAdd(id, record)` registers every
  record and `residentDataFindByName(id)` returns its pointer to any caller. Only the index accessors
  `personRecordById`, `jobRecordById`, `itemRecordById`, `skillRecordAt` recompute from the base global.
- **Saves.** `nameRegistrySave` writes the count and the ID of every person, job, item and skill into
  the save header, and units are saved by record index. A save that refers to a new record cannot
  be read by the console or by a session without the mod: against the console-compatible saves
  rule.
- **Go/no-go.** Reallocating a table: **no-go** (every cached pointer and registry entry would
  dangle). A later design could reserve spare records at boot (a `TARGET_PC` hook in the three
  loaders allocating `count + K`, registered under new IDs), but only with a save policy decided
  first (refuse saving references to new records, or keep them outside the console's bytes) and
  an audit of count-sized arrays. Not part of lot A2.

## fe10.events skip, trigger parameters, chapter transitions (lot E1)

No service struct: three game hooks, `fe10_fe_event_*` / `fe10_fe_flag` helpers (E1 block of
`svc_fe.h`, `fe_events.cpp`), the pure rules in `fe_events_logic.hpp` (tested in
`tests/fe_events_tests.cpp`) and the Luau side in `luau_fe_events.cpp` (lists through
`hook_list`, counters `e1::gTriggerHandlers` / `gChapterHandlers`). `ppcheck` reports both edited
units identical.

| Hook | Site | Evidence |
|---|---|---|
| `fe10_scripts_event_skip(header)` | `eventCallerStep` (rD), the runner of the event procs that `kind3NodeMatchSpawn` (kind 3), `kind6NodeMatchSpawn` (6), `kind1NodeFlagSpawn` (1), `kind2NodeMatchSpawn` (2), `kind4AreaEventSpawn` (4), `kind7NodeSpawn` (7), `kind8NodePairSpawn` (8), `kind9NodeSpawn` (9), `battleTalkSpawn` (10, 11), `kind15NodeSpawn` (15), `kind17NodeSpawn` / `kind18NodeSpawn` (17, 18) create with a kind and a condition. Added to its condition: `kind matches && cond(cur) && !skip(cur)`, so a skipped function takes the "no match" path (next function) | the procs set `+0x34` kind and `+0x38` condition (`lbl_80381BD4`); kinds 5, 13, 14, 19, 20 are run directly by `kind5NodeSpawn` / `kind19NodeSpawn` / `scriptSystemInit` and are not covered |
| `fe10_scripts_chapter_start(id, script)` | `chapterScriptAndMessageLoad` (rD `fn_8009283C.c`), after `scriptCmLoadScript("Scripts/<script>.cmb")`, before the messages | `chapterScriptAndMessageLoad` is the chapter script loader, called by `mapHeapSetupFromChapter` and `mapHeapSetupForConversation` (rT) with the chapter record's +0x84 id; `script` is the chapter record's script name (big-endian pointer) |
| `fe10_scripts_chapter_end()` | `displayCloseReleaseResources`, first line (it frees the messages and calls `scriptCmFreeScript`, which unloads the chapter scripts) | called by `displayClose` |

- **Memory.** A header is read only inside MEM1/MEM2 with 0x14 bytes of room. Its script is the
  32-bit address at +0x08: magic, name at +0x04, next at +0x1C, string table at +0x24 and
  function table at +0x28, all relocated 32-bit addresses in native order (the host does not
  byte-swap `.cmb` files, `scriptCmLoadScript`). `fe10_fe_event_find` walks `lbl_804CB6A0` (at most 256
  scripts, 32768 functions per table). A script whose magic ends in `'S'` is suspended
  (`scriptCmSleepScript`; C0101's turn 1 events matched but did not run inside the tutorial map of turn
  3, which fits C0101 being suspended there): `eventCallerStep` does not run
  its events (`script[3] != 0x53`), so the skip hook ignores them (`fe10_fe_event_suspended`). This
  is the meaning of the `0x53` test in `eventCallerStep`; disc files all start with `cmb\0`.
- **Mandatory.** `mentions_chapter_flag` decodes the function's bytecode by reachability (the
  operand sizes of docs/formats/maps_events.md 4.3; both sides of `jnz`/`jz`/`orjmp`/`andjmp`,
  `jmp`, `call` into the same script; stops at returns), because the last function of a script
  has no end mark in memory. A string operand starting with `gf_`, an unreadable byte, a call to a
  missing function, an unknown string offset or more than 65,536 instructions all answer
  "mandatory". `callname` is not followed. The same rule in Python (`script_checks/e1/expected.py`,
  on `cmb.py`'s decoder) agreed for the 30 functions of C0101.
- **Writes.** `fe10_fe_event_set_param` writes one s16 at header `+0x14 + 2 * slot`, only for a
  named plain parameter of the function's kind, below its declared parameter count (+0x0E), as
  an integer in range (`fe_events_logic.hpp`; turn capped at 9999 like `phaseAdvance`, tiles
  0..63). The conditions read it again at every scan (`evCheck`, `turnWindowActive`, `eventNodeMatchActionArea`,
  `eventNodeCriteriaMatch`, `nodePairFlagsMatch`, `kind9NodeMatchTest`). Nothing else is refreshed; a script reload
  restores the disc value.
- **Flags.** `fe10_fe_flag` reads the GameData flag table (`lbl_803CAB38` +0x144 names as 32-bit
  addresses, +0x544 bits, 0x80 slots; layout of `FlagTable` in rD `fn_8009E900.cpp`) by name,
  without the game's hash. Used for `cleared` (`gf_complete`).
- **Threads.** All three hooks return at once without a handler or off the script thread; the
  chapter hooks share one counter, so the start bookkeeping exists whenever an end handler does.
  The skip hook calls no game function; it runs inside the game's event scan, where a callback
  may call `events.get` / `set_param` (plain memory reads and one write).
- **Limits.** The check reached the chapter end with the bot's `setflag gf_complete` (the bot's
  `act` does not get the prologue units to the enemies: Edward loops in his item menu, Micaiah's
  path stops at 13,13). The suspended-script filter was added after the run that showed the
  tutorial-map matches and has not been rerun with a tutorial accepted. Not run: a resumed save (the other loader), game over, return to title.

## Move, spawn and remove (`fe10.units` 1.5)

Lot B2 of [DOMAIN_SERVICES_PLAN.md](DOMAIN_SERVICES_PLAN.md), in `fe_units.cpp` (pure checks in
`fe_units_logic.hpp`, tested by `fe_units_tests.cpp`). The three calls follow paths the game
itself takes; no unit field is written by the service. In-game check:
`tools/port/script_checks/b2/check.sh` (prologue, Rev 0, macOS).

**State.** Each call needs `free_cursor()` (the rule of 1.4) and a loaded battle map (valid size,
`sceneryRootGet` non-null); otherwise `FE10_UNAVAILABLE` / `FE10_INVALID_ARGUMENT`. Each ends with
the refresh of the game's instant dispos (`disposLoadByName` with no process) and of the event
option process end (`muEventInstLateUpdate`): `mapUnitsAndFogRefresh(Map)` rebuilds layer 0 (unit numbers, from
every unit of sides 0, 2, 3 and the visible ones of side 1, `Unit +0xFC`), the fog layer 2 and
the danger marks; `unitsRefreshMapPositionsActiveArmies` places the map objects of sides 0..3 (`unitMapPositionRefresh`);
`fogBufferRebuild` redraws the fog texture (returns at once without fog).

**The playable area.** `Map +8..+0xB` are `x0, y0, x1, y1` (s8), set by `mapGridBuildFromScenery` to
`border, border, w - border, h - border` with `border` = map model `+0xB0` (`sceneryMapBorderGet`),
which `sceneryLoadMapData` reads from byte 0x11 of the map file's header (`unk_11` in
`tools/formats/mapdata.py`; 10 on `bmap0101`, 32x30). The AI's unit list (rQ `aiBuildUnitOrder`)
skips a unit outside it (`MapOutU`): the first spawn of the check, on 9,10, stood still through
the enemy phase while the bandits inside acted. `move` and `spawn` refuse such tiles
(`FE10_MOVE_OUTSIDE`).

**move** = the event builtin UnitSetPos (`rK scriptUnitSetPos`): `unitSetTilePosition` (unit `+0x102/+0x103`
and a rescued partner's; no layer, as the plan's lead said) then `mapUnitsAndFogRefresh` and
`unitMapPositionRefresh`. The builtin also creates the option process (`procCreate(lbl_80384030, ...)`,
whose parent is the running event script); the service does not, and calls the refresh above
instead. Checks before: the unit is on the map (`unitIsScriptMovable`: person, side 0..3, flags
`+0x10C & 0x18` clear) and does not rescue and is not rescued (`Unit +0xF8` zero), the tile is
inside the area, no other unit stands on it (`unitFindAtTile`, which sees units hidden by fog;
the dispos loader `disposReadAndFind` uses it the same way) and its cost for the unit is at most
30000: `mapMoveCostGridBuildForUnit(Map, unit)` fills the cost table `Map +0x15294` (199 u16, one per terrain
id; 0x7FFF = cannot enter), read as the builtin UnitGetMoveCost (`rD scriptUnitGetMoveCost`) does. The
table and the two skill bytes it writes (`+0x2623D`, `+0x2623E`) are saved and put back.

**spawn** = the reinforcement path of the dispos loader, for one record built in host memory:
- the record (0x68 bytes, the layout `spawnRecordRead` fills, cleared by `disposRecordClear`): `+4` PID
  and `+8` JID as 32-bit window addresses of the person's and job's own ID texts (the
  constructor resolves them through the name registry `residentSymbolFind`; the service first checks
  the registry gives the record `fe10.data` found), `+0xC` side, `+0xD` level, `+0xE/+0xF` and
  `+0x10/+0x11` the tile (start and end, mode 1 of `formationEntryPlace` places the unit on the end
  tile), `+0x44..+0x54` the five AI sequence names (window addresses of copies in
  `fe10_alloc` memory, each checked with `residentSymbolFind` first), `+0x64` 0xFF (affinity: the
  person's, `person +0xE1`, as the loader's `affinityIndexFromName("invalid")`). Everything else 0:
  serial `+0` (`Unit +0x37E`), flags `+2`, group `+0x67` (`Unit +0xFD`, the GroupData index), AI
  team `+0x63` (`Unit +0x117`), stat modifiers `+0x58`, items `+0x14`, skills `+0x30`.
- `Spawn` (inline of `disposSpawnFromObject` and `disposJoinSpawn`): the head of the free list
  `lbl_804CB814[4]` (side lists: 11 entries of 0xC, `{head, tail}` window addresses and the side
  index at +8), `unitMoveToStateList(unit, side)` (moves it to the end of the side's list),
  `unitInitFromSpawnRecord(unit, record)` (the constructor: person, job, skills, level, stats, ranks,
  items, HP, AI); then, as `disposSpawnFromObject`: `unitMapPositionRefresh`, `unitModelSetAlpha(unit, 0)`,
  `unitSetAiFromSpawnRecord(unit, record)` (AI sequences; the constructor called it already); then as the
  instant loader: `unitSetTilePosition` on the tile, `unitModelStart(unit, 0)` (the map model) and
  `unitTurnByDirection(unit, 0x40, 0, 0, 0)` (facing; 0x40 is the empty path end the loader passes
  for a record without a facing). The loader's roster `lbl_803EC1D0` (the units of the current
  dispos call, used for its fade-in) is not touched.
- Checks before: side 0..3, level 0..40, the tile as for `move` with the job's cost table
  (`mapMoveCostGridBuildForClass(Map, job)`, the job version of `mapMoveCostGridBuildForUnit`; job = JID or the person's own,
  `person +0x14`), and for side 0 no unit of that person yet (`unitFindByPersonName`; the loader moves
  an existing player unit instead of creating one). The constructor draws random numbers
  (`scriptGetRnd`, `randomPercentRoll`, `randomRangeBelow` for random biorhythm, affinity and the like),
  so a spawn moves the RNG.
- AI names: sides 1 and 3 get the prologue bandits' (`SEQ_ALLUNITATTACK100`,
  `SEQ_NEARESTUNITMOVE`, `SEQ_NORMALHEAL`, `MTYPE_NORMAL`, `SEQ_NOMOVE`), sides 0 and 2 the
  prologue player units' (`SEQ_NOATTACK`, `SEQ_NOMOVE`, `SEQ_NOHEAL`, `MTYPE_NORMAL`,
  `SEQ_NOMOVE`), from `dispos.py` on `bmap0101/dispos_n.bin`. A unit without them would leave
  `Unit +0x394..` null, which the save writer `unitSaveAiState` looks up.

**remove** = the event builtin UnitEscape (`rD scriptUnitEscape`): `unitLeaveField(unit)` then
`mapUnitsAndFogRefresh` (the builtin's `unitMoveProcEnsure` only creates the option process). `unitLeaveField`
drops a rescued partner (`Drop`), releases the map model (`unitModelStop(unit, 1)`), and then: a
unit borrowed from another army (`+0x380` in 7..10) goes back to it; a player unit goes to side
5 with flag `+0x10C` 0x4000 (escaped); any other unit is cleared (`unitRecordReset`) and appended to
the free list. It is also the tail of the death handler `unitHandleZeroHp`.

**Not refreshed.** A move range already on screen; the rewind's step label (it reads a removed
enemy as "defeated"). A spawned unit has no dispos serial, group or AI team, so event scripts
that find units by serial (`FindByTag`) or group do not see it.

**Checked** (2026-12-18, Rev 0, macOS ARM64, `check.sh` modes 0 and 1; mode 1: 31 PASS in
session 1, 1 in session 2, 17 in `compare.py`, 0 FAIL): Edward moved 11,12 -> 11,10 was on both
readers there and his old tile empty; refusals of his own tile, Micaiah's tile, a tile his class
cannot enter (terrain table move cost 255 in `fe10.data`), a tile outside the border read from
`map.cmp` by `mapdata.py`, a spawn on Micaiah's tile and a second Micaiah changed nothing; the
spawned bandit (unit 7, the free pool's head) had PID_GOON / JID_BANDIT / side 1, HP 25 = its
`units.stats` maximum, took a Bronze Axe in slot 1, showed on the map with its move range
(screenshot of the check), walked to 10,12 and struck in the enemy phase (`on_damage` with it as the
attacker; Micaiah, next to it and to the other bandit, was at 7/15 at turn 2); the removed bandit (unit 3) never fought and its slot stayed empty; `rewind 1` at
turn 2 gave the state right after the writes, a second `rewind 1` the state before them
(Edward on 11,12, unit 3 back on 21,18, no unit 7); the Battle Save read by `savegame.py` and
the resumed session had all six units with the script's person, class, side, tile and HP, and
no unit 3. Mode 0 (no writes): every unit on the unit layer at each marker, and the same save
and resume comparison for the six original units.

## fe10.rng draws (lot F)

Pure logic in `fe_rng_logic.hpp` (SplitMix64, FNV-1a, the unbiased range, the results of the
five draw functions, the rewind blob), tested in `tests/fe_rng_tests.cpp`; the C++ SplitMix64 is
checked against the reference outputs of seed 0 and, in game, against `tools/port/script_checks/f/expected.py`.

- **Draw hook.** `src/game/rD_8008E3B4/fn_80089AA8.cpp`: each of `randomPercentRoll`, `scriptGetRnd`,
  `randomRangeBelow`, `randPercentCheck`, `randTwoRollCheck` has one `FE10_RNG_SEEN(kind, x, y);` in its existing
  `#if TARGET_PC` trace block: a local whose destructor calls `fe10_scripts_rng_draw` after the
  `return` expression is evaluated, so the Wii code is untouched (`ppcheck`: identical). The draw
  is read back from the state (`a` = last word, `b` = the first of `randTwoRollCheck`'s two). With no
  handler the entry point is one branch; it then counts the draw (atomic, any thread) and
  returns off the script thread or while a VM is in a call (`Vm::timed`). Evidence that the
  enemy AI runs on another host thread: in the prologue enemy phase, `FE10_TRACE_RNG` listed 12
  `scriptGetRnd(100)` calls from rM `aiCmdAllUnitAtk`/`aiCmdNoMoveAtk`/`aiCmdAllUnitRod`... between two
  reported battle draws, and the reported words skipped exactly 12 generator steps.
- **Rewind.** `fe10/rewind.h` `fe10_rewind_add_state(save, restore)`: up to 8 static pairs;
  `Snap::extra` holds one blob per pair, filled in `takeSnapshot` (also on its refresh path) and
  given back in `restoreTo` after the stream was read. `fe_rng.cpp` registers from a static
  initializer; its blob lists `{attach index, has, state}` per attached mod (`attach` is called
  by `install_rng`). Restore sets each value or removes it; mods attached later lose theirs.
  `Fe10Mod` pointers are kept for the session (the VMs are freed only at shutdown).
- **Session noise found by the check.** Without an early `rngset`, the enemy units' fields
  `+0x118` and `+0x378..+0x37F` and the forecast hit rates differ between any two sessions: they
  are drawn at map load from the clock-seeded stream. `gamestate.h94` differs between two
  sessions without mods. The check sets the words at boot and ignores `h94`.

## fe10.events .cmb host builtins (lot E2)

No service struct: two game hooks, `fe10_fe_cmb_*` helpers (E2 block of `svc_fe.h`,
`fe_events_cmb.cpp`), the pure rules in `fe_events_cmb_logic.hpp` (tested in
`tests/fe_events_tests.cpp`) and the Luau side in `luau_fe_events_cmb.cpp`
(`events.register_builtin`). `ppcheck` reports both edited units identical.

**The game's side (evidence from `src/game`).**
- Natives are registered by `scriptRegisterCommand(name, fn, argc)` (rG `fn_800C3C3C.cpp`) into the table
  `lbl_804CB6B0`: `lbl_804CB6AC` entries of 16 bytes `{name, function, file, s8 kind 0, u8 argc}`,
  first free slot (name 0), `lbl_804CB6AE` counts registrations; a full table sets the script
  error word `lbl_804CB6B8 = 9`. `scriptPoolsCreate(0x20, 0x300)` (rG `fn_800C358C.cpp`) allocates it
  with 0x300 slots, at boot in `scriptSystemInit` (called once, from `gameInitSubsystems`), which then runs
  the registrars (656 natives on Rev 0, docs/formats/maps_events.md 4.3), loads `startup.cmb`
  and calls one of its functions by name (`scriptVmLoadByName`).
- The entry's name goes into the global name hash (rO `residentSymbolAdd`: bucket
  `h37 % 0x7EB`, appended at the bucket's tail). `residentSymbolFind` walks the whole bucket and returns
  the **last** node whose 31-hash matches: names are compared by hash only, and a later
  registration with the same key hides an earlier one. Script functions with a name share this
  hash (`scriptTableRegister` registers each named header in table order; `scriptCmFreeScript` and the suspend
  path remove them with `residentSymbolRemove`, which removes the first match).
- `callname` (opcode 0x38 in `scriptVmRun`) looks the name up: no entry → pop the operand's
  argument count, push 0, continue (this is the "unregistered name" path, game code); entry +8
  zero → native, `scriptVmCallNative`; else a script function. `scriptVmCallNative` lowers `sp` by the
  **registered** argc (entry +0xD), calls entry +4 with that many stack words and pushes the
  result. On the host, entry +4 is a 32-bit slot: game natives are their Wii text address
  (`fe10_wii2fn`), and `fe10_c32` of a host function outside that table aborts.

**Design.**
- **Sentinel handle.** A mod builtin's function word is `0xFE100000 | n`, `n` its number
  (0..63, `fe_events_cmb_logic.hpp`). Natives are 0x80004000..0x803609A0, and the window above
  0x94000000 is never committed, so the word cannot be a real function or data address. It is
  stored through the game's own registrar: `fe10_fe_cmb_insert` passes `fe10_win + handle`,
  whose `fe10_c32` is the handle. The name is copied into `fe10_alloc` memory (the table and
  the hash keep 32-bit name addresses; see "New texts and host memory" above).
- **Dispatcher branch.** In the host copy of `scriptVmCallNative` (rR `fn_801D0EC0.cpp`, inside its
  existing `TARGET_PC` half): after `sp` is lowered, `if ((word & 0xFFFF0000) == 0xFE100000)`
  pushes `fe10_scripts_cmb_call(word, argc, vm, args)` instead of the trace and the argc
  switch. The VM save and restore around it (`scriptVmGetCurrent`/`scriptVmSetCurrent`, `s1E`/`s1F`) are the
  game's.
- **When entries are inserted.** `fe10_scripts_cmb_table()` at the end of `scriptPoolsCreate` (one
  `TARGET_PC` line; one branch when nothing is pending): mods run their main chunk in
  `fe10_scripts_init`, before the game reads a file, so their builtins are queued and take the
  first slots of the new table, before the 656 natives. 64 builtins at most per session leave
  48 of the 768 slots free. A builtin registered after boot goes in at once.
- **Names.** `Mod_` and 1..43 letters, digits or `_`. None of the 1,566 distinct names of the
  natives and of the functions of the 50 disc scripts starts with `Mod_`, and no two of them
  share a key (both hashes computed over `cmb.BUILTINS` and every script, Rev 0). Refused: a
  name with the same key as an earlier mod builtin, and after boot a name `residentSymbolFind` already
  resolves. Limit: a builtin queued before boot is not compared with the game's names (they are
  not registered yet); were a later native or script function to share its key, the game's entry
  would win (last match) and the builtin would be unreachable, never the reverse.
- **Arguments and result.** `fe10_fe_cmb_args` checks that the `argc` words lie inside the VM's
  stack (VM +0 base, +4 size in words, set by `scriptVmStackAlloc`; 0x80 words for the three event VMs).
  Each word is an int, or for an `s` of the signature the text at that address (MEM1/MEM2, NUL
  within 256 bytes, `text_at`; `nil` otherwise). The result is a number (rounded, clamped to
  int32) or a boolean (1/0); anything else, an error, a stopped mod, an argc that differs from the
  registration or arguments outside the stack give 0. A raising handler stops its mod like any
  hook (`fail`); later calls of its builtins log one warning each and return 0.
- **Threads and state.** Both hooks do nothing off the script thread. A handler runs inside the
  event VM, on the game thread, with the 250 ms budget, and must not expect a game state beyond
  "an event script is running" (it may be called during a dialogue or a map load); it calls no
  game function itself. Entries are never removed from the game table during a session.

**Evidence** (2026-12-18, Rev 0, macOS, `tools/port/script_checks/e2/check.sh`): `build_cmb.py`
appends to the disc's `C0101.cmb` (cmb.py's writer: no original byte moves) a function named
`Startup` that calls six `Mod_*` builtins and then the disc's `Startup` by index; the game's
prologue's start calls `Startup` by name, and the new one ran (the last match), at frame ~5970 of
the scripted prologue input. Mode 1: the handlers received the arguments cmb.py's reader decodes from
the built file (`20,22`; `-5,100000,7`; `"hello, E2",3`; `123456`) and their results came back
through the VM stack as the next call's argument (42, 100002, 27, -123456); `Mod_Missing` (never
registered) gave 0; `Mod_Fail` raised, the mod stopped with that error once, the next call of its
`Mod_Report` logged one warning and returned 0, and the game went on (the disc `Startup` ran: the
frame-7900 screenshot equals mode 0's byte for byte; a run to frame 31,450 showed the prologue
map's enemy-phase battle at frame 31,000). Mode 0 (only `Mod_Report` registered): all
five other names returned 0. Seven invalid registrations raised. Not run: a builtin registered
after boot, a builtin called from a talk or battle event, a string argument from HOSTMEM.

## fe10.events messages, base and shops (lot E3)

No service struct: `fe10_fe_message` / `set_message`, `fe10_fe_chapter_cid`, `fe10_fe_shop_stock`
/ `set_shop_stock` (E3 block of `svc_fe.h`, `fe_events_base.cpp`), one game hook
`fe10_scripts_screen(screen, open, label)` (E3 block of `scripts.h`), the pure rules in
`fe_events_base_logic.hpp` (tested in `tests/fe_events_tests.cpp`) and the Luau side in
`luau_fe_events_base.cpp`. `ppcheck` reports the five edited units identical.

**The name registry.** Loaded IS files register their labels in `lbl_803CB870` (rC
`fn_80075AC0.cpp`: `n`, heap, memory, 0x7EB bucket heads, all 32-bit addresses). A node is 16
bytes: next, `hash31(name)`, name, data. `residentDataLink` registers each label with data = file
data + offset (`residentSymbolAdd` appends to bucket `hash37(name) % 0x7EB`), `residentDataUnlink` removes
them at unload (`residentSymbolRemove`, first match). Lookups (`residentSymbolFind`, `residentDataFindByName`) return the
data of the **last** node of the bucket whose `hash31` matches, without comparing names. The
game's message getter `messageTextResolve` is such a lookup plus the `@` redirect (`messageGlyphExpand`).
Message files are IS files without pointers (docs/formats/text.md), so a message is the node
whose data lies in a loaded container with no pointer table, no second label table, at least
one label, registered (+0x1F = 1, header native after load) and a label with that offset and
name. `fe10_fe_message` takes the node the game would take (last `hash31` match) and requires
its name to be the ID and its data to pass that test (searching back at most 5 MiB for the
header inside MEM1/MEM2) or to be a text it wrote. The lock `lbl_803CD828` is a no-op on the
host, and the hooks and helpers run on the game thread.

- **set_message** writes one field: the node's data (+12), pointing it at a copy of the text in
  host memory (`fe10_alloc`, never freed, the A2 rule: a 32-bit Wii window address). Not
  refreshed: anything already built from the text (a drawn menu, an open window). A reload of
  the file registers new nodes, so the change is lost; unloading first removes the first
  matching node, which is still the file's own one for an ID only one loaded file has.
- **patch_messages** reads the file through the VFS (current data), appends the new texts after
  the data region (4-byte aligned, NUL-terminated), moves those labels' offsets, and adds the
  result as a buffer. Requires `data_size % 4 == 0` and no second label table (all
  `Mess/*.m` of Rev 0 pass); at most 4 MiB in and 1 MiB growth. Chapter messages are read in
  `chapterScriptAndMessageLoad` after `fe10_scripts_chapter_start`, so a buffer added there is the one loaded
  (seen for `e_c0102.m`).

**Screens.** `fe10_scripts_screen` returns at once without a handler or off the script thread.

| Screen | Open | Close | Evidence |
|---|---|---|---|
| base (0) | `basesProcCreate` after `procCreate(lbl_8038B0F0, p)` (rR `fn_801D0A40.cpp`) | `procBaseDtor`, first line | `basesProcCreate` creates the base process `lbl_8038B160` (main flow, `scriptTutorialBaseCreate`); `procBaseDtor` is its destructor (op 0x2004) |
| preparations (1) | `basesShopTablesLoad`, first line (rC2 `fn_80058604.cpp`) | `prepProcDtor`, first line | process `lbl_8037E248` (created by `sallyProcStart` and `sallyProcCreateIfAllowed`): `basesShopTablesLoad` is a step that preloads the shop files, `prepProcDtor` its destructor |
| weapon shop (2) | `basesWeaponShopOpen` before `procBaseWeaponShopSpawn(.., "WSHOP_ITEMS_<cid>")` | `procBaseItemShopLeaveRelease` (`auto/801D0000`) | base label 8; `procBaseItemShopLeaveRelease` is the wait step after the shop process |
| item shop (3) | `basesItemShopOpen` before `procBaseItemShopSpawn(.., "ISHOP_ITEMS_<cid>")` | `procBaseSellShopLeaveRelease` | base label 9, same pattern |

The base preloads `Shop/shopitem_{n,h,m}.bin` in `shopLoadItemTableAlt` by the difficulty byte
(GameData +0x11: 0 and 3 n, 1 h, 2 m), after the base open hook: at that point `shop_stock` is
`nil`. The forge (label 10), the second-hand shop (11) and the preparations' own shops are not
hooked.

**Shop lists.** The shop constructor (rI `fn_80205778.cpp`, `MK`) looks the label up in the
registry and copies the list into its process: entries of 8 bytes `{ u32 item ID address;
u8 limited (+4); u8 flag (+5, a bit of GameData +0x104, set when bought) }`, ended by a null
name. The item ID is native when the entry lies below 0x80430000 (DOL tables), big-endian
otherwise (`EntName`); a loaded shop file is big-endian, as `fe10data.py` (`parse_shop`) reads
it. `fe10_fe_shop_stock` reads the node of `[WI]SHOP_ITEMS_<cid>` (the chapter ID is the
big-endian string address at +0 of the record `gameDataCurrentChapterRecord(lbl_803CAB38)` returns).
`fe10_fe_set_shop_stock` writes a new list in host memory (HOSTMEM, 0x10000000 and up, is
below 0x80430000, so its names are stored native) and then points the node's data at it: one
field. Item IDs are checked against the item table (stride 0x50); at most
64 entries (the longest Rev 0 list has 59), flag 0..63 (Rev 0 uses up to 16). Not refreshed: an
open shop keeps the list it copied; leaving the base unloads the file and drops the change.

**Base reach.** The prologue's scripted input stops at Part 1 chapter 1. The check reaches the
base from New Game with the bot, without a save: in each map it sets `gf_complete` and ends the
turn, the chapter's own `flag_set` event ends the map (as in lot E1), and chapters C0101 to C0104
lead to the first base, before C0105 (frame about 91,000, under two minutes). A save of the
base would need a Dolphin or console import (SAVE_TRANSFER.md) and a file outside the
repository; the bot path is reproducible from the user's disc alone.

- **Limits.** Run on Rev 0, macOS, normal difficulty, the first base only. Not run: other
  difficulties (the lists of C0105 are the same in the three files), a Battle
  Save or rewind while a list is changed, a list that grows past the shop's window, a one-time
  entry added by a script and bought. The item shop's screenshot shows its first tab only; the
  added Elixir was checked by `shop_stock` after the write, not on screen.

## Exceptions and the build

`port/mods/luau_runtime.cpp` and `port/mods/luau_fe_*.cpp` are the only files built with `-fexceptions -frtti` (the rest of
the host is built with `-fno-rtti`, and `services.cpp` without exceptions). Luau reports
errors with C++ exceptions, and binding functions here hold RAII objects (`std::string`,
`std::vector`) while they raise one. Nothing is thrown out of the `fe10_scripts_*` entry
points: `guarded` catches everything and stops the mod. The Luau libraries (`Luau.VM`,
`Luau.Compiler`) come from the 0.750 release archive of `luau-lang/luau`, fetched by
`port/CMakeLists.txt` and checked against a SHA256 hash.
`-DFETCHCONTENT_SOURCE_DIR_LUAU=<checkout of the same tag>` builds offline. The option
`FE10_LUAU` (default ON, OFF on iOS) selects the runtime or `port/mods/script_stub.cpp`,
where the `fe10_scripts_*` functions do nothing and a script mod refuses to load.

## Threading and shutdown

- `fe10_scripts_init` runs at the end of `loadFst` in `dvd_rvl.cpp`, before the game's first
  file read, and returns at once when the session disables mods. `fe10_scripts_frame` runs
  from `fe10_mods_frame` in `mods.cpp` on the game thread, and returns at once when called
  from any other thread.
- `fe10_scripts_shutdown(parked)` runs from `quitClean` in `os_rvl.cpp`. `quitClean` tries
  for about two seconds to take the CPU lock (`gCpu`). With the lock (`parked = 1`) no game
  thread runs, so the shutdown callbacks run on the quitting thread, the buffers are
  released and the VMs are closed. Without it (`parked = 0`) the game thread may be inside a
  VM, so the VMs are left alone and only pending settings are written.
  Seen on 2026-12-18 (macOS, `FE10_FAST=1`, `run.sh` with `FE10_CLOSE_FRAME`): the lock was
  often not taken, so `on_shutdown` did not run; the test's `FE10_QUIT_FRAME` (600 frames
  later) also ends the process before the two seconds pass. It happened in every run that closed
  while the prologue's tutorial map loaded (frame 32000) and in about 1 of 8 runs that closed at
  the start of turn 2 (frame 31450), with and without the M3.2 changes. A mod should not rely on
  `on_shutdown` running when the game is fast-forwarded; save what matters earlier (for example
  in `fe10.save` or `storage` when it changes). Not fixed.
- `fe10::vfs` functions may be called from any thread once `DVDInit` ran, but the services
  and the VMs are for the game thread (or the parked quitting thread) only. The runtime does
  not lock them.

## Compared with Dusklight

[Dusklight](https://github.com/TwilitRealm/dusklight) (CC0) is the model.

- Same contract: services are C structs that start with a header (Dusklight's
  `ServiceHeader {struct_size, major, minor}`), identified by a string ID, and a new minor
  version only appends fields.
- Ours has no native mods, so there is no import and export metadata in a manifest and no
  loading of native libraries. The users of the registry are the script runtime and the port.
- Ours are generic services first. The FE10 domain services (data, game, units, map, rng,
  events, battle) read the game's memory, write named fields within checked ranges, call the
  game's own functions where a write needs them, and add one-line `#if TARGET_PC` hooks to
  game code (unchanged for the original compiler, `ppcheck`). Battle and events are hooks,
  not service structs. Dusklight's own services and hook mechanism were not re-read for this
  document, so no claim is made here about how they compare.
