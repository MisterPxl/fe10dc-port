# Mod package format: `mod.json`, `mod.ini` and the folder layout

Reference for mod authors. It describes what the code in `port/rvl-extra/settings.cpp`
(namespace `fe10::mods`), `port/include/fe10/json.hpp`, `port/rvl-extra/dvd_rvl.cpp` and
`port/ui/mod_install.cpp` does. The mod layer itself (settings, texture categories, launcher
screen) is in [MODS.md](MODS.md); the file system behind `files/` is in [VFS.md](VFS.md); a
practical guide per kind of mod is in [MODDING_GUIDE.md](MODDING_GUIDE.md). A ready-to-copy
package is in `mods/template_mod/`.

Status: this format is milestone M3.1 of [ROADMAP.md](ROADMAP.md). Checks so far
(2026-12-14, macOS ARM64, RFEE01 Rev 0): the six graphics suites pass, including the
catalog tests in `port/ui/launcher_tests.cpp` (`mod_manifests`) and the installer tests.
`FE10_VFS_SELFTEST` passes against the real FST. A 50-second fast-forward session loaded a
`mod.json` mod (a replaced stream file, a replaced `FE10Data.cms` under a differently cased
name, a new file under `overlay/`) and a `mod.ini` mod (a new file under `files/`), and
skipped a mod whose dependency is not installed. Not checked yet: the game itself opening a
mod-added file, a replaced stream being played, the launcher Mods screen with real packages,
and everything on Windows x64.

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
  <variant>/            only when the manifest lists variants: the three folders above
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
| `runtime` | string | empty | Stored. Reserved for the Luau runtime of M3.2. |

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

## Identity and IDs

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
  does not check `load_order`, `categories`, `runtime` or `min_port_version` against the port.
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
  disc overlay, `overlay/` is accepted as an alias, and there is no `res/` or `lib/`.
