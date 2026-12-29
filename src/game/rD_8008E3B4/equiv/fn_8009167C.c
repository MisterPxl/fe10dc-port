#include "game/names.h"
/* EQUIVALENT (register-only, round 19): scriptUnitAddSkillWhatever at regs level (30 words in the unrolled inner loop); wip fragment made self-contained. */
#include "game/rD_8008E3B4/types.h"

/* The original uses stmw/lmw for multi-register saves, not _savegpr calls. */
#pragma use_lmw_stmw on

extern u8* lbl_804CB810;
extern u8* lbl_804CB814;

void unitSetExperience(void* u, int v);
void unitSetTransformGauge(void* u, s8 v);
void unitSetHp(void* u, int v);
void unitSetBelong(void* u, u8 v);
u8 unitLinkChainLength(void* p);
void* unitFindByPersonName(void* pid);
s8 unitSupportIndexOfUnit(void* a, void* b);
void unitGetSupportPoints(void* a, int i);
int unitSupportRankAt(void* a, s8 i);
void* saveSystemBlockAddress(void);
int saveGetRoundCount(void* p);
void* saveGameBlockAddress(void);
int mapCellTerrainId(void* map, s8 x, s8 y);
void mapMoveCostGridBuildForUnit(void* map, void* u);
void* skillRecordByName(void* x);
int skillTableHasKey(void* list, void* skill);
int skillTableCountRestricted(void* list);
int unitSkillCapacityMax(void* u);
int skillTableCapacityUsed(void* list);
void skillTableRemoveKey(void* list, void* skill);
void skillTableCompact(void* list);
#if TARGET_PC
FE10_PROTO void skillTableAddByName(void* p, void *, int a, int b);
#else
void skillTableAddByName(void* p, int v, int a, int b);
#endif
void unitSetTeamByte(void* u, u8 v);
void itemSlotClearReturnSelf(void* item);
void itemSlotDtor(void* item, int flag);
void* convoyListForArmy(u8 army);
int gameDataHasConvoy(void* p);
void* convoyListForCurrentArmy(void);
void itemListStoreDiscardingCheapest(void* p, void* item);
void itemSlotSetUses(void* item, u8 v);
int itemSlotWorth(void* item);
void* itemSlotAttrsPtr(void* item);
s8 unitEquippedWeaponIndex(void* u);
s8 unitAccessorySlotIndexNone(void* u);
int unitCanActOnItem(void* u, void* data);
void unitEquipItem(void* u, int v);
void unitAnimRecordStartOrReset(void* u, int v);
#if TARGET_PC
FE10_PROTO void itemSlotInitByName(void* item, char *);
#else
void itemSlotInitByName(void* item, int v);
#endif
int unitWeaponCount(void* u);
int unitUsableItemCount(void* u);
#if TARGET_PC
FE10_PROTO void unitAddItemByName(void* u, void *);
#else
void unitAddItemByName(void* u, int v);
#endif
void unitRemoveItemSlot(void* u, s8 v);
void itemSlotClear(void* item);
void unitCompactItems(void* u);
void* itemRecordByName(void* x);
int unitFindItemSlotById(void* u, void* item);
void armyRelationTableBuild(u8* mask, int v);
int unitIsScriptMovable(void* u);
int unitIsUnderScenery(void* u);
#if TARGET_PC
FE10_PROTO void unitSetAiAttackSeq(void* u, void *);
FE10_PROTO void unitSetAiMoveSeq(void* u, void *);
FE10_PROTO void unitSetAiTwiceMoveSeq(void* u, void *);
FE10_PROTO void unitSetAiHealSeq(void* u, void *);
FE10_PROTO void unitSetAiMoveTypeTable(void* u, void *);
FE10_PROTO void unitMoveToStateList(void* u, unsigned int);
FE10_PROTO int * groupRecordAt(int v);
FE10_PROTO void chapterLoseTermSet(void* p, int a, char *);
#else
void unitSetAiAttackSeq(void* u, int v);
void unitSetAiMoveSeq(void* u, int v);
void unitSetAiTwiceMoveSeq(void* u, int v);
void unitSetAiHealSeq(void* u, int v);
void unitSetAiMoveTypeTable(void* u, int v);
void unitMoveToStateList(void* u, void* x);
int groupRecordAt(int v);
void chapterLoseTermSet(void* p, int a, int b);
#endif
void gameDataChapterSet(void* p, u8 v);
void gameDataTantoSet(void* p, u8 a, u8 b, u8 c, u8 d);
void gameDataMoneySet(void* p, int v);
void gameDataMoneyGet(void* p);
void gameDataBonusExpSet(void* p, f32 v);
void gameDataBonusExpGetInt(void* p);
#if TARGET_PC
FE10_PROTO void chapterWinTermSet(void* p, int a, char *);
#else
void chapterWinTermSet(void* p, int a, int b);
#endif
void actionStateSet(void* p, u8 id);
extern void* lbl_804CA4E8;
int unitCanJoinParty(void* u);
void* unitFindByPersonId(void* pid);
void* jobRecordByName(void* x);
extern u32 lbl_804CB700;
void* eventParentGet(void);
void classChangeSpawnKind5(void* u, void* x);
void* scriptVmGetCurrent(void);
void unitSetTilePosition(void* u, s8 x, s8 y);
void unitLinkCarryPair(void* a, void* b);
void mapUnitsAndFogRefresh(void* p);
extern u8 lbl_803EC898[];
extern void* lbl_804CA594;
void unitApplyClassChange(void* u);
void unitModelRestartIfChanged(void* u, int x);
void unitMapPositionRefresh(void* u);
void unitDropCarriedPartner(void* u, s8 x, s8 y, int z);
void* battleDownedCombatant(void* x);
extern u8 lbl_803C8E80[];
void* personRecordByName(void* x);
void* unitFindAtTile(int x, int y);
void* armyFindHeroUnit(int x);
#if TARGET_PC
FE10_PROTO void* armyFirstUnitGroupLeader(int);
#else
void* armyFirstUnitGroupLeader(void* x);
#endif

