# Rules of The Blazing Blade in a campaign

First piece of step 6 of [PHASE4_NEXT.md](PHASE4_NEXT.md) (2026-12-22, macOS ARM64, RFEE01 Rev 0). The user chose FE7 US, Lyn Hard Mode.
[gba.luau](../../sdk/campaigns/rules/gba.luau) changes the fights of a campaign to the formulas of the Game Boy Advance game. It is our own code and holds no data of that game.

## Use

Copy the file to `res/` of a format 2 project, declare it, then call it from `res/main.luau`:

```json
"rules": {"runtime": "fe10.luau@1", "modules": ["main.luau", "gba.luau"]}
```

```lua
require("./gba").apply({ bosses = { PID_batta = true } }) -- PID_ and the ID of the character
```

`thieves`, `power` and `promoted` (by `JID_` and the ID of the class) complete the EXP formulas. Every class has the power 3 without them.

## What changes

| Rule | Radiant Dawn | With the module | Hook |
|---|---|---|---|
| Attack speed | Speed − (weight − **strength**), 0 at least | Speed − (weight − **constitution**), 0 at least | `on_forecast` |
| Hit | Weapon + 2 × skill + luck | Weapon + 2 × skill + **half of the luck** | `on_forecast` |
| Avoid | 2 × attack speed + luck | The same, from the new speed | `on_forecast` |
| Weapon triangle | 1 damage, 10 hit | 1 damage, **15 hit** | `on_triangle` |
| Triangle turned around by one of the two weapons, [`reaver`](../formats/campaign.md#reaver) | The same numbers | **Twice**: 2 damage, 30 hit | `on_triangle` |
| Effective weapon | 3 × (might + triangle) | **2 ×** (might + triangle) | `on_forecast` |
| Attack with a [ballista](../formats/campaign.md#ballistae) | Its might | Its might + the **strength** of the archer | `on_forecast` |
| Biorhythm, affinity of the chapter | Yes | None. Supports stay those of the game | `on_biorhythm`, `on_affinity` |
| EXP | Its own formula | Fight, kill, boss, thief; 1 without damage | `on_exp` |
| Level-up | One roll for each statistic | All rolled again, twice at most, when none rises. From the random stream of the campaign | `on_levelup_gain` |

Already the same: a second attack at 4 more speed, a critical hit three times the damage, critical rate from half of the skill less the luck of the other, two random numbers for a hit and one for a critical hit.

Sources of the formulas, read on 2026-12-22: [Serenes Forest](https://serenesforest.net/blazing-sword/miscellaneous/calculations/) and Fire Emblem Wiki
([hit](https://fireemblemwiki.org/wiki/Hit_rate), [speed](https://fireemblemwiki.org/wiki/Attack_speed), [triangle](https://fireemblemwiki.org/wiki/Weapon_triangle),
[EXP](https://fireemblemwiki.org/wiki/Experience), [effective weapons](https://fireemblemwiki.org/wiki/Bonus_damage), read on 2026-12-25: twice for every weapon outside Japan, [random numbers and level-ups](https://fireemblemwiki.org/wiki/Random_number_generator),
[terrain](https://fireemblemwiki.org/wiki/Terrain/Game_Boy_Advance_games)). **Nothing was compared with a running copy of the game yet**, only the data of the two chapters with a [Japanese ROM](#compared-with-the-japanese-rom). Neither source says which EXP factor Lyn's modes have: the module takes 1.

## Evidence

`tools/port/script_checks/gba/check.sh NEW_FOLDER` (10 PASS, about 20 s) plays the same made-up chapter with and without the module: two fights, a kill, a level-up.
`expected.py` computes every number again from the project, not from the module. With the rules the player strikes twice (speed 5 against 1), without them the enemy does (0 against 6).
The player's weapon weighs more than strength and speed together: the game stops the speed at 0 before the hook. The first version of the module did not count with that and gave
slow units with a heavy weapon too much speed. The Prologue below showed it; the check now has such a unit, and the old module fails it.
The player's weapon is effective against the class of the enemy: might 4, triangle 1 and strength 2 give 17 without the rules and 12 with them. The game's own code says the same (`battleForecastCompute`).
That the triangle is doubled as well is our reading of the formula: the pages below give the factor, not this detail.
Rolls are forced to hit: a fight without damage and a level-up without a gain were only checked as formulas.

**With F5** (2026-12-22, same platform): `fe10_editor_engine_tests --rules` plays one fight from Campaign Studio with the module and without. The sentry keeps 12 of 30 HP
with it (two strikes) and 21 without. A module with a syntax error, and one that fails at the first turn, end the test with their file, line and message.

## Gaps of the engine

**Closed on 2026-12-22:** the bonuses of a terrain are [fields of the format](../formats/campaign.md#terrain). For the two chapters:

| Terrain there | In the project |
|---|---|
| Forest | `bushes` with `avoid` 20, `def` 1. Costs: 2, riders 3 |
| Fort | `paved` or `plain` with `avoid` 20, `def` 2, `heal` 20 |
| Gate | The same with `heal` 10 |
| Mountain | The look of `cliff` with `avoid` 30, `def` 1. Costs: 4 on foot, 3 for brigands, closed to riders |
| Peak | `cliff` with `avoid` 40, `def` 2. Cost: 4 for brigands, closed to the others |
| River | `deep`. Costs: 5 on foot and for brigands, closed to riders. Water that nobody crosses is a terrain of its own |

**Also closed on 2026-12-22:** riders with two weapon types. A Cavalier uses swords and lances there, and no rider of the disc without wings has both.
The field [`looks`](../formats/campaign.md#database) gives a class the models of another one with a weapon type: `JID_SWORDKNIGHT` with the look of `JID_LANCEKNIGHT` for the lance.

**Closed on 2026-12-23:** an enemy who walks to a tile, with `walk` and `to` ([format](../formats/campaign.md#behaviour)).

**Closed on 2026-12-25:** the last words of a boss, with the moment [`death`](../formats/campaign.md#moments), and the factor of effective weapons, two instead of three.

**Closed on 2026-12-28:** weapons that turn the triangle around, with [`reaver`](../formats/campaign.md#reaver). The Japanese ROM changes the sign and doubles both numbers, and does nothing when both weapons do it (the code at 0x2a5d4 of the file).
`tools/port/script_checks/triangle/check.sh NEW_FOLDER` plays the four pairs with the rules and without, from both sides.

**Closed on 2026-12-28 too:** Nosferatu, Luna and Eclipse, with [`effect`](../formats/campaign.md#effects) of an item: `drains`, `pierces`, `halves`. In the Japanese ROM, byte 31 of an item is 2 for a weapon that drains and 3 for one that halves, and the bit 0x20000 of its abilities (bytes 8 to 11)
ignores the defense. The code at 0x293f0 of the file sets the attack to half of the HP, rounded up and at least 1, and both critical rates to 0. One difference stays: a might of 0, that of Luna, counts as 1 here. `tools/port/script_checks/tomes/check.sh NEW_FOLDER` plays them with the rules and without.

**Closed on 2026-12-29:** magic swords (Light Brand, Runesword) and the Devil Axe, with [`magic`](../formats/campaign.md#magic) and the effect `backfires` of an item. In the Japanese ROM, the code at 0x2939c of the file takes half of the strength from the attack of items 0x10, 0x11 and 0x99, at any distance, and sets the
critical rate to 0; the bit 0x40 of byte 8 of an item makes the resistance count. Byte 31 is 4 for the Devil Axe: at 0x2989e, a strike that hits takes the HP of its user, 31 less the luck times in 100. `tools/port/script_checks/weapons/check.sh NEW_FOLDER` plays them with the rules and without.

**Also closed on 2026-12-29:** the staves Berserk and Warp, with the effects [`enrages` and `warps`](../formats/campaign.md#effects). In the Japanese ROM, the code at 0x2cc96 of the file gives the status 4 to the target of item 0x52, beside 3 for Silence and 2 for Sleep, and the code at 0x188c0 makes half of the magic at least 5, the distance of Warp.
`tools/port/script_checks/fury/check.sh NEW_FOLDER` plays them.

**Also closed on 2026-12-29:** secret shops, with the kind [`secret`](../formats/campaign.md#shops) of a place and its field `needs`. In the Japanese ROM they are the kind 0x15 beside 0x13 (armory) and 0x14 (vendor), and the code at 0x78df0 of the file asks whether the visitor carries item 0x71, the Member Card.
`tools/port/script_checks/secret/check.sh NEW_FOLDER` plays them.

**Also closed on 2026-12-29:** somebody who comes only when enough of something has happened, or not enough, with [`flags`](../formats/campaign.md#behaviour) of a unit and `set` of a door. In the Japanese ROM a scene asks a function (command 0x46): the one at 0x7e188 counts three fallen enemies, the one at 0x7e1e8 nine doors, and one of two swordsmen comes.
A unit can also join the army at the victory under such a condition. `tools/port/script_checks/tallies/check.sh NEW_FOLDER` plays them.

**Also closed on 2026-12-28:** ballistae, a kind of [place](../formats/campaign.md#ballistae). The three of the ROM have the ranges of the three of the disc. `tools/port/script_checks/ballistae/check.sh NEW_FOLDER` plays them with the rules and without: for that, a side of
[`on_forecast`](SCRIPTING.md#fe10battle) now says what `weapon` it uses.

**Also closed on 2026-12-23:** the costs and the look of a terrain. `costs` opens a closed preset, so a mountain looks like rock and no more like a marsh.
The costs in the table are those of the Japanese ROM for the classes of the two chapters.

What stands between a rebuilt chapter and the original, to extend while the two chapters are made:

| Gap | Detail | Way out |
|---|---|---|
| Moving again | There a rider may move on after a trade or a visit, not after an attack. Canto here also follows an attack, so the riders have no such skill | A hook, or nothing |
| Random values of enemies | Some enemies there differ a little in every game. Here they are fixed, inside the same range | Growths of enemies in Luau, when it matters |
| Large tent | The disc has no tent of that size as a preset; a low house of 3 × 2 stands there | A model from the asset browser |
| Faces and map models | Those of the `base` character. Own faces are possible, with eyes and a mouth that move ([pictures](../formats/campaign.md#pictures)), own models are not | Later |
| Arrow of the biorhythm | The unit window still shows it, without effect | A switch in the engine, if it disturbs |
| Enemy choices | The enemy's search uses its own copy of the speed rule and does not see the hooks ([SCRIPTING.md](SCRIPTING.md#fe10battle)). Its priorities differ too | Compare the turns first |
| Magic triangle, rank S, bonus of the Swordmaster | Left as in Radiant Dawn | Later, when a chapter needs them |
| Status screen | Whether it shows the new speed and hit was not looked at | Look, then decide |
| EXP below 1 | The sources disagree on the least EXP of a fight with damage; the module gives 0. It needs an enemy 29 levels lower | Reference copy |

## The two chapters

**Story of both chapters** (2026-12-25, macOS ARM64, Rev 0, outside this repository): opening and closing [scenes](../formats/campaign.md#scenes) with backgrounds and music, talks and battle talks, with faces that blink and speak.
The faces and backgrounds come from the user's own ROM with a script that stays with the project, and the lines are an adaptation in our own words. A bot played it once from the opening of the Prologue through the save into the end of Chapter 1, with
shortened battles (survive one turn, the bosses next to Lyn). Open: the pictures of the original on the map itself. Units can walk during a talk since the same day
([format](../formats/campaign.md#units-that-walk)); the chapters do not use it yet.

### Prologue

Rebuilt on 2026-12-22 as a format 2 project **outside this repository**: map, two enemies, their weapons, the terrain, Seize, own dialogue. Its values come from Fire Emblem Wiki
([chapter](https://fireemblemwiki.org/wiki/A_Girl_from_the_Plains), [terrain](https://fireemblemwiki.org/wiki/Terrain/Game_Boy_Advance_games)), not from a ROM. The files were written directly, not with Campaign Studio.

| | State (macOS ARM64, Rev 0, `fe10_host --campaign`, played by a bot) |
|---|---|
| Plays | From the first line to Seize and the closing line, with forced hits; the boss falls in turn 4 |
| Forecasts | Attack, speed, hit, avoid, rate and critical of the four match-ups equal the formulas of the original, with the gate's bonuses |
| Also equal by formula | Damage on a forest and on the gate, 10 % healing of the boss, EXP of a fight, a kill and the boss |
| With real dice | Four games: the boss falls in three, the player in one, and the chapter starts again. The bot never heals |
| Enemies | The boss stays on the gate. The other walks from the first turn; so it does in the Japanese ROM ([below](#compared-with-the-japanese-rom)) |
| Not done | A run by hand, **F5** in Campaign Studio, the comparison with a running copy |

### Chapter 1

Rebuilt on 2026-12-22 as the second chapter of the same project: map, three player units, five enemies, Rout ([chapter](https://fireemblemwiki.org/wiki/Footsteps_of_Fate)). Same way, same platform.

| | State (macOS ARM64, Rev 0, `fe10_host --campaign`, played by a bot) |
|---|---|
| Both in one game | Prologue, Seize, the save after it, Chapter 1 with the level and the items of the Prologue; two new members join |
| After a quit | The save opens Chapter 1 with the same army: places, HP, level, EXP, gains, number of items |
| To the end | Rout on turn 4 with forced hits, closing line, end of the campaign, the game offers its clear save |
| With real dice | Three games from that save: two won on turn 6, one not finished after eight turns. The lance rider died in two |
| Both knights in one class | Since the same day: sword and lance for both, with their ranks there. Kent takes his lance from the menu and fights with it, on the map and in the battle scene; the chapter is won. Four more games from a new save: two with forced hits won, two with dice (equal ones) not finished after five turns, Sain dead |
| Numbers | 150 forecast sides, 76 strikes and 39 EXP gains of four games equal the formulas of the original, computed from the project files, on plain and forest, with a level-up. The Prologue: 94, 51 and 19 |
| Not done | A run by hand, **F5** in Campaign Studio, the comparison with a running copy |

### Chapter 2

Rebuilt on 2026-12-25 as the third chapter of the same project, outside this repository, from the Japanese ROM: map, tiles, levels and orders of the six enemies, three houses, a cracked wall of 20 HP, Seize. Gates and thrones keep the
American bonuses (Fire Emblem Wiki: a throne gives 20 avoid, 2 defense and 5 resistance). The boss leaves his vulnerary, and the victory gives Lyn the sword that only she can use (might 8, hit 80, critical 20, weight 3, 45 uses, against armor and riders).

| | State (macOS ARM64, Rev 0, `fe10_host --campaign`, played by a bot) |
|---|---|
| In order | The three chapters in one game with a save after each. The first two were cut to one turn of survival for this. Lyn, Kent and Sain arrive with their items |
| Scenes | Opening, talk on the map, both battle talks that were tried, the closing scenes: all lines, with their faces and backgrounds |
| Last words | The bosses of the three chapters speak as they fall, each defeated once with changed numbers (1 HP). The vulnerary of the last one comes after |
| Goal | Two visits, the first blow on the wall, the boss defeated with changed numbers (1 HP), Seize, the sword in the pack |
| Enemies | Three turns with their real orders: three bandits come from the first turn, two wait, the boss stays on the throne. They strike and are struck |
| Files | `verify.py`: 131 lines, all PASS for the three chapters |
| Not done | A whole game with the real numbers and enemies, a run by hand, the original in a running game |

### Compared with the Japanese ROM

On 2026-12-23 the data of both chapters was read from a Japanese ROM (`AE7J`, revision 0), kept outside this repository. **Data only:** no game was run, and no formula was read from its code.
The project follows the American version, which can differ. A value that differs is noted here, and the project keeps its own until the user decides.

| | Result |
|---|---|
| Characters, classes, weapons | 154 values compared (statistics, growths, ranks, caps, movement, items): 150 equal. The other four are one enemy with a level given by the game (`autolevel`), one point above its base |
| Units | Same tiles, levels and items for all of them. Kent and Sain stand where the project has them |
| Orders | Both bosses hold their tile. One bandit of the Prologue and two of Chapter 1 pursue from the start, one waits for a unit in reach |
| The south bandit of Chapter 1 | His order starts with a command that names a tile, a forest three tiles west of him. The meaning of the command is read from its numbers. **Corrected on 2026-12-23**: he has the new `ai` `walk` to that tile. In three games of a bot he goes there on turn 1, and strikes who is in reach |
| Maps | 298 of 300 tiles agree. Chapter 1: the tile under Kent is a **forest**, not a plain (corrected in the project on 2026-12-23); one tile of the south river is another kind of closed ground. The ground under the enemies is right. The tent of the Prologue closes its six tiles |
| Terrain | Forest, mountain and the costs of the table above agree |
| Gate | **30 avoid and 3 defense**, against 20 and 2 in the project. Fire Emblem Wiki says that the bonuses of gates and thrones were [reduced outside Japan](https://fireemblemwiki.org/wiki/List_of_version_differences/Fire_Emblem:_The_Blazing_Blade), so the project keeps 20 and 2 |

The same page says that most effective weapons have three times the might in Japan. For the American values of a gate, of effective weapons and for the texts, only an American copy (`AE7E`) can tell.

## Not tested

Bows and magic, a staff, an ally's fight, a save and a rewind with the rules, Windows, Rev 1. The file has not been through a Luau type checker.
