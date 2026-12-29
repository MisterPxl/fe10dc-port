# Where the game knows a class or a character by its ID

The classes and the characters of a campaign are copies of records of the disc under IDs of their own ([campaign.md](campaign.md)), as its items are.
This is the list of the code that looks for the ID of the original, made on 2026-12-27 in the way of [items_by_id.md](items_by_id.md).
Marks: **[V]** seen in the game (macOS ARM64, Rev 0), **[C]** from the code only.

## How the list was made

1. `tools/port/id_uses.py JID_` and `PID_` follow the 7 class names and the 28 character names in the executable to the functions that use them: 5 and 19. None is left over.
2. Names in the files of the disc, outside of the scripts, maps and models: `FE10Data.cms`, `FE10Battle.cms`, `FE10Growth.cms`, `FE10Conversation.cms`, `FE10Epilogue.bin`, `FE10Intro.bin`,
   `Cp/cp_data.cms`, `Sound/sound_data*.cms`. A campaign writes its own scripts, placements and messages, with its own IDs.
3. Code that reads the ID from the record of a unit (+0xEC the character, +0xF0 the class) and gives it to a string function. This step is a search, not a proof.

No code asks for a class or a character by a constant number.

## What knows copies

| Code | What it decides | Evidence |
| --- | --- | --- |
| `fxEntryIndexForUnit` with `FE10BTex` | the colours of a fighter in a battle scene. They go by `AID_*`, then character, class and army. A copy of a soldier of Crimea wore the usual colours of the class (`knisL_b.tpl`), now those of Crimea (`knisL_c.tpl`) | **[V]** `script_checks/looks` |
| `battleUnitRecordForUnit` with `FE10BAnimData` | the model of a fighter: by `AID_*`, character and class, character, class. Two characters have a line that their `AID_*` or class does not lead to. A copy of `PID_RUBALE` had the model `solSb`, now `solSr`. `PID_ASTARTE_AURA` is the other one **[C]** | **[V]** a fight before and after |
| `battleUnitRecordForUnit` with `FE10BAnimData` | the battle model, by `AID_*`, character and class. A character of a campaign with a `model` gets its own (`fe10_unit_model`) | **[V]** `script_checks/models` |
| the same two, and `unitAnimSetName` | the look of a copied class in a battle and on the map (`fe10_unit_look`) | **[V]** `script_checks/looks` |

The host puts the disc's record in place of the copy: `fe10_person_original` (`port/editor/campaign_host.cpp`). With the tables of the disc, 136 of the 461 characters have colours
of their own that way, 133 of them among the 406 that can be copied: the armies of Begnion, Daein and Crimea, and many leaders.

`script_checks/copies` copies the 129 classes that do not transform and the 406 characters who have one, and compares each record with that of its base after loading: no difference **[V]**, but
for what the builder changes on purpose. It takes `SID_HERO` away, gives everyone a message for their fall, and keeps the HP within those of the class.

## What a copy does in another way, on purpose or not **[C]**

- **Portraits of a promoted character** (`unitGetFaceId`, `unitPortraitNameByPerson`, `talkFaceIdFromPerson`): Ike, Micaiah, Sothe, Lucia and Meg get another face from a skill of the class. A copy keeps its own `portrait`, or
  the first face of its `base`, which the editor shows too.
- **Battle music** (`soundBattleBgmEntryMatches`, `Sound/sound_data*.cms`): some leaders bring their own piece. A copy brings the usual one.
- **Statistics by level** (`unitAutoLevelFromTable`, `FE10Growth.cms`): the disc places some units with numbers from a table by character. A copy has none there and keeps the numbers of its record, which are those that the campaign gives.
- **Colours with a second weapon.** The lists of colours are those of a class. A copy of `PID_CRIMEASKNIGHT` that looks like a lance knight with `looks` has the usual colours of that class in a battle scene **[V]**: the
  disc has a line for `PID_CRIMEALKNIGHT` there. On the map it keeps those of Crimea.
- **Supports and bonds** (`RelianceData`, `KiznaData`) join characters of the disc. A copy has none ([fe10data.md](fe10data.md)).

## What need not know them **[C]**

- `unitCanUseItem`: a weapon that only `JID_BKNIGHT` can use. The disc has no such class.
- `unitFindWarpDestination`: takes the costs of movement of the Pegasus Knight, whoever moves.
- `unitHeronSongEffectId`, `unitHeronBlissEffectId`, `unitHeronSorrowEffectId`, `unitHeronSongIdAtLevel30`, `unitHeronSongIdAtClassMax`: how far the three herons sing. The builder copies no class that transforms, and a heron needs theirs.
- `scriptEnemyUnitCheckByPID`, `scriptEnemyMonkCheck`, `scriptEnemySelfDefenceCheck`, `scriptEnemyTigerCheck`: conditions of story chapters.
- `chapterAdvance`, `mapHeapSwapRunChild`, `armyFindHeroUnit`, `relationChartPersonCardDraw`, `staffRollLoad`, `fe8DataApplySupportsToSave`, and `PID_SOTHE` in `unitInitFromSpawnRecord`: Ike as the leader, the end of the story, data of Path of Radiance.
  Without Ike `armyFindHeroUnit` takes a unit with `SID_HERO`.
- `unitPairNotInRelationList`, `unitPairBattleAllowed` with `NOBTL_*`: characters of the story who will not fight each other. `battleScriptedPairFlagsSet`: the last fight.
- `aiSpecialAstartePrtHeal`, `aiSpecialAstartePrtHealSp`, and `aiSelectPersonIs` to `aiSelectPersonNotInListNearTarget` with `Cp/cp_data.cms`: targets of the AI by name, in orders that the builder does not give.
- `triangleAttackTalkOpen`, `scriptDefaultDieTalk`, `scriptDefaultEscapeTalk`: names of events and messages, which the builder writes for the copy. `nameRegistryPidName`, `nameRegistryJidName`: names of a save.

## What does not know them yet **[C]**

No campaign gets there today:

- **Who may learn a skill** (`unitMeetsRequirement`, called by `skillRequirementsMet` for the skill screens of the base): the lists of 18 skills name classes and characters, such as `JID_PRIEST` for `SID_COUNTER`. A copied priest
  could learn it. A campaign has no base.
- **Transformed classes and herons**, once the builder copies them: the songs above, and `SID_CALL` or the waves of the dragons in the same lists.

Skills have the same question: `id_uses.py` finds 538 functions for `SID_`. They were not read. A campaign takes the skills of the disc and does not copy them.
