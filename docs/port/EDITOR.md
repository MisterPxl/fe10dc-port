# Campaign Studio

Campaign Studio is the desktop game design tool for the native Radiant Dawn port.
Its central view comes from a second process running the game. The editor sends
a snapshot of one chapter, receives the rendered scene and sends controller input
back to the game. The game runs the camera, pathfinding, AI, menus, dialogue,
combat animations, damage and EXP.

[The River Post](../../sdk/campaigns/river-post/) is original test content for this
workflow. Its two chapters exercise authoring and the RD target. Porting another
game will additionally require a source importer, mapping reports, assets, rule
adaptations and persistent progression. See the [plan](EDITOR_PLAN.md) and
[roadmap](ROADMAP.md#phase-4--fire-emblem-campaign--multi-game-editor-engine-reuse).

## Build and launch

Start with a configured, working desktop Aurora + RmlUi host build and your own
[verified RFEE01 extraction](DISC_REVISIONS.md). From the repository root, replace
`build/ci-gfx` below with the name of your desktop build directory.

```sh
cmake --build build/ci-gfx --target fe10_host fe10_editor
```

- **macOS** — Open `build/ci-gfx/editor/Campaign Studio.app`.
- **Windows** — `.\tools\windows\build.ps1 -Editor` builds both and stages the DLLs. Run
  `build\port-gfx\fe10_editor.exe`. In the full Windows build the editor is written beside
  `fe10_host.exe`, because Windows looks for DLLs next to the executable. Use the same
  architecture and build configuration for both executables.
- Pass a project directory as the first argument or drop a project folder or
  `campaign.json` into the editor. Without an argument it opens a bundled copy of
  The River Post. **Save as** protects the example and writes a new working copy.
- The editor looks for `fe10_host` next to the executable or in its parent build
  directory and for `orig/RFEE01/files` above the host. **File → Choose RFEE01
  folder** selects an extraction containing `files` and `sys` for the session.
  For other layouts set `FE10_EDITOR_HOST` and `FE10_EDITOR_FILES` to absolute
  paths to the executable and the extracted `files` directory. Do not mix host
  and editor versions. Project files cannot choose an executable.
- Without the host or game files you can still edit, validate and save source.
  **Scene** shows a setup message. The project never includes the disc, a save,
  a render, generated tables or a compiled copy of a disc message file.

## The window

- **Viewport**, in the middle: the chapter as the game draws it (**Scene**) or its grid (**Layout**). The buttons over it
  choose the view; its corners show the state of the game and the goal.
- **Outliner**, top right: the campaign as a tree of chapters, units, goal, terrain, scenery and dialogue, then the database. A click
  selects on the map or opens a tab; the arrow of a row unfolds it. Its search looks in every chapter.
- **Details**, bottom right: what is selected, or the settings of the tool.
- **Asset browser**, at the bottom: the characters, classes and scenery of your disc, and the characters of the campaign.
- **Project checks**: what the format or the game refuses, with a button that leads there. Click the left of the bottom line to open it.

Each chapter, dialogue and table opens in a tab above the tool bar; a middle click or its cross closes it. Drag the tab of a
panel to dock it elsewhere or let it float, and the line between two panels to resize them. The **Window** menu shows and hides
them, and **Reset layout** puts them back. The places are kept in `layout.ini` beside the editor's settings. **F5** gives the viewport the room of the
outliner and the assets until it ends.

## Try The River Post

1. **Scene** starts the real game in edit mode: the map and its units stand still,
   with no HUD, turn or menu, and keys do not reach the game. Look for **Live** and
   Nell at (15, 18). Right-drag on the picture to turn the view, middle-drag to move
   it, scroll to zoom; **Reset view**, over the picture, returns to the game's camera.
   **Select**, **Paint**, **Place**, **Goal**, **Height** and **Scenery** (keys 1–6) work
   on the picture as on the grid, with the same undo steps. Units and scenery are clicked
   on their model; **Paint**, **Height** and **Goal** act on the ground. With **Select**,
   clicking a piece of scenery changes to the **Scenery** tool. Right-click without
   dragging picks up a terrain, a height or a piece. A selected piece has a handle above
   it that turns it a quarter. Outlines are fainter where they pass behind a model or a hill. A change to terrain, heights, scenery, units or goal
   shows in about 50 ms. Placing or removing a unit, or giving it another character or
   items, happens in the running scene too. Editing a character, class or item definition,
   or the map size, starts a new session, which keeps your view. Use undo to return to the
   sample placements.
   **Grid beside**, over the picture, or **G**, shows the grid under the picture. Both edit the same map: an edit
   in one shows in the other at once, and the tile under the pointer is outlined in both. A drag ends in the view where it
   began. Cards of the asset browser can be dropped on either, and WASD and F work on this grid too.
   A unit or a goal that the game would refuse is not placed, and a message says why. Other edits, such as deep water painted
   under a unit, are kept: the picture then says that it still shows the last map it could play, the footer and **Project
   checks** give the reason, and the scene catches up by itself once the chapter is mended.
2. **Layout** shows the same map as a grid, with relative coordinates. Drag a unit, choose a
   tool, or use 1–6, WASD and F. Scroll to zoom, middle-drag to pan and right-click
   to sample. Colored cells are the design grid. A painted terrain with an RD
   preset changes the movement rules in the game, never the models. The **Goal** tool
   controls the map origin, victory, defeat, dimensions and chapter order.
3. **Dialogue**, in the outliner, edits ordered start, victory and defeat lines. **Characters**,
   **Classes**, **Items** and **Terrain** open the shared database, including
   references and RD model/effect presets. Renaming IDs updates references.
4. **Play in RD** or **F5** starts the selected chapter from its current values,
   including unsaved edits. Advance the opening dialogue with Enter, select Nell
   with Enter, press Right four times, confirm (19, 18) and choose **Wait**.
   The native event checks her position after committing the action. Advance the
   victory line. **Next chapter** starts The Beacon with two Night Watch units.
5. In The Beacon move Nell up one tile to (16, 18) and choose **Attack**. Confirm
   the equipment, target and native forecast. The engine plays the 3D battle,
   resolves the enemy phase and checks for surviving opponents. The example
   gives each guard 8 HP for a short demonstration. Change Night Watch's HP
   in **Characters** to try a longer encounter.

| Editor control | In a game session |
|---|---|
| Arrows | RD cursor and menus (F5 only; edit mode takes no key) |
| Enter, Z, Space | Wii Remote 2, confirm |
| X, Backspace | Wii Remote 1, cancel |
| A, B, +, - | Corresponding Wii Remote buttons |
| R | Restart the chapter from source |
| Esc, F5 | Return to editing |
| Enter after victory | Next chapter or return to editing |

The on-screen directions and confirm/back buttons are also available. The left
and right arrows at the start of the tool bar undo and redo edits. Use the platform
save shortcut or **Save as** to keep changes. The editor revalidates the
staged source, checks for external edits and keeps a rollback copy during
publication. An interrupted save can leave a `.fe10-save` directory. Preserve
it and compare its `previous` JSON snapshot before recovering manually.
Automatic interrupted-save recovery is pending.

A script, a text editor or another Studio may write the project while it is open. The editor looks once a second and reads the
project again when you have no changes of your own; **Undo** goes back to what you had. With unsaved changes it asks, and asks again at a save:

- **Reload** takes what is on disk. **Undo** then brings your version back.
- **Keep mine** replaces the files that changed at the next save. A chapter that the other program added stays on disk, but leaves the campaign.
- **Save a copy** writes your version in another folder. **Later** changes nothing.

Only the JSON documents are watched, not the pictures, music or modules.

## Format 2 projects

Open the folder of a [format 2](../formats/campaign.md#format-2) project as any other. The menu bar shows the format beside the name. Every field survives a save; a file that
did not change is not written. **Scene** and **Layout** both edit them and **F5** plays the chapter. To play the whole campaign with its
saves, [package](../formats/campaign.md#package) it and use the launcher. **New campaign** makes format 2; format 1 projects still open, save and play.

- **Units.** A player unit has a **Deployment**: it joins the army here, must stand here, or is a free place. Whether a member
  joins or is forced follows from the earlier chapters, so the panel only offers the right one. A forced unit loses its items
  (it keeps those of the army), a free place its character. The **Place** tool has a **Free place** box for the player's side.
- **Scene** shows a chapter as the story brings it if nobody died: a forced unit with the items it joined with, the next member
  on a free place. A place that nobody is left for is an outline. A change that the game cannot show yet leaves the last
  map there, and a line over the picture says why.
- **F5** plays the chapter with the campaign's own names, classes and items, from the same files that a package would give, up to
  its victory or defeat. The army is the one of a story where nobody died: each member has the level and the items it joined
  with. Lines tied to a flag show if an earlier chapter sets it. Experience, used items and deaths do not go on to the next
  chapter, as in format 1, and the project's overlays (`files/`) are not used.
- **Rules with F5.** The [Luau modules](../formats/campaign.md#manifest) of a format 2 project run, as they are on the disk, in a mods folder and a profile of their own that go when the test ends:
  what they keep with `fe10.save` or `fe10.storage` is not there the next time. Every chapter plays as the first one of the disc (`C0101`), so a rule that asks for the chapter sees that one. When a module stops with an error, the test ends and
  the editor shows the file, the line and the message. In a package the game goes on without the rules. The Scene never runs them.
- **Make package** (Build menu, tool bar or **Settings**) writes the ZIP to share, with your changes as they are on the screen, saved
  or not. It first makes the same checks as `fe10_campaign_pack`, so it needs your disc, and says what to change. A new campaign
  needs an ID of its own before that. Players drop the ZIP on the launcher.
- **Units of the disc** become records of the campaign when you place them, with IDs of at most 15 characters. A record that you
  renamed is someone else: placing Edward again beside a Nell made from him adds Edward. A new class or HP for a member of the
  army holds in every chapter. Classes that transform (laguz) are not offered, since they cannot be packaged yet.
- **Army.** A character placed as a player unit enters the army. It leaves when its last player unit changes side.
  **Characters → Member of the army** does it by hand.
- **Behaviour** of an enemy, ally or other unit, below its character: go for the nearest opponent, go for those nearby, wait for a target, never move, do nothing, or go to a tile.
  **Goes to a tile** starts with the tile of the unit: change **Goes to X** and **Goes to Y**. The Scene and the grid mark the tile in green while the unit is selected.
  The Scene shows nobody acting: play with **F5** to see it.
- **Turn of arrival** of any unit, a free place too, except the first unit of the defeat and that of an escape: 1 is the start of the chapter. Someone who joins at a later turn joins at the victory when the chapter is won before. The Scene and the grid show everybody, whatever their turn; the grid's
  tooltip and the unit list of **F5** say when they come.
- **Visit.** Select an empty tile, then **Add a visit** at the end of **Details**, in Scene and in Layout: a text, a speaker or no name, and an item or nothing. The grid and the Scene show a blue
  tile with a bubble. The game shows nothing there, so put a house beside it with **Scenery**. A visit does not move: remove it and add it again.
  **Brings** makes a player unit that joins in this chapter come with the visit. Without a **Turn of arrival** it never comes when nobody visits; with one, it comes then at the latest. For what it says, choose the trigger
  **A unit arrives** in **Dialogue**.
- **Chest.** Select an empty tile of a flat map, then **Add a chest** at the end of **Details**, and choose what it **holds**. The Scene and the game show the disc's chest. A unit next to it opens it with
  an item that copies the Chest Key, or without one if its character copies Sothe or Heather. Visits, chests, doors and shops are in the **Outliner** too.
- **Door.** Select an empty tile of a flat map, then **Add a door** at the end of **Details**. **Turn** makes it face the other way. It closes its own tile only, so put walls beside it. A unit next to it opens it with an
  item that copies the Door Key, or as Sothe and Heather do.
- **Armory and vendor.** Select an empty tile, then **Add an armory** or **Add a vendor** at the end of **Details**. **Sell another item** lists only what that shop can sell, with its price: the project's items first, then
  those of the disc, which are copied into the project. The unit chooses **Visit** in the game, in any turn. **Settings → Gold** is what the army has at the start of the campaign. **Items → Price of each use** changes a price; it stays the same
  when **Initial uses** changes, and empty it is that of the copied item. As for a visit, the game shows nothing on the tile.
- **Goal.** Arrive, Seize, Escape, Rout, Defeat a boss or Survive, and the story flags that the victory sets. **Also defeat if lost** ticks up to three more units to keep alive, allies too, and **Turn limit** sets the last turn (0: none). **Dialogue → Shown** ties a line to a flag, and **Hidden** keeps it silent once a flag is set.
- **Dialogue during the chapter.** **During the chapter...** makes a line play at a turn, in an area, in a talk or before a fight: **When** chooses which. Other lines can then have the same **Trigger**. The moment goes with its last line.
  **Portrait** shows the speaker's face on the left or on the right.
- **Recruiting in a talk.** Choose **Two units talk** in **When**, an enemy, ally or other unit in **To whom**, then tick **Joins the army after it**. Its character enters the army, and leaves it when the tick, or the last line of the talk, goes. It can then start talks itself: **Who talks** offers it.
  The character needs to be this unit's alone: Studio refuses one that is on another side in another chapter, or the boss of the victory. **Item dropped** goes away. Add the same talk for each unit who may win it over.
- **Flags set after the lines**, below **When**, ticks the story flags that the moment sets. A line of the same chapter or of a later one can be tied to them with **Shown**, or kept silent by them with **Hidden**.
- **Writing a conversation.** **Enter** in **Text** adds the next line, right after this one, with the same trigger and the same flag, and the last two speakers take turns. A picture behind the lines stays.
  **Tab** gives the line to somebody else: first those who speak at the same moment, then the rest of the chapter; **Shift+Tab** goes back. Whoever is new in a scene gets a free place, and on the map the other side.
  **Shift+Enter** breaks the line. **Enter** in a new line without a text ends the conversation, **Backspace** goes back to the line before, and a new line that stays empty goes away. One undo takes one line.
  **Add line** adds after the selected line too. A long text wraps in the field and in the list; the game cuts its pages by itself.
- **Flags** are in **Project settings**. One in use cannot be removed. Keep their order once the campaign is published.
- **Names.** The lists of units in **Goal**, visits and dialogue show the name of the character, with the tile when several units have the same one. The ID is in the tooltip.
- **Database.** **Duplicate entry** adds a copy below an entry, with an ID of its own. A copied character is not in the army. **Copies** is the `base` of a character, class or item: type it or choose it from your disc.
  Below it are the values that a record can change in its copy: level, statistics, growths, weapon ranks and skills of a character; caps, highest
  ranks and skills of a class; might, hit, critical, weight and rank of a weapon. A grey number is that of the copy. Type over it to
  change it, clear the field or use **As the copy** to go back. Without a disc folder the grey text says only `copy`.
  The scene does not use these values: play with **F5** to see them.
- **Picture.** **Database → Characters → Choose a PNG...** gives a character a face of your own, in the balloons, on the map and in the status screen. The editor copies the file
  to `art/` in the project, so save the project first. A picture that is in `art/` already is used where it is. **Use the face of the copy** goes back. Draw a bust on a transparent background, wider than tall ([format](../formats/campaign.md#pictures)).
- **Mouth and eyes.** Below the portrait, **Mouth** and **Eyes** take a PNG each: 6 frames for the mouth (open, half open, closed, then the same with a smile) and 3 for the eyes (open, half open, closed), one below the other.
  When a frame is cut out of the portrait, the editor finds where it belongs; else it takes a likely place. Drag it on the picture, or type **X** and **Y** in pixels of the portrait. The picture speaks and blinks at the pace of the game:
  **Speaks** and **Smiles** change what it does there, not the project. It reads the files again when you save them in your drawing program. A portrait of another size moves both along.
- **Icon.** **Database → Items → Choose a PNG...** does the same for the icon of an item: 24x24 pixels, few colors.
- **Music.** **Goal → Theme of the map** lists the pieces of your disc by title. **Use a WAV file...** takes one of your own: the editor copies it to `art/`, so save the project first
  ([format](../formats/campaign.md#music)). There is no player in the editor: hear it with **F5**.
- A new chapter is led by a member who cannot have died before. A copied chapter forces those who joined in the original.
- A change that breaks a rule of the format is refused with the reader's message. Moving, removing or reordering
  chapters and units can still leave a broken project: the footer says where, **Save** refuses it, and each repair is one step.

## Runtime boundary

- [session.cpp](../../port/editor/session.cpp) creates an exclusive temporary
  folder for each run. It writes one [validated source](../formats/campaign.md)
  snapshot, drops optional overlays and starts the desktop host
  with the normal files argument. It removes inherited `FE10_*` environment
  options, sets private user, NAND and mods paths and
  supplies `FE10_EDITOR_SESSION` only to that child. Mod discovery is off, except when
  the author plays a format 2 project that has modules: then its rules are the only mod
  there, in the [sandbox](SCRIPTING.md#the-sandbox) of all script mods. Opening a project
  and its Scene run no code of it. This internal channel is separate from the release
  package launcher.
- [host.cpp](../../port/editor/host.cpp) checks the selected RFEE01 revision
  against the native build, loads the snapshot, binds a small set of existing
  disc records and installs the [compiled chapter](../../port/editor/compile.cpp)
  as [VFS memory buffers](VFS.md) during DVD initialization. It uses
  `fe10.data` 1.1 and `fe10.units` 1.3 to apply movement, HP and item charges
  once, verifying the calculated stats after class bases and caps. The compiler
  emits the chapter's event script and two placement tables. It patches copies
  of the local English message tables. No file in the extract is modified.
- [channel.hpp](../../port/editor/channel.hpp) defines a versioned, single-frame
  mailbox in the private folder. The game uses asynchronous Aurora EFB color
  readback, discards game alpha for display and sends the active image size,
  cursor, turn and unit state. The editor uploads the pixels into one reusable
  WebGPU texture. Input goes through the host's KPAD path. The boot driver
  acknowledges a fresh profile's screens until turn one. Different startup
  flows may need adaptation. The editor times out instead of substituting a
  simulated game.
- The native CMB `after_action` event checks loss first, then reach or rout,
  plays any outcome lines and returns a result. The host observes only the
  generated script's event kind and index. The editor closes the child and
  offers restart, advance or return. Each chapter starts a new session. No
  roster, inventory, progress or game saves carry between chapters. Normal
  sessions never mount the editor buffers or send frames.

## Units of the disc

The asset browser lists the units of your disc: **Characters** (people of the
story) and **Classes** (nameless units of any class). **This campaign** has the characters of the project. Each is a card with a picture of
its map model. Drag one onto the map, or click it and then a tile.
The list beside the search sets their side; a drop on a unit takes its place and keeps its side, which is how to change the player.
A new unit holds a weapon of the campaign that it can use: of the best type of its class and of the lowest rank there is. Without one it has none, and
the foot of the window says so; nothing is added to the items of the campaign. Laguz and dragons get their natural weapon from the game.

## Cards

Units and scenery share the same cards. Search, filters and order are above them: weapon, class, HP and movement for units; kind, size, rule on foot,
animation, height, map and number of uses on the disc for scenery. The list also narrows to **Favourites** (right-click a card),
**Recent** ones and those **In this chapter**. The slider goes from a plain list to large pictures. Rest the pointer on a card: the model turns, larger, with its details.

The editor draws the pictures itself from your disc, without the game, when a card comes on screen; all of them take two or three seconds. They
stay in memory: no file holds them. A few models have no picture (a texture that the disc lacks, or only smoke) and show a symbol. Favourites and recent
cards are kept in `assets.txt` beside the editor's settings.

Click a unit on the map or in the outliner. **Details** has its side, class, HP, movement, weapons and items, and removes it. Another class brings its HP and
a weapon of the campaign that it can use. Movement belongs to the class, so it changes every unit of that class; the panel says how many others there are. The game has one movement per class of
its own: a class of the disc added beside a preset of the same class (`JID_BLADE` for `myrmidon`, `JID_BANDIT` for `bandit`)
takes the movement of the preset, and a chapter whose units give one class two movements does not run. A unit keeps the name and looks the
game gives it. The project stores only the record names (`base`), never anything read from the disc.

## Projection limits

| Source | Current RD binding |
|---|---|
| Flat map | Scene `flat` makes a flat map of the chapter's grid, with `x` and `y` as the margin on each side (1 or more; 18 × 14 to 64 × 64 tiles in all). Units and the cursor stay out of the margin. Terrain without a preset is `plain`. New projects use it. The editor writes the 3D ground itself and covers it with ground textures of the disc's own maps, one per preset or the one of **Database → Terrain → Ground texture**; 28 tiles of bare earth surround the map for the camera. Light and shader settings come from `bmap0202`, a clear day, and the fog from `bmap0101`. |
| Heights | A flat map can have [`heights`](../formats/campaign.md#chapters), painted with the **Height** tool (key 5). The tool puts whole tiles at one height and the tiles next to them become slopes. The margin goes on as the edge of the grid. A slope never stops a unit, however steep: paint the side of a hill with `cliff` to close it. The host stops if the running game has another height. Not for `bmap0101`. |
| Scenery | A flat map can have [`props`](../formats/campaign.md#chapters), placed with the **Scenery** tool (key 6): click to place, drag to move, right-click to pick, Q and E to turn the next one, **Turn** and **Remove** in **Details**. The cards show 365 of the 431 models of the disc's battle maps; the others say why not under **Cannot be placed**. A model is copied with its textures and its animation from the player's disc when the map is built. A closed piece gets a terrain of the disc that only fliers enter, and the height of the model; it may not cover a unit or the goal. **On foot** changes that for one piece. Units walk on bridges, which lie on the higher bank, and on stairs, which go up half a tile per tile: paint the ground at their top that much higher. No two pieces share a tile. On a slope a piece stands at its lowest corner. Roofs do not open, chests and doors are only shapes. |
| Scene | One 32 × 30 `bmap0101` scene in the prologue chapter slot. Both River Post chapters use its existing geometry. The source rectangle translates placements and goals. It does not fence in movement. Check the actual terrain before placing units. |
| Terrain | A terrain entry's optional `radiant` preset gives its painted tiles the rules of an FE10 terrain: `plain`, `paved`, `shallows`, `sand`, `bushes`, `marsh`, `deep` (deep water) or `cliff`. Only fliers enter the last two: a unit or goal placed there is refused. Tiles without a preset keep the scene's own. On `bmap0101` the 3D ground does not change. In format 2, **Database → Terrain → Bonuses** changes avoid, defense, resistance and healing, **Costs of movement** what each kind of unit pays to enter, also a closed preset ([format](../formats/campaign.md#terrain)); the numbers of the preset are grey, and **F5** or a package shows the change, not the Scene. The host rebuilds `map.cmp` in memory and stops if the running game reads another terrain. |
| Characters | One player and up to 31 enemies. One distinct character name per preset per chapter, repeated enemies allowed. A person of the disc can stand in a chapter once if it is the player. No new database slots. |
| Classes | `myrmidon` and `bandit` use generic RD people, their existing models and equipment. 1–60 HP and 1–15 movement are further subject to RD caps. Other combat stats, skills and animations come from RD. |
| Items | Six authored slots after preset equipment. The single `herb` binding gives the Signal lamp the native healing effect. The authored use count is applied in the session. |
| Events | English text in the native parchment window, up to 64 pages per chapter. The preview folds smart punctuation and rejects unsupported characters, controls, # and the vertical bar. No portraits or custom cutscenes yet. |
| Rules | Native movement, combat and AI. Only reach, rout and loss of the one player are compiled. Project scripting, compatible mods and persistent saves stay disabled. |

## Verification

A standalone build of the source editor core requires no game or GPU. Add
`-DFE10_AURORA_DIR=/absolute/path/to/aurora` to configure the GUI as well.

```sh
cmake -S port/editor -B build/editor -G Ninja
cmake --build build/editor
ctest --test-dir build/editor --output-on-failure --no-tests=error
```

For a full desktop build with a verified extract, the opt-in test drives the
real editor's keys through ImGui, the child process and the VM. It checks opaque
color frames, edited deployment, HP and charges, native reach completion,
the next chapter's battle, enemy phase and rout. Allow a few minutes.

```sh
cmake --build build/ci-gfx --target fe10_host fe10_editor fe10_editor_engine_tests
# Add --flat, --hills, --chase or --props before the sample for the generated maps (about a minute each).
# --pieces (about 25 s): every model of the disc that can be placed, in the running game; --steps (about 45 s): a bridge and stairs.
# --ford (about two minutes): Across the ford rebuilt on a map of our own, saved, reopened and played from
# Campaign Studio (M4.2d). With an output folder, the three saved projects and two pictures stay there.
# --reload (about 20 s): three new maps and unit tiles in the running game, without a new process (M4.2e).
# --edit (about 50 s): edit mode, where keys and time move nothing, then reloads that swap, add and remove units (M4.2e).
# --camera (about 20 s): the editor turns, moves and zooms the camera of edit mode; checks the matrices (M4.2e).
build/ci-gfx/editor/fe10_editor_engine_tests sdk/campaigns/river-post build/ci-gfx/fe10_host orig/RFEE01/files
"build/ci-gfx/editor/Campaign Studio.app/Contents/MacOS/Campaign Studio" --rd-smoke
```

The last command checks 180 frames with an actual window. Use
`fe10_editor.exe --rd-smoke` on Windows. The ordinary `--smoke` checks four editor frames only.
The GPU-independent checks run in the graphics suite. The interface test finds each widget by the name that `ui::note` gives it, wherever
the panels are: give a new control a name instead of a position. No original-game parity
or Windows gameplay result follows from these tests.
