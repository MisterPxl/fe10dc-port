# Template mod

A starting point for a Radiant Dawn script mod. Copy this folder, rename it, and edit
`mod.json` and `res/main.luau`. The package format is described in `docs/port/MOD_FORMAT.md`,
the script API in `docs/port/SCRIPTING.md`, and how to make each kind of mod in
`docs/port/MODDING_GUIDE.md`.

As shipped it is a working script mod: at start it logs one line (`fe10: mod
'<folder>' info: Template Mod 1.0.0 started ...` on stderr), declares one setting and
registers an `on_update` function that counts frames. It changes nothing in the game.

## What is here

- `mod.json`: the manifest, with every key shown. `"runtime": "fe10.luau@1"` makes it a
  script mod. Delete the keys you do not need.
- `res/main.luau`: the entry point. It runs once at start, in a sandboxed Luau VM. Other
  Luau files go next to it and are loaded with `require("./name")`.
- `files/`: the disc overlay. Put a changed file at the same path it has on the disc, for
  example `files/Mess/e_common.m`. The empty `.gitkeep` is ignored by the game. Delete the
  folder if the mod does not replace files.

## Before you use it

- Change `id` (lower case letters, digits, `.`, `_`, `-`; reverse-DNS is recommended),
  `name`, `author` and `description`.
- Add `dependencies`, `conflicts` or `load_order` entries only for real mods.
- `variants` is empty. To offer alternatives, list folder names, for example
  `["standard", {"folder": "bright", "label": "Bright"}]`, and move `files/`, `textures/`
  and `res/` into each variant folder.
- `categories` set to `"ignore"` makes the mod's textures follow only the mod's own
  switch. Leave it empty, as here, for an ordinary texture mod.
- `update_url` is stored and not used yet. To make a mod without a script, set `runtime` to
  `""` (or delete the key) and delete `res/`.

## Editor support

Point luau-lsp at `sdk/luau/fe10.d.luau` for completion and `--!strict` checking
(`sdk/luau/README.md`). The runtime does not need it.

## Rules

- Ship only files you made or changed. Never include original game files.
- Texture replacements go in `textures/` (see `docs/port/MODS.md`), not in `files/`.
- A script mod runs code on the user's machine, but only inside the sandbox described in
  `docs/port/SCRIPTING.md`: no files and no network except through the port's modules.

## Install

Zip the folder (or drop the folder) onto the launcher's Mods screen, or copy it into the
mods folder (Settings, General, Open folder, Mods). The folder name is the mod's identity in
`settings.ini`; keep it the same between versions.

## Tested

Copied into a mods folder as it is, this template started in a game session and logged its
start line (2026-12-14, macOS ARM64, RFEE01 Rev 0). It was not installed through the
launcher's Mods screen, and nothing was run on Windows.
