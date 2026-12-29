# Where the game knows an item by its ID

A campaign's item is a copy of an item of the disc under an ID of its own ([campaign.md](campaign.md)). Its record is the same, but code that asks for
"the Vulnerary" does not find it. This is the list of that code, made on 2026-12-27 to end the fixes one by one.
Marks: **[V]** seen in the game (macOS ARM64, Rev 0), **[C]** from the code only.

## How the list was made

1. `tools/port/id_uses.py IID_` follows each of the 238 item names in the executable to the function that uses it: 62 functions. None of the names is left over.
2. Names in the files of the disc: `FE10Data.cms` (the claws of a class, the scroll of a skill, the shops), `Cp/cp_data.cms` (`TBL_STEALITEMS`), the scripts and the `dispos`
   files. A campaign writes its own scripts, placements and shops, with its own IDs.
3. Code that reads the ID from the record of an item, by a search for string functions that get the first word of something. This step is a search, not a proof: it was
   read by hand, and code that hides the ID behind a longer path could be missing.

A narrow search found no code that compares the number of an item (+0xE of the record) with a constant.

## What knows copies

The host puts the disc's record in place of the copy: `fe10_item_original`, `fe10_item_look` (`port/editor/campaign_host.cpp`).

| Code | What it decides | Evidence |
| --- | --- | --- |
| `fn_80111850` and the `_UFX` names | what "Use" does | **[V]** a Herb, 2026-12-20 ([fe10data.md](fe10data.md)) |
| `fn_801C6F48`, `fn_801C6FB8` | who can use a Master Seal, a Master Crown or a Holy Crown: they look at the tier of the class. A campaign answers through `fe10_promotes` | **[V]** the seal, `script_checks/promotions`; the crowns **[C]** |
| `fn_801C8858`, `fn_801C89B4`, `fn_801C875C` | what a staff or a healing item heals, its animation, healing at the start of a turn | **[V]** `script_checks/staves`, the last one **[C]** |
| `fn_8010F4F0` | which chests and doors a key opens for the player | **[V]** `script_checks/chests`, `doors` |
| `fn_8010F988`, called by `fn_8010A958` | the kind of an item for the AI | **[V]** `script_checks/potions` |
| `fn_801633C0`, `fn_801635B8`, `fn_80163808` | which healing item the AI takes | **[V]** `script_checks/potions` |
| `lbl_80387690` in `fn_80169558`, `fn_80169718`, `fn_80169870`, `fn_801699C8` | which staff the AI uses, and how | **[V]** healing staves, `script_checks/healers`; Silence and Sleep, `script_checks/rods`; the others **[C]** |
| `lbl_80387380` in `fn_80164D18`, `fn_80164F90`; `fn_801718FC` | the keys and other items the AI uses | **[V]** the two keys, with a changed builder; the others **[C]** |
| `fn_8016CB60`, `fn_8016CC18` with `TBL_STEALITEMS` | what an AI thief steals. It took no copies before | **[V]** Vulnerary, Herb and Treasure Key, with a changed builder that gave `SEQ_ATK50_STEAL`. The builder gives no such order |
| `fn_801E7218`, called by three shop screens | half prices while someone in the army has the Silver Card. A copy did nothing before | **[V]** the armory, `script_checks/shops`; the two others **[C]** |
| `fn_801241F4` | a Torch in hand shows more of the dark. With a copy a healer saw 13 tiles of a strip, not 26 | **[V]** `script_checks/copies` |
| `fn_8019FFE4` | the help of Ashera's Staff gives its range as "Total". A copy had "1" | **[V]** picture |
| `fn_8015DE48`, `fn_8015E238` | an AI unit warps with Rewarp | **[C]**: only orders of the last bosses do it, which the builder does not give |
| `fn_800A80F8` | the weapon in hand in a battle scene | **[V]** `script_checks/looks` |
| `BMW_Item` in `fn_800F7890.cpp`, code of the port | the weapon in hand with [battle models on the map](../port/BATTLE_MODELS.md). With a copy the hands were empty | **[V]** `script_checks/looks` |

`script_checks/copies` also copies all 296 items of the disc and compares each record with that of its base after loading, the kind for the AI included: no difference **[V]**.

## What need not know them **[C]**

The name only makes an item of the disc, for a skill or a command: `fn_8003F918`, `fn_8003FB34`, `fn_8004068C`, `fn_8004564C`, `fn_800484B8`, `fn_800485C4`, `fn_80049F8C`,
`fn_8004A110`, `fn_8004A2C4`, `fn_8004DE70`, `fn_8004E0A0`, `fn_80055350`, `fn_80160A0C`, `fn_80160B10`, `fn_80160C18`, `fn_80160D20`, `fn_8026D0F8`. Effects of healing items, which a copy shares:
`fn_801C7B94`, `fn_801C7C64`, `fn_801C7D38`, `fn_801C7E0C`, `fn_801C7EFC`. These fill the tables above: `fn_80164CD0`, `fn_80169510`, `fn_801C7898`, `fn_801C7AF0`, `fn_801C864C`, `fn_801C9E98`.
`fn_80205778`, `fn_80205AE4` and `fn_802167C8` have the stock of a shop without a file. `fn_80244690` puts `IID_` before the names of a save.

## Ballistae **[V]**

`fn_800663D8` keeps the weapon of a ballista as a number of 8 bits, and `fn_801AC084` finds its name on the map by the number of the four of the disc. An item of a campaign has a number above them.
So its record goes over that of the disc's item it copies, and its name over that message ([ballistae](campaign.md#ballistae)).

## What does not know them yet **[C]**

No campaign gets there today:

- **The forge.** Coins (`fn_802305AC`, `fn_80230688`, `fn_80230A34`, `fn_802319E8`, `fn_80231DC0`) and the weapon it shows (`fn_80216A8C`, which would look for a file that does not exist). A campaign has no base.
- **A Coin in a full pack or the convoy** (`fn_801116F4`): its rank among the items, 20000 more than others.
- **Ragnell** (`fn_8002C86C`): a rule for one fight between two characters of the story.

Classes and characters have the same question: [people_by_id.md](people_by_id.md).
