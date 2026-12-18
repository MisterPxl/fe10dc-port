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
than 1.1 has no `units.set`, instead of crashing on a missing pointer. Version 1.2 appended `set_item_uses` the same way, 1.3 appended `stats` (`gUnits` is now registered as 1.3, bound as `units.stats` only under its `FE10_SERVICE_HAS` check), and `fe10.data` 1.1 appended `set` (1.2 appends nothing: it marks the extra table numbers of lot A1; 1.3 appends `flag_mask`, `set_flags`, `set_ref` and `set_text`, each bound under its own check, lot A2); all
are bound only under their own `FE10_SERVICE_HAS` check. Never call a field newer than the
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

## fe10.data writes (lot A2)

`fe10.data` 1.3 appends `flag_mask`, `set_flags`, `set_ref` and `set_text` to `Fe10DataService`
(see [the minor-version bumps](#the-minor-version-bumps-fe10units-fe10data)). They are in
`fe_data.cpp`; the pure parts (field tables, masks, skill slot bytes, the text pool) are in
`fe_data_write.hpp` and tested in `tests/fe_data_tests.cpp`. Like `set`, each call writes one
field of one live record, checks the field, the bits or the ID first, calls no game function and
refreshes nothing the game derived from the old value. Runs on the game thread (service calls).

### Flag fields

| Field | Offset, width | Written by the loader | Writable mask |
|---|---|---|---|
| item `flags_hi`, `flags_lo` | +0x38, +0x3C: one `u64` in Wii word order (`fe10_wii_u64`), host-order words | `fn_8010FFFC` from the attribute names (`fn_8010A958`), then `fn_8010FE38` from the weapon type | hi `0x07FFFE1F`, lo `0xFFFFF708` |
| item `effective_vs_rt` | +0x0C, `u16` | `fn_8011097C` -> `fn_801109FC` (SFXC name -> bit) | `0x1FFF` |
| job `class_types_rt` | +0xEE, `u16` | same, in the job loader `fn_8010A2FC` | `0x1FFF` |

- **Masks.** Item flags: the bits `fn_8010FFFC` can set. Left out: `flags_lo` 0x01 to 0x80, which
  `fn_8010FE38` sets from `type_rt` (0x04 is set by both the type and the attribute `blow`), and
  bits no attribute sets. SFXC: MAGE 0x1, FLY 0x2, KNIGHT 0x4, ARMOR 0x8, ALIZE 0x10, HUMAN 0x20,
  BEAST 0x40, DRAGON 0x80, BIRD 0x100, FINAL 0x200, HERO 0x400, BOSS 0x800, DOORBREAK 0x1000
  (names read from the Rev 0 DOL at the Rev 0 address of `lbl_803680E8`; `rfee01.physical`).
  0x8000 is `fn_801109FC`'s answer for a null or unknown name, not a class: not writable.
- **Item attribute bits** (`fn_8010FFFC`, names from the DOL). `flags_lo`: 0x8 magblow, 0x100
  twice, 0x200 magsw, 0x400 revatr, 0x1000 longfar, 0x2000 poison, 0x4000 sh, 0x8000 crit0,
  0x10000 sealcrit, 0x20000 skysfxseal, 0x40000 lycsfxseal, 0x80000 lycdamhalf, 0x100000 sfxseal,
  0x200000 finalonly, 0x400000 blackonly, 0x800000 heroonly, 0x1000000 humanonly, 0x2000000
  beastonly, 0x4000000 shootonly, 0x8000000 eqA ... 0x80000000 eqE. `flags_hi`: 0x1 eqF ... 0x8
  eqI, 0x10 eqrevA, 0x200 (with lo 0x4000) stone, 0x400 movtw, 0x800 breath, 0x1000 resire,
  0x2000 weakA, 0x4000 stormsw, 0x8000 flutter, 0x10000 infinity, 0x20000 valuable, 0x40000
  healing, 0x80000 rest, 0x100000 curesilence, 0x200000 curesleep, 0x400000 powuplv, 0x800000
  expandrange, 0x1000000 sealsteal, 0x2000000 ownerreinforce, 0x4000000 lookschange.
- **Readers seen** (each reads the live record): `fn_8012BF70` (rH `fn_8012BA20.cpp`), the
  effectiveness test: the defender's job `class_types_rt & mask`, where the defender's own weapon
  can clear bits (lo 0x20000 removes FLY, 0x40000 removes BEAST 0x10, 0x100000 cancels it); its
  caller `fn_8002F220` (rB) triples `might + bonus` when it holds. The mask is the battle unit's
  copy of the attacker weapon's `effective_vs_rt` (BU +0x45E; where it is filled was not traced,
  so write a weapon's mask before the battle, as the check does); the job's bits are read at each
  strike (a write between two strikes of one battle showed at the next one).
  `fn_8002F220` also skips the Str/Mag bonus when `flags_lo & 0x4000` and ignores the opponent's
  skill `lbl_804CA57C` when `flags_hi & 0x2000`. `fn_8012ADC8` (rH `fn_80129CB8.cpp`), "can use
  the item": eqA..eqI and 0x200000/0x800000/0x2000000... need skills, humanonly needs job
  `class_types_rt & 0x20`, blackonly needs one job.
- **Person records have no flag word.** The loader (`fn_80109DF8`) keeps `unk_b3` (+0xE0, a mask
  0/3/7/15/31 in the file) whose reader was not found; it stays read-only. A person's "female"
  flag becomes the skill `SID_FEMALE` (a skill slot).

### Reference fields

- **Job `prev_job`, `next_job`, `alt_job`** (+0x10, +0x14, +0x18). The loader stores the file's
  string pointer, then `fn_801192F0` replaces each with `fn_80077064(name)`, the name registry's
  record pointer: the address of the job record. `set_ref` stores that address (window offset of
  `lbl_804CB79C + (n - 1) * 0x11C`) for an ID that `find` resolves. Refused: the record itself,
  and for `prev_job`/`next_job` a target whose chain through the same field reaches the record
  (a loop; `alt_job` pairs point at each other by design). `nil` stores 0, which the file also
  has for "none".
- **Skill slots** (person +0x4C, job +0x24, 18 x 8 bytes). `fn_8011AEA0` -> `SlotAdd` (rH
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
  `fn_800791B0(count * stride + 0x10)` then `fn_8028BE18` (array new with a count header and a
  constructor per record), zeroed and filled (`fn_80109DF8` persons, `fn_8010A2FC` jobs,
  `fn_8010A958` items). No reload path exists.
- **Pointers into the tables.** Units (+0xEC person, +0xF0 job), inventory slots (item record at
  slot +0; units, convoy, shops), battle units during a battle, job `prev/next/alt_job`, support
  and bond records (rewritten to person record addresses, lot A1), skill slots of persons, jobs and
  units (into the skill table), and the name registry: `fn_80076D48(id, record)` registers every
  record and `fn_80077064(id)` returns its pointer to any caller. Only the index accessors
  `fn_8010B1B4`, `fn_8010B1DC`, `fn_8010B204`, `fn_8010B22C` recompute from the base global.
- **Saves.** `fn_80242920` writes the count and the ID of every person, job, item and skill into
  the save header, and units are saved by record index. A save that refers to a new record cannot
  be read by the console or by a session without the mod: against the console-compatible saves
  rule.
- **Go/no-go.** Reallocating a table: **no-go** (every cached pointer and registry entry would
  dangle). A later design could reserve spare records at boot (a `TARGET_PC` hook in the three
  loaders allocating `count + K`, registered under new IDs), but only with a save policy decided
  first (refuse saving references to new records, or keep them outside the console's bytes) and
  an audit of count-sized arrays. Not part of lot A2.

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