static inline u8* GetUnit(u8 id)
{
    if (id != 0) {
        return lbl_804CB810 + (id - 1) * 0x3f0;
    }
    return NULL;
}

extern f32 lbl_804CD1B8;
extern void* lbl_804CA4EC;
u8 unitGetExperience(void* u);
int skillTableHasName(void* p, void* q);
s8 unitGetTransformGauge(void* u);
f32 unitBiorhythmRatio(void* u);
u8 unitStat3WithBiorhythm(void* u);
s16 unitEffectiveMaxHp(void* u);
s16 unitEffectiveStrength(void* u);
s16 unitEffectiveMagic(void* u);
s16 unitEffectiveSkill(void* u);
s16 unitEffectiveSpeed(void* u);
s16 unitEffectiveLuck(void* u);
s16 unitEffectiveDefense(void* u);
s16 unitEffectiveResistance(void* u);
s8 unitWeightBase(void* u);
s8 unitEffectiveMovement(void* u);
s8 unitEffectiveVision(void* u);
u8 unitControlMode(void* p);
s16 unitWeaponRankFor(void* u, int stat);
int scriptUnitGet(int id, u32 field);

int scriptUnitSet(int id, u32 field, int value);

u8 scriptForceGetFirst(int i);

u8 scriptForceGetCount(int i);

u8 scriptUnitGetByPID(void* pid);

u8 scriptUnitGetParent(int id);

u8 scriptUnitGetChild(int id);

u8 scriptForceUnitGetByPID(int i, void* x);

u8 scriptUnitGetByPos(int x, int y);

u8 scriptUnitGetHero(void);

u8 scriptUnitGetDie(void);

u8 scriptUnitGetNext(int id);

u8 scriptUnitGetForce(int id);

u32 scriptUnitGetStatus(int id);

int scriptUnitClrStatus(int id, int mask);

int scriptUnitSetStatus(int id, int mask);

u32 scriptUnitTstStatus(int id, u32 mask);

int scriptUnitBreakup(int id);

int scriptUnitPairup(int id1, int id2);


static inline u8* GetUnitEE50(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return NULL;
    }
    if (!skillTableHasName(unit + 0x12c, lbl_804CA594)) {
        return NULL;
    }
#if TARGET_PC
    if (*(int*)(((u8*)fe10_p32(*(u32*)(unit + 0xf0))) + 0x14) == 0)
