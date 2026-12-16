# Campaign source format v1

A campaign is a folder you can edit in a text editor. Start with
[The River Post](../../sdk/campaigns/river-post/campaign.json), an original two-chapter
example. The [C++ reader](../../port/campaign/campaign.cpp) checks the source without
a disc, a GPU or a running game. [Campaign Studio](../port/EDITOR.md) can write the
source and run the supported subset in a disposable Radiant Dawn session. Distribution,
installation and persistent game progress are [later steps](../port/EDITOR_PLAN.md).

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
| `format` | Exactly 1. An incompatible document needs a new format number and a migration. |
| `id`, `name` | Stable project ID and display text. |
| `revision` | Positive content revision chosen by the author. Increment for a release. This alone gives no save compatibility guarantee. |
| `chapters` | Non-empty ordered list of unique chapter IDs. The first is the entry, victory advances to the next, the last ends the campaign. No branches in v1. |
| `overlays` (optional) | Array of paths relative to `files/`. Each path is also its VFS destination. |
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
| `terrain` | None | Terrain labels for painting the grid. Costs, collision and artwork are outside v1. |

These are author values. For example, starting HP cannot simply be written to a
[PersonData](fe10data.md) base modifier. A target adapter must account for class bases,
gains and caps.

## Chapters

The file name supplies the chapter ID. A chapter contains six required fields and an optional scene.

| Field | Contract |
|---|---|
| `name` | Display text. |
| `radiant` (optional) | Object with a portable `map` ID and nonnegative integers `x` and `y`. This is the RD scene tile corresponding to source tile (0, 0). |
| `map` | Non-empty rectangular array of non-empty rows of terrain IDs. Width and height follow from the rows. `map[y][x]` starts at the top left. X increases right and Y increases down. |
| `units` | Initial placements, each with a chapter-local `id`, a `character` ID, `side` (`player`, `enemy`, `ally` or `other`), zero-based `x` and `y`, and an ordered `items` array of item IDs. Repeats create separate items. Require one or more players and one unit at most per tile. |
| `victory` | `{"kind":"reach","unit":"courier","x":4,"y":1}` names a player placement and an in-bounds tile. `{"kind":"rout"}` means clear all enemies and requires an initial enemy. |
| `defeat` | `{"kind":"unit_lost","unit":"courier"}` names a player placement. |
| `events` | Ordered dialogue lines. Each has `on` (`start`, `victory` or `defeat`), `speaker` (database character ID) and plain `text`. An empty array is allowed. |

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
action on RD (19, 18). Painting a source cell does not rewrite RD model geometry,
the terrain table or pathfinding. Unknown preset IDs remain valid source IDs so
another adapter can implement them. The current preview refuses unsupported bindings.
