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
| `fn_800A6F98` with `FE10BTex` | the colours of a fighter in a battle scene. They go by `AID_*`, then character, class and army. A copy of a soldier of Crimea wore the usual colours of the class (`knisL_b.tpl`), now those of Crimea (`knisL_c.tpl`) | **[V]** `script_checks/looks` |
| `fn_800A75E8` with `FE10BAnimData` | the model of a fighter: by `AID_*`, character and class, character, class. Two characters have a line that their `AID_*` or class does not lead to. A copy of `PID_RUBALE` had the model `solSb`, now `solSr`. `PID_ASTARTE_AURA` is the other one **[C]** | **[V]** a fight before and after |
| `fn_800A75E8` with `FE10BAnimData` | the battle model, by `AID_*`, character and class. A character of a campaign with a `model` gets its own (`fe10_unit_model`) | **[V]** `script_checks/models` |
| the same two, and `fn_800F416C` | the look of a copied class in a battle and on the map (`fe10_unit_look`) | **[V]** `script_checks/looks` |

The host puts the disc's record in place of the copy: `fe10_person_original` (`port/editor/campaign_host.cpp`). With the tables of the disc, 136 of the 461 characters have colours
of their own that way, 133 of them among the 406 that can be copied: the armies of Begnion, Daein and Crimea, and many leaders.

`script_checks/copies` copies the 129 classes that do not transform and the 406 characters who have one, and compares each record with that of its base after loading: no difference **[V]**, but
for what the builder changes on purpose. It takes `SID_HERO` away, gives everyone a message for their fall, and keeps the HP within those of the class.

## What a copy does in another way, on purpose or not **[C]**

- **Portraits of a promoted character** (`fn_801246A4`, `fn_8012486C`, `fn_8014AE04`): Ike, Micaiah, Sothe, Lucia and Meg get another face from a skill of the class. A copy keeps its own `portrait`, or
  the first face of its `base`, which the editor shows too.
- **Battle music** (`fn_80068638`, `Sound/sound_data*.cms`): some leaders bring their own piece. A copy brings the usual one.
- **Statistics by level** (`fn_8011F9C4`, `FE10Growth.cms`): the disc places some units with numbers from a table by character. A copy has none there and keeps the numbers of its record, which are those that the campaign gives.
- **Colours with a second weapon.** The lists of colours are those of a class. A copy of `PID_CRIMEASKNIGHT` that looks like a lance knight with `looks` has the usual colours of that class in a battle scene **[V]**: the
  disc has a line for `PID_CRIMEALKNIGHT` there. On the map it keeps those of Crimea.
- **Supports and bonds** (`RelianceData`, `KiznaData`) join characters of the disc. A copy has none ([fe10data.md](fe10data.md)).

## What need not know them **[C]**

- `fn_8012ADC8`: a weapon that only `JID_BKNIGHT` can use. The disc has no such class.
- `fn_8012152C`: takes the costs of movement of the Pegasus Knight, whoever moves.
- `fn_80120E6C`, `fn_80120F50`, `fn_80121080`, `fn_801211B0`, `fn_801212C0`: how far the three herons sing. The builder copies no class that transforms, and a heron needs theirs.
- `fn_8008DD3C`, `fn_8008DDB0`, `fn_8008DE5C`, `fn_8008DED4`: conditions of story chapters.
- `fn_800437D0`, `fn_80044A34`, `fn_8012D2B0`, `fn_8026697C`, `fn_80288A98`, `fn_8026D0F8`, and `PID_SOTHE` in `fn_8011D580`: Ike as the leader, the end of the story, data of Path of Radiance.
  Without Ike `fn_8012D2B0` takes a unit with `SID_HERO`.
- `fn_8011F1A8`, `fn_8011F2F0` with `NOBTL_*`: characters of the story who will not fight each other. `fn_8002C86C`: the last fight.
- `fn_801612B4`, `fn_80161684`, and `fn_80161FA4` to `fn_801629B4` with `Cp/cp_data.cms`: targets of the AI by name, in orders that the builder does not give.
- `fn_8009F630`, `fn_8009394C`, `fn_800938C4`: names of events and messages, which the builder writes for the copy. `fn_80244470`, `fn_80244580`: names of a save.

## What does not know them yet **[C]**

No campaign gets there today:

- **Who may learn a skill** (`fn_80127650`, called by `fn_80119DC8` for the skill screens of the base): the lists of 18 skills name classes and characters, such as `JID_PRIEST` for `SID_COUNTER`. A copied priest
  could learn it. A campaign has no base.
- **Transformed classes and herons**, once the builder copies them: the songs above, and `SID_CALL` or the waves of the dragons in the same lists.

Skills have the same question: `id_uses.py` finds 538 functions for `SID_`. They were not read. A campaign takes the skills of the disc and does not copy them.