#else
    if (*(int*)(*(u8**)(unit + 0xf0) + 0x14) == 0)
#endif
    {
        return NULL;
    }
    return unit;
}
int scriptInstantUnitClassChange(int id);

int scriptUnitClassChange(int id);

int scriptUnitGetX(int id);

int scriptUnitGetY(int id);

int scriptUnitGetDispX(int id);

int scriptUnitGetDispY(int id);

int scriptUnitGetMaxHP(int id);

int scriptUnitGetHP(int id);

int scriptUnitSetHP(int id, int v);

int scriptUnitSetEXP(int id, int v);

BOOL scriptUnitQueryPID(int id, void* x);

BOOL scriptUnitQueryJID(int id, void* x);


#if TARGET_PC
#define UNIT_SET_FLAG_BY_STATE(name, bit)                       \
int name(int id)                                                \
{                                                               \
    u8* unit = GetUnit(id);                                     \
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {            \
        return 0;                                               \
    }                                                           \
    switch ((((u8*)fe10_p32(*(uint32_t*)(unit + 0xf4))))[8]) {                        \
    case 0:                                                     \
    case 5:                                                     \
    case 7:                                                     \
    case 8:                                                     \
    case 9:                                                     \
    case 10:                                                    \
        *(u32*)(unit + 0x10c) |= bit;                           \
        break;                                                  \
    }                                                           \
    return 1;                                                   \
}
#else
#define UNIT_SET_FLAG_BY_STATE(name, bit)                       \
int name(int id)                                                \
{                                                               \
    u8* unit = GetUnit(id);                                     \
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {            \
        return 0;                                               \
    }                                                           \
    switch ((*(u8**)(unit + 0xf4))[8]) {                        \
    case 0:                                                     \
    case 5:                                                     \
    case 7:                                                     \
    case 8:                                                     \
    case 9:                                                     \
    case 10:                                                    \
        *(u32*)(unit + 0x10c) |= bit;                           \
        break;                                                  \
    }                                                           \
    return 1;                                                   \
}
#endif





typedef struct UnitPair803CA870 {
    u8* unit0;
    u8* unit1;
    u8 pad8[5];
    u8 unkD;
} UnitPair803CA870;

extern UnitPair803CA870 lbl_803CA870;
u8 scriptMindGetMe(void);

u8 scriptMindGetTarget(void);

int scriptMindSetMind(int id);

u8 scriptMindGetMind(void);

int scriptUnitGetRace(int id);

int scriptUnitCanParty(int id);

BOOL scriptPIDisAlive(void* x);


typedef struct Struct803CAB38 {
    s16 unk0[8];
    u8 unk10;
    u8 unk11;
    s16 unk12;
    u8 unk14[1];
} Struct803CAB38;

extern Struct803CAB38 lbl_803CAB38;
void scriptBMSetTurn(s16 v);

int scriptBMGetTurn(void);

void scriptBMSetPhase(u8 v);

u8 scriptBMGetPhase(void);

int scriptBMSetTanto(int a, int b, int c, int d);

u8 scriptBMGetTanto(int i);

int scriptBMSetMoney(int v);

void scriptBMGetMoney(void);

int scriptBMSetScore(int v);

void scriptBMGetScore(void);

int scriptBMSetWinTerm(int a, int b);

int scriptBMSetLoseTerm(int a, int b);

int scriptBMGetValue(int i);

int scriptBMSetValue(int i, int v);

int scriptBMSetChapter(int v);

u8 scriptBMGetChapter(void);


extern s16 lbl_803E9288[];

static inline void AddClamp803E9288(u8 i, s16 amt)
{
    lbl_803E9288[i] += amt;
    if (lbl_803E9288[i] > 4950) {
        lbl_803E9288[i] = 4950;
    }
    if (lbl_803E9288[i] < 0) {
        lbl_803E9288[i] = 0;
    }
}
int scriptBMAddForgeLevel(int i);


extern s16 lbl_803E50B0[];
int scriptEventGetX(void);

int scriptEventGetY(void);


#define UNIT_FLAGS(u) (*(unsigned long long*)((u) + 0x108))

int scriptUnitTransferToForce(int id, void* x);

