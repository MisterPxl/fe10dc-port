# Luau SDK

Type definitions for script mods of the FE10 port. Write a mod in Luau, get completion and
`--!strict` checking in your editor. Guide for authors: [docs/port/SCRIPTING.md](../../docs/port/SCRIPTING.md).

Status: `fe10.d.luau` declares exactly the modules the runtime installs today: `fe10.log`,
`fe10.host`, `fe10.config`, `fe10.vfs`, `fe10.storage` and the changed `print`. It was written
by reading `port/mods/luau_runtime.cpp`, not by running a type checker. The verification
record of the runtime is in [docs/port/ROADMAP.md](../../docs/port/ROADMAP.md).

## Files

- `fe10.d.luau`: the definitions. Only `export type` declarations, `declare function print`
  and one `declare function require(name: "...")` overload per module, followed by a general
  `require(name: string): any` for the mod's own relative modules. It follows the pattern of
  Dusklight's `sdk/luau/dusklight.d.luau`.

## Use with VS Code and luau-lsp

1. Install the [luau-lsp](https://github.com/JohnnyMorganz/luau-lsp) extension.
2. Point it at the definitions file in the workspace settings
   (`.vscode/settings.json`). The setting is `luau-lsp.types.definitionFiles`. Newer versions
   of the extension take an object of name to path, older versions take an array of paths.
   Check which one your installed version expects in its settings page.

   ```json
   {
     "luau-lsp.platform.type": "standard",
     "luau-lsp.types.definitionFiles": { "fe10": "sdk/luau/fe10.d.luau" }
   }
   ```

   With an older version, use `"luau-lsp.types.definitionFiles": ["sdk/luau/fe10.d.luau"]`.
3. `luau-lsp.platform.type` is `standard`: the scripts run in the port's own VM, not in
   Roblox, so no Roblox globals should be loaded.
4. Start a mod from `sdk/examples/template_mod/` (copy the folder, rename it, edit `mod.json` and
   `res/main.luau`). Put `--!strict` on the first line of each script.

## Reference mod

`sdk/examples/growth_randomizer/` is a complete script mod written from the documentation: manifest
settings, the data and storage modules, a relative `require` and one `on_update`. Read it
after the template. See its README for what was tested.

## Not verified

- Whether luau-lsp accepts string-literal overloads of the built-in `require` in a
  definitions file was **not verified** here. Dusklight ships the same pattern, which is the
  only reason to expect it works. If the editor reports `require("fe10.log")` as `any` or as
  an error, the overloads are not being applied.
- A fallback (annotating the result of `require` with a type from this file) is **unverified**:
  it only works if luau-lsp makes the `export type` names of a definitions file reachable from
  scripts, and no luau-lsp documentation was consulted to confirm that. Do not rely on it
  until you have tried it in your own setup.
- The scripts do not depend on the definitions: the runtime ignores type annotations, and a
  mod runs the same with or without an editor setup.
