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
| `itemUseEffectHandlerFind` and the `_UFX` names | what "Use" does | **[V]** a Herb, 2026-12-20 ([fe10data.md](fe10data.md)) |
| `unitCanUsePromoteItemBasic`, `unitCanUsePromoteItemForItem` | who can use a Master Seal, a Master Crown or a Holy Crown: they look at the tier of the class. A campaign answers through `fe10_promotes` | **[V]** the seal, `script_checks/promotions`; the crowns **[C]** |
| `itemHealAmount`, `itemApplyUseEffect`, `itemTurnRecoveryBonus` | what a staff or a healing item heals, its animation, healing at the start of a turn | **[V]** `script_checks/staves`, the last one **[C]** |
| `keyItemOpenFlags` | which chests and doors a key opens for the player | **[V]** `script_checks/chests`, `doors` |
| `itemUseKindFromId`, called by `gameDatabaseItemsLoad` | the kind of an item for the AI | **[V]** `script_checks/potions` |
| `aiBetterItemSlot`, `aiUseItemOnSelf`, `aiTakeHealItemFromUnit` | which healing item the AI takes | **[V]** `script_checks/potions` |
| `lbl_80387690` in `aiRunStaffHandlers`, `aiRunStaffHandlerKind81`, `aiRunStaffHandlerKind84`, `aiRunStaffHandlerOtherKinds` | which staff the AI uses, and how | **[V]** healing staves, `script_checks/healers`; Silence and Sleep, `script_checks/rods`; the others **[C]** |
| `lbl_80387380` in `aiUseTreasureOrKeyMove`, `aiLooterSelectMove`; `itemIsKey` | the keys and other items the AI uses | **[V]** the two keys, with a changed builder; the others **[C]** |
| `aiStealItemTableLookup`, `aiStealItemTableLookupAlt` with `TBL_STEALITEMS` | what an AI thief steals. It took no copies before | **[V]** Vulnerary, Herb and Treasure Key, with a changed builder that gave `SEQ_ATK50_STEAL`. The builder gives no such order |
| `shopItemOwnedCheck`, called by three shop screens | half prices while someone in the army has the Silver Card. A copy did nothing before | **[V]** the armory, `script_checks/shops`; the two others **[C]** |
| `unitEffectiveVision` | a Torch in hand shows more of the dark. With a copy a healer saw 13 tiles of a strip, not 26 | **[V]** `script_checks/copies` |
| `helpWindowDraw` | the help of Ashera's Staff gives its range as "Total". A copy had "1" | **[V]** picture |
| `aiCmdRandomRewarpMove`, `aiCmdSafetyRewarpMove` | an AI unit warps with Rewarp | **[C]**: only orders of the last bosses do it, which the builder does not give |
| `battleWeaponByItemId` | the weapon in hand in a battle scene | **[V]** `script_checks/looks` |
| `BMW_Item` in `fn_800F7890.cpp`, code of the port | the weapon in hand with [battle models on the map](../port/BATTLE_MODELS.md). With a copy the hands were empty | **[V]** `script_checks/looks` |

`script_checks/copies` also copies all 296 items of the disc and compares each record with that of its base after loading, the kind for the AI included: no difference **[V]**.

## What need not know them **[C]**

The name only makes an item of the disc, for a skill or a command: `battleForecastShowAtCursor`, `actionEnterFlutterRangeUnits`, `flutterItemSlotInit`, `actionExecuteMain`, `restTargetsScanAndSetup`, `actionSkyBlessingStart`, `actionApplyWholeAttackItem`,
`actionApplyBossSingleTargetItem`, `actionApplyWholeCondAttackItem`, `menuIsActiveHeaven`, `menuIsActiveEarth`, `blessSlotsRegister`, `aiSpecialAstarteSnglAtk`, `aiSpecialAstarteSnglAtkLt`, `aiSpecialAstarteSnglAtkDk`, `aiSpecialCepheranSnglAtkLt`, `fe8DataApplySupportsToSave`. Effects of healing items, which a copy shares:
`itemUseHerb`, `itemUseVulnerary`, `itemUseConcoction`, `itemUseElixir`, `itemUseOlivi`. These fill the tables above: `aiItemTableResolveHandles`, `aiItemIdTableResolveNames`, `itemUseEffectsRegisterStat`, `itemUseEffectsRegisterKeys`, `itemUseEffectsRegisterConsumables`, `itemUseEffectsRegisterStaves`.
`procBaseWeaponShopSpawn`, `procBaseItemShopSpawn` and `shopListWindowCtor` have the stock of a shop without a file. `nameRegistryIidName` puts `IID_` before the names of a save.

## Ballistae **[V]**

`mapObjFindOrInsertKind7` keeps the weapon of a ballista as a number of 8 bits, and `terrainInfoPanelDraw` finds its name on the map by the number of the four of the disc. An item of a campaign has a number above them.
So its record goes over that of the disc's item it copies, and its name over that message ([ballistae](campaign.md#ballistae)).

## What does not know them yet **[C]**

No campaign gets there today:

- **The forge.** Coins (`forgeShopCoinOwnedBranch`, `forgeShopCoinPanelBuild`, `forgeShopAskCoinCancelShow`, `forgeShopCoinConsume`, `forgeShopParamUpBuild`) and the weapon it shows (`shopListWindowPreviewBuild`, which would look for a file that does not exist). A campaign has no base.
- **A Coin in a full pack or the convoy** (`itemSlotWorth`): its rank among the items, 20000 more than others.
- **Ragnell** (`battleScriptedPairFlagsSet`): a rule for one fight between two characters of the story.

Classes and characters have the same question: [people_by_id.md](people_by_id.md).