int scriptUnitSetLeader(int id, int set);

int scriptUnitSetBelong(int id, int v);

int scriptUnitGetBelongCount(int v);

int scriptUnitSetOrigin(int id, u8 v);


#if TARGET_PC
#define UNIT_CALL_IF_STATE(name, func)                          \
int name(int id, int v)                                         \
{                                                               \
    u8* unit = GetUnit(id);                                     \
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {            \
        return 0;                                               \
    }                                                           \
    if ((((u8*)fe10_p32(*(uint32_t*)(unit + 0xf4))))[8] == 0) {                       \
        return 0;                                               \
    }                                                           \
    func(unit, v);                                              \
    return 1;                                                   \
}
#else
#define UNIT_CALL_IF_STATE(name, func)                          \
int name(int id, int v)                                         \
{                                                               \
    u8* unit = GetUnit(id);                                     \
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {            \
        return 0;                                               \
    }                                                           \
    if ((*(u8**)(unit + 0xf4))[8] == 0) {                       \
        return 0;                                               \
    }                                                           \
    func(unit, v);                                              \
    return 1;                                                   \
}
#endif

int scriptUnitSetCpForceNoMoveFlag(int id, int set);



#if TARGET_PC
#define UNIT_STATE_CHECK(unit)                                  \
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {            \
        return 0;                                               \
    }                                                           \
    if ((((u8*)fe10_p32(*(uint32_t*)(unit + 0xf4))))[8] == 0) {                       \
        return 0;                                               \
    }
#else
#define UNIT_STATE_CHECK(unit)                                  \
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {            \
        return 0;                                               \
    }                                                           \
    if ((*(u8**)(unit + 0xf4))[8] == 0) {                       \
        return 0;                                               \
    }
#endif

u32 scriptUnitSetCpFlag(int id, u32 mask);

u32 scriptUnitTstCpFlag(int id, u32 mask);

u32 scriptUnitClrCpFlag(int id, u32 mask);

int scriptUnitSearchItem(int id, void* x);

int scriptUnitAddItem(int id, int v);

int scriptUnitDelItem(int id, int v);


#if TARGET_PC
typedef struct UnitItem {
    FE10_P32(void) data;     /* 0x00: item data pointer */
    u8 unk4;
    u8 flag01 : 1;  /* 0x05 */
    u8 flag02 : 1;
    u8 flag04 : 1;
    u8 flag08 : 1;
    u8 flag10 : 1;
    u8 flag20 : 1;
    u8 flag40 : 1;
    u8 flag80 : 1;
    u8 pad6[0x28 - 6];
} UnitItem;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct UnitItem {
    void* data;     /* 0x00: item data pointer */
    u8 unk4;
    u8 flag80 : 1;  /* 0x05 */
    u8 flag40 : 1;
    u8 flag20 : 1;
    u8 flag10 : 1;
    u8 flag08 : 1;
    u8 flag04 : 1;
    u8 flag02 : 1;
    u8 flag01 : 1;
    u8 pad6[0x28 - 6];
} UnitItem;
#endif
int scriptUnitDelAllItems(int id);

int scriptUnitReplaceItem(int id, int slot, int v);

u8 scriptUnitGetWeaponCount(int id);

int scriptUnitGetItemCount(int id);

BOOL scriptUnitQueryEquip(int id, int slot);

int scriptUnitCanUseIt(int id, int slot);

int scriptUnitSetEquip(int id, int v);

int scriptUnitGetEquipWepI(int id);

int scriptUnitGetEquipAccI(int id);

int scriptUnitSetWeaponAway(int id);

int scriptUnitSetAccAway(int id);

int scriptUnitItemSetDrop(int id, int slot);

int scriptUnitItemSetSealSteal(int id, int slot);

int scriptUnitItemGetValuation(int id, int slot);

int scriptUnitItemSetBless(int id, int slot);

int scriptUnitItemClrAllSubItems(int id);

int scriptUnitItemSetEndurance(int id, int slot, int v);


static inline BOOL ItemIsKept(UnitItem* item)
{
    BOOL kept = 1;
    if (!(*(u32*)itemSlotAttrsPtr(item) & 0x1000000) && item->flag04 == 0) {
        kept = 0;
    }
    return kept;
}
int scriptUnitItemSendtoCurrentWarehouseAll(int id);

