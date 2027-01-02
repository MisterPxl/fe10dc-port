# Campaign source format

Two formats exist. This page describes format 1, which Campaign Studio plays in the running game, then what changes in
[format 2](#format-2), made for campaigns that keep their army from chapter to chapter.

A campaign is a folder you can edit in a text editor. Start with
[The River Post](../../sdk/campaigns/river-post/campaign.json), an original two-chapter
example. The [C++ reader](../../port/campaign/campaign.cpp) checks the source without
a disc, a GPU or a running game. [Campaign Studio](../port/EDITOR.md) can write the
source and run the supported subset in a disposable Radiant Dawn session. A campaign in
format 2 can be [packaged, installed and played](#install-and-play) with its own saves.

## Try a change

From the repository root, with CMake 3.20+, a C++17 compiler, Ninja and Python 3 for tests,
run these commands. On Windows use the project's LLVM-MinGW toolchain with clang++.

```sh
cmake -S port/campaign -B build/campaign -G Ninja -DCMAKE_CXX_COMPILER=clang++
cmake --build build/campaign
ctest --test-dir build/campaign --output-on-failure --no-tests=error
build/campaign/fe10_campaign_check sdk/campaigns/river-post
build/campaign/fe10_campaign_check --fe10-limits sdk/campaigns/river-post
```

Copy the example into a working directory, for example `build/my-campaign`. Give it a new
`id` and `name`. In [crossing.json](../../sdk/campaigns/river-post/chapters/crossing.json)
change the courier's `x` from 0 to 1. Check the copy. Try 5 next. The map has five columns
numbered 0 through 4, so the checker reports
`chapters/crossing.json#/units/0/x: outside map width`.
For a third chapter, copy an existing chapter to `chapters/return.json`, change its name
and append `"return"` to the manifest's `chapters` array.

The CLI reports the first source error with a relative file name and a zero-based field
path, or a byte offset for malformed JSON. Exit 0 means the requested checks passed, 1
means a source or target error, and 2 means invalid command syntax. The optional target
pass reports all [known projection limits](../port/EDITOR_PLAN.md#engine-constraints).
It cannot prove a map is solvable, compile new tables or simulate the game.

The [JSON Schemas](../../sdk/campaigns/schema/) give field suggestions and check individual
documents. The repository's VS Code settings associate them with `sdk/campaigns/*/`.
For another location, associate the same three files by pattern in your workspace.
Keep the common schema beside them. Run the checker for duplicate keys, cross-file
references, file names, tile occupancy and target limits.

## Layout and identity

```text
campaign.json               project identity and play order
database.json               shared records
chapters/<id>.json          one file per listed chapter
files/<disc path>           optional VFS overlay
art/<name>.png              optional pictures that the database names (format 2)
art/<name>.wav              optional music that chapters name (format 2)
res/main.luau               required only with rules
res/<module>.luau           optional additional modules
```

- JSON uses UTF-8. A leading BOM is accepted. No duplicate keys, comments, unknown fields,
  trailing commas or implicit type conversions. All fields are required unless marked optional.
  Each JSON document is limited to 2 MiB, the total to 32 MiB and nesting to 64 levels.
- Text must contain something besides spaces, tabs or line breaks. NUL is forbidden.
  Use an integer literal from 0 to 2,147,483,647 for numeric values, with the narrower
  ranges below. The checker rejects fractions and exponent notation before rounding.
- IDs match `[a-z][a-z0-9_-]{0,63}`. The names `con`, `prn`, `aux`, `nul`, `com0` through
  `com9` and `lpt0` through `lpt9` are reserved. Display names can change independently.
  IDs are unique within each table, the play order or one chapter's deployments.
- References use IDs. Reordering database records preserves identity. An ID rename must update
  every reference. Keep a published campaign's ID stable across revisions.

## Manifest

```json
{
  "format": 1,
  "id": "river-post",
  "name": "The River Post",
  "revision": 1,
  "chapters": ["crossing", "beacon"]
}
```

| Field | Meaning |
|---|---|
| `format` | 1, or 2 for [format 2](#format-2). An incompatible document needs a new format number and a migration. |
| `id`, `name` | Stable project ID and display text. |
| `revision` | Positive content revision chosen by the author. Increment for a release. This alone gives no save compatibility guarantee. |
| `chapters` | Non-empty ordered list of unique chapter IDs. The first is the entry, victory advances to the next, the last ends the campaign. In format 2 a chapter can [go elsewhere](#ways-on). |
| `overlays` (optional) | Array of paths relative to `files/`. Each path is also its VFS destination. Those under `sprites/` are [pictures of the units](../port/UNIT_SPRITES.md#in-a-campaign). |
| `rules` (optional) | Object with `runtime` equal to `"fe10.luau@1"` and `modules`, a list of relative `.luau` paths under `res/` including exactly one `main.luau`. Only main is the entry point. |

Only listed files and the fixed JSON documents are inputs. For example, the
[full manifest](../../sdk/campaigns/river-post/campaign.json) declares `river/sign.txt`
and `main.luau`. Unlisted drafts are ignored. Both optional sections can be omitted.

Use forward slashes and exact case for all declared paths. Each component is 1–64 ASCII
letters, digits, dot, underscore or hyphen. Leading and trailing dots, reserved device stems,
empty components and paths longer than 240 bytes are rejected. The checker rejects duplicate
paths within each list using the [VFS key](../port/VFS.md), including ASCII case aliases.
Below the selected root, paths must reach regular files without symlinks or Windows reparse
points. Each module is limited to 4 MiB to match [Luau](../port/SCRIPTING.md#limits).

The checker examines local paths and module sizes. It never evaluates Luau, resolves
`require`, mounts an overlay or checks asset contents. Use a stable working tree. An
installer for untrusted archives still needs separate extraction and publication checks.

## Database

[database.json](../../sdk/campaigns/river-post/database.json) contains four arrays.
Each record has an `id` and a display `name`, plus the following fields.

| Array | Additional fields | Meaning |
|---|---|---|
| `classes` | `move` ≥ 0, optional `radiant` ID | Base movement before costs. The preset selects an RD actor and equipment. |
| `characters` | `class`, `hp` ≥ 1 | Class ID and starting HP. Multiple placements may use the same template. |
| `items` | `uses` ≥ 1, optional `radiant` ID | Initial charges per instance. A preset selects an RD effect. The array can be empty. |
| `terrain` | Optional `radiant` ID and [`look`](#terrain) | Terrain labels for painting the grid. The preset names an FE10 terrain, the look a ground texture for a flat map. Costs, collision and artwork are outside v1. |

Classes, characters and items may also have `base`: a record of the player's own disc, such as `JID_SNIPER`, `PID_IKE` or
`IID_SILVERBOW` (a few class names hold a `/`). The preview then uses that record instead of a preset. A character with a
`base` needs a class with one: the game shows the person's own name and looks, with the project's `hp` and the class's `move`.
An item with a `base` is that item, with its name, and the project's `uses`. The checker only checks the form of the name.

These are author values. For example, starting HP cannot simply be written to a
[PersonData](fe10data.md) base modifier. A target adapter must account for class bases,
gains and caps.

## Chapters

The file name supplies the chapter ID. A chapter contains six required fields, an optional scene, optional heights and optional scenery.

| Field | Contract |
|---|---|
| `name` | Display text. |
| `radiant` (optional) | Object with a portable `map` ID and nonnegative integers `x` and `y`. This is the RD scene tile corresponding to source tile (0, 0). |
| `map` | Non-empty rectangular array of non-empty rows of terrain IDs. Width and height follow from the rows. `map[y][x]` starts at the top left. X increases right and Y increases down. |
| `heights` (optional) | Rows of integers, the height of each tile corner in tenths of a tile, 0 to 100: `map` has W columns and H rows, so `heights` has H+1 rows of W+1 values, and `heights[y][x]` is the top left corner of tile (x, y). Neighbouring tiles share corners, so the ground has no gaps. Absent means level ground. |
| `props` (optional) | Scenery: `{"model":"house","x":0,"y":0,"turn":1}`. `x` and `y` are the top left tile of its footprint once turned, `turn` (optional, 0 to 3) counts quarter turns. `model` is a preset of the adapter, as for terrain, or `MAP/MODEL`, a model of a battle map of the disc such as `bmap0310/hors01`. `closed` (optional, `true` or `false`) keeps units on foot out of its tiles or lets them through; without it the piece follows the disc: closed when most of its tiles there are. The project never holds the model: the player's own disc gives it. |
| `units` | Initial placements, each with a chapter-local `id`, a `character` ID, `side` (`player`, `enemy`, `ally` or `other`), zero-based `x` and `y`, and an ordered `items` array of item IDs. Repeats create separate items. Require one or more players and one unit at most per tile. |
| `victory` | `{"kind":"reach","unit":"courier","x":4,"y":1}` names a player placement and an in-bounds tile. `{"kind":"rout"}` means clear all enemies and requires an initial enemy. |
| `defeat` | `{"kind":"unit_lost","unit":"courier"}` names a player placement. |
| `events` | Ordered dialogue lines. Each has `on` (`start`, `victory` or `defeat`; in format 2 also a [moment](#moments), and `intro` or `outro` for a [scene](#scenes)), `speaker` (database character ID) and plain `text`. An empty array is allowed. |

The intended event order is start lines after placement, then the matching outcome lines
before leaving the chapter. If both outcomes apply at the same check, defeat takes priority.
The two watch placements in [beacon.json](../../sdk/campaigns/river-post/chapters/beacon.json)
share a character and have distinct unit IDs. The speaker can be off-map. A repeated
placement ID across chapters implies no automatic carry-over of inventory or progress.
The [RD adapter](../port/EDITOR.md#projection-limits) handles the three triggers with
the native VM. It supports a single player, so both victory and loss can refer to that
unit unambiguously. Each chapter starts with its authored deployment.

For example, the first chapter's `"radiant": {"map":"bmap0101","x":15,"y":17}`
places Nell at source (0, 1) on RD (15, 18). Reaching source (4, 1) means ending an
action on RD (19, 18). Painting a source cell does not rewrite the 3D model of
that scene. The map ID `flat` asks the adapter to make a flat map of the chapter's grid
instead, ground included. `x` and `y` are then the margin around it, 1 or more.
A terrain `radiant` ID names an FE10 terrain preset. With the Radiant Dawn adapter, a
painted cell whose terrain has a preset gets that terrain's rules in the running game, such as
movement cost and bonuses. Terrain without a preset keeps what the scene has. The adapter's
presets are listed in [EDITOR.md](../port/EDITOR.md). Unknown preset IDs remain valid source IDs so
another adapter can implement them. The current preview refuses unsupported bindings.

## Format 2

Status on 2026-12-20: a campaign in format 2 can be checked, [built](#what-the-builder-makes), [packaged](#package), then
[installed and played](#install-and-play) from the launcher (Windows x64, Rev 1). Campaign Studio
[opens, edits and saves it](../port/EDITOR.md#format-2-projects) in **Layout** and **Scene**, plays one chapter at a time with **F5** and makes its package. The decision and its evidence are in
[EDITOR_PLAN.md](../port/EDITOR_PLAN.md#format-v2-after-spikes-2a-to-2d). Example:
[The River Post in format 2](../../sdk/campaigns/river-post-2/campaign.json). Schemas: `sdk/campaigns/schema/v2/`.

Everything above stays true, except what follows.

### Manifest

| Field | Meaning |
|---|---|
| `format` | 2 |
| `army` | Non-empty list of character IDs: those who last. Their level, items and death follow them through the campaign. |
| `gold` (optional) | What the army has at the start of the first chapter, 0 to 9999999. Absent: nothing. A chapter that is tried alone starts with it too. See [Shops](#shops). |
| `promotion` (optional) | `"items"`: nobody is promoted by gaining a level. See [Promotion](#promotion). |
| `flags` (optional) | List of story flag IDs. Saves know a flag by its **position**: add new ones at the end, never reorder or remove one in a published campaign. The checker cannot see the earlier version. |

### Database

Classes, characters and items have an optional `base` in place of `radiant`: the record of the player's own disc that the new one copies,
such as `JID_BLADE`, `PID_EDDIE` or `IID_IRONSWORD`. The other fields replace values of that copy. There is no hidden
equipment as in the format 1 presets: weapons are items. A draft may leave `base` out, `--fe10-limits` asks for it. The checker
does not know the disc, so it only checks the form of the name. Terrain keeps `radiant`, and can have [bonuses of its own](#terrain).

A record can also change some values of its copy. All these fields are optional, and format 1 has none of them. What is absent
stays as in the record of the disc.

| Record | Field | Meaning |
|---|---|---|
| character | `level` | Starting level, 1 or more. |
| character | `stats` | Starting values: `str`, `mag`, `skl`, `spd`, `lck`, `def`, `res`, `con`. Absolute, as `hp`, which stays outside. |
| character | `growths` | Percent for `hp`, `str`, `mag`, `skl`, `spd`, `lck`, `def`, `res`. |
| character | `ranks` | Weapon type to rank. |
| character | `portrait` | A picture of the project, `nell.png` for `art/nell.png`: the face everywhere in the game. See [Pictures](#pictures). |
| character | `model` | A recipe of the project, `nell.model` for `art/nell.model`, or a list of them: the battle model. See [Battle models](#battle-models) |
| character | `mouth`, `eyes` | Pictures with the frames that move over the `portrait`, and where they stand. See [Pictures](#pictures). |
| class | `caps` | Highest values of `hp`, `str`, `mag`, `skl`, `spd`, `lck`, `def`, `res`. |
| class | `promotes` | The ID of the class of this project that comes after it. See [Promotion](#promotion). |
| class | `gains` | What a unit gains as it is promoted **to** this class: the same names as `caps`, up to 127. |
| class | `sight` | How many tiles a unit sees in the [fog of war](#fog-of-war), 0 to 20. Absent: as the copied class. |
| class | `ranks` | Weapon type to **highest** rank. A type left out can no longer be used. Only types of the copied class, or of `looks`. |
| class | `looks` | Weapon type to a `JID_*` of the disc that fights with it: the models and motions of a unit with such a weapon in hand. See below. |
| class, character | `skills` | `SID_*` list in place of the skills the player sees on the copy. `[]` removes them all. Internal ones stay. `SID_KEYFREE` is one of those, which [opens locks](#doors), and the only one that can be named. `SID_GALLDRER` lets others [act again](#songs). |
| item | `might`, `hit`, `crit`, `weight` | Integers. Only when `base` is a weapon or a staff. |
| item | `price` | What a shop asks for a new one, with all its uses: a multiple of `uses`, at most 65535 for each. Absent: each use costs what it does in the copied record. See [Shops](#shops). |
| item | `icon` | A picture of the project, `knife.png` for `art/knife.png`: the icon everywhere in the game. See [Pictures](#pictures). |
| item | `rank` | Rank needed to use it. Only when `base` is a weapon or a staff. |
| item | `only` | The one character who can use this weapon. It replaces the owner of a personal weapon of the disc. See below. |
| item | `effective` | Kinds of units it is effective against, in place of those of the copy: `armor`, `horse`, `flier`, `beast`, `dragon`. Only when `base` is a weapon or a staff. |
| item | `classes` | The classes that this item can promote. Only when `base` is `IID_MASTERPROOF`, `IID_MASTERCROWN` or `IID_HOLYCROWN`. See [Promotion](#promotion). |
| item | `reaver` | `true`: the weapon turns the [triangle](#reaver) around. Only when `base` is a sword, a lance, an axe or a tome. |
| item | `effect` | What the weapon does beside its numbers: `drains`, `pierces`, `halves` or `backfires`. For a staff, `enrages` when `base` is `IID_SLEEP`, `warps` when it is `IID_RESCUE`, or one that starts with `raises-` when it is `IID_MSHIELD`. See [Effects](#effects). |
| item | `magic` | `true`: the weapon strikes as [magic](#magic). Only when `base` is a sword, a lance, an axe, a bow or a knife. |

A staff heals like its `base`: `IID_LIVE` 10 HP, `IID_RELIVE` 20 and `IID_RECOVER` all, plus the magic of the user. Its `might` changes nothing.
Seen in the game (2026-12-26, macOS ARM64, Rev 0): `tools/port/script_checks/staves/check.sh NEW_FOLDER`.

The copies of the other staves do what those of the disc do. Seen in the game (2026-12-28, macOS ARM64, Rev 0) with
`tools/port/script_checks/rods/check.sh NEW_FOLDER`: `IID_SILENCE`, `IID_SLEEP`, `IID_RESCUE`, `IID_HAMMERNE`, `IID_MSHIELD` (Ward),
`IID_REBLOW` (Physic), `IID_RESERVE` (Fortify), `IID_UNLOCK` on a door and `IID_REST` (Restore), and the far tomes
`IID_THUNDERSTORM` (Bolting) and `IID_PURGE`. An enemy uses a copy of `IID_SILENCE` or `IID_SLEEP` by itself.
Two rules of the disc show there: Silence and Sleep last five turns, and whoever carries Restore is cured as their turn starts.
`IID_TORCH` has no entry in the menu on a map without fog; with [fog](#fog-of-war) it works. Not tried: `IID_REWARP`, `IID_ELSILENCE`, `IID_ELSLEEP`, and the far tomes in the hands of an enemy.

<a id="promotion"></a>**Promotion.** A copied class comes with the next class of the disc: its name, caps and looks are not those of the project. `promotes` gives the project its own lines:

```json
"classes": [{"id": "cadet", "name": "Cadet", "move": 5, "base": "JID_BLADE", "promotes": "duelist"},
            {"id": "duelist", "name": "Duelist", "move": 6, "base": "JID_SWORDMASTER", "gains": {"hp": 5, "skl": 3, "def": 1}}],
"items": [{"id": "crest", "name": "Crest", "uses": 1, "base": "IID_MASTERPROOF", "classes": ["cadet"]}]
```

- As soon as one class has `promotes`, a class without it is the last of its line. Without any, all classes keep the next class of the disc, as before.
- `SID_EVENT_CC` keeps a class of the disc from being promoted other than by the story: `JID_BRAVE`, `JID_ROGUE`, `JID_LIGHTMAGE`, `JID_LIGHTSAGE`. A copy with `promotes` loses it.
- `gains` are those of the class a unit becomes. What is absent stays as in the copied class. The game also adds the difference where the unit is below the bases of its new class, gives it at least the first weapon ranks of that class, and starts again at level 1.
- An item that promotes works from level 10. Without `classes`, for every class that has a next one. The tiers of the disc no longer count: a Master Seal also promotes a copy of a class of its second tier.
- A unit is also promoted by itself at the level after 20, as on the disc. `"promotion": "items"` in `campaign.json` ends that: level 20 is then the last one, until an item is used.
- A member of the army that copies a person with battle models of their own needs one for each class of the line. The builder says which one is missing.
- Seen in the game (2026-12-28, macOS ARM64, Rev 0): `tools/port/script_checks/promotions/check.sh NEW_FOLDER`. Used and refused, both ways at level 20, the new class in the next chapter and in an animated fight. A class with a new weapon type after its promotion fights with it, seen with the 26 lines of a private campaign. Not tried: the crowns, and a promotion at the base.

<a id="beasts"></a>Beasts. The laguz of the disc have two classes, a person and what it turns into. A class can copy the second one, and is then a beast for good:

```json
"classes": [{"id": "dragon", "name": "Fire Dragon", "move": 6, "base": "JID_REDDRAGON", "caps": {"hp": 127}, "skills": []}],
"characters": [{"id": "wyrm", "name": "Wyrm", "class": "dragon", "hp": 120, "base": "PID_GOLDOA_RED", "level": 20, "stats": {"str": 17}}],
"items": [{"id": "flame", "name": "Flame", "uses": 99, "base": "IID_REDBREATH1", "might": 10, "hit": 100}]
```

- There is no gauge, no other form and no command to transform, and the statistics are those of the project: the disc doubles them for a beast, the copy does not. The weapon type is `strike`.
- The unit has to carry its claws or its breath, a copy of an item such as `IID_REDBREATH1`, `IID_WHITEBREATH1`, `IID_BLACKBREATH1`, `IID_TIGERFANG1`, `IID_NAIL1`, `IID_WOLFFANG1` or `IID_CLAW1`. Nobody is born with it, unlike on the disc. It is never used up, and has the attribute `valuable` of the disc's treasures.
  A breath reaches 1 to 2 tiles. That of a white dragon counts the magic.
- The `base` of the character is somebody of the person's class: `PID_GOLDOA_RED`, `PID_GOLDOA_WHITE`, `PID_GOON_TIGER`, `PID_GOON_CAT`, `PID_PHOENICIS` for a hawk.
- `effective` against `dragon` works on them (played with a dragon; not tried for `beast`).
- A beast has 20 levels like the other classes, not the 40 of the laguz.
- A class cannot copy the person's class of a laguz. A heron can be copied like the others, which was not tried in the game; its [song](#songs) is a skill that any class can have.

Seen in the running game (2026-12-31, macOS ARM64, Rev 0): `tools/port/script_checks/beasts/check.sh NEW_FOLDER`, with the player and the computer, near and over a tile, and in animated battles; a black dragon, a cat, a wolf and a hawk also fought. Not tried: a beast that gains a level, Windows, Rev 1.

<a id="songs"></a>Whoever has `SID_GALLDRER` in its `skills`, or in those of its class, lets others act again, as a bard or a dancer of the GBA games. The song of the herons is only this skill:

- Next to an ally of the player who has acted in this turn, its menu says **Galdr**, with **Vigor** in it. The ally that the player chooses walks and acts once more. Nobody to sing for: no entry.
- The song is the singer's action, gives it 10 experience, and can be sung in each turn. It needs no weapon, no item and no transformation.
- Seen in the game (2026-12-27, macOS ARM64, Rev 0): `tools/port/script_checks/songs/check.sh NEW_FOLDER`. Not tried: the skill on a unit that the computer plays, and with `SID_BLESSING`.

Weapon types are `sword`, `lance`, `axe`, `bow`, `knife`, `strike`, `fire`, `thunder`, `wind`, `light`, `dark` and `staff`.
Ranks are `E`, `D`, `C`, `B`, `A`, `S` and `SS`. The game gives the class's starting rank first. A rank of the character then
replaces it, never above the highest of the class. A unit placed with a weapon above its rank gets the rank of that weapon.

`only` uses the letters of the disc's personal weapons: the attribute `eqA` of an item goes with the hidden skill `SID_EQ_A` of a person. The game has nine, `A` to `I`. A project can have up to nine
such characters, fewer when it copies a person or an item of the disc that already has a letter: that one keeps it. Several weapons of one character share a letter. Anybody may carry the weapon; only its owner can
attack with it. The rank is still needed. Seen in the running game (2026-12-25, macOS ARM64, Rev 0, `tools/port/script_checks/walls/check.sh`). An effective weapon counts its might and the bonus of the triangle three times, as on the disc; the
[rules of the GBA games](../port/GBA_RULES.md) make it two.

<a id="reaver"></a>With `reaver`, a weapon wins where it would lose and loses where it would win, by 1 damage and 10 hit as always. That is so whoever attacks, and for both sides. Two such weapons against each other: the usual triangle.
Radiant Dawn has no such weapon, but its fights still know the attribute, `revatr`. The [rules of the GBA games](../port/GBA_RULES.md) double the turned triangle, to 2 damage and 30 hit. The arrows next to the weapons before and during a fight are turned too. The help of the item does not say it.
Seen in the running game (2026-12-28, macOS ARM64, Rev 0, swords and axes): `tools/port/script_checks/triangle/check.sh NEW_FOLDER`. Not tried: tomes, and whether the computer chooses its targets with it.

<a id="effects"></a>With `effect`, a weapon does something beside its numbers. Without the field, a copy of a tome that drains still drains; with another effect it no longer does. The poison of a `base` stays.

- `drains`: who strikes gets the damage as HP. This is the Nosferatu of the disc (`IID_RESIRE`, a light tome); any weapon can have it.
- `pierces`: neither the defense nor the resistance of the target counts. The `might` is in the attack as always, and the game counts a might of 0 as 1.
- `halves`: takes half of the HP that the target had when the fight started, rounded up, whatever the might, and the statistics. The triangle still changes its hit rate. It is never a critical hit. A second strike in the same fight takes as much again.
- `backfires`: a strike that hits can take the HP of its user in place of the target's, with the whole damage, that of a critical hit too. It happens 31 times in 100, less one for each point of luck of the user: never from 31 on. The user can die of it. The target takes nothing, and the game says "No damage". The weapon is used up as always.

These effects are for a staff, and replace what the copied one does:

- `enrages` (`base` is `IID_SLEEP`): the target attacks anybody within reach, friend or foe, or goes to the nearest one, for five turns. The player cannot give orders to such a unit: it acts when the phase of its side ends, or in the turn of the computer. The staff hits as Sleep does, an enemy uses it by itself, and what cures Sleep cures it.
  It uses the status Shock of the disc, with its icon and its place in the save, and a mark in two bits of the unit (+0x112) that the game does not use. In a project with such a staff the status is called Berserk everywhere, also when a mastery skill of the disc gives the real Shock.
- `warps` (`base` is `IID_RESCUE`): sends an ally next to the user to a free tile that the ally could enter, as far as half of the magic of the user, from 5 to 20 tiles. The computer never uses it.
- `raises-attack`, `raises-defense`, `raises-critical` and `raises-avoid` (`base` is `IID_MSHIELD`): 10 more for an ally next to the user until the next phase of its side starts, so also when the enemies attack. The defense counts against every weapon, tomes too.
  Only a unit with [`SID_GALLDRER`](#songs) can use such an item, with the rank of a staff that it asks for: give it `"rank": "E"`. These are the rings of the bard and the dancer in The Blazing Blade, with the numbers of its code.
  One of them ends another, and every other status but the light of a torch and the barrier of a staff; every status ends it. No icon on the map shows it, only the numbers of a fight. It is kept in two fields of the unit (+0x112) that the save has.

Seen in the running game (2026-12-29, macOS ARM64, Rev 0): `tools/port/script_checks/fury/check.sh NEW_FOLDER`: an enemy that attacks another enemy, one of the player's units enraged by an enemy, five turns each, Restore against it, and an ally sent to a tile. Not tried: a Battle Save while it lasts, and an allied unit.
What raises a number: 2026-12-31, `rings/check.sh`, for the player and in the phase of the enemies, with and without the rules of the GBA games. Not tried: a Battle Save while it lasts, a unit of the side `ally`, and Windows. The `item` of an `area`: the same day, `hidden/check.sh`.

<a id="magic"></a>With `magic`, a weapon counts half of the strength of its user, rounded down, strikes the resistance of the target and not its defense, and is never a critical hit. So it is at any distance. It can have an `effect` too: `drains` makes the Runesword of the GBA games. Its rank, its triangle and who can use it stay those of its type.

The numbers of the window before the fight are those of the fight; it does not warn of a weapon that backfires. `drains` is an attribute of the disc (`resire`); the others and `magic` are done by the host, after the rules of the scripts, so a mod's `on_forecast` does not see them and cannot change them; `on_strike` and `on_damage` come later and can. A strike that backfires has the damage 0 in `on_strike`, and `on_counter` gets what its user takes.
The help of the item does not say any of this.
Seen in the running game (2026-12-28, macOS ARM64, Rev 0): `tools/port/script_checks/tomes/check.sh NEW_FOLDER`, with dark tomes and a sword, for who attacks and who answers, for the player and for an enemy, with and without the rules of the GBA games. Not tried: an ally of the computer, ballistae, and the animated battles.
`magic` and `backfires`, seen in the running game (2026-12-29, macOS ARM64, Rev 0): `tools/port/script_checks/weapons/check.sh NEW_FOLDER`, with swords and axes, for the player and for an enemy, with and without the rules of the GBA games, and in animated battles. Every roll is low there, so how often a weapon backfires was not measured. Not tried: lances, bows and knives, and whether the computer chooses its targets with either.

```json
{"id": "runner", "name": "Runner", "move": 6, "base": "JID_BLADE",
 "caps": {"hp": 50, "spd": 30}, "ranks": {"sword": "A"}, "skills": []}
{"id": "nell", "name": "Nell", "class": "runner", "hp": 24, "base": "PID_EDDIE",
 "level": 3, "stats": {"str": 9, "con": 8}, "growths": {"spd": 70}, "ranks": {"sword": "C"}}
```

Each field was seen to act in the running game (2026-12-22, macOS ARM64, Rev 0): `tools/port/script_checks/values/check.sh NEW_FOLDER`.
What the game does with them, to know before balancing a chapter:

- A statistic at its cap is not rolled at a level-up.
- The skills of a class count too: a class with `"skills": []` made from the Myrmidon loses its critical bonus of 5.
- The scene in Campaign Studio shows the units without these values. **F5** and the package use them.

There is no field for the range or the price of an item, or for the base values and growths of a class.

`looks` gives a class a weapon type that its `base` does not have. No rider of the disc without wings has both sword and lance, for
instance: the model of the sword rider has no motion with a lance. This one becomes the lance rider when it takes a lance:

```json
{"id": "cavalier", "name": "Cavalier", "move": 7, "base": "JID_SWORDKNIGHT",
 "ranks": {"sword": "A", "lance": "A"}, "looks": {"lance": "JID_LANCEKNIGHT"}}
```

- Each type of `looks` needs its rank in `ranks`. The first rank, for a character without one, is that of the other class.
- Only the look changes: movement, statistics, skills and the kind of unit stay those of `base`. Choose a class of the same kind.
- The map model changes when the weapon does: in the menu or before a fight. It keeps the colors of the character
  when the other class has them too: the disc has `AID_KINGHT_SW_Cr` and `AID_KINGHT_SP_Cr` for the riders of Crimea.
- The scene in Campaign Studio shows the look of `base`. **F5** and the package show the others.

Seen in the running game (2026-12-22, macOS ARM64, Rev 0), with battle scenes and with map animations: `tools/port/script_checks/looks/check.sh NEW_FOLDER`.
Not tried: a weapon that breaks, an enemy with two types, a class on foot with the look of a rider, Windows.

### Terrain

A terrain with a `radiant` preset can change its bonuses and its costs. All fields are optional; what is absent stays as in the preset.

| Field | Meaning |
|---|---|
| `avoid`, `def`, `res` | Added to a unit that stands on the tile, in a fight and in its forecast. |
| `heal` | Percent of its highest HP that a unit there gets back at the start of its side's turn. |
| `fight` | The 3D scene of a fight against a unit that stands on the tile: `plain`, `forest`, `mountain`, `cliff`, `river`, `bridge`, `marsh`, `desert`, `snow`, `village`, `town`, `rampart`, `hall` or `cave`. |
| `look` | The ground texture on a flat map, one of the list below. |
| `costs` | What a unit pays to enter the tile, by the kind of its class: `foot`, `armor`, `mage`, `rider`, `flier`, `thief`, `brigand`. 0: it cannot enter. |

```json
{"id": "forest", "name": "Forest", "radiant": "bushes", "avoid": 20, "def": 1}
{"id": "fort", "name": "Fort", "radiant": "paved", "avoid": 20, "def": 2, "heal": 20}
{"id": "mountain", "name": "Mountain", "radiant": "cliff", "avoid": 30, "def": 1, "costs": {"foot": 4, "rider": 0, "brigand": 3}}
{"id": "floor", "name": "Temple floor", "radiant": "paved", "fight": "hall", "look": "slabs"}
{"id": "snow", "name": "Snow", "radiant": "sand", "look": "snow", "fight": "snow"}
```

- The kind of a class is that of its `base`: `brigand` is the Bandit alone, `thief` also the Rogue and the Assassin, `mage` also those who heal, `rider` everyone on a horse.
  Laguz, dragons and villagers keep the costs of the preset.
- Costs separate the rules of a terrain from its look: a mountain that units climb takes the preset `cliff`, a river that they cross `deep`.
  Without `costs` only fliers enter both presets, and on `cliff` they cannot stop.
- `costs` that let somebody walk also let units, the goal and visits stand there. The checker does not compare the kind of a unit with the costs of its tile.

- The game's terrain window shows the project's `name` for such a terrain, and its numbers. The name follows the rule of the others: 1 to 18 plain ASCII characters.
  Without any of these fields, or with `look` alone, it still shows the name of the preset.
- **Looks.** The ground of a flat map is a texture of the game's own maps, read from the player's disc when the map is built. Without `look` it is that of the
  preset: `plain` grass, `paved` cobbles, `shallows` water, `sand` sand, `bushes` leaves, `marsh` swamp, `deep` water-deep, `cliff` rock. The values are:
  `grass`, `grass-stony`, `grass-dry`, `straw`, `field`, `leaves`, `leaves-yellow`, `leaves-dark`, `earth`, `earth-dark`, `earth-red`, `dust`, `gravel`, `rubble`, `cobbles`, `cobbles-light`, `cobbles-grass`, `bricks`, `slabs`, `slabs-dark`, `sand`, `sand-flat`, `rock`, `rock-dark`, `rock-brown`, `rock-pale`, `snow`, `snow-patches`, `embers`, `ash`, `water`, `water-deep`, `water-dark`, `water-muddy`, `swamp`.
  A look is only a picture: the terrain keeps the rules, the name and the scene of a fight of its preset. It does not count for the 20 terrains below.
  It changes nothing on `bmap0101`. Format 1 has this field too.
- **Fights.** With battle scenes on, a fight takes place where the attacked unit stands, as in the game: an archer in the open who shoots at somebody
  in a wood fights in the wood. The scenes are those of the disc. Without `fight` a flat map takes the scene of the preset: `plain` plain, `paved` town,
  `shallows` and `deep` river, `sand` desert, `bushes` forest, `marsh` marsh, `cliff` mountain. A bridge has its own scene, and stairs that of `plain`.
  On `bmap0101` every fight is in its town, except on a terrain with `fight`.
- Units that fly have a second set of bonuses in the game. It stays that of the preset, 0 for all of them; healing counts for them too (from the code, not tested).
- For Radiant Dawn (`--fe10-limits`): 100 at most for each bonus, 20 for each cost, and 20 terrains with any of these fields but `look` in a campaign.
- The scene in Campaign Studio does not have the bonuses. **F5** and the package do.

Seen in the running game (2026-12-22, macOS ARM64, Rev 0): `tools/port/script_checks/terrain/check.sh NEW_FOLDER`.
The fourteen scenes were (2026-12-25, same platform): `tools/port/script_checks/fights/check.sh NEW_FOLDER`.

### Units

A player unit has one more field, `deploy`:

| `deploy` | Other fields | Meaning |
|---|---|---|
| `join` | `character`, `items` | Joins the army here, with these items. Once per character. |
| `forced` | `character` | A member of the army who must stand here, with the items it has. If it is dead, the place is free. |
| `free` | none | The first living member who is not on the map takes the place, in the order they joined. It may stay empty. With [preparations](#preparations), the player chooses. |

The character of a `join` or `forced` unit is in `army`. Each of the three can have a [`turn`](#arrivals). Enemy, ally and other units are as in format 1, with an optional [`ai`](#behaviour) and [`turn`](#arrivals), and with characters outside
the army, except one that [joins in a talk](#talks-that-recruit). A chapter needs at least one `join` or `forced` unit.

### Victory, defeat and events

| Victory | Meaning |
|---|---|
| `{"kind": "rout"}` | No enemy left on the map. Those who [arrive later](#arrivals) do not count. |
| `{"kind": "seize", "unit": "courier", "x": 1, "y": 0}` | The unit chooses Seize on the tile. |
| `{"kind": "arrive", "unit": "courier", "x": 4, "y": 1}` | The unit chooses Arrive on the tile. |
| `{"kind": "escape", "unit": "courier", "x": 4, "y": 1}` | The unit chooses Escape on the tile. Any player unit may leave there before it: it is off the map until the next chapter. |
| `{"kind": "boss", "unit": "sentry"}` | This enemy falls, whoever else still stands. No other unit of the chapter has its character. It may [arrive later](#arrivals). |
| `{"kind": "survive", "turns": 8}` | Won as turn 9 starts. 1 to 98. |

The defeat names a unit, and can have two more fields:

```json
"defeat": {"kind": "unit_lost", "unit": "courier", "others": ["guide"], "turns": 10}
```

- `unit` is a player unit who is there from the start, so the player always has somebody on the map.
- `others`: up to three more units, the player's or of the side `ally` or `other`. The chapter is lost when one of them dies. They may arrive later. One that is not the player's has a character that nobody else has in the chapter.
- `turns`: the last turn, 1 to 98. The chapter is lost as the next one starts. It must be longer than a `survive`, and the unit of the victory must come before its end.

The unit of an `escape` is one that the defeat names, there from the start: whoever must leave last stands on the map until then. Such a chapter has no `free` place with a `turn`, because the game
would give it to somebody who has left. The `defeat` lines are said for every defeat.

Each was seen in the running game (2026-12-22, macOS ARM64, Rev 0): `tools/port/script_checks/goals/check.sh NEW_FOLDER`. Not tried: a unit that leaves while it carries another.

`reach` is gone. Every victory can have `"set": ["flag", ...]`, the flags it sets, and `"item": "lamp"`, an item
for the `unit` of the defeat: it comes after the `victory` lines and before the `outro`. An event can have `"if": "flag"`: its line shows only
when the flag is set. With `"unless": "flag"` it shows only when that flag is not set. With both, both must hold.

**No dead end.** The unit of an objective or of a defeat must be alive. If a character could have died in an earlier
chapter, the checker refuses to make the chapter depend on it: `#/defeat/unit: ivo may have died before`. A character is safe
in a chapter when the `defeat` names it, or when it cannot be on the map (no unit for it and no free place).

### Ways on

`next` on a chapter lists where its victory can lead. The first way whose conditions all hold is taken. When none does, the next chapter of `chapters` follows, as without the field.

```json
"next": [
  {"to": "badon", "flags": {"of": ["guard_1_fell", "guard_2_fell", "guard_3_fell"], "most": 2},
   "ask": {"text": "Look for the pirates?", "yes": "Find them", "no": "Go on"}},
  {"to": "coast"}
]
```

| Field | The way is open when |
|---|---|
| `to` | A later chapter of `chapters`. A way never leads back. |
| `end` | `true`, in place of `to`: the campaign ends here. Every way has one of the two. |
| `if`, `unless` | This flag of the campaign is set, or is not. |
| `flags` | At most `most` of the flags in `of` are set: "two of the three guards live". `most` is less than their number. |
| `turns` | The chapter was won in this many turns at most. |
| `levels` | The levels of those in `of` who are alive add up to `least` or more. |
| `gained` | Those in `of` have gained more levels since they joined than those in `above`. A promotion counts 20. |
| `ask` | The player says yes. `text` has 1 to 200 characters, `yes` and `no` (optional) are the two answers. Asked last, only when the rest holds. |

- A way with only `to` or `end` is always open: nothing may come after it. Use it to skip a side chapter that is next in the list.
- **Two routes** in one campaign: a question leads to the first chapter of the one or the other, and the last chapter of the first route has `"next": [{"end": true}]`. The last chapter of the list ends the campaign without it.
- The number in the title, "Ch.5", counts along the ways: one more than the highest number of the chapters that lead there. So two routes count apart.
- Every chapter must have a way that leads to it. The checker names one that has none.
- Each chapter is checked against the ways that lead there: a character may join in either of two chapters that exclude each other, but only once on any one way. Who joined on only some of the ways is absent on the others, as if fallen: a `forced` place stays free.
- A [visit](#places) can set flags as well: `"set": ["merchant_met"]`.
- For two versions of a chapter (another boss, another story), write two chapters and two ways with `if` and `unless`.
- The question comes after the `outro`, on a black screen, and cannot be skipped. **Limit:** after a story skipped with START whose last text is a plain window, without portraits, the screen stays black until one press. The same happens at the end of a chapter without a question.
- Experience is not counted, only levels: "700 points in this chapter" cannot be written.
- Seen in the game (2026-12-28, macOS ARM64, Rev 0): `tools/port/script_checks/ways/check.sh NEW_FOLDER`, twelve chapters with yes, no, a flag, counted flags, turns, levels and levels gained. Not run: Windows, Rev 1, a promotion among the levels gained.

### Departures

`"depart": ["ivo", "mara"]` on a chapter names members of the army who leave it for good after the victory and the `outro`, whatever way follows. They take
their items along; the gold and the convoy stay.

- They must have joined, in this chapter or before, on some way that leads here. Whoever did not come, or has fallen, is passed over.
- From then on they cannot be placed, and they are not in the ending, which shows only those still in the army.
- A person who comes back later with other values is a second character of the database: another ID, the same name.
- The scripts of the disc do the same for those who leave for good (`UnitTransferToForceByPID` with force 7, for example in `C0205`).
- Seen in the game (2026-12-28, macOS ARM64, Rev 0): `tools/port/script_checks/routes/check.sh NEW_FOLDER`, two routes after a common chapter. The leavers are gone in the
  chapters after it, also after a quit and a save, and the first route ends the campaign with the chapters of the other after it in the list. Not run: Windows, Rev 1.

### Preparations

With `"preparations": true` in the chapter, the battle preparations of the game open before the battle:

```json
"radiant": {"map": "flat", "x": 8, "y": 5},
"preparations": true,
"units": [
  {"id": "courier", "character": "nell", "side": "player", "deploy": "forced", "x": 1, "y": 3},
  {"id": "second", "side": "player", "deploy": "free", "x": 0, "y": 3}
]
```

- **`free`** places without a `turn` are the player's choice, under Choose Units. Until then the first living members stand there, as without preparations. The player may leave some empty, and trade the tiles of
  those who come under Reposition.
- **`forced` and `join`** units without a `turn` must come and stay on their tile, as the leaders of the disc's chapters do.
- A `forced` unit with a `turn` is in the list in red: nobody can choose it, and it comes at its turn. A `free` place with a `turn` takes the first member whom the player left out.
- The `intro` comes before the preparations, the lines and walks of `start` after them.
- The menu has Items, Conditions, Options and Save too. A save made there opens them again with the same choice, and so does **Restart**.
- `false` is refused: leave the field out. There is no base.

In Campaign Studio: **Battle preparations**, in the goal of the chapter.

Seen in the running game (2026-12-27, macOS ARM64, Rev 0): `tools/port/script_checks/preparations/check.sh NEW_FOLDER`. Items, Conditions and Options were not opened there.

### Fog of war

With `fog` in the chapter, enemies show only where a unit of the player or of an ally sees them. The rest of the map is dark.

```json
"fog": {"turn": 3}
```

- `turn`, 1 to 98, is the turn that starts with fog. It stays until the end of the chapter. With 1 it is there before anybody stands on the map.
  At a later turn it comes first: whoever arrives at that turn and is not seen stays hidden, and a [moment](#moments) of the turn can speak about it.
- How far a unit sees is a number of its class, `sight`. On the disc most classes on foot have 3, armors and riders 2, thieves 4, assassins 5. Two units see for each other.
- A copy of `IID_JACKLIGHT` lights the way of who uses it by 4 tiles, one less each turn. A copy of the staff `IID_TORCH` shows 2 more in hand, and lights more of the map when it is used.
- The tiles in the dark have 90/255 of their light. Before the fog comes, only the margin of the map is that dark.
- There is no fog that goes away, and none that one enemy brings.

In Campaign Studio: **Fog of war**, in the goal of the chapter, and **Sight in the fog** of a class. The scene there stays clear.

Seen in the running game (2026-12-31, macOS ARM64, Rev 0): `tools/port/script_checks/fog/check.sh NEW_FOLDER`, and 13 chapters of a larger campaign for some turns against the computer. Not tried: a Battle Save
in the fog, Windows, Rev 1.

### Behaviour

`ai` says what an enemy, ally or other unit does in its turn. A player unit has none.

| `ai` | Effect |
|---|---|
| `advance` | Attacks an opponent it can reach, or else walks to the nearest one. The same as no `ai`. |
| `near` | Stays until an opponent is within twice its movement plus the range of its weapon, then acts as `advance`. |
| `wait` | Stays until it can reach an opponent in this turn, then attacks. |
| `hold` | Never leaves its tile. Attacks from there. |
| `raid` | Attacks an opponent it can reach, or else goes to the nearest [visit](#places) with `destroyable` and destroys it as it gets there. When none is left, or none can be reached, it walks to the nearest opponent. |
| `idle` | Never acts. It strikes back. |
| `walk` | Attacks an opponent it can reach, or else walks to the tile `to` and stays there. |

```json
{"id": "sentry", "character": "watch", "side": "enemy", "x": 3, "y": 0, "items": ["hatchet"], "ai": "hold"}
{"id": "scout", "character": "watch", "side": "enemy", "x": 4, "y": 0, "items": ["hatchet"], "ai": "walk", "to": {"x": 2, "y": 1}}
```

`drop` names one of the unit's `items`: whoever defeats it gets that item. Without it the unit leaves nothing. A player unit has none.

`to` is a tile of the chapter. `walk` needs it and no other `ai` takes it. If somebody else stands on that tile, the unit stops beside it. The checker does not
say whether the unit can get there. A campaign has room for 40 different tiles, counted in each chapter (`--fe10-limits`).

Each was seen in the running game (2026-12-22, `walk` on 2026-12-23 and also after a Battle Save; macOS ARM64, Rev 0): `tools/port/script_checks/behaviour/check.sh NEW_FOLDER`.

What the game does besides, for every unit it plays:

- **A healer** that carries only a staff that heals uses it on its own side: `advance` and `wait` walk to a wounded unit in reach, `hold` heals from its tile, `idle` does nothing.
- **A wounded unit** (below 30 % of its HP) uses the healing item it carries that fits best. Without one it walks to a healer. `hold` uses its item, but stays on its tile; `idle` does neither, and can still be healed.
- **A key** is only carried, as by the enemies of the disc: no `ai` opens a chest or a door.

Seen in the game (2026-12-27, macOS ARM64, Rev 0): `tools/port/script_checks/healers/check.sh NEW_FOLDER` and `potions/check.sh`. Healers with `near` or `walk` and the staves that do not heal
(Sleep, Silence, ...) were not tried.

### Arrivals

`turn`, from 2 to 99, brings a unit as that turn starts. Without it the unit is there from the start.

```json
{"id": "patrol", "character": "watch", "side": "enemy", "x": 4, "y": 0, "items": ["hatchet"], "ai": "near", "turn": 3}
```

- It comes at the beginning of the player's phase, so the player sees it before it acts in the same turn.
- If somebody stands on its tile, it takes the nearest free one.
- Units of a chapter can have the same tile in the file when they arrive at different times: one from the start, one at turn 2, one in the enemies' phase of turn 2, and so on. Two that arrive at the same
  time cannot. Those that a visit brings count as there from the start here, or as of their `turn`.
- Its character may be on the map already, or may have died there: each unit is a new one.
- A `rout` does not wait: when the last enemy on the map falls, the chapter is won, whoever was still to come. So it needs an enemy who is there from the start.
- Units still to come count for the limit of 254.

With `"phase": "enemy"` beside its `turn`, a unit of another side comes as the enemies' phase of that turn starts:

```json
{"id": "raider", "character": "watch", "side": "enemy", "x": 4, "y": 0, "items": ["hatchet"], "turn": 1, "phase": "enemy"}
```

- The player has not seen it when it comes, and an enemy acts at once, in that phase. The allies' phase is after it, so an ally should act in the same turn; that of the `other` side is before it, so such a unit should wait for the
  next turn. Neither of these two was played.
- `turn` may be 1 here.
- The lines of a `turn` moment come before it, in the player's phase. Those of an `arrival` moment are said as it stands there.
- With a turn limit in the `defeat`, the enemy of a `boss` must come before the enemies' phase of the last turn.
- A player unit has no `phase`.

A unit of another side that has a `turn` may come only under a condition: `"if"` or `"unless"` with a flag of the campaign, or both with two flags, as for a line of `events`. With `"flags"` how many of some flags are set counts: `{"of": [...], "most": 1}` for no more than one, or `{"of": [...], "least": 2}` for two or more. All the conditions of a unit must hold.

```json
{"id": "heir", "character": "watch", "side": "enemy", "x": 4, "y": 0, "items": ["hatchet"], "turn": 3, "if": "chief_fell"}
{"id": "rival", "character": "rival", "side": "ally", "x": 4, "y": 1, "items": [], "turn": 10, "flags": {"of": ["door_1", "door_2", "door_3"], "least": 2}}
```

- The flags count as its turn, or the enemies' phase of it, starts, and only then. The lines of a `turn` moment of the same turn come later. If the condition does not hold, the unit never comes, and its `arrival` moment is not said.
- A flag of an earlier chapter works, and so does one that a [moment](#moments) of this chapter sets, such as the `death` of a boss, or a [door](#places) as a unit opens it.
- A player unit with the `deploy` `join` can have such a condition too. When it holds as its turn starts, the unit comes and joins. When it holds at the victory, the unit joins then, as every `join` with a turn that has not come. Otherwise it never joins, and its `forced` places in later chapters are free. With the turn 99 only the victory counts.
  No victory and no defeat can depend on such a unit, in this chapter or a later one.
- It cannot be the enemy of a `boss` victory. It [walks](#units-that-walk) only in the lines of its own `arrival` or of a talk or a fight that names it: elsewhere nobody knows whether it is there.
- A try with F5 takes the flags that the chapters before can have set as set.

`flags`, the `join` under a condition and the flag of a door were seen in the running game (2026-12-29, macOS ARM64, Rev 0): `tools/port/script_checks/tallies/check.sh NEW_FOLDER`. Not tried: a Battle Save between the flag and the turn.

In Campaign Studio: **In the enemies' phase**, **Comes**, **Stays away** and **Flags counted** (once the campaign has flags), under the turn of arrival. To put several units on one tile, give them their turns, then drag one onto the other: the map shows how many there are, and **Units on
this tile** chooses one. The scene has everybody at once, so it shows only the first to come; a try with F5 has them all.

A player unit can arrive too, with any `deploy`:

```json
{"id": "scout", "character": "ivo", "side": "player", "deploy": "join", "x": 0, "y": 2, "items": ["knife"], "turn": 2}
```

- `join`: if the chapter is won before that turn, the character joins the army at the victory, with its items. The next chapters can count on it.
- `forced`: the character is kept for that turn. No `free` place of the chapter takes it before. If it is dead, the place is free from that turn.
- `free`: the first living member who is not on the map and is not kept for later comes at that turn.
- The `unit` of the `defeat` cannot have a `turn`: the player always has somebody on the map. Its `others` and the unit of an objective can, except that of an `escape`. As for any other, it must not have been able to
  die in an earlier chapter.

Each was seen in the running game (2026-12-22, the enemies' phase and the conditions 2026-12-27 for an enemy and an ally, macOS ARM64, Rev 0): `tools/port/script_checks/arrivals/check.sh NEW_FOLDER` for the other sides,
`tools/port/script_checks/members/check.sh NEW_FOLDER` for the player's.

### Places

`places` (optional) lists tiles where a player unit can do something of its own, once in the chapter except in a shop or an arena. With the `kind` `visit`, a unit that ends its move
there has **Visit** in its menu, reads the text and gets the item, or gold for the army. With `chest`, a unit next to the tile has **Chest** in its menu and gets the item.
With `door`, the tile is closed until a unit next to it chooses **Door**. With `wall`, it is closed until attacks have taken its HP.
With `armory`, `vendor` or `secret`, a unit that ends its move there can [buy](#shops). With `arena`, it can bet gold on a [fight](#arenas).

```json
"places": [{"kind": "visit", "x": 2, "y": 0, "speaker": "watch", "text": "Take this, and hurry.", "item": "lamp"},
           {"kind": "chest", "x": 4, "y": 0, "item": "salve"}, {"kind": "door", "x": 3, "y": 2, "turn": 1},
           {"kind": "wall", "x": 6, "y": 2, "turn": 1, "hp": 20}]
```

A visit:

- `text` is needed. `speaker` is a character, whose name comes before the text; without it the text stands alone. `item` may be absent.
- `gold` (optional, 1 to 9999999) goes to the army, beside an `item` or alone. The game says how much. The army never has more than 9999999.
- `unit` (optional) is a player unit of the chapter with `deploy` `join`, whom the visit [recruits](#recruits).
- Choosing **Visit** ends the action of the unit. Choosing **Wait** leaves the visit for later.
- With a full pack the game asks what to drop.
- Any player unit can visit. The other sides never do.
- With `"destroyable": true`, a unit with the [`ai`](#behaviour) `raid` that ends its move there ends the visit: its text, its item, its gold and its `unit` are lost. Any class can do it. No other unit does.
  A `unit` with a `turn` of its own comes anyway, so the checker refuses the two together.
- The scenery `house_crm01`, `house_crm02` or `bar_crm01` (Cottage, brown roof 1 and 2, Timber barn) on a tile next to such a visit falls down with it, and leaves the disc's ruin. Its tiles stay closed.
  Any other scenery stays as it is.
- A unit may start on one. Somebody on foot must be able to stand there: no deep water, cliff or closed scenery.
- Nothing marks the tile in the game: put a piece of scenery beside it, a house for example.

<a id="recruits"></a>A visit that recruits:

```json
"units": [{"id": "archer", "character": "wren", "side": "player", "deploy": "join", "x": 3, "y": 0, "items": ["bow"], "turn": 3}],
"places": [{"kind": "visit", "x": 2, "y": 0, "speaker": "elder", "text": "Take my son with you.", "unit": "archer"}],
"moments": [{"id": "met", "on": "arrival", "unit": "archer"}]
```

- The unit is not on the map until then. It appears on its own tile, or on the nearest free one, after the text of the visit, and can act in the same turn.
- With a `turn`, it comes by itself as that turn starts if nobody has made the visit, and the visit is over: its text, its item and its gold are lost. If the chapter is won before, it joins at the victory.
- With `"later": true` on the visit, and no `turn`, it joins at the victory when nobody has made the visit, also when a `raid` has destroyed the place. The next chapters can count on it. Its arrival moment stays silent then.
- Without either, it never joins when nobody makes the visit. In later chapters its `forced` place is then free, as if it had died, and no `defeat` or objective can name it.
  It cannot get a second chance: a character has one `join` in the campaign.
- One visit for each unit. The `unit` of the `defeat` cannot come this way, and that of an objective needs a `turn`.
- What it says is a moment with [`arrival`](#moments), which plays whichever way it comes.

A chest:

- `item` is needed. There is no `text` or `speaker`.
- A unit opens it with an item whose `base` is `IID_TREASUREKEY`; one use of the key is spent. A character whose `base` is `PID_SOTHE` or `PID_HEATHER` needs no key, because the copy
  keeps the hidden skill `SID_KEYFREE`; any other character or class gets it with that name in its `skills`. A key with the base `IID_DOORKEY` opens no chest.
- The builder puts the disc's chest on the tile, and closes the tile. It opens in the game and stays open. No unit and no scenery can be there, and the map must be a flat one.
- The project may have a chest that nobody can open, or that nobody can reach: the checker does not look at it.

<a id="doors"></a>A door:

- `turn` (0 to 3, 0 when absent) counts quarter turns. At 0 and 2 the gate stands in a wall that runs from west to east; at 1 and 3, from north to south. There is no `item` or `text`.
- A unit opens it with an item whose `base` is `IID_DOORKEY`; one use of the key is spent. A copy of `PID_SOTHE` or `PID_HEATHER`, or whoever has `SID_KEYFREE` in its `skills`, needs no key. A key with the base `IID_TREASUREKEY` opens no door.
- With `"sealed": true`, no unit has **Door** in its menu there, with a key or without: only the `opens` of a [moment](#moments) opens it. The checker does not look for one.
- `set` (optional) lists flags of the campaign that are set as a unit opens the door. A sealed door has none: the moment that opens it can set them.
- Closed, nobody enters or crosses the tile, fliers neither (from the rules of the terrain; only seen on foot). Opened, it has its painted terrain, and stays open, also in a Battle Save.
- The builder puts the gate `gate_day01` of the disc there, which goes with the scenery `wall`. Only its own tile is closed: put walls or closed ground beside it.
- As for a chest, the map must be a flat one, no unit or scenery can be on the tile, and the checker does not look for a key or a way.

A wall, cracked:

- `hp` (1 to 100) is needed. `turn` is that of a door. There is no `item` or `text`.
- A player unit with a weapon that reaches the tile has **Break Wall** in its menu. The attack always takes the attack power of the unit from the HP, and ends its action. At 0 the wall falls and the tile has its painted terrain.
- The HP that are left stay in a Battle Save.
- The builder puts the cracked sandstone wall `wall_sand_br01` of the disc there. `bmap0105/wall_sand01` is the same wall without a crack. Only its own tile is closed.
- As for a door, the map must be a flat one and no unit or scenery can be on the tile. Nobody of the other sides was seen attacking one.

A dead tree, which falls over a river:

```json
"places": [{"kind": "tree", "x": 7, "y": 4, "hp": 20, "to": {"x": 6, "y": 4}, "terrain": "bridge"}]
```

- All the fields are needed. `hp` is that of a wall. `to` is the tile it falls on, right beside it, which no other place, goal or scenery can use. `terrain` is what that tile is from then on, one of the campaign's own that units can stand on.
- It closes its own tile, except to fliers, until attacks take its HP: the command is **Break Terrain**. Its tile then has its painted terrain, and a trunk lies over both. Every side can walk on it.
- A Battle Save keeps the HP, the trunk and the new terrain.
- The builder puts the models `fdtr03` and `fdtr01` of the disc there. The map must be a flat one. The banks need the same height: a step of a fifth of a tile stops units.

<a id="ballistae"></a>A ballista:

```json
"items": [{"id": "arbalest", "name": "Old Ballista", "uses": 5, "base": "IID_LONGARCH", "might": 8, "hit": 70}],
"places": [{"kind": "ballista", "x": 9, "y": 8, "item": "arbalest", "turn": 1}]
```

- `item` is needed: what it shoots with, a copy of `IID_LONGARCH` (3 to 10 tiles), `IID_IRONARCH` (3 to 15) or `IID_KILLERARCH` (3 to 10). Its `uses` are the shots of each ballista, for all who stand on it, and nothing gives them back.
  All three are effective against fliers unless the item has its own `effective`. `turn` is where the model looks at the start: it turns to whom it shoots at.
- Units stand on the tile, also from the start. One whose class copies an Archer, a Sniper or a Marksman (`SID_SHOOT` of the disc, which `"skills": []` does not remove) has **Ballista** in its menu when an opponent is in range, grey once it is empty. Other archers, such as those on horses, have not.
  It shoots on any side. The disc's only shoot to one side of the map.
- The attack is the might alone, without the strength of the archer. The [rules of the GBA games](../port/GBA_RULES.md) add it.
- Enemies and allies of these classes shoot too. `hold` shoots only from the ballista where it starts; the others, except `idle`, also walk to a ballista within their movement and shoot when an opponent is in its range.
- The game knows the weapon of a ballista by a number that is too small for the items of a campaign, so the builder writes the item over the record of the disc that it copies. A campaign has one item for each of the three at most, for any number of ballistae.
- The builder puts the ballista `shot01` of the disc half a tile in front of the archer. The tile costs and gives what a plain does, whatever is painted under it, and its window shows the name, the might and the shots left. The map must be a flat one, and no scenery can be on the tile.

<a id="shops"></a>An armory or a vendor:

```json
"places": [{"kind": "armory", "x": 5, "y": 1, "items": ["knife", "hatchet"]}, {"kind": "vendor", "x": 6, "y": 1, "items": ["salve"]}]
```

- `items` is needed: what it sells, each item once and at least one. There is no `text` or `speaker`.
- Prices are halved while someone in the army carries an item whose `base` is `IID_SILVERCARD`.
- An armory sells weapons and tomes, crossbows too; a vendor staves, tomes, cards and other items. The tomes of a vendor are on its page **Staff**: the game's screen has none for them. The screens have no page for anything else, so the builder refuses an item in the wrong shop, and claws in both.
  It also refuses an item without a price: some records of the disc have none, so give a copy of them a `price`.
- A `secret` shop sells all that the two others sell, together on the page **Bargain** of the vendor's screen. The two other pages of that screen are empty.
- `needs` (optional, for any shop): an item of the project. Only a unit that carries it has **Visit** in its menu there, and nothing tells the others that there is a shop. The item stays with the unit. It can come from a visit, a chest, a `drop`, or a thief who steals it (`SID_STEAL`). For a card that does nothing else, copy a gem such as `IID_WHITEGEM`; a copy of `IID_SILVERCARD` would halve the prices.
- The menu says **Visit**. The game's own shop opens over the map, with the shopkeepers of the disc: Muston in an armory, Aimee at the others. Leaving ends the action of the unit, whether it bought something or not.
- A shop stays open: any player unit can come, in any turn, and its stock has no end.
- The game asks who gets what is bought and lists the whole army on the map, not only the visitor. Somebody with a full pack is grey. Nothing can be sold.
- The gold is that of the army. It is kept from chapter to chapter, and in a Battle Save.
- As for a visit, a unit may start on one, somebody on foot must be able to stand there, and nothing marks the tile in the game.

<a id="arenas"></a>An arena:

```json
"places": [{"kind": "arena", "x": 5, "y": 1, "items": ["iron_sword", "iron_axe", "iron_bow"], "opponents": ["gladiator", "hunter"]}]
```

- `items` and `opponents` are needed. `items` are weapons that the arena lends to both sides: each fights with the type it knows best, and its own weapons stay as they are. `opponents` are characters outside the army, each once.
  The builder refuses an opponent who can use none of the weapons.
- The menu says **Visit**, only for a unit that can use one of the weapons. The game chooses an opponent, who appears on the nearest free tile, and names the stake: 800 gold, more against somebody stronger than the visitor and less against somebody weaker.
  **Leave** costs nothing, but ends the action of the unit.
- After each exchange of blows the player can fight on or give up. Who wins gets twice the stake and the experience of one fight. Who gives up loses the stake. Who falls is dead, with all that this brings, such as the defeat of the chapter. Wounds stay.
- The opponent is of a level up to 4 above or below that of the visitor, from the `growths` of its character: write it at a low `level`. Its statistics then come closer to those of the visitor, and each side can hurt the other.
  In a project with its own [promotions](#promotion), a unit of a class that others are promoted to meets opponents of such classes, as long as there are any, and the others meet the others.
- They only meet when both weapons reach the same distance: a sword never meets a bow.
- An arena stays open: any player unit can come, in any turn. The other sides never do.
- As for a visit, a unit may start on one, somebody on foot must be able to stand there, and nothing marks the tile in the game.

This is the arena of The Blazing Blade, read from its code, with these differences: a player there gives up with a button during the fight, the game counts the wins of a unit and sends stronger opponents after five, and it gives a weak opponent a better weapon.

Seen in the running game (2026-12-31, macOS ARM64, Rev 0): `tools/port/script_checks/arena/check.sh NEW_FOLDER`, fights against 29 classes of a larger campaign, and the Game Over when the unit of the defeat falls. Not tried: Windows, Rev 1, and battles without animation.

All:

- Two places cannot share a tile, nor can a place have the tile of the objective.
- Each place takes a flag position while its chapter lasts: the flags of the campaign and the places of a chapter are 96 at most together.

The first three points of a visit, who opens a chest or a door and what happens then, were seen in the running game (2026-12-22, macOS ARM64, Rev 0):
`tools/port/script_checks/places/check.sh NEW_FOLDER`, `chests/check.sh` and `doors/check.sh`; those of a wall on 2026-12-25 with `walls/check.sh`; those of a recruit, except the acting in the same turn as it comes by itself, on 2026-12-26 with `recruits/check.sh`; `destroyable` on 2026-12-27 with `raids/check.sh`, but not after a Battle Save; `later` on 2026-12-27 with `recruits/check.sh`; those of a shop on 2026-12-26 with `shops/check.sh`, except the gold in the next chapter; the tomes of a vendor on 2026-12-27 with the same check; those of a secret shop and `needs` on 2026-12-29 with `secret/check.sh`, except after a Battle Save; those of a ballista on 2026-12-28 with `ballistae/check.sh`, except an ally who shoots, a second archer on the same one, and a Battle Save. The others come from the code and the checker.

### Moments

`moments` (optional) says when lines of `events` play in the middle of a chapter. Each has an `id`, which a line names in `on` where the others have
`start`, `victory` or `defeat`. Each plays once.

```json
"moments": [{"id": "dusk", "on": "turn", "turn": 2}, {"id": "gate", "on": "area", "x": 3, "y": 0, "width": 2, "height": 1},
            {"id": "meet", "on": "talk", "unit": "courier", "with": "guide"}, {"id": "duel", "on": "battle", "unit": "sentry", "with": "courier"}],
"events": [{"on": "dusk", "speaker": "nell", "text": "It gets dark.", "side": "left"}, {"on": "dusk", "speaker": "ivo", "text": "Faster, then.", "side": "right"}]
```

- `turn` (1 to 98): as the player's phase of this turn starts, after the units that arrive.
- `area`: when a player unit ends its move on one of these tiles. `x` and `y` are the top left one.
- `talk`: the player unit `unit`, or one that [joins in another talk](#talks-that-recruit) of the chapter once it has, has **Talk** in its menu next to `with`, a unit of any side. If `with` is the player's too, either may start. The unit may still act afterwards.
  With `"joins": true`, `with` [joins the army](#talks-that-recruit) after the lines.
- `battle`: before a fight with the enemy `unit`. With `with`, only against this player unit; without it, against anybody who has no moment of their own with this enemy.
  It does not matter who attacks.
- `death`: as `unit`, of any side, falls: after the fight, on the map, while it is still there. What it leaves comes after the lines. If its loss ends the chapter, the lines come before those of `victory` or `defeat`.
- `arrival`: once `unit`, of any side, has come at its [`turn`](#arrivals) or with a [visit](#recruits). Not when it joins at the victory. A member of the army who may have died before cannot have one.
- A talk, a battle and a death need units whose character nobody else has in the chapter: the game knows them by it. So a `free` place cannot be named.
- The unit of a `death` cannot [walk](#units-that-walk) in its lines.
- A moment needs at least one line. If the `if` or the `unless` of its lines keeps all of them silent, it shows nothing, but a talk still has its entry in the menu.
- `"set": ["flag", ...]` on a moment of any kind sets these flags of the campaign after its lines, also when all of them stayed silent. The lines that come later in the chapter know them, those of the `victory`
  and the `outro` too, and so do the next chapters. Nothing clears a flag, but a chapter that starts again has those it began with.
- `"opens": [{"x": 3, "y": 2}]` on a moment of any kind opens these [doors](#doors) after its lines and its flags, without a key: a lever, for example, is an `area` of one tile.
  The camera goes to each one as it opens. One that is open already stays as it is.
- `"item": "lamp"` on an `area` gives this item to the unit, after the lines. Such a moment needs no line. With a full pack the game asks what to drop.
  With `"chance": 9` beside it, in percent, a unit that ends its move there finds it only so often, and can come back; whoever has the skill `SID_STEAL` always finds it. Nothing tells the player that there is one.
- The other moments give no item, and only a talk with `joins` changes a side.
- Each one but those of a turn, a death or an arrival takes a flag position while its chapter lasts, like a place: 96 at most with those and the flags of the campaign.

<a id="talks-that-recruit"></a>A talk that recruits:

```json
"units": [{"id": "sentry", "character": "watch", "side": "enemy", "x": 3, "y": 0, "items": ["hatchet"]}],
"moments": [{"id": "sway", "on": "talk", "unit": "courier", "with": "sentry", "joins": true}]
```

- `with` is an `enemy`, an `ally` or an `other` unit, whose character is in `army` and has not joined in an earlier chapter. This is the only case where a character of the army may stand on another side.
- After the lines it is the player's, on its tile and with its items, and can act in the same turn. It has no `drop`.
- Several talks may win over the same unit, each with its own lines. The first one done ends the others.
- `"also": ["scout", ...]` beside `joins` names more units who join in the same talk, under the same rules as `with`. Who has fallen before is skipped. None may arrive after `with`.
  The talk also ends those whose own `with` is one of them. So two talks with the same lines, each with the other's unit in `also`, are one scene that either unit starts.
- Nobody has to talk to it, and it may die before. In later chapters its `forced` place is then free, and no `defeat` or objective can name it, as after a [visit](#recruits) without a `turn` or `later`.
- It cannot be the `unit` of the victory `boss`, nor leave the map in a [walk](#units-that-walk). A `rout` is won when the last enemy joins.

Seen in the running game (2026-12-26, macOS ARM64, Rev 0), except a unit of the side `other`: `tools/port/script_checks/turncoats/check.sh NEW_FOLDER`. It also has a talk that a recruit starts, flags set by talks, and (2026-12-27) `also`.

**Portraits.** A line of `events`, at any trigger, may have a `side`: `left` is the balloon at the top left, `right` the one at the bottom right.
It then shows the speaker's own [picture](#pictures), or else the face of the person that the speaker's `base` names, with the name the campaign gives the speaker. Without `side` the line has the plain window, with the name before the text.
Lines with a `side` that follow each other at the same trigger, with the same `if` and `unless`, make one conversation: both faces stay, and whoever takes a side sends away the face that stood there.
A person of the disc without a face of its own shows an emblem (`PID_GOON`: an axe).

Seen in the running game (2026-12-22, `death` on 2026-12-25, macOS ARM64, Rev 0): `tools/port/script_checks/moments/check.sh NEW_FOLDER`.
The `opens` of an `area`, a sealed door and `SID_KEYFREE` on a door: 2026-12-27, `doors/check.sh`. Not tried: `opens` on the other kinds, that skill on a chest.

### Units that walk

A line with `walk` has no speaker and no text: units walk on the map, and the next line comes when all of them have arrived.

```json
{"on": "start", "speaker": "nell", "text": "Wait here, I'll look.", "side": "left"},
{"on": "start", "walk": [{"unit": "courier", "x": 3, "y": 1}, {"unit": "guide", "x": 4, "y": 2, "leave": true}]},
{"on": "start", "speaker": "nell", "text": "Nobody. Come.", "side": "left"}
```

| Field | Meaning |
|---|---|
| `unit` | The ID of a unit of this chapter, of any side. Its character stands only once in the chapter |
| `x`, `y` | The tile where it goes, and stays. A battle save keeps it there |
| `leave` | `true`: the unit leaves the map there. One of the player's is back in the next chapter. Not for the units of the victory and the defeat |

- The units of one line set out together. Two lines: one after the other. The camera goes to the first unit of the line and follows it.
- They go around closed ground and past other units, whatever their `move`. It costs no action: in a talk, whoever talks can still act afterwards, from the new tile.
- With `if` or `unless`, they only walk when the flag says so. No other field goes with `walk`.
- At any trigger on the map: `start`, `victory`, `defeat` and the [moments](#moments). Not in the `intro` or the `outro`, nor after a `background` or an `illustration`.
- **Somebody who comes in:** place the unit at the edge of the map, or let it [arrive](#arrivals) there, and walk it from there: in `start`, or in a moment of the turn of its arrival.
- The faces of a conversation go away before a walk. The next line shows them again.
- When the player skips the talk with PLUS, everybody is put on the last tile.

**Refused:** a `free` place (nobody knows who stands there); somebody who arrives later, has left before, falls in the victory or the defeat, or is about to fight in this `battle`; the tile of a door or a chest; a tile closed to the class;
no way to the tile; and in `start`, where the places are known, a tile that is taken.

What stays open when the campaign is built, and what the game then does:

- After `start` nobody knows who stands where. If the tile is taken, the unit stops at the nearest free one. Somebody dead or absent does not walk.
- Doors count as open after `start`, and the way of a player unit is only looked for in `start`. With no way, the unit stays where it is.
- Somebody who is carried stays with the carrier. The carrier walks with them, and does not leave.
- Heights do not count when a way is looked for, and on a map of the disc only the painted tiles are known.

What the game does: [maps_events.md](maps_events.md#45-how-a-script-walks-units).
Seen in the running game (2026-12-25, macOS ARM64, Rev 0): `tools/port/script_checks/walks/check.sh NEW_FOLDER`.

### Scenes

A line with a `background` starts a scene: from there on, the lines of the same trigger play in front of that picture, with large portraits and one window of text, as the story scenes of the game do.
Two triggers exist only for them: `intro`, before the map is there, and `outro`, after the `victory` lines. Any other trigger may have one too.

```json
{"on": "intro", "background": "views/hall.png", "music": "BGM_EVT_NORMAL1"},
{"on": "intro", "text": "The next morning."},
{"on": "intro", "speaker": "ivo", "side": "left"},
{"on": "intro", "speaker": "nell", "text": "Hm... No.", "side": "far-right", "mood": "smile", "eyes": "closed"},
{"on": "intro", "speaker": "nell", "leave": true}
```

| Field | Meaning |
|---|---|
| `background` | A PNG in `art/`, a picture of the disc (`s/` and its three characters), or `black` for no picture. Another one later in the same trigger changes the place, and nobody stands there yet |
| `illustration` | Instead of a `background`, and named like one: the picture shows whole, on the whole screen, and [nobody stands in front of it](#black-screens-and-illustrations) |
| `music` | Only with a `background`, an `illustration` or a [`map`](#the-world-map), in the `intro` or the `outro`: a label of the disc, `BGM_...`. It plays until another one, or until the map |
| `speaker` | May be missing: a text without a name |
| `text` | May be missing: the line is then only a picture, or somebody who comes in without a word |
| `side` | The place of the speaker: `far-left`, `mid-left`, `left`, `center`, `right`, `mid-right`, `far-right`. They stay there until they leave, move, or somebody else takes the place. Who speaks without ever having had one is a voice from outside |
| `mood`, `eyes` | How the speaker looks while this line lasts: `smile`; `closed` or `half`. Also for a balloon on the map, with a `side` |
| `leave` | `true`: the speaker goes. No text then |

- Everybody but the speaker is darker. At most five stand there at once.
- All lines of a scene have the same `if` and `unless` as its first line.
- The picture of a `background` fills 608x296 and is cut where it does not fit. The game shows it with ornaments on both sides on a 16:9 screen.
- The builder writes the rhythm of the disc's English texts: a rest after a sentence, a shorter one after a comma, a closed mouth for "...". A page ends with a sentence when it can. Balloons with a portrait have it too.

Seen in the running game (2026-12-25, macOS ARM64, Rev 0): `tools/port/script_checks/scenes/check.sh NEW_FOLDER`.

#### Black screens and illustrations

```json
{"on": "intro", "background": "black", "speaker": "stranger", "text": "Can you hear me?"},
{"on": "intro", "speaker": "nell", "side": "left", "text": "Who is there?"},
{"on": "intro", "illustration": "views/shore.png", "text": "She had slept on the shore."},
{"on": "intro", "speaker": "nell", "text": "Where am I?"}
```

- In front of `black` people stand and speak as in any scene. When nobody does from there on, the texts have a smaller window without a plate for a name.
- Somebody whom nobody knows yet is a character of the database called `??` (`"name": "??"`), who speaks without a `side`: a voice.
- Over an illustration only texts show, with the name of the speaker if there is one: no `side`, `leave`, `mood` or `eyes`.
- An illustration is 608x448 in the game. Another shape is made to fit, in the middle of a black screen: nothing is cut off. On a 16:9 screen the game shows it with ornaments on both sides.
- The window lies over the lower quarter of the picture. An illustration without any text shows for three seconds.
- Both also work on the map, at `start`, `victory`, `defeat` and the [moments](#moments): the screen fades out and in again, and the map comes back at the end of the trigger.

Seen in the running game in 4:3 and 16:9 (2026-12-25, macOS ARM64, Rev 0): `tools/port/script_checks/frames/check.sh NEW_FOLDER`.

### The world map

A line of the `intro` or the `outro` with a `map` opens a world map instead of a background: the narration of the game, with a camera, lights on places, routes that grow, and portraits.
The lines after it play there, until another `map`, `background` or `illustration`.

```json
{"on": "intro", "map": "maps/sea.png", "music": "BGM_EVT_NORMAL1", "text": "Two towns by the sea."},
{"on": "intro", "text": "This is the west.", "view": {"x": 120, "y": 60, "height": 130}, "marks": [{"x": 120, "y": 60, "color": "red"}]},
{"on": "intro", "speaker": "nell", "side": "left", "text": "I am on my way.",
 "route": {"points": [{"x": 120, "y": 60}, {"x": 250, "y": 60}, {"x": 380, "y": 100}], "color": "blue"}}
```

| Field | Meaning |
|---|---|
| `map` | A PNG in `art/`, or `tellius`: the map of the disc, 1024 x 760 |
| `view` | Where the camera goes: what stands in the middle, and how many pixels show from top to bottom. The first line of a map shows all that fills a 16:9 screen when it has none |
| `marks` | Lights, up to 20: `red`, `green`, `blue` or `yellow`. They stay until a line has other marks; an empty list puts them out |
| `route` | An arrow that grows from point to point, 2 to 16 of them: `red`, `green` or `blue`. It stays. Up to 8 on one map |
| `speaker`, `side`, `leave`, `text`, `music`, `if`, `unless` | As in a [scene](#scenes). The portraits are smaller and do not move: no `mood` and no `eyes` |

- All places are pixels of the picture, from its top left corner. The game shows it up to 1024 pixels a side: a larger one is made smaller, a smaller one up to four times as large. The builder refuses a place outside the picture.
- The camera never leaves the picture, if it is large enough: a place near the edge is then not in the middle. The same height shows on a 4:3 and on a 16:9 screen, which shows more on the sides.
- In a line everything happens in this order: camera, lights, route, who leaves, who comes in, text. A line without `text` waits until its route is drawn.
- The text and the name stand in the lower quarter of the screen: keep what matters above.
- **A campaign has room for two maps of its own**, and `tellius` besides. They may show in any number of chapters.
- There are no small figures that walk on the map. A route stands for them.

What the game does: [maps_events.md](maps_events.md#5-the-world-map).
Seen in the running game in 4:3 and 16:9 (2026-12-25, macOS ARM64, Rev 0): `tools/port/script_checks/worlds/check.sh NEW_FOLDER`.

### Pictures

`portrait` (optional, on a character) and `icon` (optional, on an item) name a PNG in the `art/` folder of the project. The game then shows it wherever it shows this person's face: the balloons of
a line with a `side`, the panel of the map, the status screen; or this item's icon: the panel of the map, the status screen, the lists of items.

```json
{"id": "nell", "name": "Nell", "class": "runner", "hp": 24, "base": "PID_EDDIE", "portrait": "nell.png"}
{"id": "knife", "name": "Boat knife", "uses": 40, "base": "IID_IRONSWORD", "icon": "icons/knife.png"}
```

- A portable relative path that ends in `.png`; folders inside `art/` are allowed. Several records may share a picture. At most 4 MiB and 2048 pixels a side, any color type, not interlaced.
- **Portrait.** Draw the bust on a transparent background, wider than tall (192x128 is the size of the face in a balloon). The builder scales the picture to fit, without distortion, and stands it at the bottom centre.
  The small face of the map panel is the same picture, 64x64.
- The game's faces have 256 colors, transparency included. The builder reduces them, so soft gradients can show steps.
- **Eyes and mouth.** Without more, they do not move. `"mouth": {"picture": "nell-mouth.png", "x": 32, "y": 48}` names a sheet of frames, one below the other, and the pixel of the portrait where they stand:
  always six: open, half open, closed, then the same with a smile (repeat the first three if it has none). `eyes` has three: open, half open, closed, both eyes in one frame. The mouth then moves with the text, and the eyes blink.
- A person without `portrait` keeps the face of its `base`, which moves as on the disc.
- **Icon.** 24x24 pixels, on a transparent background. Another size is made to fit, in the middle, without distortion.
- All icons of the game are on one sheet of 256 colors. The disc's own need about 220 of them, so all icons of a campaign share about 36 new ones: a color that finds no place becomes the closest one.
  Use few colors, the same ones for all icons.
- The sheet has 256 cells for items. An own icon takes one that no item of the campaign shows, so the disc's icons in use never change. Records with the same picture share a cell.
- The PNG is in the package as the author made it. It is converted on the player's machine.

Seen in the running game (2026-12-22, macOS ARM64, Rev 0): `tools/port/script_checks/portraits/check.sh NEW_FOLDER` and `icons/check.sh`.

### Battle models

`model` (optional, on a character) names a recipe in the `art/` folder. The character then fights with a model of its own, whatever its class,
its `base` and a promotion.

```json
{"id": "nell", "name": "Nell", "class": "runner", "hp": 24, "base": "PID_EDDIE", "model": "nell.model"}
```

- A model of the disc has motions for some weapons only. A list, `["nell.model", "nell-lance.model"]`, gives one character several
  models, at most 8: the first with motions for the weapon in hand fights. A cavalier then has one for its sword and one for its lance.
  A game older than 2026-12-31 refuses a list.
- A recipe says how to make the model out of one of the player's disc: which parts to keep, by how much points move, new points, colours and
  drawn pictures. It holds nothing of the disc, so a package can have it. The player's computer makes the model when the campaign starts.
- `tools/mods/model_kit.py` writes recipes: [CHARACTER_MODELS.md](../port/CHARACTER_MODELS.md). `tools/mods/model_recipe.py` explains the bytes.
- Several characters can start from the same model of the disc, and share a recipe. All others keep the disc's model.
- The motions are those of the model it starts from. With a weapon that no model of the list has motions for, the character has the usual look
  of the class for that fight. A transformed unit also has its usual look.
- The colours are the same on every side of the war.
- `fe10_campaign_pack` refuses a recipe that holds 64 bytes in a row of the models it names, and one made for another version of their files.
  A player with such a disc gets the usual look, and a line on stderr.
- The figures on the map do not change: those are sprites.

Seen in the running game (2026-12-28, macOS ARM64, Rev 0): `tools/port/script_checks/models/check.sh NEW_FOLDER`. Not seen: fliers, whose
second model for fights in the air gets the same shapes, and Rev 1.

### Music

`music` (optional, on a chapter) is the theme of its map: a piece of the player's disc, or a file of the project.

```json
"music": "BGM_MAP04"
"music": "songs/ford.wav"
```

- **A piece of the disc** has a name in capitals that starts with `BGM_`. Campaign Studio lists those of the Sound Room with their titles (`BGM_MAP04` is A Gathering of Storms).
  The builder refuses a name that the player's disc does not have.
- **A file of the project** is a WAV in the `art/` folder, `art/songs/ford.wav` here: a portable relative path that ends in `.wav`. PCM of 16 or 24 bits, mono or stereo, 8000 to 48000 samples per second,
  at least one second, 64 MiB at most (about 6 minutes at 44100 Hz in stereo). 32000 Hz is the rate of the game: it converts another one in a simple way, so convert it yourself for the best sound.
- It repeats without a break: from the loop marked in the file (its `smpl` chunk, which many sound editors write), else from the start. What stands after the end of that loop never plays.
- Several chapters may share a file. There is room for 63 different ones (counted on 2026-12-28, Rev 0, with no theme of the disc in use).
- Without `music`, the map keeps the theme of the disc's chapter in the same slot: `BGM_MAP00` for the first chapter. Those after the 54th have the one that the disc gives to chapters without a record.
- The jingles at the start of a phase, the themes of fights and the music of the base and the preparations stay those of the disc.
- A package holds the WAV as the author made it, without compression: it can be large. Only use music that you may distribute.

Heard in the running game's own recording (2026-12-22, macOS ARM64, Rev 0): `tools/port/script_checks/music/check.sh NEW_FOLDER`.

### Target limits

`--fe10-limits` adds: 78 chapters (54 on the slots of the disc, 24 new ones), of which one playthrough passes 59 at most because a save keeps a list of them, 96 flags, 254 units counting the whole army and the others of the chapter, a `base` for each record, and at most
15 characters in the ID of a class, character or item, and two [world maps](#the-world-map) of its own. `stats` and `caps` stop at 127, `growths` and the numbers of an item at
255, `level` at 20, and a `skills` list holds 6 skills at most. The game has 128 places for flags and needs some for itself: with
all of them taken it cannot register `gf_complete`, and no chapter can be won.

### What the builder makes

`port/editor/build.hpp` turns a project and the player's own disc into files of the game, in memory. No file of the disc is
changed, and **the result holds disc data: it is never part of a package**. The same inputs give the same bytes.
A new usable item works like its `base`: the host gives it the same effect (`Built::effects`).

| Project | In the game |
|---|---|
| Character `nell`, class `runner`, item `knife` | `PID_nell`, `JID_runner`, `IID_knife`: copies of `base` at the end of their tables. The disc has no lowercase name, so nothing collides |
| `portrait` of `nell` | `Face/own_nell.cms` and `Face/wide/own_nell.cms`, a record at the end of both tables of faces, and the face of `PID_nell` |
| A character in a [scene](#scenes) | A record `FID_L_nell` in both tables, and for an own `portrait` the files `own_L_nell.cms`, up to 288x280 |
| `background` | A TPL in `s/` and a record `RID_own_0` at the end of `s/rect.bin`. One of the disc keeps its own, and `black` is `RID_MASK`, the black screen of the game |
| `illustration` | The same, 608x448. The script shows it over `RID_MASK` |
| `map` | One of the pictures `gmap/tpl/gmap_dayne` and `gmap_crimea`, with its copy for 16:9, under the name of a map of the disc that shows it. `tellius` is `GID_0302` |
| `route` | A file `gmap/curve/own_<chapter>_<n>.bin` |
| `model` of `nell` | `zu/own0/pack.cmp` and `zu/own0/own0.tpl`, for a flier also `zu/own0_sky/`. The motions of the first model show in the same folder without a copy (`vfs::link_folder`). For her fights the host gives the game a copy of that model's record in `FE10BUnit` that names this folder (`Built::models`) |
| `icon` of `knife` | A cell of `window/icon.cms` and `window/icon_wide.cms`, and its number in the record `IID_knife` |
| Terrain `forest` with bonuses | A record of `TerrainData` that nothing on the disc uses, with its own numbers, and its name `MT_own_forest` ([fe10data.md](fe10data.md#terraindata-0x14f20-199-records--0x10)) |
| `music` of a chapter | The record of its slot in `Sound/sound_data_en.cms`. A file of the project is a stream in `Sound/strm/`, under the name of one that only scenes of the disc play ([sound.md](sound.md#own-music-of-a-campaign)) |
| Flag `beacon_warned` | `C_beacon_warned`, registered in `startup.cmb` after those of the disc, in the order of the manifest |
| Chapter 1, 2, ... | The slots of the disc in play order: `C0101`, `C0102`, ... each with its own script, messages, map, placements and goals |
| After the last chapter | The ending (`CFINAL`) with the army of the campaign, then the screen for the clear data |

Rules for `base`, checked when the player's disc is read:

- A laguz class is refused: it needs a second class.
- `hp` and the `stats` of a character must stay within the caps of its class (`con` has none), and not too far from the class's base values.
- The `ranks` of a character stay within the highest ranks of its class, and a class only uses weapon types of its `base` or of its `looks`.
- An item with weapon fields needs a weapon or a staff as `base`.
- A class in `looks` must be on the disc, fight with that weapon type, and not transform.
- A skill must be on the disc and visible to the player, or `SID_KEYFREE`. A character and its class show 6 skills at most together.
- A character with battle models of its own cannot move to an unrelated class.
- Names need 1 to 18 plain ASCII characters.

Not done yet:

- **No base** between chapters, only the save screen. Nobody can trade with the convoy or spend bonus experience.
- **The ending** shows the name of each survivor over an empty text: the format has no field for it.

### Package

What an author shares: a folder, or a ZIP with that folder inside, named after the campaign ID. **Make package** in Campaign Studio writes the ZIP.
Without the editor:

```bash
ninja -C build/port-gfx fe10_campaign_pack
build/port-gfx/fe10_campaign_pack MY_PROJECT orig/RFEE01/files my-campaign.zip   # a name without .zip gives a folder
fe10_campaign_check --package FOLDER                                             # reads one again, without a disc
```

- **It holds the declared sources only:** `campaign.json`, `database.json`, the listed chapters, `files/`, `res/` and the files of `art/` that a character, an item or a chapter names. Drafts stay out. The
  JSON is written again in one layout; overlays, modules, pictures and music keep their bytes. There is no second manifest.
- **The same project gives the same ZIP, byte for byte.** Files are sorted, stored without compression and dated 1980-01-01. A Git checkout
  that changes the line ends of a module changes its bytes, so the ZIP too.
- **Content hash.** SHA-256 of a text: the line `fe10 campaign package 1`, then one `sha256sum` line (`<hash>  <path>`) for each file in
  byte order of the paths, each line ended by LF. The reader computes it from the files. It is not stored in the package, which could lie. It names the
  exact version of a campaign, and its [saves](#install-and-play).
- **Reading is strict.** Every file must be declared; links and junctions are refused. Only `.DS_Store`, `Thumbs.db` and `desktop.ini` are ignored.
- **Limits:** 1 GiB and 20,000 files. Modules are Luau source in UTF-8, not bytecode.

**No disc data.** The tool needs the author's own disc to check this. It refuses to write a package when:

- the campaign does not build with this disc;
- an overlay has the name of a file the builder makes, such as `FE10Data.cms`;
- an overlay is a file of the disc, under any name;
- an overlay that replaces a file of the disc still shares 64 bytes in a row with it, LZ10 packed or not. A run with fewer than 12 different
  values, such as padding, does not count.

It cannot find everything: a changed disc file under a new name, a converted picture or sound, or a copied dialogue passes. The author remains responsible.

### Install and play

Drop the ZIP on the launcher and confirm **Install**, then **Campaigns**, **Play**. The player needs their own *Radiant Dawn*, already set up. For
tests, without the launcher:

```bash
fe10_host --campaign PACKAGE_FOLDER [FILES_DIR]
```

The package is read and built at every start. On any error the game says why and stops with code 3. It never starts the normal game instead.

| In the user folder | Content |
|---|---|
| `campaigns/<id>/package/` | The installed package. **Remove** deletes this folder only |
| `campaigns/<id>/saves/<content>-<builder>/` | The whole profile of one version: `nand/`, `mods/`, `settings.ini`, backups, logs |

- **Saves belong to one exact version**: the first 16 digits of the content hash, then `builder_version` (`port/editor/build.hpp`). Saves hold the
  positions of records and flags, so another version cannot read them safely. A new version starts with no save. The old saves stay, and load
  again when the old version is installed again. No migration exists.
- `identity.json` in that folder holds the campaign ID, its revision, the full hash and the builder version. When it does not match, for a folder
  renamed by hand, nothing starts and nothing changes.
- **The normal profile is only read.** Controls, sound and picture are copied from it when its `settings.ini` is the newer one. The player's mods,
  cloud sync and `FE10_NAND_TEMPLATE` are not used. Both share `cache/` (shaders).
- `files/` is mounted over the disc, below the built files. `res/main.luau` runs as a script mod.

### From format 1 to 2

By hand, in a copy of the project:

1. In `campaign.json`, set `format` to 2 and list the player characters in `army`.
2. In `database.json`, replace `radiant` with `base` for classes and items, add `base` to characters, and add the weapons that the presets
   gave (`IID_IRONSWORD` for `myrmidon`, `IID_BRONZEAXE` for `bandit`).
3. In each chapter, give the player units a `deploy`, put the weapons in `items`, and remove `items` from `forced` units.
4. Replace `reach` with `arrive`.
