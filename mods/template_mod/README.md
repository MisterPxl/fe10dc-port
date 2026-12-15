# Template mod

A starting point for a Radiant Dawn mod package. Copy this folder, rename it, and edit
`mod.json`. The package format is described in `docs/port/MOD_FORMAT.md`; how to make
each kind of mod is in `docs/port/MODDING_GUIDE.md`.

## What is here

- `mod.json`: the manifest, with every key shown. Delete the keys you do not need. The
  dependency is optional, so this template loads even when no other mod is installed.
- `files/`: the disc overlay. Put a changed file at the same path it has on the disc, for
  example `files/Mess/e_common.m`. The empty `.gitkeep` is ignored by the game.

## Before you use it

- Change `id` (lower case letters, digits, `.`, `_`, `-`; reverse-DNS is recommended),
  `name`, `author` and `description`. Remove the example `dependencies`, `conflicts` and
  `load_order` entries or point them at real mods.
- `variants` is empty. To offer alternatives, list folder names, for example
  `["standard", {"folder": "bright", "label": "Bright"}]`, and move `files/` and
  `textures/` into each variant folder.
- `categories` set to `"ignore"` makes the mod's textures follow only the mod's own
  switch. Leave it empty, as here, for an ordinary texture mod.
- `update_url` and `runtime` are stored and not used yet.

## Rules

- Ship only files you made or changed. Never include original game files.
- Texture replacements go in `textures/` (see `docs/port/MODS.md`), not in `files/`.

## Install

Zip the folder (or drop the folder) onto the launcher's Mods screen, or copy it into the
mods folder (Settings, General, Open folder, Mods). The folder name is the mod's identity in
`settings.ini`; keep it the same between versions.