int scriptUnitItemSendtoCurrentWarehouse(int id, int slot);

int scriptAddToCurrentWarehouseWhatever(int v);

int scriptUnitItemSendtoWarehouseAll(int army, int id);

int scriptUnitItemSendtoWarehouse(int army, int id, int slot);

int scriptAddToWarehouseWhatever(int army, int v);

int scriptDelItemsFromForce(int army, void* x);


typedef struct ItemList {
    int count;
    UnitItem* items;
} ItemList;
int scriptDelItemsFromCurrentWarehouse(void* x);

u8 scriptUnitGetTeam(int id);

int scriptUnitSetTeam(int id, int v);

int scriptUnitGetTeamCommander(int v);

int scriptUnitGetTeamCount(int v);

int scriptUnitAddSkill(int id, int v);



/* Unit skill list at unit+0x12c: 18 entries of 8 bytes. */
#if TARGET_PC   /* Wii layout: 32-bit slot, MWCC bit order (first field = MSB) */
typedef struct SkillEntry {
    FE10_P32(u8) skill;      /* 0x00: skill data (0x1e: cost, 0x1f: removable?) */
    u8 kind;        /* 0x04: 2 = removable/learned? */
    u8 f01 : 1;     /* 0x05 */
    u8 free : 1;    /* 0x02: skill costs nothing */
    u8 f04 : 1;
    u8 f08 : 1;
    u8 f10 : 1;
    u8 f20 : 1;
    u8 f40 : 1;
    u8 f80 : 1;
    u8 pad6[2];
} SkillEntry;
#else
typedef struct SkillEntry {
    u8* skill;      /* 0x00: skill data (0x1e: cost, 0x1f: removable?) */
    u8 kind;        /* 0x04: 2 = removable/learned? */
    u8 f80 : 1;     /* 0x05 */
    u8 f40 : 1;
    u8 f20 : 1;
    u8 f10 : 1;
    u8 f08 : 1;
    u8 f04 : 1;
    u8 free : 1;    /* 0x02: skill costs nothing */
    u8 f01 : 1;
    u8 pad6[2];
} SkillEntry;
#endif
int scriptUnitTstSkill(int id, void* x);

int scriptUnitClrSkill(int id, s8* name);

int scriptUnitReorderSkill(int id);

u16 scriptItemGetIndex(void* x);

u8 scriptMapGetTerrain(s8 x, s8 y);

u8 scriptMapGetSight(s8 x, s8 y);

int scriptUnitGetMoveCost(int id, int i);

u32 scriptGCST(void);

u32 scriptGetBattleType(void);

int scriptSysGetRound(void);

int scriptSysGetEventFlag(void);

u8 scriptGameGetRound(void);

u32 scriptCpClrNoMoveFlag(int id);

int scriptGetLanguage(void);


/* ---- from build/tmp/r19hpbs/frag_167c.c ---- */
static inline u8 SkillEntryCost(SkillEntry* e)
{
    return e->free ? 0 : e->skill[0x1e];
}

static inline SkillEntry* FindCheapestSkill(SkillEntry* e)
{
    u8 bestCost = 0xff;
    SkillEntry* best = NULL;
    int i;
    for (i = 0; i < 18; e++, i++) {
        if (e != NULL && e->skill != NULL && e->skill[0x1f] != 0 && SkillEntryCost(e) != 0 &&
            SkillEntryCost(e) < bestCost) {
            bestCost = SkillEntryCost(e);
            best = e;
        }
    }
    return best;
}

int scriptUnitAddSkillWhatever(int id, int v) {
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    skillTableAddByName(unit + 0x12c, fe10_i2p(v), 2, 0);
#else
    skillTableAddByName(unit + 0x12c, v, 2, 0);
#endif
    while ((u8)skillTableCountRestricted(unit + 0x12c) > 6 || unitSkillCapacityMax(unit) - skillTableCapacityUsed(unit + 0x12c) < 0) {
        skillTableRemoveKey(unit + 0x12c, FindCheapestSkill((SkillEntry*)(unit + 0x12c))->skill);
        skillTableCompact(unit + 0x12c);
    }
    return 1;
}