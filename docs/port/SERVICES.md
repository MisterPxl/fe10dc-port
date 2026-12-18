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
`fe10_host` on macOS ARM64. The generic service layer has a unit-test suite
(`fe10_services_tests`, built with the graphics tests); the `fe_*.cpp` files are not in it,
because they read the game's memory (see below). The verification record is in
[ROADMAP.md](ROADMAP.md). Windows x64 is not built. Units, map, battle, events, rng and all writes to game data are
planned, not present.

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
| `fe10.data` **1.2** | `count`, `find`, `fields`, `string_fields`, `number`, `string`, and since 1.1 `set` | Tables `person`, `job`, `item`, and since 1.2 the read-only tables (lot A1; no field appended: 1.2 only tells a client that asks for it that these table numbers exist) `skill`, `terrain`, `reliance`, `reliance_partner`, `reliance_param`, `kizna`, `triangle`, `bio`, `bio_param` (`fe_data_tables.cpp`). `set` writes one plain numeric field of the runtime table (`writable()` whitelist in `fe_data.cpp`; integer within the field's width and sign; not the file). `count` is 0 and every lookup fails until the game has built the tables. Records from 1. `number` and `string` give `FE10_INVALID_ARGUMENT` for an unknown table or field and `FE10_NOT_FOUND` for no such record, tables not loaded, or (strings) an empty slot. IDs for `find`: 1 to 64 printable ASCII characters. Field names are fixed lists (see `fe_data.cpp`). |
| `fe10.units` **1.3** | `count`, `fields`, `string_fields`, `number`, `string`, `item`, `at`; since 1.1 `set`; since 1.2 `set_item_uses`; since 1.3 `stats` | Units 1 to 254 of the game's unit array; an empty slot (no person) is `FE10_NOT_FOUND`. `set` writes one byte: `hp` (whole number 0 to 127), `exp` (0 to 99) or, since 1.2, `gain_*` (-128 to 127) of an occupied slot; `set_item_uses` sets the uses (0 to 255) of a stored slot 1 to 7 that holds an item; anything else gives `FE10_INVALID_ARGUMENT`. No game function is called. `stats(unit, int out[10])` fills the current stats in the order of the `FE10_UNIT_STAT_*` enum (`HP_MAX`, `STR`, `MAG`, `SKL`, `SPD`, `LCK`, `DEF`, `RES`, `MOV`, `CON`; `FE10_UNIT_STAT_COUNT` = 10) by calling the game's getters (rH `fn_801237EC` to `fn_8012408C`: bases, gains, job caps, laguz doubling, item bonuses, auras, biorhythm, difficulty bonus); a pure read, game thread only; `FE10_NOT_FOUND` for an empty slot or a unit whose person or job is not a table record. `item` slots 1 to 7. IDs come from `id_of`, which accepts only an address on a record boundary of the table. |
| `fe10.map` | `size`, `terrain`, `unit` | Size 0 x 0 unless the battle map holds a size of 1 to 64 in both directions. Tiles outside it: terrain -1, unit 0. |
| `fe10.rng` | `state(out)` | The three 16-bit words, read-only. No draw function. |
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

`fe10.data` and `fe10.game` are views of host memory that the game's own code fills, so
The `fe_*.cpp` files treat every address as possibly not ready or not valid:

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
  size, `fn_8013B9A8` non-null) and the tile is inside it:
  - terrain override: type 0x11 entry of the map object list `lbl_803CB770` (128 entries of 8
    bytes, `fn_800661A0` adds without a bound check, so the service refuses at 112), then
    `fn_801379F8(model, 0)`, as `SetTerrData` (rK `fn_800DE8EC`); IDs 0..198 (cost table
    `Map + 0x15294`, 199 entries);
  - range: `fn_80067168(unit)` for a unit on the unit layer whose person and job are records;
    the bytes it writes (`Map + 0x0C`, `+0x708E..+0xF18E`, `+0x15190`, `+0x15294`,
    `+0x2562C..+0x2623E`, rH `map.h`) are saved before and put back after;
  - fog: `lbl_804CB830` (read), `SetSight` `fn_800DC0A8` (write), layer 2 `Map + 0x200D`;
  - doors and chests: `fn_80135800` finds the model object, types 0x21/0x23 of the object list
    say open, `fn_800DD7C4`/`fn_800DD940`/`fn_800DDDAC` write, closing a chest is the rewind's
    `fn_8006625C` + `fn_801CAA24(obj, 0, 3)`;
  - dispos: `fn_80077064(label)` (the name registry), with a host copy of the label, then
    `room_at` and the dispos.py layout (version 7 only).
  Not refreshed after a write: `set_terrain` changes no model or terrain name; `set_chest`
  gives no item; `set_fog` changes the hidden-unit flags (0x40) itself. The evidence is in
  [SCRIPTING.md](SCRIPTING.md#fe10map).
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
than 1.1 has no `units.set`, instead of crashing on a missing pointer. Version 1.2 appended `set_item_uses` the same way, 1.3 appended `stats`, 1.4 the item, skill and support functions (`gUnits` is now registered as 1.4; each Luau function is bound only under its own `FE10_SERVICE_HAS` check), and `fe10.data` 1.1 appended `set` (1.2 appends nothing: it marks the extra table numbers of lot A1); both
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
  (called from rB `fn_80028A68` for a strike that hit, result 0x6E, or crit, 0x6F) and
  `fe10_scripts_exp(unit, opponent, exp)` (rO `fn_8006C2D0`, CalcExp) run the `on_damage` and
  `on_exp` handlers and return the final value, clamped to 0..127 and 0..100; they return the
  argument unchanged with no handler or off the script thread. `fe10_scripts_event_begin(header)`
  (rR `fn_801D0D58`) and `fe10_scripts_event_end(header, result)` (`fn_801D0EC0`) feed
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
| `fe10_scripts_strikes(..., 1)`, `fe10_scripts_follow_up(..., 1)` | `auto/80020000/fn_8002C774.c`: the preview count (strikes, x2 on a follow-up) that `fn_8002C84C` gives the preview window (`wip/fn_8003DD6C.cpp`: 2 -> `x2`, 4 -> `x4`) and the battle scene (rG `fn_800AB734`) | returns the count / 0..1 |
| `fe10_scripts_follow_up(battle, a, d, rule, 0)` | rB `fn_8002B828.cpp` (one exchange), both sides; `rule` is the speed rule (`+0x44C` at least 4 above, and for side a not `f15ec & 0x200/0x8000`). After it the game still requires `!lbl_803C8DA0.xa2` and that the opponent's `x482` (set by a stopping skill in `fn_80028A68`) is clear | returns 0..1 |
| `fe10_scripts_triangle(battle, a, d, ta, td)` | rB `fn_8002742C.cpp`, end of `fn_8002A8A4` (after `fn_80112A3C` read `lbl_803EC3AC`, the parsed `3SukumiData`, and reaver negation) | BU `+0x474` damage, `+0x476` hit (s16), -127..127 |
| `fe10_scripts_affinity(bu, bonus, kind)` | rB `fn_8002FA8C.c`: `fn_8002FAB0` (kind 0, support partner, `fn_8002FC64`) and `fn_8002FB78` (kind 1, unit affinity against `lbl_803CAB38 +0x92`, the 8x8 `DivineParam` table `lbl_80412B18` via `fn_80119424`), before the six s8 are added to BU `+0x448/+0x44A/+0x44E/+0x450/+0x454/+0x456` | the six s8 in place |
| `fe10_scripts_biorhythm(unit, value, bonus)` | rH `fn_801209D0.cpp`, `fn_801278B8` (after `fn_80107864` read `BioParam`): every caller (stats in `fn_8002F220`, skill rolls in `fn_80027D9C` / `fn_8002B2AC` / `fn_80028A68`, status windows) | s8 `[2]` hit, `[3]` avoid, `[4]` crit, `[5]` skill activation; `[0]`, `[1]`, `[6]` untouched |

- **Roll slots.** Each strike consumes one slot of `lbl_803C8DA0` (u8 `[0x20]` at +0x00, s16 `[0x20]`
  at +0x20 and +0x60, next slot u8 at +0xA0, advanced by `fn_80025FD0` in `fn_800285CC`; reset
  at the end of `fn_8002B2AC`). Past slot 0x1F a strike would read the next arrays as forced
  results (+0x20 flags read 0x3039) and scripted damage (+0x60 != 0x3039). The original stays
  under 32 (at most 10 per round). So a resolved round's increase is fitted:
  `(0x20 - slot) / 5` base strikes (5 = Astra), never below the game's count
  (`fe_battle_rules.hpp`, tested in `fe_battle_tests.cpp`). Limit: rounds the handlers leave alone
  are not limited, so a battle whose earlier rounds were raised can still use more slots if a
  later round procs Astra; not seen.
- **Not refreshed.** The strike count and follow-up change only the rounds; the enemy AI's attack
  choice (rM `fn_801586C8`) keeps its own speed rule. The triangle and affinity values are
  recomputed by the game at every `fn_800282A0` call, so a handler must answer every call.
- **Helpers** (`svc_fe.h`, D1 block): `fe10_fe_bu_triangle` / `fe10_fe_bu_set_triangle` (Battle BU
  only, -127..127), `fe10_fe_roll_slot` (`lbl_803C8DA0 +0xA0`), `fe10_fe_unit_number` (a Battle BU
  through its unit pointer, or a unit-table record boundary).
- **Battle log** (Battle `+0xDE0`, rA `fn_8002600C`): s16 count, then 4-byte entries `{u8 code,
  u8, s16 value}`; codes below 0x88 are stored as given. One strike: `0x24`, `0x25` (BU a strikes)
  or `0x26` (BU b), `0x29` in a follow-up round, ..., `0x2A`; `0x71` after the header means the
  side cannot attack; `0x28` opens a status strike (`fn_80027AE0`). The enemy phase's attack
  search (`fn_8002742C(..., 0xF)`) reuses the Battle, so a dump must be taken before it.
  `tools/port/script_checks/d1/check_dump.py` reads it from a state dump.
- Evidence: see SCRIPTING.md, `fe10.battle`. Limits: only Edward against one bandit in the
  prologue (no brave weapon, no Astra, no non-zero affinity bonus from the game), Rev 0, macOS.

## The strike resolution, counter and staff EXP hooks

Lot D2 (2026-12-17). Three game lines, each one `#if TARGET_PC` call, one branch with
no handler and a no-op off the script thread (`ppcheck` identical):

- `fe10_scripts_strike(battle, attacker, defender, damage, result)` in rB `fn_800285CC`, after
  `fn_80028A68` and the Resolve/Wrath logs (0x46, 0x47, 0x49), before `fn_80026288` closes the
  strike's log group and `fn_8002A780` subtracts the HP. `fn_8002A780` applies whatever
  damage BU +0x45A holds whatever the result byte (+0x445) says, so a miss with damage loses
  HP; it also sets BU +0x492 ("dealt damage", read by CalcExp) when the damage is not 0.
- `fe10_scripts_counter(battle, attacker, defender, damage, kind)` in rB `fn_80027AE0`, after
  the clamp of BU +0x488 to 0..0x7F and before Mercy's cap (`lbl_804CA6A0`); `kind` is the
  struck unit's +0x486 (0x64 Counter, 0x69 Aura, 0x57..0x5A Howl/Sonic/Call/Vortex, set in
  `fn_80028A68`).
