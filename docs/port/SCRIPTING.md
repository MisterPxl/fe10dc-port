# Script mods (Luau)

For mod authors. A script mod is a mod package ([MOD_FORMAT.md](MOD_FORMAT.md)) that carries
Luau code. The code runs inside the game, in a sandbox, and reaches the port only through a
few small modules. Developers who want to add a module: [SERVICES.md](SERVICES.md). Editor
setup and type definitions: [../../sdk/luau/README.md](../../sdk/luau/README.md).

Status: the script runtime, the eight generic services (`fe10.log`, `fe10.host`,
`fe10.config`, `fe10.vfs`, `fe10.storage`, `fe10.save`, `fe10.texture`, `fe10.ui`) and the Fire Emblem services (`fe10.data`,
`fe10.game`, `fe10.units`, `fe10.map`, `fe10.rng`, `fe10.events`, `fe10.battle` (with `on_forecast`, `on_damage`, `on_exp`, `on_strikes`, `on_follow_up`, `on_triangle`, `on_affinity`, `on_biorhythm`, `on_strike`, `on_skill`, `on_counter`, `on_staff_exp`, `on_action_exp`, `on_proc`); all 1.0 except `fe10.data`
1.4, `fe10.units` 1.5, `fe10.map` 1.1 and `fe10.rng` 1.1) are implemented in `port/mods/luau_runtime.cpp`, `port/mods/luau_fe_*.cpp`,
`port/mods/services.cpp` and `port/mods/fe_*.cpp` and are linked into `fe10_host` on
macOS ARM64 and Windows x64. Luau is version 0.750. This text describes what that code does.
Scripts read the game's data, units, map, battles and events and change the
fields, hooks and calls each module section lists; what is still missing is in
[Open points](#open-points).
The verification record is in [ROADMAP.md](ROADMAP.md).

## What a script mod is

A package whose `mod.json` has `"runtime": "fe10.luau@1"` and whose active folder contains
`res/main.luau`:

```
my-mod/
  mod.json            { "id": "...", "runtime": "fe10.luau@1", ... }
  res/
    main.luau         entry point, run once at start
    util.luau         optional modules, loaded with require("./util")
  files/              optional: disc overlay, as for any mod
```

- `"fe10.luau@1.0"` is accepted too. A major version other than 1, or a minor version above
  0, makes the mod refuse to load (the launcher shows why).
- With variants, `res/` is read from the selected variant folder, like `files/`.
- A script mod can also ship `files/` and `textures/`. They work as in any other mod.
- A mod is a script mod only when it is switched on and loadable (no blocking error, its
  required dependencies on). A recovery session that disables mods starts no scripts.
- A port built with `FE10_LUAU=OFF` has no script runtime: script mods then refuse to load.

## Lifecycle

1. **Start.** At the end of the game's file system setup, before the game reads its first
   file, every script mod starts. Mods start in reverse mod order: the lowest-priority mod
   first, so that when two mods add a buffer for the same path, the higher-priority mod's
   buffer comes last and wins (same rule as for `files/`). Each mod gets its own VM, runs
   `res/main.luau` once, and has 5 seconds for it. Whatever `main.luau` returns is ignored.
   The port prints `fe10: script mod '<folder>' started` or `... failed to start` on stderr.
2. **`on_update`.** Functions registered with `host.on_update` run once per frame, on the
   game thread, from the port's per-frame hook right after the frame begins. They run in mod
   start order, and in registration order inside a mod. A function registered while the
   callbacks run is called in the same pass. Each call has 250 ms.
3. **`on_shutdown`.** Functions registered with `host.on_shutdown` run when the game quits
   cleanly (the window is closed, or the launcher is requested), in the reverse order of
   start. Each has 250 ms. Then the mod's buffers are removed and its VM is closed. They do
   **not** run after a crash, a kill, or when the game thread cannot be stopped within about
   two seconds of the quit request. Do not rely on them for data you cannot lose: write with
   `storage.write` when the data changes.
4. **A failing mod stops.** An error that nothing catches (in `main.luau`, in a callback, or
   in a module), an exhausted time budget, a memory error, or a call to `host.fail` stops the
   mod: the error is logged (`fe10: mod '<folder>' error: stopped: ...`), its buffers are
   removed, none of its callbacks runs again and its VM is closed. Other mods and the game
   continue. Files the game had already loaded from a buffer keep that data until they are
   opened again. Settings already stored and files already in `storage` stay.

**Order between mods.** Every kind of callback (`on_update`, the watchers, `on_talk`,
`on_levelup_gain`, `on_forecast`) runs mod by mod in start order, that is the lowest-priority
mod first, and in registration order inside a mod. A mod that wants to see the changes of
another mod must therefore have a **higher** priority (it runs later in each frame, so it
sees what the earlier mod did in that frame), or read state in a later frame. Changes made
by several mods to the same value are applied in that order and the last one stays. In
`on_levelup_gain` and `on_forecast` each handler sees the result of the previous ones. Ask the
user to put such a mod higher in the Mods screen, or use `load_order` in `mod.json`.

Setting changes made with `config.set` are written to `settings.ini` at the end of start, about
every 120 frames and at a clean quit. A crash can lose the last two seconds of changes.

## The sandbox

Each mod's script runs in its own Luau VM. Nothing is shared between mods.

- **Available:** the Luau base functions (`assert`, `error`, `pcall`, `xpcall`, `select`,
  `pairs`, `ipairs`, `next`, `type`, `typeof`, `tostring`, `tonumber`, `rawget`, `rawset`,
  `rawequal`, `rawlen`, `setmetatable`, `getmetatable`, `newproxy`, `collectgarbage`,
  `gcinfo`, `_G`, `_VERSION`), and the libraries `coroutine`, `table`, `string`, `math`,
  `utf8`, `bit32`, `buffer`, `vector`, `debug` (`info`, `traceback`) and `os` (`clock`,
  `date`, `difftime`, `time`).
- **Removed:** `getfenv` and `setfenv`, because they reach the globals of other functions on
  the call stack. The Luau library has no `io`, `loadstring`, `dofile`, `package` or
  `os.execute`, and the port adds none: a script cannot open a file, start a program or use
  the network except through the services.
- **Replaced:** `print` writes its arguments (converted with `tostring`, joined by tabs) as one
  info log line. `require` is the port's own (see [require](#require)).
- **Read-only:** the global table, every library table, the string metatable and the module
  tables. Assigning to an existing global, or to a field of a library, raises an error.
- **Per-file globals:** assigning to a name that is not a global creates a global that only
  this file (`main.luau`, or one module) sees. `_G` is the shared read-only table, so
  `_G.x = 1` fails. Use `local` and return tables from modules instead.
- **Wall clock:** `os.time`, `os.date` and `os.clock` give real time. There is no frame
  counter or game time yet. Count frames in an `on_update` callback.
- Type annotations are optional and ignored at run time. Luau compiles the script without a
  type check, so a type error in the editor does not stop a mod from running.

## Limits

| What | Limit | When exceeded |
|---|---|---|
| Memory of one VM (all Luau values, buffers included) | 64 MiB | A "not enough memory" error. `pcall` can catch it. Uncaught, the mod stops. |
| Time of `main.luau` (with the modules it requires) | 5 s | "the script ran for too long": the mod stops. |
| Time of one callback (`on_update` or `on_shutdown`) | 250 ms | Same. |
| Size of one script file | 4 MiB | "<path> is larger than 4 MiB". |
| Callbacks per mod | 64 `on_update`, 64 `on_shutdown` | An error from the registering call. |
| File of the mod's `res/` read with `vfs.resource` or `require` | 64 MiB | "the operation failed". |
| Game file read with `vfs.read` or `vfs.read_original` | 256 MiB | "invalid name, path, type or size". |
| Data given to `vfs.add_buffer` | 256 MiB | Same. |
| Disc path | 512 bytes, no control characters | `exists` gives false, other calls refuse it. |
| New files in the game's file table (all mods) | 32768 | `add_buffer`: "the operation failed". |
| Setting name | 1 to 64 of `A-Z a-z 0-9 _ -` | Refused. |
| Setting string value | 1024 bytes, see `config.set` | Refused. |
| Stored file name | 1 to 64 of `A-Z a-z 0-9 . _ -`, not starting or ending with `.`, not a Windows device name | Refused. |
| Stored file size | 16 MiB | Refused. |
| Stored files per mod (names starting with `.` are not counted) | 64 | A new file fails with "the operation failed". |
| Log line | 4096 bytes | Cut. |

How the time budget works: the VM checks the clock at loops and calls (about every 1024 of
them). Once the budget is spent, every following check raises, so `pcall` cannot hide it.
A single long call into the library, such as a pathological `string.find` pattern or a huge
`buffer.fill`, runs to its end before the check can happen. Keep work per frame small.

A file larger than the memory limit cannot be read at all: `vfs.read` raises a memory error,
because the buffer would not fit in the VM. Big files are for the game, not for scripts.

## require

`require` has two forms.

- `require("fe10.log")`, `"fe10.host"`, `"fe10.config"`, `"fe10.vfs"`, `"fe10.storage"`,
  `"fe10.save"`, `"fe10.texture"`, `"fe10.ui"`,
  `"fe10.data"`, `"fe10.game"`, `"fe10.units"`, `"fe10.map"`, `"fe10.rng"`,
  `"fe10.battle"` and `"fe10.events"` return the module table. Any other name that starts with `fe10.` raises "this version of
  the port has no module". A module is only there when the port build has its service.
- `require("./name")` and `require("../name")` load a Luau file of the mod, relative to the
  file that calls `require`, without extension. `./util` finds `res/util.luau`, else
  `res/util/init.luau`. A name that does not start with `./` or `../`, or that leaves
  `res/`, raises an error. Writing `.luau` in the name does not work (`./util.luau` looks for
  `util.luau.luau`).

```lua
-- res/main.luau
local util = require("./util")            -- res/util.luau
local rules = require("./rules")          -- res/rules/init.luau
```

```lua
-- res/rules/init.luau
local util = require("../util")           -- from res/rules/ back to res/util.luau
return { name = "rules", double = util.double }
```

- A module returns exactly one value that is not `nil`. It runs once per VM, the result is
  cached, and it has its own per-file globals.
- Two modules that require each other raise an error naming the cycle.
- A module cannot yield. A failed module is not cached: requiring it again retries.
- The time of a module counts against the budget of the call that required it.

## Modules

Complete mods are listed in [Example mods](#example-mods). A worked reference:
[`sdk/examples/growth_randomizer/`](../../sdk/examples/growth_randomizer/README.md) is
a script mod written from this document alone and run in a game session. It uses manifest
settings, `data.get` and `data.set`, `storage`, `require("./prng")` and one `on_update`. It
shows a larger mod than `sdk/examples/template_mod/`, the minimal starting point. Its own README states
what was tested (seed 12345, spread 20, keep_total on: 187 of 461 person records changed,
every growth within 20 and 0 to 255, every sum kept, 0 mismatches on the other fields
against `tools/formats/fe10data.py`; the same seed twice gave the same result; the pass took
about 4 ms) and what was not.

Every function below is called with a dot (`log.info("x")`), not a colon. A wrong argument
type raises an argument error from the Luau library. Strings given to the port cannot hold
a NUL byte (error: "the string contains a NUL byte"). When a service refuses a call, the
error text is `<function>: <reason>`, with one of these reasons:

| Reason | Cause |
|---|---|
| `invalid name, path, type or size` | The service refused the name, path, type or size. |
| `not found` | The setting does not exist (config functions only). |
| `not available for this mod` | The mod's folder name cannot be used in a settings key, or the mod has been stopped (`vfs.add_buffer`, `storage.write`). |
| `the operation failed` | An I/O error, a full table, or a file over its size limit. |

Luau normally adds the file and line of the calling script to these messages.

### fe10.log

Lines go to stderr as `fe10: mod '<folder>' <level>: <message>`. Control characters in the
message become spaces, so one call is one line. The port does not filter by level.

| Function | Behaviour |
|---|---|
| `log.debug(message: string)` | A debug line. |
| `log.info(message: string)` | An info line. |
| `log.warn(message: string)` | A warning line. |
| `log.error(message: string)` | An error line. It does not stop the mod. |

`message` can also be a number (Luau converts it). Returns nothing.

### fe10.host

| Member | Behaviour |
|---|---|
| `host.port_version: string` | The mod interface version of this build (`"1.0.0"` now). Compare it yourself. |
| `host.mod_folder: string` | The folder name of the mod. |
| `host.mod_id: string` | The package ID (`id` of `mod.json`; the folder name when none). |
| `host.mod_name: string` | The `name` of `mod.json`. |
| `host.mod_version: string` | The `version` of `mod.json`. |
| `host.on_update(callback: () -> ())` | Registers a per-frame function. |
| `host.on_shutdown(callback: () -> ())` | Registers a function for a clean quit. |
| `host.fail(message: string?): never` | Stops the mod now, see below. |

`on_update` and `on_shutdown` raise an argument error when the value is not a function, and
"too many callbacks (the limit is 64)" at the 65th. Callbacks take no arguments and their
results are ignored. There is no way to unregister one.

`host.fail(message)` marks the mod as stopped, logs the message (default "the mod stopped
itself"), removes the mod's buffers, and raises an error to unwind the script. The first
failure message is the one logged. If the script catches that error with `pcall`, the mod is
still stopped: the code after the `pcall` can run until the current call ends, but
`vfs.add_buffer` and `storage.write` are refused, and no callback runs again.

### fe10.config

Typed settings of the mod, stored in `settings.ini` as `mod-config.<folder>.<name>`. The
launcher and the game read the same file.

There are two ways to have a setting. **Manifest settings** are listed in the `settings` key
of `mod.json` ([MOD_FORMAT.md](MOD_FORMAT.md#settings)). The launcher's Mods screen shows a
control for each, and the script reads them with `config.get` without declaring them.
**Declared settings** come from `config.declare` in the script; the launcher does not show
them, so a user changes them by editing `settings.ini`. Prefer manifest settings for
anything the user should change.

| Function | Behaviour |
|---|---|
| `config.declare(desc: ConfigDesc): ConfigValue` | Declares a setting and returns its current value. |
| `config.get(name: string): ConfigValue` | The current value of a declared setting. |
| `config.set(name: string, value: ConfigValue)` | Stores a value. |

`desc` is a table `{ name = "...", type = "bool" | "int" | "float" | "string", default = ... }`.

- `name` and `type` must be strings. An unknown type raises "config: unknown type 'x' (bool,
  int, float or string)".
- `default` is optional and must match the type: a boolean, a number, or a string. Left out,
  it is `false`, `0`, `0` or `""`. An `int` default must be a whole number with an absolute
  value of at most 2^53, else "config: an int setting needs a whole number". A `float` must
  be finite.
- Declaring the same name again with the same type replaces the default. With another type it
  is refused.
- A stored value that is outside a manifest setting's `min`, `max` or `options` reads as the
  default, silently: nothing is logged and the file is not corrected.
- The returned value is the stored one when `settings.ini` holds a value that parses as the
  type, else the default. Booleans in the file may be `on`, `true`, `1`, `yes` or `off`,
  `false`, `0`, `no`. Declaring does not write anything.
- `get` and `set` raise "not found" for a name that was not declared in this run. Declare
  settings at the top of `main.luau`.
- `set` takes the type of the declaration: a boolean, a number or a string. A number for an
  `int` must be whole. A `float` must be finite. A string must be at most 1024 bytes, have no
  control characters, no space at either end and no ` ;` (`settings.ini` could not give the
  same text back). Anything else raises "invalid name, path, type or size".
- Integers come back as Luau numbers, so values beyond 2^53 lose precision.
- **Manifest settings.** `config.declare` of a name that is in the manifest returns the
  current value and keeps the manifest's default (the script's `default` is ignored); its
  `type` must equal the manifest's. `config.get` returns the stored value only when it is
  valid for the type, within the manifest's `min` and `max` and among its `options`;
  otherwise the manifest default (the same rule as the launcher). `config.set` checks the
  type and format only, not `min`, `max` or `options`: a value it stores outside them reads
  back as the default.

### fe10.vfs

The game's files, by disc path (`Mess/e_common.m`, `FE10Data.cms`; case-insensitive for ASCII
letters, see [VFS.md](VFS.md)), and the files of the mod's own `res/` folder. Data crosses
the boundary as `buffer` values.

| Function | Behaviour |
|---|---|
| `vfs.exists(path: string): boolean` | Whether the file exists (disc, mod files, buffers). A path that is empty, longer than 512 bytes or has control characters gives `false`. |
| `vfs.read(path: string): buffer?` | The current data (buffers and mods applied). `nil` when there is no such file. |
| `vfs.read_original(path: string): buffer?` | The disc's own file, ignoring buffers and mods. `nil` for a file the disc does not have. |
| `vfs.add_buffer(path: string, data: buffer \| string)` | Replaces or adds a file in memory. |
| `vfs.remove_buffer(path: string): boolean` | Removes a buffer this mod added. `true` when there was one, `false` otherwise. |
| `vfs.resource(path: string): buffer?` | A file of this mod's `res/` folder. `nil` when missing. |

- `read` and `read_original` return a new buffer each time. Changing it changes nothing
  until you pass it to `add_buffer`. Reading is on the game thread and blocks the frame.
- `add_buffer` copies the data. The buffer belongs to the mod and is removed when the mod
  stops or quits. If another mod already has a buffer on the path, this one replaces it and
  the port logs a line naming both mods. The previous owner's buffer is not restored if this
  mod removes its own later. A file the game has already loaded keeps its old data until the
  game opens it again, so patch in `main.luau`, which runs before the game's first read. A
  path that names a directory, or a full table of new files, raises "the operation failed".
- `remove_buffer`: the file returns to its mod or disc data. A buffer that only existed as a
  new file disappears.
- `resource` paths are relative to `res/`, use `/`, and have no empty, `.` or `..` part, no
  `\` and no `:`. A link inside `res/` that leads outside it is refused.
- A `FE10Data.cms` or similar file is compressed and structured. The port gives you its
  bytes, not a parser. See [MODDING_GUIDE.md](MODDING_GUIDE.md) for what is known.

### fe10.storage

Reading gives a `buffer`. To get text: `buffer.readstring(b, 0, buffer.len(b))` (or
`buffer.tostring(b)`; both exist in Luau 0.750). `vfs.read` and `vfs.resource` give buffers
the same way. `storage.write` and `vfs.add_buffer` accept a string directly.

Files the mod keeps between sessions, in `<user dir>/mod-data/<folder>/<name>`. They are not
tied to a save slot and not part of the console-compatible save file.

| Function | Behaviour |
|---|---|
| `storage.read(name: string): buffer?` | The file's bytes, or `nil` when there is none. |
| `storage.write(name: string, data: buffer \| string)` | Writes the file. |
| `storage.remove(name: string): boolean` | Deletes the file. `true` when there was one. |

`name` is 1 to 64 of `A-Z a-z 0-9 . _ -`. It does not start or end with `.` and is not a
Windows device name (`NUL`, `CON`, `PRN`, `AUX`, `COM1` to `COM9`, `LPT1` to `LPT9`, judged
on the part before the first dot, in any letter case), so a mod's files are valid on every
platform. At most 16 MiB per file and 64 files per mod (leftover temporary files, which
start with `.`, are not counted). `storage.remove` raises "the operation failed" on an I/O
error, and returns `false` only when there was no such file. `write` goes through a temporary file and a rename, so a crash
does not leave half a file. Names that differ only by letter case may be the same file on
macOS and Windows: keep names lower case.

### fe10.save

Data that follows the game's save slots: written when the game writes a save, a new game or a
battle save, and read back when the game loads one. The game's save file (`FE10_US.dat`) is
never changed; the port keeps one file per mod and slot in
`<user dir>/mod-saves/<folder>/save<1-6>.bin` or `suspend<1-6>.bin`. How the port follows the
slots, and its limits: [MOD_SAVES.md](MOD_SAVES.md).

| Function | Behaviour |
|---|---|
| `save.current(): {kind: "save" \| "suspend", slot: number}?` | The slot the data belongs to: the last one the game loaded or wrote, `nil` before any. `slot` is 1 to 6. |
| `save.get(name: string): buffer?` | The value, or `nil`. |
| `save.set(name: string, data: buffer \| string)` | Keeps the value in memory; it reaches the disk with the game's next save. |
| `save.remove(name: string): boolean` | `true` when there was a value. |
| `save.clear()` | Removes every value of this mod. |
| `save.on_load(fn: (info) -> ())` | After the game loaded a slot: `info = {kind, slot}`. |
| `save.on_save(fn: (info) -> ())` | After the game wrote a slot: `info = {kind, slot, new_playthrough}`. |

Names follow the rules of `fe10.storage`. At most 64 names and 1 MiB per mod (names count).
`set`, `remove` and `clear` raise "not available for this mod" once the mod has been stopped;
a stopped mod's values stay and follow the saves.

- The data is the mod's in memory. A load replaces it with the files of the loaded slot
  (nothing when the slot has none, or when its file was written for other slot bytes, for
  example a save imported from Dolphin). A save writes it to the files of that slot.
- `on_load` and `on_save` run at the next update after the game's save thread did the work,
  so `units` and `game` already show the loaded state. Each mod sees at most the last 16
  events.
- A new game started after a load of another playthrough starts empty: the save that creates
  it gets `new_playthrough = true`, and every mod's data was emptied before it was written.
  Without an earlier load (a new game right after boot) the values set during the session
  are kept.
- Values are not part of rewind snapshots, except the value `fe10.rng` (a mod's own random
  stream), which a rewind restores (see `fe10.rng`). Copying a file in the game's file menu copies the
  mods' files too; erasing one erases them.

```luau
local save = require("fe10.save")
save.on_load(function(info)
    local seed = save.get("seed")
    print("loaded", info.kind, info.slot, seed and buffer.tostring(seed) or "no seed")
end)
save.on_save(function(info)
    if info.new_playthrough then save.set("seed", tostring(os.time())) end
end)
```

### fe10.texture

Replacement textures from a script, through the renderer's texture replacement (the same
mechanism as texture packs, docs/port/MODS.md).

| Function | Behaviour |
|---|---|
| `texture.replace(name: string, data: buffer \| string)` | Replaces the textures that `name` addresses with the PNG or DDS file `data`. The same name again replaces the earlier data. |
| `texture.remove(name: string): boolean` | `true` when this mod had a texture of that name. |
| `texture.clear()` | Removes all of this mod's textures. |

`name` is a file name of the Dolphin texture pack scheme,
`tex1_<w>x<h>[_m]_<texhash>[_<tluthash>\|_$]_<fmt>[_arb].png` or `.dds`, at most 128 bytes;
`$` as the texture hash matches every texture of that size and format. `FE10_TEX_DUMP=DIR`
writes the names of the textures the game binds. The data must start like a PNG or DDS file;
it is decoded when the game next binds a matching texture. A script texture wins over every
texture pack; between scripts the latest call wins. At most 32 MiB per texture, 512 textures
and 256 MiB per mod. A stopped mod's textures are removed. Mip sidecars (`_mip1`) are not
supported. "not available for this mod" also means a build without the renderer's texture
replacement.

```luau
local texture = require("fe10.texture")
local vfs = require("fe10.vfs")
texture.replace("tex1_128x128_$_14.png", vfs.resource("red.png") :: buffer)
```

### fe10.ui

Values the mod shows in its panel in the launcher's Mods screen. The panel itself is declared
in `mod.json` (`"panel"`, [MOD_FORMAT.md](MOD_FORMAT.md)), because the launcher runs before
any script; its `status` items show what a script stored here in an earlier session.

| Function | Behaviour |
|---|---|
| `ui.set_status(key: string, text: string)` | Stores the value shown by the panel's `status` item `key`. |
| `ui.clear_status(key: string): boolean` | `true` when the key had a value. |

`key` is 1 to 64 of `A-Z a-z 0-9 _ -`; `text` is UTF-8, at most 256 bytes, without control
characters; at most 32 keys per mod. Values stay until cleared. They are written to
`<user dir>/mod-ui/<folder>.json` every two seconds when changed and at a clean quit.

### fe10.data

A view of the game's data tables. `"person"`, `"job"` (class) and `"item"` are the tables the
game builds in memory; the read-only tables `"skill"`, `"terrain"`, `"reliance"`,
`"reliance_partner"`, `"reliance_param"`, `"kizna"`, `"triangle"` (also `"sukumi"`), `"bio"` and
`"bio_param"` are described [below](#the-read-only-tables). Since version 1.1 a list of plain numeric fields can be written
(`data.set`, below). The other way to change data is to patch `FE10Data.cms` with `fe10.vfs`
before the game loads it (example (b)).

| Function | Behaviour |
|---|---|
| `data.count(table: DataTable): number` | Number of records. `0` until the game has loaded the tables. |
| `data.find(table: DataTable, id: string): number?` | The record number of an ID string (`"PID_..."`, `"JID_..."`, `"IID_..."`), or `nil`. |
| `data.get(table: DataTable, index: number): DataRecord?` | The record as a new table, or `nil`. |
| `data.set(table: DataTable, index: number, field: string, value: number)` | Writes one numeric field of the live table. Present only when the service is 1.1 or later. |
| `data.flag_mask(table: DataTable, field: string): number?` | The bits of a flag field a script may change, or `nil` for a field that is not one. 1.3 or later. |
| `data.set_flags(table: DataTable, index: number, field: string, set: number, clear: number?)` | Sets and clears bits of a flag field of the live table. 1.3 or later. |
| `data.set_ref(table: DataTable, index: number, field: string, id: string?)` | Points a reference field at an existing record (`nil` clears it). 1.3 or later. |
| `data.set_text(table: DataTable, index: number, field: string, text: string)` | Points a message-ID field at a new copy of `text`. 1.3 or later. |

- **Timing.** The tables do not exist until the game has loaded the file, some time after
  start. Until then `count` is 0 and `find` and `get` give `nil`. In one measured run it took
  about 11,400 frames after boot. Do not read them in `main.luau`: wait with `game.state()`
  (example (d)).
- **Numbering.** Records are numbered from 1, as the game's own accessors do. `get` returns
  `nil` for a number below 1, above `count`, or not whole. A table name that is not listed raises
  an argument error.
- **The record table** has one number per numeric field, one string per string field, and
  `index` (the record number). A string field whose slot is empty in that record is absent.
  Strings are the game's own bytes (Shift-JIS; IDs are plain ASCII), not UTF-8. `get` builds
  a fresh table each call; keep what you need instead of calling it every frame.
  `find` scans the table, so cache its result too.
- **Names.** Field names are lower case with underscores. An array field has one name per
  element (`growth_hp`, `growth_str`, ... or `weapon_ranks_rt_1` ... `_12`). Stat suffixes
  are `hp str mag skl spd lck def res` (item `stat_bonus_*` adds `mov con`). A name ending in
  `_rt` is the game's transformed value (an index, a bit mask, a rank EXP), not the file's
  text. `unk_*` fields are raw values whose meaning is unknown or is given in
  [../formats/fe10data.md](../formats/fe10data.md). A 64-bit flag word is two numbers,
  `flags_hi` and `flags_lo`.

**`data.set`.** It writes into the game's runtime table, not into the file. The writable
fields are: person `base_<stat>`, `growth_<stat>`, `level`, `con`, `authority`, since 1.4 `affinity_rt` (1 to 8); job
`base_<stat>`, `cap_<stat>`, `growth_<stat>`, `promo_gain_<stat>`, `move`, `con`,
`skill_capacity`; item `might`, `hit`, `crit`, `weight`, `uses`, `wexp`, `range_min`,
`range_max`, `price_per_use`, `stat_bonus_<stat>`, `growth_bonus_<stat>`. The value must be
a whole number within the field's width and sign (0 to 255 for an unsigned byte, -128 to 127
for a signed one, 0 to 65535 for a 16-bit field). Any other field, a table other than the
three, or a bad value raises "data.set: invalid name, path, type or size". A record number
that does not exist, or tables that are not loaded yet, raises "data.set: not found". Records
are numbered from 1. The change lasts until the game rebuilds the tables. No reload path was
found in the source (the loader runs at boot only). A rewind does not undo it and a Battle Save
does not store it: the tables are not part of either, so a resumed save starts from the disc's
values and a mod that wants its change back applies it again (for example in `game.on_chapter`).
The port has no in-game soft reset: the Wii's (HOME menu > Reset, `OSRestart`) is a stub, and
"Return to launcher" ends the game process, so the next session loads the tables from the disc.

**Flags, references and texts (1.3).** The same rules as `data.set` apply: the live table only,
no undo, gone at the next session, not in a rewind snapshot or a Battle Save. Each call writes
one field of one record and calls no game function. Evidence, masks and bit names:
[SERVICES.md](SERVICES.md#fe10data-writes-lot-a2).

- `data.set_flags(table, index, field, set, clear)` computes `(old & ~clear) | set`. Flag fields:
  item `flags_hi`, `flags_lo` (the 64-bit attribute word, high word first), item
  `effective_vs_rt` (the classes the weapon is effective against) and job `class_types_rt` (the
  classes of a job). `set` and `clear` are whole numbers 0 to 0xFFFFFFFF; every bit must be in
  `data.flag_mask(table, field)` and no bit may be in both, else the call raises. The masks leave
  out the bits the loader derives from the weapon type (`flags_lo` 0x01 to 0x80) and the
  "unknown class" bit 0x8000. A weapon is effective when a bit of its `effective_vs_rt` is in the
  defender's job `class_types_rt` (the battle reads both live; a battle already started keeps its
  copy of the weapon's mask). Person records have no flag word.
- `data.set_ref(table, index, field, id)` takes an ID of an existing record and stores the
  game's own pointer to it: job `prev_job`, `next_job`, `alt_job` take a `"JID_..."` (not the
  record itself; for `prev_job` and `next_job` not one whose chain leads back to it); person and
  job `skill_1` to `skill_18` take a `"SID_..."` that is not already in another slot of the
  record, and fill the slot as the loader does. `id = nil` empties the field. Units copy their
  skills when the game builds them: a person's or job's skill change shows in units built later,
  not in units already on the map.
- `data.set_text(table, index, field, text)` points `name_msg` or `help_msg` of a person, job or
  item at a copy of `text`, 1 to 63 printable ASCII bytes without spaces. The text is a message
  ID: the game looks it up in its messages when it draws the name, so use an ID that exists (a
  new message needs a message service, which does not exist yet). The copy is made once per
  distinct text and never freed; at most 256 texts and 16 KiB per session (then the call raises
  "data.set_text: the operation failed"). IDs (`pid`, `jid`,
  `iid`) are not writable: the game's name registry and the save header are keyed by them.
- Not writable: the read-only tables, job `natural_weapon`, person `job` and the `extra_skill`
  fields (no reader of the live value was traced), person `unk_b3`, and new records.

```luau
-- The bandits' class becomes "armour": hammers and other anti-armour weapons are effective.
local data = require("fe10.data")
local game = require("fe10.game")
local done = false
game.on_chapter(function()
	if done or not game.state().tables_loaded then return end
	local bandit = data.find("job", "JID_BANDIT")
	if bandit and data.set_flags then -- nil before service 1.3
		data.set_flags("job", bandit, "class_types_rt", 0x8) -- SFXC_ARMOR
		data.set_ref("job", bandit, "skill_3", "SID_CRITUP5")
		done = true
	end
end)
```

### The read-only tables

Read through `count`, `find` and `get` with these names (`set` raises for them). They are the
game's own copies in file form (big-endian, read with byte swaps), so they show what the game
uses, including a value another mod wrote into `FE10Data.cms` before load. Records from 1, in
file order. Absent strings are absent keys, as for person. Every record and field was compared
with `tools/formats/fe10data.py` (counts below; evidence in
[SERVICES.md](SERVICES.md#fe10data-extra-tables-lot-a1) and [../formats/fe10data.md](../formats/fe10data.md)).

| Table | Records | Fields (numbers; strings) |
|---|---|---|
| `skill` | 142 | `id unk_1d capacity icon list_a_count list_b_count unk_22 unk_23`, `list_a_flag_1..7`, `list_b_flag_1..8` (0 beyond the list count); `sid name_msg help_msg help2_msg effect1 effect2 item`, `list_a_1..7`, `list_b_1..8` (IDs of the two lists) |
| `terrain` | 199 | `id unk_0d unk_0e unk_0f bonus_a_avoid bonus_a_def bonus_a_res bonus_b_avoid bonus_b_def bonus_b_res heal flags`, `move_cost_1..23` (255 = cannot enter); `name_jp name_msg effect sound1 sound2` |
| `reliance` | 71 | `partner_count first_partner` (number in `reliance_partner`, 0 if none); `pid` |
| `reliance_partner` | 5041 | `owner` (record of `reliance`) `slot` `person` (record of `person`) `unk_4` (signed) `unk_5 unk_6`; `pid owner_pid` |
| `reliance_param` | 1 | `raw_1..raw_16` (bytes of RelianceParam, meaning not established) |
| `kizna` | 46 | `person_a person_b unk_8 value unk_a`; `pid_a pid_b` |
| `triangle` | 27 | `attacker defender` (weapon type index of the game: sword 0, lance 1, axe 2, flame 6, thunder 7, wind 8, light 9, dark 10, elemental 17) `damage hit` (signed) |
| `bio` | 10 | `amp scale freq base` (floats) |
| `bio_param` | 5 | `mult` (float) `bonus_1..8` (signed) |

- `find` takes `"SID_..."` for `skill`, `"PID_..."` for `reliance` (the owner) and `kizna` (the
  first ID, first match). It answers `nil` for the other tables (no ASCII ID).
- `kizna` and `reliance_partner`: the game replaces the IDs by person records at load. A
  string is read back through that person, so it is absent when the file's ID names no person.
  Rev 0 has one such pair, kizna record 46 (the Japanese test units `ヘル` and `デス`
  of map M1-5B); the game's own scan stops before it, this table keeps it with `person_a = person_b = 0`.
- Meanings are the file's: `unk_*`, `flags` of terrain, `raw_*` and the biorhythm names
  (`amp scale freq base`, from the biorhythm formula of `biorhythmThresholdsScaled`) are not established beyond that.
- `bio` and `bio_param` are found by the game's block directory (`residentDataFindByName`), a read-only
  lookup. Nothing here is written: a change to these tables is a patch of `FE10Data.cms` with
  `fe10.vfs` before the game loads it.

```lua
local data = require("fe10.data")
local skill = data.get("skill", data.find("skill", "SID_HOWL") :: number)
-- skill.capacity, skill.list_a_1 == "SID_HOWL", skill.list_a_flag_1 == 1
local plain = data.get("terrain", 2) -- bonus_a_def, move_cost_1 ... move_cost_23
local first = data.get("reliance", 1) -- Ike: first_partner = 1, partner_count = 71
local pair = data.get("reliance_partner", first.first_partner) -- pair.pid, pair.unk_5
```

`data.set` and `units.set` change live game state. There is no undo and no check that the
new value is consistent with the rest of the game (a lower `uses` than the game expects, a
growth the game never produces). Keep the old value if you may want it back.

`units.set` writes into the unit records, which the rewind snapshots and the Battle Save
store. A write on the free map cursor of the player phase is a change of the units like an
action, so the rewind takes a new step for it ("Something changed"). Rewinding to that step
keeps the write; rewinding past it undoes it. A Battle Save after the write keeps it, and the
resumed game has the written values (checks: "Rewind and Battle Save" below).

Fields per table (numbers, then strings):

| Table | Records | Number fields | String fields |
|---|---|---|---|
| `person` | 461 | `record_index`, `level`, `authority`, `con`, `biorhythm`, `affinity_rt`, `base_<stat>` (8), `growth_<stat>` (8), `weapon_ranks_rt_1..12`, `laguz_turn_gain`, `laguz_battle_gain`, `laguz_turn_loss`, `laguz_battle_loss`, `unk_b1`, `unk_b2`, `unk_b3`, `unk_b18` | `pid`, `name_msg`, `help_msg`, `face`, `job`, `anim_1..4`, `skill_1..18` |
| `job` | 171 | `record_index`, `con`, `move`, `skill_capacity`, `class_types_rt`, `max_level_rt`, `base_<stat>` (8), `cap_<stat>` (8), `growth_<stat>` (8), `promo_gain_<stat>` (8), `base_ranks_rt_1..12`, `max_ranks_rt_1..12`, `unk_b1`..`unk_b4`, `unk_b7`, `unk_b8`, `unk_b11`, `unk_b12` | `jid`, `name_msg`, `name_jp`, `help_msg`, `prev_job`, `next_job`, `alt_job`, `natural_weapon`, `anim`, `base_ranks_str`, `extra_skill`, `skill_1..18` |
| `item` | 296 | `record_index`, `type_rt`, `type2_rt`, `category_rt`, `rank_rt`, `icon`, `price_per_use`, `might`, `hit`, `crit`, `weight`, `uses`, `wexp`, `range_min`, `range_max`, `effective_vs_rt`, `flags_hi`, `flags_lo`, `stat_bonus_<stat>` (10), `growth_bonus_<stat>` (8), `unk_b12`, `unk_x0` | `iid`, `name_msg`, `help_msg`, `effect1..3` |

`prev_job`, `next_job` and `alt_job` give the ID of the other job (`"JID_..."`); `skill_n`
gives the skill's ID. The record counts are those of the verified run.

The record counts in the table (461, 171, 296) are what the verified `FE10Data.cms` held, not
a guarantee of the API: always use `data.count`. The number of person records that carry
growths is data-dependent too.

Evidence and limits (2026-12-14, macOS ARM64, RFEE01 Rev 0, one fast-forward session): a
script logged every record of the three tables after the game loaded them, and the values
were compared with the independent Python reader `tools/formats/fe10data.py` on the same
`FE10Data.cms`: person 461 records and 69 fields, job 171 and 99, item 296 and 44, 61,762
field values in all, 0 mismatches. Not checked: any value after the
game has changed a table during play. The tables are read from the game's memory as it is
at the moment of the call.

### fe10.game

| Function | Behaviour |
|---|---|
| `game.state(): GameState` | A new table `{ tables_loaded, chapter, phase, turn }`. |
| `game.on_chapter(callback: (chapter: number) -> ())` | Called when the chapter ID changes. |
| `game.on_turn(callback: (turn: number) -> ())` | Called when the turn number changes. |
| `game.on_phase(callback: (phase: number) -> ())` | Called when the phase changes. |

The three `on_*` functions are watchers. The port compares `chapter`, `turn` and `phase`
once per frame, before the `on_update` functions run, and only while the tables are loaded.
The values at the first frame with loaded tables are remembered, not announced, so nothing is
called for the initial values. A change calls the callbacks with the new value, in the order
chapter, then turn, then phase, in mod start order. Each callback has 250 ms and is limited to
64 per kind per mod. A callback that raises stops its mod. Evidence (2026-12-15, macOS ARM64,
Rev 0, prologue run): `on_chapter(1)` and `on_turn(1)` each fired once, in the same update
in which a script's own polling saw the change, and nothing fired at table load. `on_phase`
never fired (the phase stayed 0), and no two values changed in one frame, so phase and the
ordering are untested. These functions exist only in the Luau module; the service stays 1.0.

`tables_loaded` is true when the person, job and item tables are loaded. `chapter` is the
chapter ID of the game data, `phase` is 0 player, 1 enemy, 2 allied, 3 other, and `turn` is
the turn number. Limits: `chapter`, `phase` and `turn` were read on the title screen
(all 0) and in the prologue map (chapter 1, phase 0, turn 1). Their locations come from host
code that already uses them (`rewind.cpp`, `gameplay.cpp`); they were confirmed for the
prologue only. The turn counter became 1 before the map existed, so also check `map.size()`. They are not a promise
about menus, cutscenes or battles.

### fe10.units

The units of the current map, by unit number 1 to 254 (the game's own slot number plus one).
Numbers are those of the game's unit array; an empty slot has no unit.

| Function | Behaviour |
|---|---|
| `units.count(): number` | The number of unit **slots** (254), not of units present. |
| `units.get(unit: number): Unit?` | The unit as a new table, or `nil` for an empty slot or a number out of range or not whole. |
| `units.at(x: number, y: number): number?` | The number of the unit on a tile, or `nil` (no unit, outside the map, or a coordinate that is not a whole number). |
| `units.set(unit: number, field: UnitWritable, value: number)` | Writes one byte of an occupied slot: `hp`, `exp` or `gain_*`. Present only when the service is 1.1 or later. |
| `units.set_item_uses(unit: number, slot: number, uses: number)` | Sets the uses of an inventory slot that holds an item. Present only when the service is 1.2 or later. |
| `units.stats(unit: number): UnitStats?` | The unit's current stats as a new table, or `nil`. Present only when the service is 1.3 or later. |
| `units.give_item(unit, iid, uses?): number?` | Gives an item; returns its stored slot, `nil` when the inventory is full. 1.4 or later, as every function below. |
| `units.take_item(unit, slot)` | Removes the item of a stored slot; later items move up. |
| `units.equip(unit, slot): number?` | Equips a weapon, staff or accessory; returns its slot afterwards, `nil` when the unit cannot use it. |
| `units.skills(unit): { UnitSkill }?` | The skill list `{ slot, sid, kind, flags, capacity, visible }`, or `nil` for an empty slot. |
| `units.skill_capacity(unit): (number?, number?)` | Capacity and the part used, or `nil`. |
| `units.add_skill(unit, sid): (boolean, string?)` | Adds a skill; `false` and a reason when a limit refuses it. |
| `units.remove_skill(unit, sid): boolean` | Removes a skill; `false` when the unit does not have it. |
| `units.supports(unit): { UnitSupport }?` | Support partners `{ index, pid, points, level }`, or `nil` for an empty slot. |
| `units.set_support_points(unit, index, points)` | Writes the points (0 to 255) with one partner. |
| `units.move(unit, x, y): (boolean, string?)` | Moves a unit to a tile, as the event command UnitSetPos; `false` and a reason when refused. 1.5 or later, as the two below. |
| `units.spawn(pid, jid?, side, x, y, level?): (number?, string?)` | Creates a unit through the game's reinforcement path; returns its number, or `nil` and a reason. |
| `units.remove(unit)` | Takes a unit off the map, as the event command UnitEscape. |
| `units.on_side(callback: (change: SideChange) -> ())` | Runs after a unit changed lists: deployed, recruited, retreated, defeated, deleted. |

- A `Unit` has the numbers `side` (army ID, `-1` without one), `level`, `exp`, `hp`, `x`, `y`,
  `flags_hi`, `flags_lo` (the 64-bit unit flags, high word first) and `gain_hp`, `gain_str`,
  `gain_mag`, `gain_skl`, `gain_spd`, `gain_lck`, `gain_def`, `gain_res`; the strings `pid`
  and `jid` (IDs of the person and job, absent when they cannot be resolved); `index` (the
  unit number); and `items`, an array of `{ slot, iid, uses, flags }`. The inventory has 7
  slots, but `items` lists only the non-empty ones, in slot order, so an index of `items` is
  not a slot number: use the `slot` field. Signed fields (`gain_*`, and `hp`, `x`, `y`) read
  as negative numbers when negative (an earlier build returned them as large positive
  numbers). `hp` is the field at the game's unit offset 0x114; it is not documented here
  as current or maximum HP in the first builds; it is the current HP (a signed byte at unit +0x114). The
  level is at +0xFE. Maximum HP is not stored by the game, only computed: read it with `units.stats`.
- `units.set` accepts `hp` (a whole number 0 to 127), `exp` (0 to 99) and, since version 1.2,
  `gain_hp`, `gain_str`, `gain_mag`, `gain_skl`, `gain_spd`, `gain_lck`, `gain_def`,
  `gain_res` (-128 to 127), of an occupied slot. It writes one byte, as the port's test bot
  does. **No game function is
  called**, so anything the game derives from the value (a displayed HP bar, a death check,
  a level-up) is not refreshed or triggered by it. Every other field, an empty slot, a value
  that is not a whole number in range, or NaN raises "units.set: invalid name, path, type or
  size" and changes nothing. A unit number that is not a whole number at least 1 is an
  argument error.
- `units.set_item_uses(unit, slot, uses)`: `slot` is the stored slot 1 to 7 (the `slot` field of
  `items`, not an index into `items`), `uses` a whole number 0 to 255. An empty slot, a slot
  out of range or a bad value raises "units.set_item_uses: invalid name, path, type or
  size". The unit number rule is the one of `units.set`; a slot number that is not a whole
  number from 0 to 1000 is an argument error. As with `set`, no game function is called.
- `units.stats(unit)` returns a new table `{ hp_max, str, mag, skl, spd, lck, def, res, mov, con }`,
  or `nil` for an empty slot or a unit whose person or job is not a record of the tables. The
  values come from the game's own getters (the status-screen and battle functions, rH
  `unitEffectiveMaxHp` to `unitEffectiveMovement`): person and job bases, gains, job caps, laguz doubling,
  equipped and carried item bonuses, auras, biorhythm and the difficulty bonus. It is a pure read.
  Current HP stays `units.get(u).hp`. A unit number that is not a whole number at least 1 is an
  argument error. Evidence: 11 units in the prologue and tutorial maps, 110 of 110 values equal
  person base + job base + unit gains capped at the job cap, computed from `FE10Data.cms` with
  `tools/formats/fe10data.py`. None of those units had item, aura or biorhythm bonuses, so that
  part of the computation is not compared.
- **Items, skills and supports (1.4).** Evidence, offsets and the game functions used are in
  [SERVICES.md](SERVICES.md#items-skills-and-supports-fe10units-14).
  - **When.** `give_item`, `take_item`, `equip`, `add_skill` and `remove_skill` call game
    code, so they only act while the player phase waits on its free map cursor: no battle,
    command or map menu, move range, conversation or tutorial demonstration (the rule of the
    rewind). At any other time they raise "not available for this mod". Wait for that state
    in `host.on_update` (for instance after `game.on_turn`); never call them from a battle
    hook. Reads and `set_support_points` work at any time.
  - `give_item(unit, iid, uses?)` uses the game's own add path (the one of trades and the
    promotion items): the item gets its maximum uses, or `uses` (0 to 255), goes to the first
    free slot, and is equipped when it is a weapon the unit can use and nothing is equipped.
    It returns that slot, or `nil` when all 7 slots are full. An unknown IID, a unit whose
    person or job is not a record, or bad uses raise.
  - `take_item(unit, slot)` removes the item and moves the later ones up (`unitRemoveItemSlot`). An
    empty slot raises. When the removed item was the equipped weapon, nothing is equipped
    until the game or `equip` picks one.
  - `equip(unit, slot)` first asks the game whether the unit can use the item (rank, class and
    skill rules); if not it returns `nil` and changes nothing. A weapon or staff becomes the
    only equipped one and the game moves it to slot 1, so the result is 1; an accessory keeps
    its slot. An item that is neither raises.
  - `skills(unit)`: `kind` 0 for the person's own skills and 1 for the class's in the
    prologue (the status screen locks the class ones), 2 for added ones; `flags` 2 means it
    costs no capacity (Edward's Wrath); `visible` skills are the ones the status screen lists,
    at most six. `skill_capacity` is the game's own (class capacity, plus the laguz gauge
    bonus).
  - `add_skill(unit, sid)` adds the skill as a scroll or the base menu would (kind 2), unless
    the unit has it, has no free slot of 18, would show a seventh skill, or would exceed its
    capacity: then it returns `false` and the reason. The game's own learn conditions (class
    or race restrictions of the skill) are **not** applied. `remove_skill` removes any skill,
    class and person ones included. An unknown SID raises.
  - `supports(unit)`: one entry per partner of the person's RelianceData, in its order (every
    playable character of the prologue has the same 71 partners). `level` is the game's
    `unitSupportRankAt`: 0 up to 50 points, 1 (C) up to 100, 2 (B) up to 150, 3 (A) above.
    `set_support_points` writes one point byte and **calls no game function**: the support
    conversations the game has recorded (other unit fields) are not changed, so the status
    screen still lists no partner after Edward's points with Micaiah went to 120 (level B).
  - Nothing else is refreshed after a write: a move or attack range already shown, a menu
    already open. The game reads the inventory and skills again when it next needs them.
  - Checked in the prologue (2026-12-17, Rev 0, `tools/port/script_checks/b1/check.sh`, modes
    0 and 1): a Bronze Sword given with 7 uses and equipped moved to slot 1, Edward's next
    forecast attack was 11 (Str 7 + might 3 + triangle 1) instead of 14 with his Iron Sword,
    and his status screen showed it equipped at 7/50 and Atk 10; a Steel Sword (rank C) was
    refused by `equip` with nothing changed; the removed Vulnerary was gone from the status
    screen; Miracle appeared on the skills page with capacity 10/15; a Battle Save read by
    `tools/formats/savegame.py` held the same items, skills and support points (120) as the
    script, and so did the resumed session.

- **Move, spawn and remove (1.5).** Evidence and the game functions used are in
  [SERVICES.md](SERVICES.md#move-spawn-and-remove-fe10units-15).
  - **When.** The same rule as the 1.4 writes: only at the free map cursor of the player
    phase, else they raise "not available for this mod"; a battle map must be loaded. Each call
    ends with the refresh the game does after its own placements: the unit, fog and danger
    layers are rebuilt from every unit, the map objects of all units are placed again and the
    fog texture is redrawn. A move range already shown is not.
  - **Tiles.** `move` and `spawn` take a tile of the **playable area**: the map minus a border
    on each side (the map file's header byte 0x11; 10 tiles on the prologue's 32x30 map, so x
    10..21 and y 10..19). Units outside it are skipped by the enemy AI and the cursor cannot
    reach them, so a tile outside is refused with "outside the playable area". They also refuse
    a tile another unit stands on ("tile occupied", hidden units included), the unit's own tile
    ("already on the tile") and a tile its class cannot enter ("the unit cannot enter the
    tile", the game's movement cost table). A coordinate that is not a whole number 0..63 is an
    argument error.
  - `move(unit, x, y)` sets the position at once (no walk animation, no movement used up, the
    unit's acted state unchanged). Only units of sides 0..3 on the map; a unit that rescues or
    is rescued raises.
  - `spawn(pid, jid, side, x, y, level)`: side 0 player, 1 enemy, 2 ally, 3 other. `jid` `nil`
    gives the person's own class; `level` `nil` or 0 the person's own level, else 1..40 (the
    game caps it at 20 without the laguz skill). The unit has no items (give them with
    `give_item`), the person's affinity, the class and person skills, full HP, and an AI: sides 1
    and 3 attack what they can reach and approach the nearest unit (`SEQ_ALLUNITATTACK100`,
    `SEQ_NEARESTUNITMOVE`, `SEQ_NORMALHEAL`, `MTYPE_NORMAL`, `SEQ_NOMOVE`), sides 0 and 2 none
    (`SEQ_NOATTACK`, `SEQ_NOMOVE`, ...). It takes the first unit of the game's free pool; `nil`
    and a reason when the tile is refused, when no free unit is left or an AI name is not
    loaded, or for side 0 when the person already has a unit (the game's loader would move
    that unit instead). Unknown PID or JID raise. The constructor draws from the game's random
    numbers (biorhythm and similar), so a spawn changes later rolls.
  - `remove(unit)` does what the event command UnitEscape does: a player unit leaves the map
    for the escaped list and stays in the army (it is back at the next chapter's preparations);
    any other unit is deleted and its slot returns to the free pool, so a later spawn may reuse
    the number. A unit it was carrying is dropped on its tile first. Only units of sides 0..3.
  - Checked in the prologue (2026-12-18, Rev 0, `tools/port/script_checks/b2/check.sh`, modes 0
    and 1): Edward moved two tiles north was on `map.unit` and `units.at` there and his old
    tile was empty; a spawned bandit (PID_GOON, JID_BANDIT, side 1) given a Bronze Axe rendered
    at its tile with Lv 1, HP 25/25 and its move range on hover (screenshot), walked to Micaiah
    and struck her in the enemy phase; the removed bandit never appeared again; rewinding to the
    snapshot after the writes gave the same state back, rewinding to the one before them gave
    Edward his tile, the removed bandit back and no spawned one; the Battle Save read by
    `tools/formats/savegame.py` and the resumed session held every unit where the script left
    it (person, class, side, tile, HP) and no removed one.

- **`on_side`** tells which list a unit left and which it entered: `{ unit, pid, from, to, dead }`.
  0 is the player, 1 the enemy, 2 the ally, 3 the other army; 4 is the free pool (a new unit comes
  from it, a deleted one goes to it); 5 and up are the lists of units in the army but not on the
  map. `dead` is true when the unit was defeated. The handler runs at the next update, where every
  service may be used; several moves of one unit between two updates are one call with the first
  `from` and the last `to`. So a recruit is `to == 0` with `from` 1 to 3, a character created in the
  player's army `from == 4`, one who comes back from the bench `from` 5 or more. The prologue
  creates some characters more than once (its tutorial maps). Resuming a Battle Save does not
  report the units it holds as new. Checked on Windows, Rev 1 (`script_checks/g` and `examples`):
  a removed unit (to 4), two defeats, the characters of the prologue. Not run: a recruitment by
  conversation.

```luau
local units = require("fe10.units")
local host = require("fe10.host")
local game = require("fe10.game")
local done = false
host.on_update(function()
	if done or game.state().phase ~= 0 then return end
	-- a bandit at 14,12 with an axe, or nothing yet (not the free cursor: try next update)
	local ok, n, why = pcall(units.spawn, "PID_GOON", "JID_BANDIT", 1, 14, 12)
	if not ok then return end
	done = true
	if n then units.give_item(n, "IID_BRONZEAXE") else print("no spawn: " .. tostring(why)) end
end)
```

```luau
local units = require("fe10.units")
local host = require("fe10.host")
local done = false
host.on_update(function()
	if done then return end
	local e = units.at(12, 13)        -- whoever stands there
	if not e then return end
	local ok, slot = pcall(units.give_item, e, "IID_BRONZESWORD", 10)
	if not ok then return end         -- not the free cursor yet: try again next update
	done = true
	if slot then units.equip(e, slot) end
	local added, why = units.add_skill(e, "SID_MIRACLE")
	if not added then print("no Miracle: " .. tostring(why)) end
end)
```

### fe10.events

| Function | Behaviour |
|---|---|
| `events.on_talk(callback: (text: string) -> ())` | Called when a conversation starts or continues with a new text. |
| `events.on_event(callback: (ev: EventInfo) -> ())` | Called when an event script function starts or ends. |
| `events.on_trigger(callback: (ev: EventDef) -> boolean?)` | Called when an event's trigger matched, before it runs; `true` skips it (not a mandatory event). |
| `events.get(script: string, index: number) -> EventDef?` | One function of a loaded script: kind, parameters, `mandatory`. |
| `events.set_param(script: string, index: number, name: string, value: number)` | Changes one plain-value trigger parameter. |
| `events.on_chapter_start(callback: (c: ChapterInfo) -> ())` | Called after a chapter's event script is loaded. |
| `events.on_chapter_end(callback: (c: ChapterInfo) -> ())` | Called before the chapter's event script and messages are unloaded. |
| `events.register_builtin(name: string, signature: string, handler: (...any) -> any)` | Adds a function `.cmb` event scripts can call by name (lot E2). |

`text` is the resolved message body as the game's raw bytes (Shift-JIS, game control codes
included), not a message ID, cut at 4096 bytes. It is a read-only observation: the
callback cannot change the text. The callback runs inside the game's talk hook, on the game
thread, with 250 ms; a callback that raises stops its mod, and a slow one stalls the
conversation. At most 64 per mod. Evidence (same run): 3 texts arrived (1671, 142 and 94
bytes), all after the map was up.

**`on_event`.** The callback receives `{ kind, index, script, ended, result }`: `kind` is the
trigger kind (docs/formats/maps_events.md 4.2), `index` the function index in its script,
`script` the owning `.cmb` file name (`""` if unreadable), `ended` false at the start and true at
the end, and `result` (only when `ended`) the return value. It fires when a `.cmb` function with a
trigger kind other than 0 starts at the top level of a VM (`scriptVmPushFrame`) and when a top-level
function returns (`scriptVmRun`). Events that wait (dialogue) end later. Plain functions (kind
0) are not reported. Events run by other entry points (kind 0x0E and others, run directly by
`conversationNodeRun` and `kind5NodeCriteriaRun`) may not be reported; none were seen in the tutorial maps.
A callback cannot change an event (skipping is `on_trigger`). The budget, error rule and limit of 64
are those of `on_talk`. Evidence: in the prologue map, `C0101.cmb` gave turn events (kind 3) at
turn start and enemy phase, after_action (7) after Wait, unit_action (15) and battle_talk (9) that
ended 630 frames later after its dialogue; 8 begins and 8 ends, all paired.

**`on_trigger`, skipping an event.** The game's event runner (`eventCallerStep`) walks every
loaded function of one trigger kind and runs those whose condition holds; the callback is
called for each of them, just before it would run, with `{ kind, index, script, mandatory,
params }`. Returning `true` skips the function: the game treats it as a trigger that did not
match, so nothing of its body happens (no dialogue, no flag set) and `on_event` does not see it.
It covers the kinds that runner scans: 1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 15, 17, 18. Location
events (5), base conversations (14) and the others run elsewhere and never reach the callback.
Events of a script the game has suspended (magic `cmbS`) are not reported, since the game does
not run them.

- **Mandatory events are never skipped.** `mandatory` is true for the kinds 1 and 2 (flag
  events: `gf_complete` ends the chapter), 7 (after_action: win and loss checks), 10 and 11
  (retreat, defeat: game over, death quotes), 17 and 18 (unknown), and for any event whose code,
  following jumps and calls to functions of the same script, names a `gf_` flag
  (`gf_complete`, `gf_gameover`: turn-limit wins, debug wins). A `true` for one is ignored and
  logged once as a warning. Skippable: 3, 4, 6 (turn, area, turn_end), 8, 9 (talk,
  battle_talk), 15 (unit_action), without a `gf_` flag. Over the 50 scripts of the disc, 56 of
  the 660 turn, turn_end and area events name a `gf_` flag. Calls by name (`callname`, for example to
  `startup.cmb` helpers) are not followed, and skipping a turn event can still change the rules
  (`BMSetLoseTerm` in 3 events, reinforcements).
- **Events that fire again.** The game keeps no "done" mark: a function fires every time its
  trigger matches. Talks and battle talks (8, 9), area events (4) and location events carry a
  flag parameter that the body sets; skipped, that flag stays clear, so the event fires again at
  the next matching action. For example C0101 #19 (Micaiah fights a goon) fired at turn 1 and
  again at turn 2 when skipped, once when not. unit_action (15) fires after every action and its
  bodies test their own flag. Turn events fire at each matching phase start: one with
  `turn_min == turn_max` does not come back after its turn, one with a range or 0 (any turn)
  fires again next turn.
- The callback runs inside the game's event scan on the game thread, with 250 ms; every mod's
  callbacks are called, and the event is skipped when one of them returned `true`. A callback
  that raises stops its mod and does not skip. At most 64 per mod.

**`get` and `set_param`, trigger parameters.** `events.get("C0101", 19)` (with or without
`.cmb`) reads function 19 of the loaded script, or `nil` when the script is not loaded or has
fewer functions. `params` holds the plain-value parameters only (the others are offsets into the
script's string table and are not exposed):

| Kinds | Names and ranges |
|---|---|
| 3 turn, 6 turn_end | `turn_min`, `turn_max` 0..9999 (0 = any turn), `phase` -1..3 (-1 = any; 0 player, 1 enemy, 2 allied, 3 other) |
| 4 area | `x0`, `y0` 0..63, `x1`, `y1` -63..63 (0 or less: counted from the far edge), `army` -1..3 |
| 5 location | `x`, `y` 0..63, `command` 0..255 |
| 8 talk, 9 battle_talk | `both_ways` 0..1 (1: either unit may start it) |

`set_param` writes one of them, an integer in its range, into the loaded script; it raises for
anything else (unknown script, function or name, value out of range or not an integer). The game
reads the parameter at its next scan of that kind (a turn event at the next phase start).
Nothing else is refreshed. The write lives in the loaded script only: the next chapter, a resumed
Battle Save and a reload of the script read the disc value again, so set it again in
`on_chapter_start`. Rewind snapshots were not tested with a changed parameter.

**`on_chapter_start` / `on_chapter_end`.** `on_chapter_start` runs when the game's chapter
loader (`chapterScriptAndMessageLoad`) has loaded the chapter's event script and before it loads the messages or
runs any event; the table is `{ chapter, script }` (`script` like `"C0101"`, so `events.get` and
`set_param` work on it at once). `on_chapter_end` runs when the chapter's script and messages are
about to be unloaded (`displayCloseReleaseResources`), with `{ chapter, script, cleared }`: the values of the last
start, and `cleared` when the `gf_complete` flag was set. At that point `game.state().chapter`
is already the next chapter. The tutorial maps of the prologue load their scripts another way and
are not chapter transitions. Not seen yet: a return to the title screen or a game over, which may
also unload the scripts (then `cleared` is false), and a resumed save.

```lua
local events = require("fe10.events")
events.on_chapter_start(function(c)
    if c.script == "C0101" then
        events.set_param("C0101", 28, "phase", 0) -- the turn 2 tutorial in the player phase
    end
end)
events.on_trigger(function(ev)
    if ev.script == "C0101.cmb" and ev.kind == 9 then return true end -- no battle talks
    return nil
end)
```

Evidence (2026-12-18, Rev 0, macOS, `tools/port/script_checks/e1/check.sh`, prologue to Part 1
chapter 1): `events.get` equals `cmb.py` for the 30 functions of C0101 (kind, parameters, and
`mandatory` by a Python version of the rule), 8 of 8 invalid `set_param` calls raised. Without
changes, battle talk #19 ran once (316 frames) and `on_talk` received the bytes of
`MS_0101_BT_Z_MICAIAH` as `mess.py` reads them from `e_c0101.m`; turn event #28 ran at turn 2,
enemy phase. With #19 skipped, it triggered twice, never began, and that text never arrived;
skips asked for #18 and #25 were refused with a warning and both ran; #28 with `phase = 0` ran at
turn 2, player phase. In both runs the chapter ended through its own #25 after the bot set
`gf_complete` at turn 3 (see the limits in SERVICES.md), and the hooks fired once each in the
order start C0101, end C0101 (`cleared`), start C0102.

#### `.cmb` host builtins: `register_builtin` (lot E2)

`events.register_builtin(name, signature, handler)` adds a builtin to the game's table of event
script natives. A `.cmb` function then calls it with `callname`, exactly like a game native
(`UnitGetHP`), and gets the handler's result on its stack.

- `name` is `Mod_` followed by 1 to 43 letters, digits or `_` (no game native or disc script
  function starts with `Mod_`). The game compares names by hash only: a name the game already
  knows, or one that another mod registered, is refused.
- `signature` has one character per argument, at most 8: `i` an integer, `s` a string (the
  script pushes its address; the handler gets the text, or `nil` when it is not readable). The
  game pops exactly that many values, so a script must pass that many.
- The handler's result: a number (rounded, clamped to the int32 range) or a boolean (1/0); `nil`
  or anything else gives 0. It runs inside the event script, on the game thread, with 250 ms; one
  that raises stops its mod, and the call gives 0. Every later call of a stopped mod's builtin
  gives 0 and logs one warning. A call of a name nobody registered gives 0 (the game's own rule).
- Register in the main chunk: those builtins go into the table when the game creates it at boot.
  Later registration also works. At most 64 per session, over all mods; they cannot be removed.
- `register_builtin` raises for a bad name or signature, a taken name, a full table, or a call
  from another thread. A handler should not assume more than "an event script is running" (a
  dialogue or a map load may be in progress) and calls no game function by itself.

```lua
local events = require("fe10.events")
-- In a .cmb: v = Mod_Bonus(UnitGetByPID("PID_MICAIAH"), "gold")
events.register_builtin("Mod_Bonus", "is", function(unit: number, kind: string?): number
    if kind == "gold" then return 500 end
    return 0
end)
```

`tools/formats/cmb.py` can build such a call: `Patch` appends strings and functions to a disc
script without moving its bytes, and `Code.callname(name, argc)` emits the call
(`tools/port/script_checks/e2/build_cmb.py` is a complete example). A new function named like an
existing one of the same script replaces it for calls by name (the game takes the last match) and
can still call the original by index. Strings a `callname` names must sit below offset 0x8000 of
the string table (the operand is sign-extended), so patch scripts smaller than about 32 KiB. The
editor's compiler (`port/editor/compile.cpp`) already emits `callname` for any name; its plans
have no input for a mod builtin yet.

Evidence (2026-12-18, Rev 0, macOS, `tools/port/script_checks/e2/check.sh`): a patched C0101
`Startup` called `Mod_Add(20, 22)`, `Mod_Sum3(-5, 100000, 7)`, `Mod_Str("hello, E2", 3)` and
`Mod_Neg(123456)`; the handlers received the values cmb.py decodes from the built file and their
results (42, 100002, 27, -123456) came back through the VM as the next call's argument;
`Mod_Missing(1, 2)` gave 0 in both modes, and so did every unregistered name in mode 0; a raising
`Mod_Fail` stopped the mod, gave 0, and the prologue went on. Details and limits in
[SERVICES.md](SERVICES.md#fe10events-cmb-host-builtins-lot-e2).

#### Messages, base, preparations and shops (lot E3)

**Messages.** `events.message(id)` returns the current text of a loaded message (raw bytes,
Shift-JIS) as the game finds it, or `nil` when no loaded `Mess/*.m` file has that label
(`e_common.m` stays loaded; a chapter's `e_cXXXX.m` is loaded between `on_chapter_start` and
`on_chapter_end`). Labels of other files (record IDs, shop lists) answer `nil`. A text that
starts with `@` refers to another message; it is returned as is.

There are two ways to change a text:

- `events.set_message(id, text)` changes a loaded message at once: the game shows the new text
  the next time it looks the message up (a menu built later, the next conversation). It returns
  `false` when the message is not loaded. The text is at most 4095 bytes without NUL; a session
  keeps at most 256 distinct texts (64 KiB), reused when set again. The change lasts until the
  game loads the file again: the next chapter for a chapter file, never for `e_common.m` in a
  session. A screen already drawn keeps its old text.
- `events.patch_messages(path, changes)` adds a VFS buffer of a message file (`"Mess/e_c0102.m"`)
  in which the messages of `changes` (ID -> text) are replaced. The game reads it the next time
  it loads the file, so call it before: in `main.luau` for any file, or in `on_chapter_start`
  of that chapter for its own file (the chapter loader reads the messages after that hook). It
  returns the number of changed messages and raises for a path outside `Mess/*.m`, an ID the
  file lacks, or a text over 4095 bytes. It starts from the file as the VFS serves it then, so
  a second call, or another mod's buffer of that file added before, keeps the earlier changes;
  a buffer added later by another mod replaces it.

**`on_base`, `on_preparations`, `on_shop`.** Each callback gets `{ open, chapter }`;
`on_shop` adds `kind` (`"weapon"` for the Armory, `"item"` for the Shop) and `label` (the stock
list, such as `"WSHOP_ITEMS_C0105"`). The base opens when its process starts, before it loads
its files, and closes when the player leaves it (before the preparations). The preparations
open at their first file preload and close when the map starts. A shop opens before it reads
its stock list and closes when the player leaves it. The forge, the second-hand shop and the
shops reached from the preparations (`Items` > shop in some chapters) are not reported.

**`shop_stock` and `set_shop_stock`.** `events.shop_stock(kind, chapter?)` returns the stock
list of the base shop of a chapter (`"C0105"`, default the current chapter) as
`{ { item, limited, flag } }`, or `nil` when the shop file is not loaded (outside the base, and
in the base until it has loaded the file; inside `on_shop` it is). `limited` marks a one-time
entry, gone from the shop once bought; `flag` (0..63) is the GameData bit that records it.
`events.set_shop_stock(kind, entries, chapter?)` replaces the list: at most 64 entries, each an
item ID or a table `{ item, limited, flag }`. The shop reads its list when it opens, so the
change shows the next time it opens; inside `on_shop` with `open = true` it shows at once. It
returns `false` when the list is not loaded and raises for an unknown item, too many entries or
a flag out of range. The change is lost when the base unloads the shop file; set it again in
`on_shop`.

```lua
local events = require("fe10.events")
events.on_chapter_start(function(c)
    if c.script == "C0102" then
        events.patch_messages("Mess/e_c0102.m", { MS_0102_OP_02 = "..." })
    end
end)
events.on_base(function(b)
    if b.open then events.set_message("MMM_BSUPPORT", "Bonds") end
end)
events.on_shop(function(s)
    if s.open and s.kind == "weapon" then
        local list = events.shop_stock("weapon") or {}
        table.insert(list, 1, { item = "IID_SILVERSWORD" })
        events.set_shop_stock("weapon", list)
    end
end)
```

Evidence (2026-12-18, Rev 0, macOS, `tools/port/script_checks/e3/check.sh`, New Game to the
first base before Part 1 chapter 4): both shop lists of C0105 equal `fe10data.py`'s reading of
`Shop/shopitem_n.bin` (12 weapons; 2 items and 5 one-time items with flags 0 to 4);
`message("MMM_BSUPPORT")` and the talk `MS_0102_OP_02` equal `mess.py`. With changes, the base
menu the game built listed `Bonds` (the bot logs the entries of the menus it sees, and the
screenshot shows it), the Armory listed Silver Sword above Bronze and Iron Sword, and the
patched `MS_0102_OP_02` reached `on_talk` instead of the disc text. Hooks fired once each in
the order base open, weapon shop open and close, item shop open and close, base close,
preparations open and close.

### fe10.map

| Function | Behaviour |
|---|---|
| `map.size(): { w: number, h: number }` | The size of the battle map, `0` by `0` when no map is loaded. |
| `map.terrain(x: number, y: number): number?` | The terrain ID of a tile, or `nil` outside the map. |
| `map.unit(x: number, y: number): number?` | The unit number on a tile, or `nil`. |
| `map.set_terrain(x, y, id: number?)` | Overrides the terrain ID of a tile (0 to 198), or removes the override (`nil`). 1.1. |
| `map.range(unit): buffer?` | The game's move and attack range of a unit, `w * h` bytes. 1.1. |
| `map.danger(side: number?): buffer?` | The ranges of every unit of army `side` (default 1) on the map, ORed. 1.1. |
| `map.fog(): number?` | The fog-of-war mode, `nil` without a map. 1.1. |
| `map.visible(x, y): boolean?` | Whether fog of war leaves the tile visible; `nil` outside the map. 1.1. |
| `map.set_fog(mode: number)` | Sets the fog-of-war mode 0 to 3 with the game's `SetSight`. 1.1. |
| `map.objects(): { MapObject }` | The map object list: `{ x, y, type, ext, data }`. 1.1. |
| `map.door(x, y)` / `map.chest(x, y)` | `"open"`, `"closed"`, or `nil` without such an object on the tile. 1.1. |
| `map.set_door(x, y, open: boolean)` / `map.set_chest(x, y, open: boolean)` | Opens or closes it. 1.1. |
| `map.dispos(group: string): { DisposUnit }?` | The units of a loaded placement group, or `nil`. 1.1. |
| `map.on_deploy(callback: (unit: DeployUnit) -> DeployChange?)` | Every unit a map places, before it exists; the returned table changes it. |

Tiles are `x` from 0 to `w - 1` and `y` from 0 to `h - 1`. A coordinate that is not a whole
number gives `nil` from the read functions and an argument error from the writes. Terrain IDs
are the game's own (`TerrainData`, `tools/formats/fe10data.py --table terrain`). The functions
marked 1.1 exist only when the service is 1.1 or later (`FE10_SERVICE_HAS`). All of them run on
the game thread, from `on_update` or a watcher, on a loaded battle map; call them in the player
phase, not from the battle hooks (`on_forecast`, `on_damage`, `on_exp`), which run inside the
battle code. A refused write raises "map.<name>: invalid name, path, type or size" (bad
argument, tile outside the map), "not available" (no map), "not found" (no door or chest object
on the tile) or "I/O error" (the object list is full, the game's command failed).

- **`set_terrain`** adds or changes an entry of type 0x11 in the game's map object list and
  rebuilds the tactical grid, exactly as the event command `SetTerrData` does (rK
  `scriptSetTerrData`, with the ID instead of a terrain name): the rebuild (`sceneryRefreshTerrainAfterChange`) lays the
  map's panels, the closed roofs and then every type 0x11 entry on the terrain layer, and
  recomputes the layers derived from it (stop and wall flags). Scope: the tactical layer only;
  the 3D map and its textures do not change. Whether the terrain window then shows the new
  ID's name was not checked (the game also has a separate name override, type 0x10,
  `SetTerrName`). Because the entry lives in the object
  list, it survives later rebuilds (an opened door, a script's own `SetTerrData`), it is written
  to a Battle Save and the chapter's save, and the rewind restores the list. It is refused when
  the list already holds 112 entries (the game's list has 128 and no bound check). IDs above
  198 are refused: the map's cost table has 199 entries.
- **`range`** calls the game's own range display for the unit (`unitMoveRangeComputeWithExtras`: move costs by
  the flood fill `mapMoveRangeFloodFill` with the unit's terrain costs and team blocks, then the attack
  tiles of each usable weapon `mapRangeMarkFromStoppableSquares`), reads layer 6 (move) and layer 9 (attack), and
  puts back every map byte those functions write (layers 6 to 9, the current-layer pointer,
  the cost table and the flood-fill queues), so a range shown on screen is not disturbed. Bit
  0 (1) of a byte is a tile the unit can move to, bit 1 (2) a tile it can attack. Read a tile
  with `buffer.readu8(r, x + y * w)`. A unit that does not stand on the map's unit layer (not
  deployed, dead, or hidden by fog) or whose person or job is not a table record gives `nil`.
- **`danger(side)`** ORs the ranges of every unit of that army (0 to 3) standing on the map, so
  with fog of war it covers only the enemies the player can see.
- **Fog.** `fog()` is the byte the game sets from the map header (flags `& 0xC0000`,
  `sceneryPickSightAndWeather`): 0 none, 1 and 2 fog of war, 3 no fog but the outside of the play area
  darkened (the prologue). `visible` reads layer 2 (`Map + 0x200D`), which `mapUnitsAndFogRefresh` fills
  with 1 within each player-side unit's sight in modes 1 and 2 and with 0xFF everywhere
  otherwise; an enemy on a hidden tile gets unit flag 0x40 (`flags_lo`). `set_fog` calls
  `SetSight` (`scriptSetSight`): it sets the mode, rebuilds the unit and visibility layers and
  redraws the fog texture.
- **Doors and chests.** A door is a model object that the game's door commands find on the tile
  (`sceneryFindEntryByFlags`, group flags 0x1000 without 0x10); it is open when the object list holds type
  0x21 on that tile. `set_door` calls `InstantDoorOpen` / `InstantDoorClose` (`scriptInstantDoorOpen` /
  `scriptInstantDoorClose`), which move the leaf without animation and rebuild the terrain. A chest is an
  object that `TBoxOpen` accepts (flags 0x200 without 0x410: animated props such as some
  houses match too, so `chest` is not a list of real chests); it is opened when type 0x23 is
  on the tile. `set_chest(x, y, true)` calls `TBoxOpen` (`scriptTBoxOpen`: lid animation and the
  mark, **no item is given**); `false` removes the mark and puts the lid back as the rewind
  does, since the game has no command for it. Use the tile the chapter's own events use.
- **`dispos(group)`** looks the group label up in the game's name registry (`residentDataFindByName`, the
  lookup `DisposRank` and the loader use) and reads its records at the offsets of
  `tools/formats/dispos.py`: `{ serial, flags, pid, jid, x, y, x_end, y_end, level, army,
  items }`. A chapter's `dispos_n/h/c.bin` stay loaded, with every label, while its map runs
  (14 groups in the prologue). An unknown or malformed name gives `nil`. Deployment writes are
  not available.
- **Turn and phase.** There is no map hook: `game.on_phase` already runs before the AI acts
  (in the prologue, every enemy was still on its tile when `on_phase(1)` ran), so a script
  can read `danger` or change the map there. Hooks inside the AI would duplicate it.
- The first three functions only read. No visual is changed by `set_terrain`; the others
  change what the game draws through its own commands.

- **`on_deploy`** sees every deployment record the game reads from a `dispos` file (chapter start,
  reinforcements, characters an event places), before the unit is made: `{ serial, flags, pid, jid,
  army, level, x, y, x_end, y_end, gauge, items, skills, stat_mod }`. A returned table replaces
  the fields it names, all of them except `serial` and `flags`; `items` and `skills` are whole
  lists. One bad field (an unknown ID, a level above 40, more than 7 items or 5 skills...) and the
  whole change is ignored, with one warning per field. Handlers run in load order, each seeing the
  changes of the ones before it.
  The game reads one record several times (planning, the units, the models), each time from the
  file. So the handler must give the same answer for the same record: compute it from the record
  (its `serial`), never from a counter or a new random draw. The level and `stat_mod` go through
  the game's own computation (growths, class), so the unit's stats are not a plain sum.

```lua
local map = require("fe10.map")
-- Every bandit: two levels more and a Vulnerary to drop.
map.on_deploy(function(u)
	if u.army ~= 1 or u.jid ~= "JID_BANDIT" or #u.items >= 7 then return nil end
	local items = table.clone(u.items)
	table.insert(items, "IID_VULNERARY/D")
	return { level = math.min(20, u.level + 2), items = items }
end)
```

```lua
local map = require("fe10.map")
local units = require("fe10.units")
local game = require("fe10.game")

-- At each enemy phase, log how many tiles the visible enemies threaten.
game.on_phase(function(phase)
	if phase ~= 1 then return end
	local d = map.danger(1)
	if not d then return end
	local n = 0
	for i = 0, buffer.len(d) - 1 do
		if bit32.band(buffer.readu8(d, i), 2) ~= 0 then n += 1 end
	end
	print("tiles in the danger zone: " .. n)
end)

-- Make one tile impassable for every movement type (TerrainData 131, barrels).
map.set_terrain(11, 11, 131)
```

**Evidence (2026-12-17, macOS ARM64, Rev 0, prologue map `bmap0101` reached by scripted input,
`tools/port/script_checks/c/check.sh`, 14 checks in mode 0 and 26 in mode 1, none failed).**
- Terrain: the 960 tiles equalled `tools/formats/mapdata.py` (the roof layer, terrain names
  resolved as `databaseTerrainIdFind` does); the main layer alone differs on 28 house tiles that closed
  roofs overlay. Mode 1: `set_terrain(11, 11, 131)` turned the tile from 21 to 131 with a type
  0x11 entry, every other tile unchanged; Edward's range went from 10 to 9 move tiles, the
  game's blue range on screen had a hole on that tile, and the cursor put there with OK did not
  move him (he moved there in mode 0). Removing the override gave 21 back. With ID 167 (the
  "no entry" terrain of the tutorial borders) the map cursor itself cannot enter the tile.
- Range and danger zone: Edward's 10 move tiles matched the blue tiles on screen (read twice,
  the same); of his 4 attack-only tiles the screen marks the free one red (under an enemy) and
  leaves the 3 barrel and crate tiles unmarked; `danger(1)` equalled the OR of the 4 enemies' ranges. At the
  end of the enemy phase, each enemy stood on a move tile of the range read at `on_phase(1)`,
  and the one player unit hit stood in `danger(1)` read then.
- Fog: mode 3 read, as `mapdata.py` gives for `bmap0101`; 960 of 960 tiles visible. Mode 1,
  turn 2: `set_fog(1)` left 32 visible tiles, exactly the union of radius-3 diamonds around the
  2 player units; the 3 enemies on hidden tiles had flag 0x40 and the visible one did not; the
  screenshot showed the darkened map with the hidden enemies gone. `set_fog(3)` gave 960
  visible tiles and no flagged enemy.
- `dispos`: 14 groups loaded, 41 units equal to `dispos.py` in every field read; unknown and
  malformed names gave `nil`.
- Doors and chests: no door object on this map, as `mapdata.py` gives (no mapdesc with flags
  0x1000 and not 0x10); `set_door` and `set_chest` were refused on a tile without one. The
  object list held 3 entries of type 0x12.
- Not run: `set_terrain` across a rewind or a Battle Save.

**Evidence (2026-12-19, Windows x64, Rev 1).** `c/check.sh` on the prologue: 14 and 26 checks, none
failed. `h/check.sh` on 1-4 (`bmap0105`, from a base save): the 2 doors and 5 chests are those
of the map file and read `"closed"`; opening a door let a unit's range through it and closing it
blocked the range again; a chest opened and closed; `set_fog(1)` hid 497 tiles and `set_fog` back
showed them. `g` on the prologue: the records `on_deploy` shows equal `map.dispos`; bandits given
level 5, +6 HP, two skills and an item were made that way, at full HP.

### fe10.rng

| Function | Behaviour |
|---|---|
| `rng.state(): { a: number, b: number, c: number }` | The three 16-bit words of the game's random number generator. Reading does not change them. |
| `rng.seed(seed: number \| string)` | Sets this mod's stream. A whole number from 0 to 2^53 - 1 is the state itself; a string is hashed (FNV-1a 64) into it. Anything else raises. |
| `rng.random(m?: number, n?: number): number` | A draw on this mod's stream, like `math.random`: no argument gives [0, 1) with 53 random bits, `random(n)` a whole number 1..n, `random(m, n)` m..n (whole numbers, m <= n, n - m < 2^53; no bias). Never touches the game's words. |
| `rng.advance(n?: number): number` | One draw on the **game's** stream, by the game's own `scriptGetRnd(n)`: n whole, 1 to 32767, default 100; returns 0..n-1. See the warning below. |
| `rng.on_draw(callback: (draw: RngDraw) -> ())` | Observes the game's draws. Observe only. |

`seed`, `random`, `advance` and `on_draw` exist since `fe10.rng` 1.1.

**The game's stream** (evidence: rD `fn_80089AA8.cpp`). `lbl_804CB5D0` holds the three words
`a b c`. One step computes `t = (b << 11) + (a >> 5)`, `c = (c << 1) | (b >> 15)`, `t ^= c`,
then shifts `c = b, b = a, a = t` and returns `t`. Five functions draw: `randomPercentRoll()` 0..99,
`scriptGetRnd(n)` 0..n-1, `randomRangeBelow(lo, hi)` lo..hi-1, `randPercentCheck(rate)` one roll `< rate`,
`randTwoRollCheck(rate)` two rolls averaged `< rate`. The battle's hit roll is
`randTwoRollCheck(hit_rate)` and its crit roll `randPercentCheck(crit_rate)` (rB `battleFinalHitCritCompute`); the enemy
AI draws with `scriptGetRnd(100)` (rM `aiCmdAllUnitAtk` and neighbours). The game seeds it at boot
from the clock (`randomSeedFromTick(OSGetTick())`, rA `fn_800227D4`).

**The mod stream.** Each mod has its own stream (SplitMix64, 64-bit state); the game's words
never move when a mod draws on it.

- **Reproducible only when seeded.** A stream that was never seeded (or was reset) seeds itself
  from host entropy at its first draw, so it differs between sessions. Call `rng.seed` for the
  same draws on every run and every machine.
- **It follows the save slots.** The state is the 8-byte value `fe10.rng` of the mod's
  `fe10.save` data, read and written at every draw (in memory; the game's save writes the
  files). A save or Battle Save keeps it, a load brings back the slot's stream, a new
  playthrough clears it. It is one of the 64 names; `save.clear()` or `save.remove("fe10.rng")`
  resets the stream, and a value of another length written there is replaced at the next draw.
  A stopped mod, or one whose ID cannot be a file name, gets "not available" from `seed` and
  `random`; a full save data gets an error.
- **Rewind restores it, always.** Unlike other `fe10.save` values, the stream is part of the
  rewind snapshots, and going back puts each mod's stream back as it was in that snapshot
  (removed if the mod had none yet), whatever `[rewind] rng` says. A mod's own logic stays
  reproducible across rewinds; that setting only decides the game's three words.

**`advance` breaks the comparison with Dolphin.** It moves the game's own stream, so everything
the game draws afterwards differs from a session without the mod: from that call on, the
session can no longer be compared with Dolphin (`oracle.py`, `ppcdiff`, `rngcmp.py`). The first
call of each mod in a session logs a warning saying so. It runs at once, on the game thread; at
any moment it is memory-safe, but inside `on_damage` it shifts the rest of that battle's rolls.
It raises inside an `on_draw` handler. Use `random` unless the mod wants console-like behaviour.

**`on_draw`.** The callback receives `{ kind, n?, lo?, hi?, rate?, raw, raw2?, roll?, result, index }`
after one of the five draw functions computed its result, before the game uses it:

- `kind`: `"percent"`, `"below"` (`n`), `"between"` (`lo`, `hi`), `"chance"` or `"chance2"` (`rate`);
  `raw` the 16-bit word drawn (`raw2` the second one of `chance2`; both 0 under the bot's
  `rnglow`); `roll` the 0..99 value compared with `rate`; `result` the function's return (a
  boolean for the chance kinds). An `on_forecast` user finds the hit roll as the next `chance2`
  whose `rate` is the forecast `hit_rate`, and the crit roll as the `chance` after a hit.
- Not reported: draws made on another thread, which includes **the enemy AI's draws**, and draws
  caused by script code (any mod's handler or update running, `advance` included). `index`
  counts the game's draws on every thread since the first `on_draw` handler was registered, so
  a jump of `index` shows how many draws were not shown.
- Nothing can be changed. Handlers run in mod start order and registration order, inside the
  game's code, with the 250 ms budget each; a handler that raises stops its mod. At most 64 per mod.

```luau
local rng = require("fe10.rng")
local save = require("fe10.save")
local battle = require("fe10.battle")
if not save.get("fe10.rng") then rng.seed("my-mod-v1") end   -- reproducible from a new game
local bonus = rng.random(1, 3)                                  -- the game's words do not move
battle.on_forecast(function(info) print("hit rate", info.attacker.hit_rate) return nil end)
rng.on_draw(function(d)
    if d.kind == "chance2" then print("hit roll", d.roll, "vs", d.rate, d.result) end
end)
```

**Evidence (2026-12-18, macOS ARM64, Rev 0, `tools/port/script_checks/f/check.sh`).** Prologue,
the bot sets the game's words at boot and to a marker before Edward attacks; three sessions
with the check mod and one without any mod.

- Seed 12345: the draws `45 98 2162586141 0.17611780724496118`, then `64 47 213093954
  0.43145857388310627`, and the saved states equalled an independent Python SplitMix64
  (`expected.py`), identical in two sessions.
- The game's words were still the marker after the mod's draws. The state dump at that point
  (`oracle.py compare`) of a session drawing only on the mod stream was equal to a session
  without the mod, and so was a session with hook handlers (1,326 values, 0 differences, same
  RNG state; host heap addresses `units.*.raw[0x0b0]` and `mind[0x000]`, which move between
  sessions, ignored). The bot's action line showed the same random state with and without the mod.
- Rewinding one step at a time down to the chapter start snapshot (taken before the draws):
  the stream read back 12345 and gave the first four draws again, in every session, with and
  without hook handlers. (A newer snapshot held the stream as it was when that snapshot was last
  refreshed, which can be after the draws.)
- `on_draw` during Edward's battle and the enemy phase: 9 or 10 draws, each equal to the next
  words of the generator from the marker (Python), with results by the game's formulas; 5 hit
  rolls had the forecast's `hit_rate`; hits equalled the `on_damage` calls. The 12 AI draws of
  the enemy phase were not reported and showed as an `index` jump of 12.
- Mode 1: `advance(100)` returned the percent of the next generator word, the words moved by
  exactly one step, `on_draw` did not report it, and the mod's own draws were unchanged.
- Not run: `advance` inside a battle hook, a load of a saved slot carrying a
  stream (it goes through the unchanged `fe10.save` path, checked by its own tests).

### fe10.battle

| Function | Behaviour |
|---|---|
| `battle.on_levelup_gain(callback: (roll: LevelupRoll) -> number?)` | Registers a function that can replace the gain of one stat in a level-up. |
| `battle.on_forecast(callback: (info: Forecast) -> ForecastChange?)` | Registers a function that can change the numbers of a strike before they are used. |
| `battle.on_damage(callback: (info: DamageInfo) -> number?)` | Registers a function that can replace the damage of a strike that hit. |
| `battle.on_exp(callback: (info: ExpInfo) -> number?)` | Registers a function that can replace the EXP gained after a battle. |
| `battle.on_strikes(callback: (info: StrikesInfo) -> number?)` | Registers a function that can replace the number of strikes of one round (forecast and battle). |
| `battle.on_follow_up(callback: (info: FollowUpInfo) -> boolean?)` | Registers a function that can decide whether a side gets a follow-up round (forecast and battle). |
| `battle.on_triangle(callback: (info: TriangleInfo) -> TriangleChange?)` | Registers a function that can change the weapon triangle bonuses of both sides. |
| `battle.on_affinity(callback: (info: AffinityInfo) -> AffinityChange?)` | Registers a function that can change a support or chapter affinity bonus. |
| `battle.on_biorhythm(callback: (info: BiorhythmInfo) -> BiorhythmChange?)` | Registers a function that can change a unit's biorhythm bonus. |

When the game decides the gain of one stat at a level-up, the port first computes its own
result (the original rule, or the rule chosen in `settings.ini` under `[rules] levelups`),
then calls the registered functions. The game's random draws are therefore the same with
or without handlers.

- The callback receives a table `{ growth, blossom, level, stat, gain }`: the stat's growth
  value and the `blossom` argument as the game passes them, the unit's level, the stat
  (0 HP, 1 Str, 2 Mag, 3 Skl, 4 Spd, 5 Lck, 6 Def, 7 Res) and `gain`, the result so far.
- It returns a number to replace the gain. The number is rounded to the nearest whole value
  and clamped to 0 to 3 (the game's own range). Returning `nil`, anything that is not a number,
  or NaN keeps the gain.
- Handlers run in mod start order and, inside a mod, in registration order. Each one sees the
  gain left by the previous one. A level-up asks for each of the 8 stats, so a handler is
  called up to 8 times per level-up, each call with its 250 ms budget.
- A handler that raises, or runs out of time, stops its mod. The gain stays what it was
  before that handler.
- At most 64 handlers per mod (the same limit as the other callbacks). `battle.on_levelup_gain`
  is available in every build that has the script runtime.
- Limit: with `on_forecast`, `on_damage` and `on_exp` these are the battle rules scripts can
  change. Other formulas are not reachable.
- Verification: only with the port's self-test (`FE10_SCRIPT_SELFTEST=1`, where the host calls
  the hook with fixed arguments). Not verified in a real battle level-up.

**`on_damage`.** `info` is `{ attacker, defender, damage, crit, defender_hp }`: `attacker` and
`defender` are unit numbers (or `nil`), `damage` the strike's damage, `crit` a boolean and
`defender_hp` the defender's HP before this strike. It is called per strike that hit or crit,
after the crit multiplier and the skill procs (rB `skillsResolveAndAmendDamage`), before the 0-damage log, drain,
Miracle-type caps and the HP subtraction. It is not called for misses, nullified strikes, the
1-HP Miracle returns, or counter or Pavise-type damage. A number result replaces the damage
(rounded, clamped 0 to 127); `nil` keeps it. Handlers chain like `on_levelup_gain`. The whole
battle is computed when it starts, before its animation, so HP changes show later. Evidence: in
the prologue, 5 strikes compared: the defender's HP after the animation equalled `defender_hp`
minus the damage (clamped at 0) every time; a handler replacing a 45 crit with 3 left the bandit
at 22 of 25 HP.

**`on_exp`.** `info` is `{ unit, opponent, exp, killed }`: unit numbers (or `nil`), the EXP the
game computed and `killed` (the opponent's HP is 0). It is called after a battle with the result
of CalcExp (rO `menuDescInitPlateTable`: formula, Paragon/Blossom multiplier, cap). A number result
replaces it (rounded, clamped 0 to 100) and the game's cap applies again, so a unit at max level
still gets 0. It is not called for staff or other EXP sources, nor when the opponent has the
skill that gives 0 EXP. Handlers chain. Evidence: 4 battles, the unit's EXP gain (counting a
level-up as 100) equalled the hook value every time; returning 50 gave exactly 50 (level-up from
99).

**`on_forecast`.** The hook sits at the end of the game function that prepares the numbers of
one strike. That function runs for the preview window (twice), at the start of a battle and
before every exchange, so **a handler is called several times per battle and must be
idempotent**: derive its result from the numbers it is given and never accumulate.

- The callback receives `{ attacker = side, defender = side }`. `attacker` is the striking side
  of that call. A side is `{ unit, weapon, attack, defense, speed, hit, avoid, hit_rate, crit,
  crit_avoid, crit_rate }`: `unit` is the unit number (as in `fe10.units`, absent when it
  cannot be resolved), `weapon` the `IID_*` of what it strikes with (that of the ballista for an
  archer who shoots with one, who still holds a bow; absent for a side that cannot strike back)
  and the rest are signed 16-bit numbers. `speed` comes from its formula
  only and is not independently confirmed. The number of strikes and the damage are not
  available (the damage is computed later, per exchange).
- It may return `{ attacker = {...}, defender = {...} }` with whole-number replacements from
  -32768 to 32767 for any of the nine fields. The changes are applied only if the handler
  returns without error. A key that is not a field, or a value that is not such a number, is
  ignored, with one warning in the log per mod and name.
- A campaign's weapon that [pierces or halves](../formats/campaign.md#effects) is applied after the handlers: they do
  not see it and cannot undo it.
- The game's roll reads `hit_rate` and `crit_rate` directly. Changing `hit`, `avoid`, `crit`
  or `crit_avoid` does **not** recompute the rates: set the rates to change the odds.
- Handlers run in mod start order and registration order; each sees the changes of the
  previous ones. 250 ms each; a handler that raises stops its mod and its changes are not
  applied. At most 64 per mod.
- Evidence (2026-12-15, macOS ARM64, Rev 0, battles reached by scripted input): 13 forecast
  calls were logged; in one battle the 20 values the script saw (9 stats and the unit, both
  sides) equalled the port's state dump (0 mismatches). A handler forcing `hit_rate = 100`
  and `crit_rate = 0` showed in the dump (from 90 and 9), the defender was untouched, and the
  battle ran to its end. A handler failing mid-battle was not run.
- Outcome (2026-12-15, same setup, prologue enemy phase, two runs with the same input): without
  a handler a bandit hit Micaiah (15 -> 7 HP) and she hit back (25 -> 15). With a handler that
  returned `hit_rate = 0, crit_rate = 0` for the enemy and `hit_rate = 100, crit_rate = 100`
  for the player, Micaiah took no damage and the bandit fell (25 -> 0); she gained 47 EXP
  instead of 19. Handlers are told the game's values before any handler's change.

**Strikes, follow-ups, triangle, affinity and biorhythm.** Five more hooks, each one line of
`#if TARGET_PC` in the game's code (`tools/port/ppcheck.py` reports the units identical; evidence
and sites in [SERVICES.md](SERVICES.md#the-strike-triangle-affinity-and-biorhythm-hooks)). They
chain like `on_damage`: each handler sees the previous one's result; `nil` (or a value of the
wrong type) keeps it. Like `on_forecast` they run many times (every forecast frame, the enemy's
attack search, each exchange): **derive the result from the arguments, do not count calls**.

- `on_strikes`: `info` is `{ attacker, defender, strikes, forecast }`. `strikes` is the game's
  count for one round before the skills that add strikes: 1, or 2 with a brave weapon. A number
  replaces it (rounded, clamped 1 to 4). Astra, Adept and the doubling skill then work from the
  new count. `forecast = true` is the preview count (rB `battleBlowCountForSide`), `false` a round the game
  resolves (`blowCountDecide`, once per round, the follow-up round included). For a resolved round,
  an increase is lowered when the battle's 32 roll slots could run out (5 slots per base strike,
  for Astra), never below the game's own count; a decrease is always kept.
- `on_follow_up`: `info` is `{ attacker, defender, attacker_speed, defender_speed, follow_up,
  forecast }`. `follow_up` is the game's speed rule (attack speed at least 4 above the other's,
  and not a battle type without follow-ups). A boolean replaces it. In a resolved battle
  (`battleExchangeRun`), the game's own stops still apply after it (the defender died, a skill that
  stops the opponent, a scripted battle).
- The preview window shows `x2` for 2 strikes and `x4` for 4 (preview count = strikes x 2 with a
  follow-up). Other counts show no mark, but the battle uses them. The enemy AI's attack choice
  uses its own copy of the speed rule (rM `aiSimulateDuelOutcome`) and does not see these hooks.
- `on_triangle`: `info` is `{ attacker, defender, attacker_type, defender_type, attacker_damage,
  attacker_hit, defender_damage, defender_hit }`, called after the game set both sides' bonuses
  from `3SukumiData` (rB `weaponTriangleBonus`, reaver weapons already reversed). The types are the
  game's weapon type numbers (item byte +0x13: 0 sword, 2 axe in the checks). A table may
  replace any of the four numbers (rounded, clamped -127 to 127). Not called when a side has no
  weapon or a weapon outside the triangle, or in the game modes the function skips.
- `on_affinity`: `info` is `{ unit, kind, attack, defense, hit, avoid, crit, crit_avoid }` with
  `kind` `"support"` (the support partner's bonus, rB `unitSupportBonusApply`) or `"chapter"` (the unit's
  affinity against the chapter's, `DivineParam`, `battleStatsAffinityBonusFill`: hit and avoid only). A table
  may replace any of the six numbers (-127 to 127); they are added to the strike's stats.
- `on_biorhythm`: `info` is `{ unit, value, hit, avoid, crit, skill }`: `value` the unit's
  biorhythm (a number), the four bonuses the game derived from it (`BioParam`, rH
  `unitBiorhythmBonus`); `skill` is added to skill activation rates. A table may replace any of them
  (-127 to 127). Every reader of the bonus sees the change: battle stats, skill rolls and the
  status screen. `unit` is absent for a unit outside the unit table and the Battle.

```luau
local battle = require("fe10.battle")
local units = require("fe10.units")
-- Brave weapons for the player army: two strikes per round, shown as x2 / x4 in the preview.
battle.on_strikes(function(e)
	local u = e.attacker and units.get(e.attacker)
	if u and u.side == 0 and e.strikes < 2 then return 2 end
	return nil
end)
-- A stronger triangle: twice the game's bonuses.
battle.on_triangle(function(e)
	return { attacker_damage = e.attacker_damage * 2, attacker_hit = e.attacker_hit * 2,
		defender_damage = e.defender_damage * 2, defender_hit = e.defender_hit * 2 }
end)
```

- Evidence (2026-12-17, macOS ARM64, Rev 0, `tools/port/script_checks/d1/run.sh`: prologue,
  fixed RNG, Edward (Iron Sword) attacks a bandit (Bronze Axe), state dump after the battle).
  Mode 0 (observe): the dump's battle log held 2 Edward strikes (1 follow-up) and 1 bandit
  strike, the sum of the `on_strikes` results (1 + 1 and 1) with `on_follow_up` true for
  Edward only (speed 12 against 4); the triangle in the dump was +1/+10 and -1/-10, equal to
  `3SukumiData` read by `tools/formats/fe10data.py`; the preview showed `x2` on Edward's side.
  Mode 1 (3 strikes for the player, follow-ups reversed, damage 0): the dump's log held 3
  Edward strikes and no follow-up, 2 bandit strikes with 1 follow-up; the preview showed `x2`
  on the bandit's side and none on Edward's; the triangle +7/+33 and -7/-33 were in the dump.
  The forecast attack and hit of the player equalled might + Str + triangle + both affinity
  attacks and weapon hit + 2 Skl + Lck + triangle + biorhythm + affinity hits in every checked
  call (14 -> 22 attack and 130 -> 169 hit with the mode-1 changes). Not seen: a non-zero
  support or chapter affinity bonus from the game (all were 0 in the prologue), a brave
  weapon, Astra or Adept with a changed count, a biorhythm bonus on a player unit (Edward's
  was 0; a bandit's was +10 hit, +10 avoid, +10 skill).

#### Resolution side: `on_strike`, `on_skill`, `on_proc`, `on_counter`, `on_staff_exp`, `on_action_exp` (lot D2)

| Function | Behaviour |
|---|---|
| `battle.on_strike(callback: (info: StrikeInfo) -> number?)` | Every strike, with its final damage; a number replaces it, also on a miss or a nullified strike. |
| `battle.on_skill(callback: (info: SkillInfo) -> ())` | Observes each skill a strike or a counter logs. |
| `battle.on_counter(callback: (info: CounterInfo) -> number?)` | Counter-type skills; a number replaces the damage sent back. |
| `battle.on_staff_exp(callback: (info: StaffExpInfo) -> number?)` | The EXP of a staff use; a number replaces it. |
| `battle.on_action_exp(callback: (info: ActionExpInfo) -> number?)` | The EXP of an action that is neither a battle nor a staff; a number replaces it. |
| `battle.on_proc(callback: (info: ProcInfo) -> boolean?)` | Every activation roll of a skill; a boolean replaces the result. |

**`on_strike`.** Called once per strike (rB `battleBlowResolve`), after the skill procs, `on_damage`
and the game's Miracle-type caps, before the HP subtraction. `info` is `{ attacker, defender,
result, damage, defender_hp, nullified, skills }`: unit numbers (or `nil`), `result` `"hit"`,
`"crit"` or `"miss"` (a nullified strike is a `"hit"` with `nullified = true`, set when the log
names Pavise or Mantle), `damage` the damage the game is about to deal (0 on a miss or a
nullified strike), `defender_hp` the defender's HP before the strike, and `skills` the list of
`{ skill = "SID_...", code, by = "attacker" | "defender" }` the strike logged (see `on_skill`).
A number result replaces the damage (rounded, clamped 0 to 127); `nil` keeps it. Handlers chain.
Limits: a value returned on a hit bypasses the Miracle and Mercy caps, which ran before; on a
miss the animation still shows a miss while the HP drops; the strike's result does not change,
so a miss that kills does not count as a hit for EXP.

**`on_skill`.** Observation only, the result is ignored. One call per skill code in the log of a
strike (`during = "strike"`) or of a counter (`during = "counter"`), in log order: `{ skill, code,
unit, attacker, defender, during }`, where `unit` is the unit whose skill it is. The code to
skill table is the game's own (`battleEventSkillRecordForCode`, the battle animation's skill banner), so a skill
the game does not log (passive bonuses) is not reported.

**`on_proc`.** Called at each activation roll of a battle (rB `skillsResolveAndAmendDamage` and `blowCountDecide`: Astra,
Aether, Adept, the mastery skills, Pavise, Counter...): `{ unit, opponent, skill, rate,
proc }`, where `unit` has the skill, `rate` is the chance in percent (below 0 or above 100 is
possible) and `proc` the game's result. The game has drawn its random number already, so its stream
is the same whatever the handler returns: `true` or `false` replaces the result, `nil` keeps it.
Skills that work without a roll (Wrath, Vantage...) do not come here.

**`on_counter`.** Called when a counter-type skill answers a strike (rB `battleCounterBlowResolve`: Counter,
Aura, Howl, Sonic, Call, Vortex): `{ attacker, defender, damage, defender_hp, code, skill }`,
where `attacker` is the unit that counters and `damage` what it sends back (after the game's
0 to 127 clamp, before Mercy's cap, which still applies). A number replaces it (0 to 127).

**`on_staff_exp`.** Called when a staff use gives EXP (rO `battleStaffExpAward`: the staff's EXP field / 20
+ 10, the Paragon/Blossom multiplier, the cap): `{ unit, target, item, exp }` (`item` the staff's
item ID when readable). A number replaces it (0 to 100); the game's cap applies again.

**`on_action_exp`.** The same for an action that is neither a battle nor a staff, such as Sacrifice
(rO `battleExpPushEventForDuel`, `unitExperienceAwardWithGrowth`): `{ unit, base, exp }`, `base` being the action's own value before
the multiplier and the cap. The bonus EXP given at the base does not come here.

```lua
local battle = require("fe10.battle")
-- A miss still grazes: 1 damage, never lethal.
battle.on_strike(function(info)
	if info.result == "miss" and info.defender_hp and info.defender_hp > 1 then return 1 end
	return nil
end)
battle.on_skill(function(s) print(s.skill, "by unit", s.unit) end)
```

Evidence (2026-12-17, macOS ARM64, Rev 0, `tools/port/script_checks/run_lot.sh
tools/port/script_checks/d2 OUT MODE 34000`: second prologue entry, Edward set to 5 of 19 HP,
enemy hit rate 0 and player attack capped through `on_forecast`): 6 strikes in two battles
(Edward's attack and the enemy phase); every hit's `damage` equalled the `on_damage` value; the
2 misses had damage 0; after the animations both units' HP equalled the last `defender_hp`
minus damage (Edward 5, the bandit 9; the bot's state dump also shows Edward at 5). Each of
Edward's 4 strikes logged Wrath (code 0x49, his HP at 26%): `on_skill` named `SID_WRATH` with
`unit` 6 and the strike's `skills` listed it. Mode 1 (misses deal 1): Edward ended at 3 HP
instead of 5 in the dump, equal to the hook values.

Evidence (2026-12-19, Windows x64, Rev 1, `script_checks/g` on the prologue with bandits given
Pavise and Counter by `on_deploy`, and `h/check.sh` on 1-4): a Pavise roll forced to true gave a
strike with `nullified`; Counter sent back the 3 damage the handler asked for and the HP followed;
Sacrifice gave the 33 EXP asked for instead of 10; a staff gave 40 instead of 11; without a
handler that returns something, nothing changed. Not seen: `on_skill` during a counter.

## Examples

Each example is a complete `res/main.luau`. (a) to (d) were run as written in a game session
(2026-12-14, macOS ARM64, RFEE01 Rev 0), (b) with its setting switched on and `PATH` set to
another disc file; they ran to the end and logged what they describe. The session was ended
by a signal, so the `on_shutdown` part of (c) did not run. (e) started and its handler was
called through `FE10_SCRIPT_SELFTEST=1` without error (2026-12-15); no call in that test had
a Strength gain of 0, and no real level-up was played, so its effect was not observed.

### (a) Declare a setting and log it

```lua
--!strict
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")

local greeting = config.declare({ name = "greeting", type = "string", default = "hello" }) :: string
local loud = config.declare({ name = "loud", type = "bool", default = false }) :: boolean

local text = greeting
if loud then
	text = string.upper(text)
end
log.info(string.format("%s %s: %s", host.mod_name, host.mod_version, text))
```

To change the values, edit `settings.ini` while the game is closed, for example
`mod-config.<folder>.loud = on`.

### (b) Patch a game file in memory at start

This copies a game file, changes one byte and gives it back to the game before the game
opens it. `PATH`, `OFFSET` and `NEW_BYTE` are placeholders: replace them with a real
location in a file whose format you know. The setting `apply_patch` is off by default, so
the example does nothing until the user turns it on.

```lua
--!strict
local log = require("fe10.log")
local config = require("fe10.config")
local vfs = require("fe10.vfs")

local PATH = "Mess/e_common.m" -- placeholder: the disc path to patch
local OFFSET = 16              -- placeholder: byte offset in that file
local NEW_BYTE = 0             -- placeholder: the new value, 0 to 255

local apply = config.declare({ name = "apply_patch", type = "bool", default = false }) :: boolean
if apply then
	local data = vfs.read(PATH)
	if data == nil then
		log.warn(PATH .. " does not exist")
	elseif OFFSET >= buffer.len(data) then
		log.warn(PATH .. " is too short for the patch")
	else
		local old = buffer.readu8(data, OFFSET)
		buffer.writeu8(data, OFFSET, NEW_BYTE)
		vfs.add_buffer(PATH, data)
		log.info(string.format("%s: byte %d changed from %d to %d", PATH, OFFSET, old, NEW_BYTE))
	end
end
```

The buffer is removed again when the mod stops, so the next session starts from the original
data unless the mod patches again.

### (c) Keep a counter across sessions

```lua
--!strict
local log = require("fe10.log")
local host = require("fe10.host")
local storage = require("fe10.storage")

local function read_number(name: string): number
	local data = storage.read(name)
	if data == nil then
		return 0
	end
	return tonumber(buffer.tostring(data)) or 0
end

local sessions = read_number("sessions.txt") + 1
local total_frames = read_number("frames.txt")
storage.write("sessions.txt", tostring(sessions))
log.info(string.format("session %d, %d frames in earlier sessions", sessions, total_frames))

local frames = 0
host.on_update(function()
	frames += 1
end)

-- Only runs at a clean quit. If the game crashes, this session's frames are not counted.
host.on_shutdown(function()
	storage.write("frames.txt", tostring(total_frames + frames))
end)
```

### (d) Wait until the game's tables are loaded

The tables do not exist when `main.luau` runs. This registers an `on_update` function that
checks once per frame, reads the tables when they are there, and then stops checking.

```lua
--!strict
local log = require("fe10.log")
local host = require("fe10.host")
local data = require("fe10.data")
local game = require("fe10.game")

local done = false

host.on_update(function()
	if done then
		return
	end
	if not game.state().tables_loaded then
		return
	end
	done = true -- read once, then stop checking

	local first = data.get("person", 1)
	if first == nil then
		return
	end
	log.info(string.format("%d persons; first: %s, level %d, base hp %d", data.count("person"),
		tostring(first.pid), first.level :: number, first.base_hp :: number))
	-- data.find("person", "PID_...") gives a record number from an ID string.
end)
```

The record has the fields listed above. The values are the game's runtime values, so read
`_rt` fields with care. `first.level :: number` narrows the union type of a record field for
`--!strict`.

### (e) A level-up rule: at least one point in Strength

Every Strength gain of at least 1 point, for every unit that levels up. A growth of 0 stays
0 for the other stats.

```lua
--!strict
local battle = require("fe10.battle")
local log = require("fe10.log")

local STR = 1

battle.on_levelup_gain(function(roll)
	if roll.stat == STR and roll.gain < 1 then
		return 1
	end
	return nil -- keep the game's result for everything else
end)

log.info("level-up rule: Strength gains at least 1")
```

Limits: the rule applies to every unit, including enemies if the game rolls their level-ups
through the same function (not checked). The result is clamped to 0 to 3. The hook was only
tested with fixed arguments, not in a real level-up, and a mod that changes gains makes a
run differ from a run without it, so it is not "console-identical".

### (f) A balance tweak with `data.set`

Raises one class's base Strength by one point once the tables are loaded. It was not run.
`JID_...` stands for a real job ID: replace it with one read from `data.get("job", n).jid`.

```lua
--!strict
local log = require("fe10.log")
local host = require("fe10.host")
local data = require("fe10.data")
local game = require("fe10.game")

local JOB_ID = "JID_..." -- placeholder: a real job ID
local done = false

host.on_update(function()
	if done or not game.state().tables_loaded then
		return
	end
	done = true -- apply once
	local index = data.find("job", JOB_ID)
	if index == nil then
		log.warn(JOB_ID .. " not found")
		return
	end
	local job = data.get("job", index)
	if job == nil then
		return
	end
	local old = job.base_str :: number
	data.set("job", index, "base_str", old + 1)
	log.info(string.format("%s base_str %d -> %d", JOB_ID, old, old + 1))
end)
```

The change is in memory only and is not undone. A value outside -128 to 127 (`base_str` is a
signed byte) raises an error and stops the mod.

## Example mods

[`sdk/examples/`](../../sdk/examples/) holds complete mods, each with a README that explains the method:

| Mod | Shows |
|---|---|
| `template_mod` | The minimal starting point. |
| `growth_randomizer` | Manifest settings, `data.get` / `data.set`, `storage`, a module of its own. |
| `randomizer` | `map.on_deploy` (enemies), `battle.on_triangle`, `units.on_side`, `data.set` and `set_ref` with a way back, `events.set_shop_stock`, `vfs.add_buffer` on chapter scripts, and choices that stay with each game (`fe10.save`). |
| `custom_skill_demo` | A new skill: a free skill record, `events.set_message`, `units.add_skill`, `battle.on_strike`. |

The last two were run on 2026-12-19 (Windows x64, Rev 1) with
`tools/port/script_checks/examples/check.sh OUT SAVE`: 34 checks, none failed, in eight sessions (the
prologue without the mods, twice with one seed, once with another, its Battle Save resumed; 1-5
from a base save without them and with two seeds).
- `randomizer`: the same seed gave the same enemies and the same characters, another seed others;
  levels within 2; on 1-5, 12 of 27 enemies got another weapon with one seed, 13 with the other, all of
  the same type and rank; the log's extra skills were on the units; Micaiah and Edward joined with
  stats within 3 of the original and full HP, and had exactly the same stats in the resumed
  save; the characters already in the 1-5 save did not change; each triangle matchup seen was kept
  or reversed for both sides.
- `custom_skill_demo`: Edward, and only he, had the skill, named "Grudge" (the game's text is
  "dummy"); at 8 of 19 HP each of his hits went from 14 to 19 (11 HP lost), and the bandit's HP
  followed. Not looked at: the status screen's picture of the skill, the help text's window.

## Open points

- Battle: `on_forecast` (the numbers of a strike), `on_damage`, `on_exp`, `on_strikes`,
  `on_follow_up`, `on_triangle`, `on_affinity`, `on_biorhythm`, `on_strike` (any strike's
  final damage, misses included), `on_skill` (observation), `on_proc`, `on_counter`,
  `on_staff_exp` and `on_action_exp` exist (see `fe10.battle`). The strike count changes only the
  base before Astra/Adept and the preview marks only 2 and 4. A script cannot show a skill banner.
- Game services: what each module reads and writes is in its section (M3.2 lots A1 to F,
  2026-12-17 and 18). Still missing: battle formulas other than the hooked ones (level-up gain,
  forecast numbers, strike damage, battle EXP, strike count, follow-up, triangle, affinity,
  biorhythm, final strike damage, counter damage, skill rolls, staff and action EXP); writes to
  the extra data tables; new data records (no-go, see SERVICES.md "New records"); showing a
  message box from a script; the forge, second-hand and preparations shops. The checks of the
  lots ran on macOS with Rev 0 and, since 2026-12-19, on Windows x64 with Rev 1, mostly on
  the prologue map.
- `fe10.map` 1.1 (lot C, 2026-12-17): terrain overrides, ranges and the danger zone, fog,
  doors and chests, and dispos groups (see `fe10.map`), and `on_deploy`.
  Open: fog read on a map whose header has fog; a terrain override across a rewind or a Battle
  Save; no hook was added for turns and phases
  (`game.on_phase` runs before the AI).
- Against the game's own computations (2026-12-15, prologue, Rev 0): after `data.set` added 5
  to the `might` of every item that has one, the next battle's `on_forecast` attack was 15 on
  both sides instead of 10. After `units.set(unit, "exp", 99)`, the unit's next fight gave a
  real level-up (level 1 -> 2): `on_levelup_gain` was called once per stat (8 calls, the
  unit's level and growths), and the unit's `gain_*` after the level-up equalled the logged
  gains without a handler and 2 for every stat with a handler returning 2.
- Rewind and Battle Save (2026-12-15, prologue, Rev 0, `tools/port/script_checks/rewind_save.sh`):
  on the free cursor after Micaiah waited, a script set Edward's HP 19 -> 15, Micaiah's EXP
  0 -> 42 and Edward's weapon `might` 6 -> 13. The rewind took a new step "Something changed"
  for it; Edward's next forecast attack used the new might (21). After the attack and the enemy
  phase, rewinding to that step gave HP 15 / EXP 42 / might 13, and one more step back (Micaiah
  waited) gave HP 19 / EXP 0 with might still 13. A second write (HP 13, EXP 77), then a Battle
  Save: the suspend slot read by `tools/formats/savegame.py` holds HP 13 and EXP 77 with valid
  CRCs, and a second session that resumed it read HP 13, EXP 77 and might 6 (the disc value).
  Not run: a write during the enemy phase or a battle (no snapshot is taken there), saving in
  the preparations screen.
- Turn and phase watchers (same run): ending the player turn gave `on_phase` 3, then 1 four
  updates later, then 2 and, with `on_turn(2)`, 0 at the start of turn 2. Each time
  `game.state().phase` inside the callback equalled the argument. Phase 3 and 2 lasted four
  updates each with no unit of those sides on the map.
- `fe10.units` 1.4 (items, skills, supports) was checked on one unit in the prologue only,
  on the free player cursor, on Rev 0 and macOS. Not tried: base and preparations screens
  (refused, since there is no free map cursor there), accessories with `equip`, laguz units
  (gauge capacity), a full inventory or skill list in game, units of other armies, the
  convoy. `set_support_points` does not create the support conversations the
  game records elsewhere in the unit (bit sets at +0x2EC and +0x348 to +0x368), and the
  game's learn conditions for skills are not applied by `add_skill`.
- Events (lot E1): skipping and `set_param` were run in the prologue (C0101) only. The chapter end
  in that check was reached by a bot shortcut that sets `gf_complete` at turn 3, not by a rout (the
  bot does not play the prologue's town map); the end event and the transition were the game's own.
  Not run: a talk (kind 8) or area event (4) skip, `set_param` on kinds 4, 5, 6, 8 and 9, a
  changed parameter across rewind, `on_chapter_end` at a game over or a return to the title, a
  resumed save (`on_chapter_start` should fire from the other loader, `mapHeapSetupForConversation`), Rev 1.
  `mandatory` does not follow calls by name, and a skippable event can still change the rules of
  the map (lose conditions, reinforcements).
- `fe10.units` 1.5 (move, spawn, remove) was checked in the prologue only (Rev 0, macOS), on
  the free player cursor, with one enemy spawned and one removed, through the enemy phase,
  two rewinds and a Battle Save. Not tried: spawning or removing a player, ally or other-side
  unit in game (side 0 and 2 spawns have no AI; a removed player unit goes to the escaped list
  as with UnitEscape, its return at the next chapter was not run), maps with fog (the fog
  texture and hidden flags come from the game's refresh, unverified), a unit that rescues or is
  rescued (refused), a full unit array, spawn items or AI other than the defaults, an event
  that looks a spawned unit up by its dispos serial (it has none: serial 0, no group, no AI
  team). The spawned unit's affiliation is group 0 (`fd`), not the group of
  the map's dispos; the status screen's affiliation text was not looked at. The rewind's step
  label reads a remove as "<unit> defeated <enemy>".
- `.cmb` host builtins (lot E2): run from the start of the prologue (a patched C0101 `Startup`)
  only. Not run: a builtin registered after boot, calls from talk, battle or turn events, from
  `startup.cmb` (its strings sit past offset 0x8000, so it cannot be patched by appending), a
  string argument outside MEM1/MEM2. A builtin queued before boot is not compared
  with the game's own names, which are registered after it; were one to share its hash key, the
  game's entry would win. No tooling compiles Luau-side source to `.cmb`: callers are built with
  cmb.py's `Patch` or the editor's compiler.
- Declared settings (`config.declare`) are not shown in the launcher. Only the `settings` of
  `mod.json` are. A string manifest setting without options is read-only there.
- No hot reload: scripts are read at start. Restart the game to change one.
- `host.on_shutdown` runs only when the quitting thread can park the game thread within about
  two seconds; with the game fast-forwarded (turbo "Max", `FE10_FAST`) that often fails and the
  shutdown callbacks are skipped (SERVICES.md, "Threading and shutdown"). Do not rely on it to
  save state.
- A failing handler mid-battle and enemy units (lot Z, 2026-12-18, prologue, Rev 0, macOS,
  `tools/port/script_checks/z/check.sh`): an `on_damage` handler that raises at the first strike
  of a battle stopped its mod once (one `stopped:` line); no callback of that mod ran afterwards
  (its other `on_damage` handler, `on_phase`, its update tick and `on_shutdown`); the bot's
  memory dump before the battle, and at turn 2 apart from HP, was identical to a run whose
  handler returned `nil` (the bandit died; Edward 19 -> 15 HP after the battle, EXP 61) and the
  game reached turn 2. HP at turn 2 is not compared: an enemy hit in the enemy phase (AI draws
  on its own thread) left Edward at 11 or 15 in runs of either mode. The four `side = 1`
  units (Pugo and three bandits) agreed across `units.get`, `units.stats`, `units.at`,
  `map.unit` and `on_forecast`, and matched `dispos.py` (person, class, level, items) and
  `fe10data.py` (HP = person and class bases + the dispos modifier). One bandit stood away from
  its dispos tile (moved by an event), so tiles were not compared. Not explained: in mode 0 an
  `on_damage` call with that bandit as defender was logged in the enemy phase after it had died
  in Edward's battle.
- `storage` is per mod, not per save slot, and is not part of the save file.
- `fe10.rng`: one stream per mod (no named streams). `on_draw` does not see the enemy AI's
  draws (another thread; only counted in `index`) nor draws caused by scripts, and cannot change
  a draw. The value `fe10.rng` of a mod's save data is the one save value that rewind restores.
  Checked in the prologue only (Rev 0, macOS); a stream carried by a loaded slot was not run.
- Windows x64: every check mod ran there on 2026-12-19 (RFEE01 Rev 1; [ROADMAP.md](ROADMAP.md), "Windows x64
  checks"). Where a line above says Rev 0 and macOS, the same check passed there too, with
  that revision's values. Rev 1 on macOS and Rev 0 on Windows were not run.
- `fe10.data` strings are Shift-JIS bytes with no conversion helper yet.
- `fe10.data` tables `skill`, `terrain`, `reliance`, `reliance_partner`, `reliance_param`, `kizna`,
  `triangle`, `bio`, `bio_param` are read-only (writes deferred: no consumer of a written value was traced). Compared with
  `fe10data.py` in the first prologue map only (Rev 0, macOS); the meaning of most `unk_*` fields is unknown.
- `fe10.game` chapter, phase and turn were read in the prologue map and in the tutorial
  maps it opens (chapter 80) only. The turn counter became 1 before the map existed, so also check `map.size()`.
- Units and map were compared with the port's own state dump (7 units, 133 field values, 3
  inventory items, a 32 by 30 map, 1,920 cells, 0 mismatches), which reads the same offsets
  with independent code but not independently derived offsets. Only sides 0 and 2 were
  present then; `side = 1` units were read and compared with the Battle Save since (lot B2).
- `units.set` was confirmed for `hp` and `exp` in a session, and `gain_*` (-3 and 127) and an
  item's uses (7) in the port's state dump (neighbouring slot untouched, 11 refusals). A
  changed HP is not refreshed by the game. `data.set`: one field changed in each table, then
  all records were re-compared with `tools/formats/fe10data.py`: exactly 3 mismatches (the
  changed fields) out of 61,762 values, 10 refusals, and the new values were still read back
  12,000+ updates later.
- `data.set_flags`, `set_ref`, `set_text` (2026-12-18, prologue, Rev 0,
  `tools/port/script_checks/a2`): the bandits' Bronze Axe got SFXC bit 0x80 in
  `effective_vs_rt`; the bandit's forecast attack on Micaiah stayed 10 (might 5 + Str 5); the hook
  then gave her job `JID_LIGHTMAGE` the same bit in `class_types_rt`, and the game's next
  computation of the same strike gave 20 (3 x 5 + 5). Mode 0 kept 10. A bandit's `name_msg` set to
  a new copy of `MPID_IKE` showed as "Ike" in the game's unit window (mode 0: "Bandit"). The 8
  written records differed from `fe10data.py` in exactly the 8 written fields (`compare.py`), 16
  refused calls changed nothing. Not checked in game: a skill slot or job reference change read by a
  game function (read back only), `help_msg`. A new message ID with no message
  behind it was not tried.
- No per-frame time or frame number is given to callbacks.
- The time budget cannot interrupt one long call into a library function.
- A script cannot read a file larger than about 64 MiB, although the services allow 256 MiB.
- There is no way to unregister a callback or to stop another mod.
- Error messages for refused calls are generic: they do not say which rule was broken. A
  stopped mod gets "not available for this mod" from `vfs.add_buffer` and `storage.write`.
- `host.mod_*` values are fixed when the VM starts and do not change if `mod.json` changes.
- Type definitions have not been tried in luau-lsp (see the SDK README).
