# Mod package format: `mod.json`, `mod.ini` and the folder layout

Reference for mod authors. It describes what the code in `port/rvl-extra/settings.cpp`
(namespace `fe10::mods`), `port/include/fe10/json.hpp`, `port/rvl-extra/dvd_rvl.cpp` and
`port/ui/mod_install.cpp` does. The mod layer itself (settings, texture categories, launcher
screen) is in [MODS.md](MODS.md); the file system behind `files/` is in [VFS.md](VFS.md); a
practical guide per kind of mod is in [MODDING_GUIDE.md](MODDING_GUIDE.md). A ready-to-copy
package is in `sdk/examples/template_mod/`.

Status: this format is milestone M3.1 of [ROADMAP.md](ROADMAP.md). Checks so far
(2026-12-14, macOS ARM64, RFEE01 Rev 0): the six graphics suites pass, including the
catalog tests in `port/ui/launcher_tests.cpp` (`mod_manifests`) and the installer tests.
`FE10_VFS_SELFTEST` passes against the real FST. A 50-second fast-forward session loaded a
`mod.json` mod (a replaced stream file, a replaced `FE10Data.cms` under a differently cased
name, a new file under `overlay/`) and a `mod.ini` mod (a new file under `files/`), and
skipped a mod whose dependency is not installed. On Windows x64 (2026-12-19,
`tools/port/script_checks/formats/check.sh`) the game played a package of replaced files: unit
placement, `FE10Data.cms`, messages, a map pack, pictures and a music stream. Not checked yet: the
game itself opening a mod-added file, and the launcher Mods screen with real packages.

## Package layout