- `fe10_scripts_staff_exp(unit, target, exp)` in rO `fn_8006C794` (called from the staff
  effect functions in `auto/801C0000`), after `CapExp`; the result is capped again.
- **Helpers** (svc_fe.h, D2 block). `fe_battle_resolve.cpp` exports three read-only helpers:
  `fe10_fe_battle_log_group` reads the open group of the battle log at Battle +0xDE0 (rA
  `fn_8002600C` list: s16 count at +0, s16 mark at +2, 4-byte entries `{u8 code; u8; s16
  value}` from +4, at most 0x1FF; `fn_80026208` opens a group and sets the mark,
  `fn_80026288` closes it; groups do not nest), only for the game's Battle `lbl_803C8E80`
  and only when `1 <= mark <= count <= 0x1FF`. Codes below 0x88 are stored as given
  (`fn_8002607C`). `fe10_fe_battle_skill` maps a code to a skill ID with the game's own table
  `fn_801CFF0C` (rF, the battle skill banner; 43 codes, `fe_battle_resolve_logic.hpp`): each
  case names an .sdata slot that holds the host address of the ID string (generated host
  data; the strings were read from it, e.g. `lbl_804CA688` -> `SID_WRATH`); the string must
  start with `SID_`. `fe10_fe_bu_item2` gives the item ID at BU +0x41C (the staff
  `fn_8006C794` reads), through `id_of`. Limits: a skill the game does not log is not seen; the
  owner side of a code follows `fn_801D0214` (0x47, 0x5E, 0x5F, 0x6A are the defender's).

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
| `fe10.events` | `fe_events.cpp`; `fe_events_base.cpp`; `fe_events_cmb.cpp` | `luau_fe_events.cpp`; `luau_fe_events_base.cpp`; `luau_fe_events_cmb.cpp` |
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
| skill | `lbl_804CB7AC` (count `lbl_804CB7A8`), 0x2C-byte records, file form; list pointers at +0x24/+0x28 point at 8-byte `{flag, pad, BE ptr id}` entries | `fn_8010B22C`, loader `fn_80109B18` |
| terrain | `lbl_804CB7B0`, 199 records of 0x10; +8 points at a 0x2C parameter block (bonuses, heal, flags, three strings, 23 move costs from +20) | `fn_8010B240`, `fn_8011D17C` (0xC7 loop) |
| reliance | `lbl_804CB7B4`, count = BE u32 before it; variable records `{ptr pid, u32 k, k x {ptr, s8, u8, u16}}`; partner pointers were replaced by person record addresses | `fn_801198C8` |
| reliance_param | `lbl_804CB808` = block `RelianceParam`, 16 bytes | `fn_801198C8` |
| kizna | `lbl_804CB7E4`, count = BE u32 before it, 0xC records; both IDs replaced by person records; the game's loop ends at the first null | `fn_80112C84` |
| triangle | native array `lbl_803EC3AC[9][3]` of `{attacker, defender, s8 damage, s8 hit}`, filled from `3SukumiData` (weapon type indices through `fn_8010F73C`) | `fn_80112980`, `fn_80112A3C` |
| bio, bio_param | not stored: the game finds blocks `BioData` (10 x 4 BE floats) and `BioParam` (5 x {BE float, 8 s8}) by name each time | `fn_80106F98`, `rP NOTES.md` |

Limits: the block names resolve through `fn_80077064` (a hash lookup under the game's lock), called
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
  bit-fields from the top bit; `fn_80110D38` clears every field). Bytes +6..+0x27 hold a forged
  name and bonuses (`fn_801116B8.cpp`), not used here.
- Skills: 18 entries of 8 bytes at +0x12C (`fn_8011ABCC.cpp`, `fn_8011B32C.cpp`; the battle copy
  reads `x12c`): a 32-bit window offset of a SkillData record, a kind byte, a flag byte. Skill
  records stay in file form (big-endian ID pointer at +0) in the array `lbl_804CB7AC`, 0x2C
  bytes each, `lbl_804CB7A8` of them (rP `fn_80109B18`, `fn_8010B22C`). +0x1E is the capacity
  cost (`fn_8011B8A4` sums it for entries without flag 2), +0x1F non-zero makes it a shown
  skill (`fn_8011AB30` counts them; the skill scroll `fn_8004B03C` and the base menu
  `fn_80204348` allow 6), +0x20 is the length of the first condition list (the slot
  constructor sets flag 1 when it is 0). Capacity: `fn_80127A90` = job +0xF7 (`skill_capacity`
  of `fe10data.py`), +15 or +50 with the laguz gauge.
- Supports: the person's RelianceData record (person +0xDC, a window offset set by
  `fn_801198C8`; the record stays big-endian: partner count at +4, then 8-byte entries whose
  first word is the partner's person record). Points: one byte per partner at unit +0x300
  (0x48 bytes, `fn_8012ECF8`), in the record's order. Level: `fn_8012E8BC` against the three
  thresholds at `lbl_804CB808` (RelianceParam: 50, 100, 150 on the disc).

**Game functions called** (only while `free_cursor()` holds, the rule of `rewind.cpp`
`blockReason`: phase 0, `E_BMapPlph` at its free cursor, no move range, conversation, tutorial
demonstration, `E_BattleSeq`, map menu, move-limit view, command plate or `E_BMainSeq2`;
otherwise `FE10_UNAVAILABLE`):
- give: `fn_80111B34` (temporary entry), `fn_80110BFC` (item by IID through the name registry,
  maximum uses), then the uses, `fn_8012A0F4` (first free slot, auto-equip when nothing is
  equipped; the add of trades `rT fn_80047164`, the convoy `fn_8004AD18` and `fn_8011E120`),
  `fn_80111C24`. The registry's result must be the record `fe10.data` found for the IID.
  `fn_8012A440`, the event builtin's add (`fn_80090138`), does the same with maximum uses.
- take: `fn_8012A80C` (the event builtin `fn_80090198` and the discard path call it): clears
  the slot and compacts (`fn_8012A850`). The equipped flag is not moved to another item.
- equip: `fn_8012A088` (weapon or staff, item flags word +0x3C & 0x11: `fn_80129CB8`; accessory,
  & 0x60: `fn_80129F40`). `fn_80129CB8` with an index clears every weapon's flag before its own
  usability test, and the unit would be left with nothing equipped: the service calls the
  same test, `fn_8012ADC8`, first. An equipped weapon is moved to slot 1 by `fn_80129B20`.
- skills: `fn_8011AD1C(list, skill, 2, 0)` (the base menu's add, `rI fn_8021D17C`; 2 and 0
  as the event builtin `fn_80091610` passes to `fn_8011AEA0`, the by-ID wrapper) and
  `fn_8011B32C` (the base menu's remove), each followed by `fn_8011A36C` (sort, as the skill
  scroll after an add and the base menu after a remove). The by-ID wrappers `fn_8011AEA0` /
  `fn_8011B430` go through the name registry and were not used. Neither function checks for
  a free slot: `fn_8011AD1C` writes through a null pointer when all 18 are taken, hence the
  service's check.
- reads: `fn_80127A90`, `fn_8011B8A4`, `fn_8011AB30`, `fn_8012E8BC`, `fn_80127520`.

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
- Ours are generic services first. The FE10 domain services are read-only so far (data, game), and
  Dusklight's own services were not re-read for this document.
