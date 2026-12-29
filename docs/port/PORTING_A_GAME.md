# Porting another Fire Emblem to this engine

How to bring a whole game of the series into a campaign for the Radiant Dawn engine, quickly. Written on 2026-12-28 from the port of
The Blazing Blade (FE7, 48 chapters), which is not finished: see [What is proven](#what-is-proven). Advice that comes from judgement and not from that port is marked *(judgement)*.

**In one sentence:** read the whole game first, convert it all by program, fix what stops the most chapters first, and keep hands and agents for what a program cannot do, which is mostly the text.

## The mistake to avoid

FE7 was first ported chapter by chapter. Every chapter hit a wall of its own (a lever, a visit that recruits, an arrival under a condition), each wall was
solved for that chapter, and nobody knew what the next one would need. Chapters 3 to 6 took from 2026-12-25 to 2026-12-27.
After that the ROM was mapped as a whole. All 48 chapters were then imported, and 41 of them written, between 2026-12-27 and 2026-12-28.

Working by chapter is right for two or three of them, to learn what a good chapter looks like here. After that, work **by layer**: one kind of data, for all chapters at once.

## The order

| Step | Result | Go on when |
|---|---|---|
| 0. Choose and prepare | Game, version, rules on content, a private folder | The owner's own copy is identified by its hash |
| 1. One pilot by hand | One small chapter, played | It feels right in the game |
| 2. Map the whole game | Every chapter, scene, text and table as JSON, and a list of gaps | Every text has a known place or is listed as an orphan |
| 3. Shared tables | One entry for every person, class, item, terrain | No chapter reports a missing entry. Then **freeze the IDs** |
| 4. Import everything | A program that writes any chapter, in any mode | A batch check of all variants passes, exceptions listed |
| 5. Whole campaign | One project with all chapters in order | The checker accepts it as one piece |
| 6. Gaps of the engine | Format and engine work, widest gap first | Each gap has a small check of its own |
| 7. Text | One file for each chapter | Checked by program, then read in story order by one reader |
| 8. Play | Notes, balance, corrections | A person has finished it |

Steps 6 and 7 can run side by side: they touch different files. Step 5 belongs **before** the text. In FE7 it came after, and that was too late (below).

## 0. Choose and prepare

- **Content stays out of the repository.** The tools read the player's own copy. No text, picture, music, map or table of the other game goes into this repository or a shared package. Keep the port in a folder beside it.
- **Text is rewritten, not translated:** an adaptation in our own words. Say so to everybody who writes.
- Look for existing knowledge of the format first (disassembly, community documentation), and check its licence. Use it to find addresses, then check them against the file itself.
- Decide early, and write down: which routes and difficulties, one ending or several, what happens to a player avatar, which side modes are dropped.
- Choose the version by what can be read best. The language of the original matters little if the text is rewritten. English names are then a table of their own.

## 1. One pilot by hand

Take an early chapter with few features. Build it in Campaign Studio and play it. The aim is a **reference**: size of the map, look of the tiles, pace of a scene, balance of the numbers under the [rules module](GBA_RULES.md).
Two or three of them are enough. Later the importer must give the same chapter, so the pilot is also its first test.

## 2. Map the whole game

One program reads the file and writes one JSON for each chapter, one for each table, and a readable list. Nothing is converted yet.

1. **Find the chapter table** and follow its pointers: map, tile set, events, units, goal, music, next chapter.
2. **Decode every event command**, also those that will be ignored. Get the length of each from the interpreter in the game's code, not by guessing. An unknown command is recorded with its count.
3. **Decode every text**, with control codes (speaker, position, face, pause).
4. **Turn the question around:** which texts and scenes are used by nothing? In FE7 this found scenes that are called from code, the lines of fights and deaths, and supports.
5. **Read each mode and difficulty apart.** Read all at once, FE7's later chapters had far too many reinforcements.
6. **Count the gaps:** each feature the campaign format lacks, with the list of chapters that use it. This list orders step 6.

What to look for, by layer:

| Layer | Usual shape on a cartridge | In a campaign |
|---|---|---|
| Maps | Compressed grid of tile numbers, one tile set for several maps | Terrain, height and scenery, through a table from tile to terrain |
| Units | Lists with person, class, level, start and target tile, items, behaviour | `units`, `deploy`, behaviour, `turn` |
| Events | Bytecode, called by turn, tile, talk, flag | `moments`, `places`, scenes, flags |
| Text | One table of compressed strings, called by number | Lines of a scene |
| People, classes, items | Records of a fixed size | `database.json`, each a copy of a record of the disc with other numbers |
| Portraits, icons | Pieces and palettes | Pictures of the project, made on the player's machine |

GBA titles share much of this. GameCube, Wii, DS, 3DS and Switch titles have other containers and scripts: only the method carries over. Path of Radiance should be closest to this engine *(judgement)*.

## 3. Shared tables

Everything a person decides goes in **tables that can be edited, never in the code of the importer**: names and IDs, tile to terrain, class to class of the disc, item to item, owner of a personal weapon, faces, moods to music.

- Fill them for the whole game in one go. One person with two numbers is one entry. A boss met again with other numbers is two.
- Leave something out **on purpose** with an explicit empty entry. A missing entry stays an error.
- Freeze the IDs before several people or agents start. A renamed ID breaks every file that has it.
- A copied record is known to the engine by its ID in more places than the tables. Read [items_by_id.md](../formats/items_by_id.md) and [people_by_id.md](../formats/people_by_id.md) before choosing what to copy, not after the first odd behaviour.

## 4. Import everything

`import NEW_FOLDER CHAPTERS --mode M --difficulty D`:

- Always writes a **new folder**, never over a project. Same input, same output.
- Reports what it dropped, moved or guessed, chapter by chapter. Silence means exact.
- Moves nobody and invents nothing without a note.
- Has a batch: every chapter × mode × difficulty, in parallel, with one line for each failure. FE7 has 216 variants and they take about a minute. Run it after every change, not only on the chapter being fixed.

A fix made by hand in an imported project is lost at the next import. Put it in a table, in the importer or in a separate file that is applied afterwards, as the text is.

## 5. One campaign, early

A chapter that passes alone can still be wrong in its place. Put all chapters in one project **as soon as the importer writes them**. In FE7 this step alone found:

- a member of the army who stands as an ally in a chapter before joining: the format refuses it, so a double stands in;
- people who were taken as members before any chapter brought them, and some whom no chapter brings;
- a lord who must survive in one chapter and could fall in an earlier one, where the defeat did not name them;
- a last chapter without an army, because it goes on from the one before;
- places for the army that no scene names, only the header of the chapter.

Have the program print **who joins where, and who never joins**. That list is the fastest review of a whole campaign.
Alternative chapters: the format is one line of chapters. Choose one, and prefer the one whose consequences agree with later chapters.

## 6. Gaps of the engine

Sort them by the number of chapters, then by how badly the chapter suffers. For each one:

1. **Does Radiant Dawn do it already?** Then only the format lacks it: usually cheap. FE7's list has weapons that turn the triangle around, doors, levers, staves, fog, ballistae.
2. **Can a Luau rule do it?** See [MOD_HOOKS.md](MOD_HOOKS.md) and [GBA_RULES.md](GBA_RULES.md).
3. **Can the design be bent?** Two conditions for victory become one, a secret shop becomes an ordinary one. Note it, go on, come back if it matters.
4. Only then new engine code.

One gap at a time, each with a small project and a check in `tools/port/script_checks/`, on the disc's data only. Then import everything again: a gap closed in the importer closes in all chapters at once.

Limits that shaped FE7 (reference: [campaign.md](../formats/campaign.md)):

| Limit | What it means |
|---|---|
| 254 live units, the army and those still to come included | Endless reinforcements must be cut |
| 78 chapters, 59 of them in one playthrough; 96 flags with the places and moments of the chapter | FE7 with all its routes needs exactly 78 |
| 15 characters for the ID of a person, class or item | Think of it when naming |
| 127 for a statistic or a cap | A last boss with more needs another way |
| 20 terrains with rules of their own | FE7 needs exactly 20: merge early |
| A defeat names a unit and three others, never an enemy | An enemy who must live cannot be protected |
| One `if` and one `unless` for a scene, five portraits at once | Split the scene |
| A route is a list of chapters of its own | Import each route apart, then merge them: a question leads to one or the other ([Ways on](../formats/campaign.md#ways-on)) |

## 7. Text

This is the longest part by hand, and the one that parallel agents do well: chapters are independent files.

Prepare first, in this order:

1. A **file format for writers**, plain text, one file for each chapter. Nobody writes JSON by hand.
2. `brief N`: everything the original has for that chapter, in order: scenes, speakers, slots to fill (talks, visits, bosses).
3. `check N`: imports the chapter in each mode, applies the text, runs the checker, and lists empty slots and unused sections. Its answer is `OK` or a list with line numbers.
4. A **guide**: rules, length, voices of the people, spelling of the names, and what happens chapter by chapter, so that nobody knows something too early.
5. One **model chapter**, seen in the game. Its form is copied by everybody, with its faults.

Then one agent for each chapter:

- It writes one file and changes nothing shared. If a table or tool seems wrong, it reports it.
- It gets the guide, the model, the brief and the command to check. Nothing else is needed.
- Its report is short: result, what it left out, **what the importer seems to get wrong**. For FE7 these reports were the best review of the importer: missing lords, recruits, goals.
- Start with three or four, correct the guide, then the rest *(judgement: with FE7 the guide was corrected after the fact)*.

Afterwards **one reader reads all chapters in story order**. The program finds an empty slot; it does not find somebody who arrives twice, a secret told ten chapters early, or two alternative chapters that both tell the same scene. Every one of these happened.

## 8. Tests

Say which rung was reached, never just "works":

1. **Checked:** `fe10_campaign_check --fe10-limits`.
2. **Built:** `fe10_campaign_pack` with the disc, and `fe10_campaign_build`.
3. **Starts:** the game opens the chapter, and every unit of turn 1 is on the tile of the project.
4. **Seen:** pictures of the opening, looked at.
5. **Played:** a person or a bot finishes it, victory and defeat.
6. **Campaign:** chapters in a row with army and save.

- Automated runs: `FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SND_OUT=null`, with a throwaway user folder for each run. Four to six side by side are fine.
- Test the test. A probe that listed units when the turn began saw none once chapters had long openings; it had to wait until the list stood still. A check that reports the same for everything is broken until shown otherwise.
- Take samples by feature, not by number: one chapter with fog, one with a boat, one with doors, the first, the last, the largest.
- Copies of the checker go stale while others change the format. Refresh them before blaming the project.

## Working with several agents or sessions

- **Fan out over data, not over the engine.** Chapters are independent. The importer, the format and the engine are not: one writer each.
- The one who fans out keeps the shared files, collects the reports and fixes the shared tools between two waves.
- Simple, repeated work goes to a smaller model; reading everything in order and engine work do not.
- Write facts in a file as soon as they are found (addresses, commands, decisions, with their evidence). A long port outlives any conversation.
- Copy a tool or project before changing it, with the reason in the folder's name.
- Commit engine work gap by gap. It is of use without the port.

## For the next game, from the first day

1. Pilot chapter by hand, played.
2. Map of the whole file, with orphans and gaps counted.
3. Tables for the whole game, IDs frozen.
4. Importer with batch check; whole campaign in one project the same day.
5. "Who joins where" read by a person who knows the game.
6. Engine gaps by width, one session at a time. Beside it: text tools, three trial chapters, corrected guide, then all others.
7. One reader over everything; samples in the game after every wave.
8. A person plays from the start. Balance only now: before this, the numbers still move.

Much can be used again: the campaign format, the checks, the story format with its brief and check, and for GBA games the rules module. New each time: the reader of the file, the tables, the cast and the guide *(judgement)*.

## What is proven

State of the FE7 port on 2026-12-28, macOS ARM64, `RFEE01` Rev 0:

- 215 of 216 imports pass the checker. The one that does not has more than 254 units (chapter 44, Hector, hard).
- Two whole campaigns on normal, 28 and 32 chapters with their text, pass the checker as one project each, are packed and built with the disc, and start in the game with their first chapter.
- In the game: openings of seven chapters looked at in pictures; units of turn 1 on their tiles in eight chapters with text.
- **Not proven:** no chapter from 12 on was played to its end, so no second chapter of a campaign was reached. Balance, pace and the hand-over between those chapters are unknown. Windows was not tried.