A package is one folder. Its name is the mod's identity in `settings.ini` (see
[Identity](#identity-and-ids)).

```
<mod folder>/
  mod.json              manifest (read first); or the legacy mod.ini
  files/                disc overlay: files that replace or add disc files
  overlay/              same, Dusklight's folder name; applied after files/
  textures/             texture replacement, see MODS.md (portraits/, illustrations/, fonts/,
                        other/, icons/, <category>-original/)
  sprites/              pictures instead of the 3D map units, see UNIT_SPRITES.md
  res/                  script mods only ("runtime": "fe10.luau@1"): res/main.luau and the
                        Luau modules and data it reads, see SCRIPTING.md
  <variant>/            only when the manifest lists variants: the folders above
                        live inside the variant folder, mod.json stays at the root
```

- A path below `files/` or `overlay/` is a disc path: `files/Mess/e_common.m` replaces
  `Mess/e_common.m`. A path the disc does not have becomes a new file the game can open by
  its full path. Limits are in [VFS.md](VFS.md#limits).
- A mod with both `files/` and `overlay/` applies `overlay/` last, so it wins on a shared
  path. Disc paths compare case-insensitively for ASCII letters.
- Files and folders whose name starts with `.` are skipped in `files/` and `overlay/`
  (`.gitkeep` is ignored).
- A folder with no manifest, no `files/`, no `overlay/` and no variants is treated as a bare
  texture pack (MODS.md).

## `mod.json`

Strict JSON (RFC 8259): UTF-8, no comments, no trailing commas, at most 64 levels of nesting,
at most 1 MiB. A leading UTF-8 byte order mark is accepted. With duplicate keys the last one
wins. The top level must be an object. Unknown keys are ignored.

When a key has the wrong type, the game uses the default silently. The launcher's installer
is stricter and refuses the package (see [Installer checks](#zip-packaging-and-the-installer)).

| Key | Type | Default | Meaning |
|---|---|---|---|
| `id` | string | folder name | Package ID, the name other manifests use. 1 to 64 of `a-z 0-9 . _ -`, first character a letter or digit. Reverse-DNS is recommended (`com.example.hd-portraits`). An invalid `id` makes the mod refuse to load. |
| `name` | string | folder name | Name shown in the launcher. An empty string also gives the folder name. |
| `version` | string | empty | Dotted numeric version (`1.2`, `1.10.3`). Compared by `dependencies[].version`. |
| `author` | string | empty | Shown to the user. |
| `description` | string | empty | Shown to the user. |
| `min_port_version` | string | none | Lowest port version that can load the mod. This build is `1.0.0` (`portVersion` in `mod_catalog.hpp`). A higher value makes the mod refuse to load. |
| `dependencies` | array | none | Mods this one needs. Each item is `"id"` or `{"id": "...", "version": "1.2", "optional": false}`. `version` is a minimum. `optional` defaults to false. |
| `conflicts` | array | none | IDs of mods that do not work with this one. Items as in `dependencies` (only `id` is used). Warning only. |
| `load_order` | object | none | `{"after": [ids], "before": [ids]}`. See [Order](#order). |
| `variants` | array | none | Alternative folders the user can choose from. Each item is `"folder"` or `{"folder": "...", "label": "..."}`. The first one is the default. Folder names cannot contain `/`, `\` or `:`. |
| `default` | boolean | `true` | Whether the mod starts switched on before the user chooses. |
| `priority` | integer | `0` | Texture priority: a higher number wins among mods the user has not ordered. Not used for disc files. Clamped to plus or minus 1,000,000. |
| `categories` | string | none | `"ignore"`: the mod's textures follow only its own switch, not the texture categories (MODS.md, button-icons). Any other value is the same as none. |
| `update_url` | string | empty | Stored. Not used yet. |
| `runtime` | string | empty | The script runtime the mod needs. `"fe10.luau@1"` (or `"fe10.luau@1.0"`) makes the mod a script mod that starts at `res/main.luau` ([SCRIPTING.md](SCRIPTING.md)). Empty means no script. Any other value, including a minor version above the port's, makes the mod refuse to load. |
| `settings` | array | none | Settings the user can change in the launcher and a script reads with `config.get`. See [Settings](#settings). |
| `panel` | object | none | A page of the mod in the launcher's Mods screen: text, setting controls and values the mod's script left. See [Panel](#panel). |

`icon` and `banner` are Dusklight keys. They are ignored here for now.

### Example

```json
{
  "id": "com.example.hd-portraits",
  "name": "HD Portraits",
  "version": "1.2.0",
  "author": "Example Author",
  "description": "Replaces the unit portraits with upscaled versions.",
  "min_port_version": "1.0.0",
  "dependencies": [
    "com.example.base-pack",
    { "id": "com.example.fonts", "version": "2.0", "optional": true }
  ],
  "conflicts": ["com.example.other-portraits"],
  "load_order": { "after": ["com.example.base-pack"], "before": [] },
  "variants": [
    "standard",
    { "folder": "bright", "label": "Bright colours" }
  ],
  "default": true,
  "priority": 10,
  "categories": "ignore",
  "update_url": "https://example.com/hd-portraits/update.json",
  "runtime": ""
}
```

## Legacy `mod.ini`

When a folder has no `mod.json`, the game reads `mod.ini`. It is a plain `key = value` file
(lines starting with `#`, `;` or `[` are skipped). `mod.json` wins when both exist; the
installer still checks that an accompanying `mod.ini` is sound.

| `mod.ini` key | Same as in `mod.json` | Notes |
|---|---|---|
| `name` | `name` | |
| `description` | `description` | |
| `priority` | `priority` | A leading `+` is accepted. |
| `default` | `default` | `off`, `0` and `false` mean false; anything else is true. |
| `categories` | `categories` | Only `ignore` has an effect. |
| `variants` | `variants` | Comma-separated folder names. |
| `labels` | `label` of each variant | Comma-separated, same order as `variants`. |

`mod.ini` has no `id`, `version`, `author`, `dependencies`, `conflicts`, `load_order`,
`min_port_version`, `update_url` or `runtime`. A mod with only a `mod.ini` has no package ID
beyond its folder name and cannot declare dependencies.

## Settings

`settings` lists values of the mod that the user changes on the launcher's **Mods** screen.
They are stored in `settings.ini` as `mod-config.<folder>.<name>`. A script mod reads them
with `config.get` ([SCRIPTING.md](SCRIPTING.md#fe10config)) without declaring them. Source:
`port/include/fe10/mod_catalog.hpp` (`parse_setting`, `setting_value`).

| Sub-key | Type | Meaning |
|---|---|---|
| `name` | string | Required. 1 to 64 of `A-Z a-z 0-9 _ -`. Unique in the mod. |
| `type` | string | Required: `"bool"`, `"int"`, `"float"` or `"string"`. |
| `default` | same type | Required. A boolean, a whole number (absolute value at most 2^53), a finite number, or a string. |
| `label` | string | Name shown in the launcher. Default: `name`. |
| `description` | string | Text shown under the control. |
| `min`, `max` | number | Bounds, `int` and `float` only. `min` must not exceed `max`, and the default must lie inside. |
| `options` | array | A fixed list of values, `int` and `string` only, at most 64. Each item is a value or `{"value": ..., "label": "..."}`. The values are unique, have the type, lie within `min` and `max`, and the default is one of them. |

A string value is at most 1024 bytes, has no control characters, no space at either end and
no ` ;`, because `settings.ini` would not give the same text back. At most 32 settings per
mod.

- **Which value counts.** The stored value when it is valid for the type, within `min` and
  `max`, and among the `options` if there are some. Otherwise the default. The launcher and the
  script runtime use the same rule (`setting_value`), so a hand-edited out-of-range value
  reads as unset in both.
- **Game and installer.** The game and the launcher are lenient: an invalid or duplicate
  entry, an entry after the 32nd, or a `settings` that is not an array is skipped. The
  installer is strict and refuses the package for the first problem.
- **Setting the value by hand.** In `settings.ini` the key `mod-config.<folder>.<name>` is a
  line under a `[mod-config]` section, with the folder name, a dot and the setting name. With
  the example above and a mod folder `my-mod`:

  ```ini
  [mod-config]
  my-mod.speed = 4
  my-mod.mode = safe
  ```

  A boolean is `on` or `off` (`true`, `1`, `yes`, `false`, `0`, `no` also read). A value that
  is not valid for the type, outside `min` and `max`, or not among the `options` reads as the
  default, silently: nothing is logged and the file is not corrected.
- **In the launcher** (shown while the mod is switched on): a `bool` is an On/Off button; a
  setting with `options` is one button per option; an `int` or `float` without options has
  minus and plus buttons (step 1 for an `int`; for a `float` one twentieth of the range, or
  0.1 without both bounds), kept within `min` and `max`; a `string` without options is
  shown but **read-only** (the text says to edit `settings.ini`). When the folder name
  cannot be part of a settings key, a note says the settings cannot be edited.

```json
"settings": [
  { "name": "verbose", "type": "bool", "default": false, "label": "Verbose log" },
  { "name": "speed", "type": "int", "default": 2, "min": 1, "max": 5, "label": "Speed" },
  { "name": "mode", "type": "string", "default": "fast",
    "options": [ "fast", { "value": "safe", "label": "Safe" } ] }
]
```

## Panel

`panel` gives the mod its own page in the launcher's **Mods** screen: the mod's row gets a
**Panel** button, and Back returns to the list. Scripts do not run in the launcher (they start
with the game), so the page is declared here; a `status` item shows a value the mod's script
wrote during the last game session. Source: `port/include/fe10/mod_catalog.hpp`
(`parse_panel`, `parse_panel_values`) and `port/ui/mod_manager.cpp`.

```json
"panel": {
  "title": "Growth randomizer",
  "items": [
    { "type": "heading", "text": "Seed" },
    { "type": "text", "text": "Free text.\nA second line." },
    { "type": "setting", "name": "seed" },
    { "type": "status", "key": "last_seed", "label": "Last seed", "fallback": "not played yet" }
  ]
}
```

| Sub-key | Type | Meaning |
|---|---|---|
| `title` | string | Shown at the top of the page. Default: the mod's `name`. At most 64 bytes, no control characters. |
| `items` | array | What the page shows, in order. At most 64 items. |

| Item `type` | Other keys | Shows |
|---|---|---|
| `heading` | `text` (required, not empty) | A bold line. |
| `text` | `text` (required, not empty) | A paragraph. `\n` starts a new line. |
| `setting` | `name` (required) | The control of that setting, the same as in the mod's details. `name` must be a valid entry of the mod's `settings`. |
| `status` | `key` (required), `label`, `fallback` | `label` (default: the key), then the value of `key` from the status file, or `fallback` when there is none (an em dash when `fallback` is missing or empty). `key`: 1 to 64 of `A-Z a-z 0-9 _ -`. |

- **Text limits.** `text`, `label` and `fallback` are at most 1024 bytes with no control
  characters; only `text` of a `text` item may contain line feeds. Every string is shown as
  plain text (escaped): no markup, images or file paths. Unknown keys are ignored.
- **Game and installer.** The game ignores `panel`. The launcher is lenient and shows a
  warning in the mod's details: a `panel` that is not an object gives no panel; an invalid
  `title` gives the default; an `items` that is not an array gives an empty page; an invalid
  item (unknown `type`, missing or invalid text, a `setting` not among the valid settings, an
  invalid `key`, `label` or `fallback`, not an object) is skipped, and items after the 64th are
  not shown. The installer is strict and refuses the package for any of these.
- **Settings on the page** follow the rules of [Settings](#settings): they change and save
  the same `settings.ini` keys, and while the mod is switched off they show their value
  without controls and the page says to enable the mod.

### Status values file

The game side (the script module `fe10.ui`, [SCRIPTING.md](SCRIPTING.md)) writes
`<user dir>/mod-ui/<folder>.json`, where `<folder>` is the mod's folder name and the user
dir is the profile folder that holds `settings.ini`:

```json
{ "version": 1, "values": { "last_seed": "12345" } }
```

The launcher reads it each time the panel page opens and when the Mods screen is refreshed,
and checks it as untrusted:

- The whole file is ignored when it is above 64 KiB, is not valid JSON, its top level is not
  an object, `version` is not the number 1, or `values` is present and not an object.
- An entry is skipped when its key breaks the `key` rule above or its value is not a string
  of at most 256 bytes without control characters. At most 32 keys are kept (the first 32
  valid ones); a repeated key keeps its last value.
- A missing file means no values: every `status` item shows its fallback.

## Identity and IDs

- A mod whose manifest says `"default": false` starts switched off. To switch it on by hand,
  add `<folder> = on` under `[mods]` in `settings.ini` (or use the launcher's Mods screen):

  ```ini
  [mods]
  growth_randomizer = on
  ```

  `off` switches it off. The key is the folder name, not the package `id`.
- The **folder name** is the mod's identity for the user: `[mods] <folder> = on|off`, the
  chosen variant (`<folder>.variant`) and the saved order in `settings.ini` all use it. Keep
  the folder name the same between versions so the user's choices carry over.
- The **package ID** (`id`) is the name other manifests use in `dependencies`, `conflicts`
  and `load_order`. A reference is matched against package IDs first, then against folder
  names. Without an `id`, the folder name is the package ID.
- The launcher's installer names the folder after the package folder (or the ZIP or folder
  name when `mod.json` is at the package root), not after `id`. See below.
- Two mods with the same package ID both load; the launcher shows a warning.

## Dependencies, conflicts and order

**Dependencies.** A dependency is required unless `"optional": true`. `version` is a minimum
and is compared with the dependency's own `version` as dotted numbers: missing parts count
as 0 (`1.2` equals `1.2.0`) and text after the numbers (`-beta`) is ignored. A version that
starts with a letter, such as `v1.2`, compares as 0, so write plain digits. A dependency
without a `version` key accepts any version. Optional dependencies never block loading, but
an installed optional dependency still counts for [order](#order).

**Conflicts.** `conflicts` is a warning. When both mods are switched on and loadable, the
launcher shows "Conflicts with ..." on the mod that declares it. Both still load.

### Order

When two mods supply the same disc file, the one ranked higher wins. The rules, in this order:

1. The user's saved order (launcher **Mods** screen) always wins. A mod the user has placed
   ranks above every mod they have not placed.
2. Among the mods the user has not placed, a mod ranks **above** its dependencies and above
   the mods in its `load_order.after`, and **below** the mods in its `load_order.before`.
   Think of "after" as "loaded after, so it overrides".
3. Everything else keeps the legacy rules: for disc files, the later folder name
   alphabetically wins; for textures, a higher `priority` wins first, then the same
   alphabetical rule.

If the hints contradict each other (a cycle), the list order is used and the launcher shows
a warning. A reference to a mod that is not installed is skipped.

Example 1, dependency. `com.example.hd-portraits` depends on `com.example.base-pack`. Both
ship `files/Face/face_01.cms`. The user has not ordered either. The portraits mod ranks
above the base pack, so its `face_01.cms` is used.

Example 2, `load_order`. `com.example.fix` sets `"load_order": {"after": ["com.example.text"]}`
and `com.example.text` sets nothing. Both ship `files/Mess/e_common.m`. `fix` ranks above
`text`, so `fix`'s file is used. If the user later drags `text` to the top of the list in
the launcher, `text` wins, because the saved order beats the manifests.

## What makes a mod refuse to load

A mod with a blocking problem is not applied at all (no disc files, no textures). The
launcher shows the reason.

- `mod.json` cannot be read: invalid JSON, a top level that is not an object, or larger than
  1 MiB.
- `id` is present but invalid (wrong characters, too long, empty, not a string).
- `min_port_version` is higher than the port's version.
- `runtime` is not empty and names a script runtime this build does not have (an unknown
  name, another major version, a minor version above the port's, or a build made without the
  Luau runtime). The launcher shows "Needs the script runtime ...".
- A required dependency is not installed, is older than the `version` asked for, or cannot
  load itself (this follows chains).
- A required dependency (direct or indirect) is switched off in the launcher.

These are warnings only; the mod still loads: conflicts, duplicate package IDs and
contradictory `load_order`.

A mod is also not applied when the user switches it off, and for one launch when the user
chooses to play once without mods.

## ZIP packaging and the installer

The launcher installs a dropped folder or `.zip` (MODS.md, "Launcher mod manager"). Rules
taken from `port/ui/mod_install.cpp`:

- The package root holds `mod.json` or `mod.ini`. The root may be inside a single enclosing
  folder; folders starting with `.` and `__MACOSX` are ignored when looking for it. Two or
  more candidate folders and no manifest at the top is an error.
- The installed folder name (the mod's folder identity) is the enclosing folder's name, or the
  ZIP or source folder name when the manifest is at the root. Characters other than
  `A-Z a-z 0-9 - _ .` become `-`; leading `.` and `-` are removed; the name is cut to 128
  characters. It is not taken from `id`. Name the enclosing folder as you want the folder
  identity to be, and keep it between versions.
- ZIP: stored or deflated entries, single volume, ZIP32 (under 4 GiB), CRCs checked.
  Links, special files, repeated paths and unsafe paths (absolute, `..`) are refused. Limits:
  100,000 entries, 64 levels of folders, 32 GiB expanded.
- Every file and folder name must work on Windows, macOS and Linux: valid UTF-8, at most
  255 bytes, none of `/ \ : < > " | ? *` or control characters, no trailing dot or space, no
  Windows device names (`CON`, `NUL`, `COM1`, ...). A folder install refuses links the same
  way.
- `mod.json` checks by the installer: top level is an object; `id` valid if present; `name`,
  `version`, `author`, `description`, `min_port_version`, `update_url` are strings if present;
  `default` is a boolean; `priority` is an integer; `dependencies` and `conflicts` are arrays
  whose items are strings or objects with a string `id`; every `variants` item is a string or
  an object with a string `folder` (and string `label`), each folder a valid file name. It
  checks `settings` entry by entry (see [Settings](#settings)) and `panel` item by item (see
  [Panel](#panel)). It does not check `load_order`, `categories`, `runtime` or `min_port_version` against the port.
- A `mod.ini` is checked for lines that are too long (512 bytes), NUL bytes and variant names.
- An installed folder with the same name asks for a replace. The new package is checked and
  staged first; a failed check leaves the installed mod untouched. Settings are kept.
- Do not ship original game files. Include only files you made or changed.

## Differences from Dusklight's `mod.json`

[Dusklight](https://github.com/TwilitRealm/dusklight) (CC0) is the model for the format. The
points below were read from its source on 2026-12-14: `src/dusk/mods/loader/manifest.cpp`
(`load_manifest`, `parse_runtime`), `src/dusk/utilities.cpp` (`is_valid_mod_id`),
`src/dusk/mods/svc/overlay.cpp` and `src/dusk/mods/loader/natives.cpp`.

- Dusklight reads only `id`, `name`, `version`, `author`, `description`, `icon`, `banner`
  and `runtime`. The other keys of the table above are FE10 extensions that Dusklight ignores.
- Dusklight IDs allow `a-z 0-9 _ .` (no `-`). Here `-` is allowed too, so an ID with `-`
  is not portable to Dusklight.
- Dusklight's dependencies are service imports of native code, or the one service named by
  `runtime` (`"<service id>@<major>.<minor>"`), not manifest keys. It has no conflict or load
  order keys, and no user-defined order was found in its loader.
- Dusklight's folders are `res/`, `overlay/`, `textures/` and `lib/`. Here `files/` is the
  disc overlay, `overlay/` is accepted as an alias, `res/` holds the Luau files of a script
  mod ([SCRIPTING.md](SCRIPTING.md)), and there is no `lib/` (no native mods).
