#include "game/names.h"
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
#else
void unitSetAiAttackSeq(void* u, int v);
void unitSetAiMoveSeq(void* u, int v);
void unitSetAiTwiceMoveSeq(void* u, int v);
void unitSetAiHealSeq(void* u, int v);
void unitSetAiMoveTypeTable(void* u, int v);
void unitMoveToStateList(void* u, void* x);
#endif
#if TARGET_PC
FE10_PROTO int * groupRecordAt(int v);
#else
int groupRecordAt(int v);
#endif
#if TARGET_PC
FE10_PROTO void chapterLoseTermSet(void* p, int a, char *);
#else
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

int scriptUnitGet(int id, u32 field)
{
    u8* unit = GetUnit(id);
    u8* pid;
    s8 c;
    int b;
#if TARGET_PC
    if (unit == NULL || (pid = ((u8*)fe10_p32(*(u32*)(unit + 0xec)))) == NULL)
#else
    if (unit == NULL || (pid = *(u8**)(unit + 0xec)) == NULL)
#endif
    {
        return 0;
    }
    switch (field) {
    case 0:
        return 0;
    case 1:
#if TARGET_PC
        if (((u8*)fe10_p32(*(u32*)(unit + 0xe8))) != NULL)
#else
        if (*(u8**)(unit + 0xe8) != NULL)
#endif
        {
#if TARGET_PC
            return (((u8*)fe10_p32(*(u32*)(unit + 0xe8))))[0xfc];
#else
            return (*(u8**)(unit + 0xe8))[0xfc];
#endif
        }
        return 0;
    case 2:
#if TARGET_PC
        if (((u8*)fe10_p32(*(u32*)(unit + 0xe4))) != NULL)
#else
        if (*(u8**)(unit + 0xe4) != NULL)
#endif
        {
#if TARGET_PC
            return (((u8*)fe10_p32(*(u32*)(unit + 0xe4))))[0xfc];
#else
            return (*(u8**)(unit + 0xe4))[0xfc];
#endif
        }
        return 0;
    case 3:
#if TARGET_PC
        return (((u8*)fe10_p32(*(u32*)(unit + 0xf4))))[8];
#else
        return (*(u8**)(unit + 0xf4))[8];
#endif
    case 4:
#if TARGET_PC
        if (((u8*)fe10_p32(*(u32*)(unit + 0xf8))) != NULL)
#else
        if (*(u8**)(unit + 0xf8) != NULL)
#endif
        {
#if TARGET_PC
            return (((u8*)fe10_p32(*(u32*)(unit + 0xf8))))[0xfc];
#else
            return (*(u8**)(unit + 0xf8))[0xfc];
#endif
        }
        return 0;
    case 5:
        return unit[0xfc];
    case 6:
        return *(s8*)(unit + 0xfe);
    case 7:
        return unitGetExperience(unit);
    case 8:
        b = skillTableHasName(unit + 0x12c, lbl_804CA4EC) ? 100 : 0;
        c = unitGetTransformGauge(unit);
        return c + b;
    case 9:
        return *(s8*)(unit + 0x102);
    case 10:
        return *(s8*)(unit + 0x103);
    case 0xb:
        return lbl_804CD1B8 * unitBiorhythmRatio(unit);
    case 0xc:
        return unitStat3WithBiorhythm(unit);
    case 0xd:
        return unitEffectiveMaxHp(unit);
    case 0xe:
        return *(s8*)(unit + 0x114);
    case 0xf:
        return unitEffectiveStrength(unit);
    case 0x10:
        return unitEffectiveMagic(unit);
    case 0x11:
        return unitEffectiveSkill(unit);
    case 0x12:
        return unitEffectiveSpeed(unit);
    case 0x13:
        return unitEffectiveLuck(unit);
    case 0x14:
        return unitEffectiveDefense(unit);
    case 0x15:
        return unitEffectiveResistance(unit);
    case 0x16:
        return unitWeightBase(unit);
    case 0x17:
        return unitEffectiveMovement(unit);
    case 0x18:
        return unitEffectiveVision(unit);
    case 0x19:
        return *(u16*)(unit + 0x382);
    case 0x1a:
        return *(u16*)(unit + 0x384);
    case 0x1c:
        return *(u16*)(unit + 0x388);
    case 0x1d:
        return *(u16*)(unit + 0x38a);
    case 0x21:
        return *(u16*)(unit + 0x38c);
    case 0x22:
        return unit[0x38e];
    case 0x23:
        return unit[0x38f];
    case 0x24:
        return unitControlMode(unit + 0x390);
    case 0x25:
        return *(u16*)(pid + 0x1c);
    case 0x26:
#if TARGET_PC
        return *(u16*)(((u8*)fe10_p32(*(u32*)(unit + 0xf0))) + 0xec);
#else
        return *(u16*)(*(u8**)(unit + 0xf0) + 0xec);
#endif
    case 0x27:
        return unit[0xfd];
    case 0x28:
        return unitWeaponRankFor(unit, 0);
    case 0x29:
        return unitWeaponRankFor(unit, 1);
    case 0x2a:
        return unitWeaponRankFor(unit, 2);
    case 0x2b:
        return unitWeaponRankFor(unit, 3);
    case 0x2c:
        return unitWeaponRankFor(unit, 6);
    case 0x2d:
        return unitWeaponRankFor(unit, 7);
    case 0x2e:
        return unitWeaponRankFor(unit, 8);
    case 0x2f:
        return unitWeaponRankFor(unit, 0xb);
    case 0x30:
        return unitWeaponRankFor(unit, 9);
    case 0x31:
        return unitWeaponRankFor(unit, 10);
    case 0x32:
        return unitWeaponRankFor(unit, 5);
    case 0x33:
        return unitWeaponRankFor(unit, 4);
    case 0x34:
        c = *(s8*)(unit + 0x118);
        if (c == -1) {
            c = *(s8*)(pid + 0xe1);
        }
        return c;
    }
    return 0;
}

int scriptUnitSet(int id, u32 field, int value)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    switch (field) {
    case 0:
        return 0;
    case 6:
        *(s8*)(unit + 0xfe) = value;
        break;
    case 7:
        unitSetExperience(unit, value);
        break;
    case 8:
        unitSetTransformGauge(unit, (s8)value);
        break;
    case 0xb:
        *(s16*)(unit + 0x37c) = value;
        break;
    case 0xe:
        unitSetHp(unit, value);
        break;
    case 0x19:
        *(s16*)(unit + 0x382) = value;
        break;
    case 0x27:
        unitSetBelong(unit, (u8)value);
        break;
    case 0x34:
        *(s8*)(unit + 0x118) = value;
        break;
    }
    return value;
}

u8 scriptForceGetFirst(int i)
{
    u8* p;
    if (i < 0 || i >= 11) {
        return 0;
    }
#if TARGET_PC
    p = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + i * 0xc)));
#else
    p = *(u8**)(lbl_804CB814 + i * 0xc);
#endif
    if (p == NULL) {
        return 0;
    }
    return p[0xfc];
}

u8 scriptForceGetCount(int i)
{
    if (i < 0 || i >= 11) {
        return 0;
    }
    return unitLinkChainLength(lbl_804CB814 + i * 0xc);
}

u8 scriptUnitGetByPID(void* pid)
{
#if TARGET_PC
    u8* p = (u8 *)unitFindByPersonName(pid);
#else
    u8* p = unitFindByPersonName(pid);
#endif
    if (p == NULL) {
        return 0;
    }
    return p[0xfc];
}

u8 scriptUnitGetParent(int id)
{
    u8* unit = GetUnit(id);
    if (unit != NULL) {
#if TARGET_PC
        u8* p = ((u8*)fe10_p32(*(u32*)(unit + 0xf8)));
#else
        u8* p = *(u8**)(unit + 0xf8);
#endif
        if (p != NULL && (*(u32*)(p + 0x10c) & 2)) {
            return p[0xfc];
        }
    }
    return 0;
}

u8 scriptUnitGetChild(int id)
{
    u8* unit = GetUnit(id);
    if (unit != NULL) {
#if TARGET_PC
        u8* p = ((u8*)fe10_p32(*(u32*)(unit + 0xf8)));
#else
        u8* p = *(u8**)(unit + 0xf8);
#endif
        if (p != NULL && (*(u32*)(p + 0x10c) & 4)) {
            return p[0xfc];
        }
    }
    return 0;
}

u8 scriptForceUnitGetByPID(int i, void* x)
{
    void* key = personRecordByName(x);
    u8* next;
#if TARGET_PC
    u8* p = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + i * 0xc)));
#else
    u8* p = *(u8**)(lbl_804CB814 + i * 0xc);
#endif
    while (p != NULL) {
#if TARGET_PC
        next = ((u8*)fe10_p32(*(u32*)(p + 0xe8)));
#else
        next = *(u8**)(p + 0xe8);
#endif
#if TARGET_PC
        if (key == ((void*)fe10_p32(*(u32*)(p + 0xec))))
#else
        if (key == *(void**)(p + 0xec))
#endif
        {
            return p[0xfc];
        }
        p = next;
    }
    return 0;
}

u8 scriptUnitGetByPos(int x, int y)
{
#if TARGET_PC
    u8* p = (u8 *)unitFindAtTile(x, y);
#else
    u8* p = unitFindAtTile(x, y);
#endif
    if (p != NULL) {
        return p[0xfc];
    }
    return 0;
}

u8 scriptUnitGetHero(void)
{
#if TARGET_PC
    u8* p = (u8 *)armyFindHeroUnit(0);
#else
    u8* p = armyFindHeroUnit(0);
#endif
    if (p == NULL) {
#if TARGET_PC
        p = (u8 *)armyFirstUnitGroupLeader(NULL);
#else
        p = armyFirstUnitGroupLeader(NULL);
#endif
    }
    if (p != NULL) {
        return p[0xfc];
    }
    return 0;
}

u8 scriptUnitGetDie(void)
{
#if TARGET_PC
    u8* p = (u8 *)battleDownedCombatant(lbl_803C8E80);
#else
    u8* p = battleDownedCombatant(lbl_803C8E80);
#endif
#if TARGET_PC
    if (p != NULL && ((u8*)fe10_p32(*(uint32_t*)(p + 0x3f0))) != NULL)
#else
    if (p != NULL && *(u8**)(p + 0x3f0) != NULL)
#endif
    {
#if TARGET_PC
        return (((u8*)fe10_p32(*(u32*)(p + 0x3f0))))[0xfc];
#else
        return (*(u8**)(p + 0x3f0))[0xfc];
#endif
    }
    return 0;
}

u8 scriptUnitGetNext(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL) {
        return 0;
    }
#if TARGET_PC
    if (((u8*)fe10_p32(*(u32*)(unit + 0xe8))) != NULL)
#else
    if (*(u8**)(unit + 0xe8) != NULL)
#endif
    {
#if TARGET_PC
        return (((u8*)fe10_p32(*(u32*)(unit + 0xe8))))[0xfc];
#else
        return (*(u8**)(unit + 0xe8))[0xfc];
#endif
    }
    return 0;
}

u8 scriptUnitGetForce(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    return (((u8*)fe10_p32(*(u32*)(unit + 0xf4))))[8];
#else
    return (*(u8**)(unit + 0xf4))[8];
#endif
}

u32 scriptUnitGetStatus(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return *(u32*)(unit + 0x10c);
}

int scriptUnitClrStatus(int id, int mask)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    if (mask < 0) *(u32*)(unit + 0x108) = 0;  /* Wii-order words: high at 0x108, low at 0x10C */
    return *(u32*)(unit + 0x10c) &= ~(u32)mask;
#else
    return *(unsigned long long*)(unit + 0x108) &= ~(long long)mask;
#endif
}

int scriptUnitSetStatus(int id, int mask)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    if (mask < 0) *(u32*)(unit + 0x108) = 0xFFFFFFFFu;
    return *(u32*)(unit + 0x10c) |= (u32)mask;
#else
    return *(unsigned long long*)(unit + 0x108) |= (long long)mask;
#endif
}

u32 scriptUnitTstStatus(int id, u32 mask)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return *(u32*)(unit + 0x10c) & mask;
}

int scriptUnitBreakup(int id)
{
    u8* other;
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    if (((u8*)fe10_p32(*(u32*)(unit + 0xf8))) == NULL)
#else
    if (*(u8**)(unit + 0xf8) == NULL)
#endif
    {
        return 0;
    }
    if (*(u32*)(unit + 0x10c) & 4) {
#if TARGET_PC
        unit = ((u8*)fe10_p32(*(u32*)(unit + 0xf8)));
#else
        unit = *(u8**)(unit + 0xf8);
#endif
    }
#if TARGET_PC
    other = ((u8*)fe10_p32(*(u32*)(unit + 0xf8)));
#else
    other = *(u8**)(unit + 0xf8);
#endif
    unitDropCarriedPartner(unit, *(s8*)(unit + 0x102), *(s8*)(unit + 0x103), 1);
#if TARGET_PC
    *(u32*)(unit + 0x10c) &= ~1u;
#else
    *(unsigned long long*)(unit + 0x108) &= ~1ULL;
#endif
#if TARGET_PC
    *(u32*)(other + 0x10c) &= ~1u;
#else
    *(unsigned long long*)(other + 0x108) &= ~1ULL;
#endif
    return 1;
}

int scriptUnitPairup(int id1, int id2)
{
    u8* a = GetUnit(id1);
    u8* b;
    if (a == NULL || *(int*)(a + 0xec) == 0) {
        return 0;
    }
    b = GetUnit(id2);
    if (b == NULL || *(int*)(b + 0xec) == 0) {
        return 0;
    }
    unitSetTilePosition(b, *(s8*)(a + 0x102) + 1, *(s8*)(a + 0x103));
    unitLinkCarryPair(a, b);
    mapUnitsAndFogRefresh(lbl_803EC898);
    return 1;
}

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

int scriptInstantUnitClassChange(int id)
{
    u8* unit = GetUnitEE50(id);
    if (unit != NULL) {
        unitApplyClassChange(unit);
        unitModelRestartIfChanged(unit, 0);
        unitMapPositionRefresh(unit);
        return 1;
    }
    return 0;
}

int scriptUnitClassChange(int id)
{
    u8* unit;
    if (lbl_804CB700 & 0x8001) {
        return scriptInstantUnitClassChange(id);
    }
    unit = GetUnitEE50(id);
    if (unit != NULL) {
        classChangeSpawnKind5(unit, eventParentGet());
#if TARGET_PC
        unit = (u8 *)scriptVmGetCurrent();
#else
        unit = scriptVmGetCurrent();
#endif
        unit[0x1c] = 1;
        return 1;
    }
    return 0;
}

int scriptUnitGetX(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return *(s8*)(unit + 0x102);
}

int scriptUnitGetY(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return *(s8*)(unit + 0x103);
}

int scriptUnitGetDispX(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return *(f32*)(unit + 0x4);
}

int scriptUnitGetDispY(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return *(f32*)(unit + 0x8);
}

int scriptUnitGetMaxHP(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return unitEffectiveMaxHp(unit);
}

int scriptUnitGetHP(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return *(s8*)(unit + 0x114);
}

int scriptUnitSetHP(int id, int v)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    unitSetHp(unit, v);
    return 0;
}

int scriptUnitSetEXP(int id, int v)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    unitSetExperience(unit, v);
    return 0;
}

BOOL scriptUnitQueryPID(int id, void* x)
{
    u8* unit = GetUnit(id);
    void* pid;
#if TARGET_PC
    if (unit == NULL || (pid = ((void*)fe10_p32(*(u32*)(unit + 0xec)))) == NULL)
#else
    if (unit == NULL || (pid = *(void**)(unit + 0xec)) == NULL)
#endif
    {
        return 0;
    }
    return pid == personRecordByName(x);
}

BOOL scriptUnitQueryJID(int id, void* x)
{
    u8* unit = GetUnit(id);
    void* job;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    job = ((void*)fe10_p32(*(u32*)(unit + 0xf0)));
#else
    job = *(void**)(unit + 0xf0);
#endif
    return job == jobRecordByName(x);
}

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

UNIT_SET_FLAG_BY_STATE(scriptUnitForcedSally, 0x10000)
UNIT_SET_FLAG_BY_STATE(scriptUnitDontMoveSally, 0x20000)
UNIT_SET_FLAG_BY_STATE(scriptUnitNeverSally, 0x200000)

#if TARGET_PC   /* CmdState lbl_803CA870 (Wii layout): 32-bit unit slots, read through FE10_U */
typedef struct UnitPair803CA870 {
    u32 unit0;
    u32 unit1;
    u8 pad8[5];
    u8 unkD;
} UnitPair803CA870;
#define FE10_U(x) ((u8*)fe10_p32(x))
#else
typedef struct UnitPair803CA870 {
    u8* unit0;
    u8* unit1;
    u8 pad8[5];
    u8 unkD;
} UnitPair803CA870;
#define FE10_U(x) x
#endif

extern UnitPair803CA870 lbl_803CA870;

u8 scriptMindGetMe(void)
{
    if (lbl_803CA870.unit0 != NULL) {
        return FE10_U(lbl_803CA870.unit0)[0xfc];
    }
    return 0;
}

u8 scriptMindGetTarget(void)
{
    if (lbl_803CA870.unit1 != NULL) {
        return FE10_U(lbl_803CA870.unit1)[0xfc];
    }
    return 0;
}

int scriptMindSetMind(int id)
{
    actionStateSet(&lbl_803CA870, id);
    return id;
}

u8 scriptMindGetMind(void)
{
    return lbl_803CA870.unkD;
}

int scriptUnitGetRace(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (skillTableHasName(unit + 0x12c, lbl_804CA4EC)) {
        return 2;
    }
    return skillTableHasName(unit + 0x12c, lbl_804CA4E8);
}

int scriptUnitCanParty(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return unitCanJoinParty(unit);
}

BOOL scriptPIDisAlive(void* x)
{
#if TARGET_PC
    u8* unit = (u8 *)unitFindByPersonId(personRecordByName(x));
#else
    u8* unit = unitFindByPersonId(personRecordByName(x));
#endif
    if (unit == NULL) {
        return 0;
    }
    return !(*(u32*)(unit + 0x10c) & 8);
}

typedef struct Struct803CAB38 {
    s16 unk0[8];
    u8 unk10;
    u8 unk11;
    s16 unk12;
    u8 unk14[1];
} Struct803CAB38;

extern Struct803CAB38 lbl_803CAB38;

void scriptBMSetTurn(s16 v)
{
    lbl_803CAB38.unk12 = v;
}

int scriptBMGetTurn(void)
{
    return lbl_803CAB38.unk12;
}

void scriptBMSetPhase(u8 v)
{
    lbl_803CAB38.unk11 = v;
}

u8 scriptBMGetPhase(void)
{
    return lbl_803CAB38.unk11;
}

int scriptBMSetTanto(int a, int b, int c, int d)
{
    gameDataTantoSet(&lbl_803CAB38, a, b, c, d);
    return 1;
}

u8 scriptBMGetTanto(int i)
{
    return lbl_803CAB38.unk14[i];
}

int scriptBMSetMoney(int v)
{
    gameDataMoneySet(&lbl_803CAB38, v);
    return v;
}

void scriptBMGetMoney(void)
{
    gameDataMoneyGet(&lbl_803CAB38);
}

int scriptBMSetScore(int v)
{
    gameDataBonusExpSet(&lbl_803CAB38, v);
    return v;
}

void scriptBMGetScore(void)
{
    gameDataBonusExpGetInt(&lbl_803CAB38);
}

int scriptBMSetWinTerm(int a, int b) {
#if TARGET_PC
    chapterWinTermSet(&lbl_803CAB38, a, (char*)fe10_i2p(b));
#else
    chapterWinTermSet(&lbl_803CAB38, a, b);
#endif
    return 1;
}

int scriptBMSetLoseTerm(int a, int b) {
#if TARGET_PC
    chapterLoseTermSet(&lbl_803CAB38, a, (char*)fe10_i2p(b));
#else
    chapterLoseTermSet(&lbl_803CAB38, a, b);
#endif
    return 1;
}

int scriptBMGetValue(int i)
{
    return lbl_803CAB38.unk0[i];
}

int scriptBMSetValue(int i, int v)
{
    lbl_803CAB38.unk0[i] = v;
    return v;
}

int scriptBMSetChapter(int v)
{
    gameDataChapterSet(&lbl_803CAB38, v);
    return v;
}

u8 scriptBMGetChapter(void)
{
    return lbl_803CAB38.unk10;
}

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

int scriptBMAddForgeLevel(int i)
{
    if (i >= 0 && i < 6) {
        AddClamp803E9288(i, 50);
    }
    return 1;
}

extern s16 lbl_803E50B0[];

int scriptEventGetX(void)
{
    return lbl_803E50B0[0];
}

int scriptEventGetY(void)
{
    return lbl_803E50B0[1];
}

#if TARGET_PC
#define UNIT_FLAGS(u) (*(u32*)((u) + 0x10c))  /* low word (Wii-order words); only low bits are used */
#else
#define UNIT_FLAGS(u) (*(unsigned long long*)((u) + 0x108))
#endif

int scriptUnitTransferToForce(int id, void* x)
{
    u8* unit = GetUnit(id);
    u8* other;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    other = (u8 *)armyFirstUnitGroupLeader((int)fe10_c32(x));
#else
    other = armyFirstUnitGroupLeader(x);
#endif
    if (other != NULL) {
        UNIT_FLAGS(unit) &= ~0x100ULL;
        unitSetBelong(unit, other[0xfd]);
    }
#if TARGET_PC
    unitMoveToStateList(unit, fe10_c32(x));
#else
    unitMoveToStateList(unit, x);
#endif
    unitModelRestartIfChanged(unit, 0);
    unitMapPositionRefresh(unit);
    return 1;
}

int scriptUnitSetLeader(int id, int set)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (set) {
        UNIT_FLAGS(unit) |= 0x100ULL;
    } else {
        UNIT_FLAGS(unit) &= ~0x100ULL;
    }
    return 1;
}

int scriptUnitSetBelong(int id, int v)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (!groupRecordAt(v)) {
        return 0;
    }
    unitSetBelong(unit, v);
    return 1;
}

int scriptUnitGetBelongCount(int v)
{
    u8 mask[16];
    int count = 0;
    int i;
    u8* unit;
    armyRelationTableBuild(mask, 3);
    for (i = 1; i <= 0xfe; i++) {
        unit = GetUnit(i);
#if TARGET_PC
        if (*(int*)(unit + 0xec) != 0 && mask[(((u8*)fe10_p32(*(uint32_t*)(unit + 0xf4))))[8]] && unitIsScriptMovable(unit) &&
#else
        if (*(int*)(unit + 0xec) != 0 && mask[(*(u8**)(unit + 0xf4))[8]] && unitIsScriptMovable(unit) &&
#endif
            !unitIsUnderScenery(unit) && v == unit[0xfd]) {
            count++;
        }
    }
    return count;
}

int scriptUnitSetOrigin(int id, u8 v)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    unit[0x380] = v;
    return 1;
}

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
    func(unit, (char*)fe10_i2p(v));   /* the value is a pointer: window address */ \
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

UNIT_CALL_IF_STATE(scriptUnitSetCpAttackSeq, unitSetAiAttackSeq)
UNIT_CALL_IF_STATE(scriptUnitSetCpMoveSeq, unitSetAiMoveSeq)
UNIT_CALL_IF_STATE(scriptUnitSetCpTwiceMoveSeq, unitSetAiTwiceMoveSeq)
UNIT_CALL_IF_STATE(scriptUnitSetCpHealSeq, unitSetAiHealSeq)
UNIT_CALL_IF_STATE(scriptUnitSetCpMTypeID, unitSetAiMoveTypeTable)

int scriptUnitSetCpForceNoMoveFlag(int id, int set)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    if ((((u8*)fe10_p32(*(u32*)(unit + 0xf4))))[8] == 0)
#else
    if ((*(u8**)(unit + 0xf4))[8] == 0)
#endif
    {
        return 0;
    }
    if (set) {
        *(u32*)(unit + 0x3b4) |= 0x2000000;
    } else {
        *(u32*)(unit + 0x3b4) &= ~0x2000000;
    }
    return 1;
}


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

u32 scriptUnitSetCpFlag(int id, u32 mask)
{
    u8* unit = GetUnit(id);
    UNIT_STATE_CHECK(unit)
    return *(u32*)(unit + 0x3b4) |= mask;
}

u32 scriptUnitTstCpFlag(int id, u32 mask)
{
    u8* unit = GetUnit(id);
    UNIT_STATE_CHECK(unit)
    return *(u32*)(unit + 0x3b4) & mask;
}

u32 scriptUnitClrCpFlag(int id, u32 mask)
{
    u8* unit = GetUnit(id);
    UNIT_STATE_CHECK(unit)
    return *(u32*)(unit + 0x3b4) &= ~mask;
}

int scriptUnitSearchItem(int id, void* x)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return unitFindItemSlotById(unit, itemRecordByName(x));
}

int scriptUnitAddItem(int id, int v) {
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    unitAddItemByName(unit, (char*)fe10_i2p(v));
#else
    unitAddItemByName(unit, v);
#endif
    return 1;
}

int scriptUnitDelItem(int id, int v)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (v < 0) {
        return 0;
    }
    unitRemoveItemSlot(unit, v);
    return 1;
}

#if TARGET_PC   /* Wii layout: 32-bit slot, MWCC bit order (first field = MSB) */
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
} UnitItem;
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

int scriptUnitDelAllItems(int id)
{
    u8* unit = GetUnit(id);
    int i;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        itemSlotClear(&((UnitItem*)(unit + 0x1bc))[i]);
    }
    unitCompactItems(unit);
    return 1;
}

int scriptUnitReplaceItem(int id, int slot, int v) {
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    itemSlotInitByName(&((UnitItem*)(unit + 0x1bc))[slot], (char*)fe10_i2p(v));
#else
    itemSlotInitByName(&((UnitItem*)(unit + 0x1bc))[slot], v);
#endif
    return 1;
}

u8 scriptUnitGetWeaponCount(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return unitWeaponCount(unit);
}

int scriptUnitGetItemCount(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return (u8)unitWeaponCount(unit) + (u8)unitUsableItemCount(unit);
}

BOOL scriptUnitQueryEquip(int id, int slot)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return ((UnitItem*)(unit + 0x1bc))[slot].flag80 != 0;
}

int scriptUnitCanUseIt(int id, int slot)
{
    u8* unit = GetUnit(id);
    void* data;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    data = ((UnitItem*)(unit + 0x1bc))[slot].data;
    if (data != NULL) {
        return unitCanActOnItem(unit, data);
    }
    return 0;
}

int scriptUnitSetEquip(int id, int v)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    unitEquipItem(unit, v);
    if (v >= 0 && v <= 3) {
        unitAnimRecordStartOrReset(unit, -1);
    }
    return 1;
}

int scriptUnitGetEquipWepI(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return unitEquippedWeaponIndex(unit);
}

int scriptUnitGetEquipAccI(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return unitAccessorySlotIndexNone(unit);
}

int scriptUnitSetWeaponAway(int id)
{
    u8* unit = GetUnit(id);
    int slot;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (skillTableHasName(unit + 0x12c, lbl_804CA4E8)) {
        return -1;
    }
    slot = unitEquippedWeaponIndex(unit);
    if (slot < 0) {
        return -1;
    }
    ((UnitItem*)(unit + 0x1bc))[slot].flag80 = 0;
    if (slot >= 0 && slot <= 7) {
        unitAnimRecordStartOrReset(unit, -1);
    }
    return slot;
}

int scriptUnitSetAccAway(int id)
{
    u8* unit = GetUnit(id);
    int slot;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    slot = unitAccessorySlotIndexNone(unit);
    if (slot < 0) {
        return -1;
    }
    ((UnitItem*)(unit + 0x1bc))[slot].flag80 = 0;
    return slot;
}

int scriptUnitItemSetDrop(int id, int slot)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    int i;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    item = (UnitItem*)(unit + 0x1bc);
    for (i = 0; i < 7; item++, i++) {
        if (item->data != NULL && item->flag40 && i != slot) {
            return 0;
        }
    }
    item = &((UnitItem*)(unit + 0x1bc))[slot];
    if (item != NULL && item->data == NULL) {
        return 0;
    }
    item->flag40 = 1;
    return 1;
}

int scriptUnitItemSetSealSteal(int id, int slot)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    item = &((UnitItem*)(unit + 0x1bc))[slot];
    if (item != NULL && item->data == NULL) {
        return 0;
    }
    item->flag04 = 1;
    return 1;
}

int scriptUnitItemGetValuation(int id, int slot)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    item = &((UnitItem*)(unit + 0x1bc))[slot];
    if (item != NULL && item->data == NULL) {
        return 0;
    }
    return itemSlotWorth(item);
}

int scriptUnitItemSetBless(int id, int slot)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (slot < 0 || slot >= 7) {
        return 0;
    }
    item = &((UnitItem*)(unit + 0x1bc))[slot];
    if (item != NULL && item->data == NULL) {
        return 0;
    }
    if (!(*(u32*)((u8*)itemSlotAttrsPtr(item) + 4) & 1)) {
        return 0;
    }
    item->flag10 = 1;
    return 1;
}

int scriptUnitItemClrAllSubItems(int id)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    int i;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    item = (UnitItem*)(unit + 0x1bc);
    for (i = 0; i < 7; i++, item++) {
        if (item != NULL && item->data == NULL) {
            return 0;
        }
        item->flag08 = 0;
    }
    return 1;
}

int scriptUnitItemSetEndurance(int id, int slot, int v)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (slot < 0 || slot >= 7) {
        return 0;
    }
    item = &((UnitItem*)(unit + 0x1bc))[slot];
    if (item != NULL && item->data == NULL) {
        return 0;
    }
    itemSlotSetUses(item, v);
    return 1;
}

static inline BOOL ItemIsKept(UnitItem* item)
{
    BOOL kept = 1;
    if (!(*(u32*)itemSlotAttrsPtr(item) & 0x1000000) && item->flag04 == 0) {
        kept = 0;
    }
    return kept;
}

int scriptUnitItemSendtoCurrentWarehouseAll(int id)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    int i;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    item = (UnitItem*)(unit + 0x1bc);
    for (i = 0; i < 7; i++, item++) {
        if (item != NULL && item->data != NULL && !(*(u32*)((u8*)itemSlotAttrsPtr(item) + 4) & 4)) {
            if (!ItemIsKept(item)) {
                if (gameDataHasConvoy(&lbl_803CAB38)) {
                    itemListStoreDiscardingCheapest(convoyListForCurrentArmy(), item);
                }
                itemSlotClear(item);
            }
        }
    }
    unitCompactItems(unit);
    return 1;
}

int scriptUnitItemSendtoCurrentWarehouse(int id, int slot)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    BOOL kept;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (!gameDataHasConvoy(&lbl_803CAB38)) {
        return 0;
    }
    item = &((UnitItem*)(unit + 0x1bc))[slot];
    if (item->data == NULL) {
        return 0;
    }
    if (*(u32*)((u8*)itemSlotAttrsPtr(item) + 4) & 4) {
        return 0;
    }
    kept = 1;
    if (!(*(u32*)itemSlotAttrsPtr(item) & 0x1000000) && item->flag04 == 0) {
        kept = 0;
    }
    if (kept) {
        return 0;
    }
    if (gameDataHasConvoy(&lbl_803CAB38)) {
        itemListStoreDiscardingCheapest(convoyListForCurrentArmy(), item);
    }
    unitRemoveItemSlot(unit, slot);
    return 1;
}

/* Uses a stack UnitItem with C++ ctor (itemSlotClearReturnSelf) / dtor (itemSlotDtor(this, -1)). */
int scriptAddToCurrentWarehouseWhatever(int v) {
    UnitItem item;
    BOOL kept;
    if (!gameDataHasConvoy(&lbl_803CAB38)) {
        return 0;
    }
    itemSlotClearReturnSelf(&item);
#if TARGET_PC
    itemSlotInitByName(&item, (char*)fe10_i2p(v));
#else
    itemSlotInitByName(&item, v);
#endif
    if (*(u32*)((u8*)itemSlotAttrsPtr(&item) + 4) & 4) {
        itemSlotDtor(&item, -1);
        return 0;
    }
    kept = 1;
    if (!(*(u32*)itemSlotAttrsPtr(&item) & 0x1000000) && item.flag04 == 0) {
        kept = 0;
    }
    if (kept) {
        itemSlotDtor(&item, -1);
        return 0;
    }
    itemListStoreDiscardingCheapest(convoyListForCurrentArmy(), &item);
    itemSlotDtor(&item, -1);
    return 1;
}

int scriptUnitItemSendtoWarehouseAll(int army, int id)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    int i;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (army <= 0 || army >= 6) {
        return 0;
    }
    item = (UnitItem*)(unit + 0x1bc);
    for (i = 0; i < 7; i++, item++) {
        if (item != NULL && item->data != NULL && !(*(u32*)((u8*)itemSlotAttrsPtr(item) + 4) & 4)) {
            if (!ItemIsKept(item)) {
                itemListStoreDiscardingCheapest(convoyListForArmy(army), item);
                itemSlotClear(item);
            }
        }
    }
    unitCompactItems(unit);
    return 1;
}

int scriptUnitItemSendtoWarehouse(int army, int id, int slot)
{
    u8* unit = GetUnit(id);
    UnitItem* item;
    BOOL kept;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (!gameDataHasConvoy(&lbl_803CAB38)) {
        return 0;
    }
    if (army <= 0 || army >= 6) {
        return 0;
    }
    item = &((UnitItem*)(unit + 0x1bc))[slot];
    if (item->data == NULL) {
        return 0;
    }
    if (*(u32*)((u8*)itemSlotAttrsPtr(item) + 4) & 4) {
        return 0;
    }
    kept = 1;
    if (!(*(u32*)itemSlotAttrsPtr(item) & 0x1000000) && item->flag04 == 0) {
        kept = 0;
    }
    if (kept) {
        return 0;
    }
    itemListStoreDiscardingCheapest(convoyListForArmy(army), item);
    unitRemoveItemSlot(unit, slot);
    return 1;
}

int scriptAddToWarehouseWhatever(int army, int v) {
    UnitItem item;
    BOOL kept;
    if (army <= 0 || army >= 6) {
        return 0;
    }
    itemSlotClearReturnSelf(&item);
#if TARGET_PC
    itemSlotInitByName(&item, (char*)fe10_i2p(v));
#else
    itemSlotInitByName(&item, v);
#endif
    if (*(u32*)((u8*)itemSlotAttrsPtr(&item) + 4) & 4) {
        itemSlotDtor(&item, -1);
        return 0;
    }
    kept = 1;
    if (!(*(u32*)itemSlotAttrsPtr(&item) & 0x1000000) && item.flag04 == 0) {
        kept = 0;
    }
    if (kept) {
        itemSlotDtor(&item, -1);
        return 0;
    }
    itemListStoreDiscardingCheapest(convoyListForArmy(army), &item);
    itemSlotDtor(&item, -1);
    return 1;
}

int scriptDelItemsFromForce(int army, void* x)
{
    void* key = itemRecordByName(x);
    u8* next;
    UnitItem* item;
    int found;
    u8* unit;
    BOOL changed;
    int i;
    if (key == NULL) {
        return 0;
    }
    found = 0;
#if TARGET_PC
    unit = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + army * 0xc)));
#else
    unit = *(u8**)(lbl_804CB814 + army * 0xc);
#endif
    while (unit != NULL) {
#if TARGET_PC
        next = ((u8*)fe10_p32(*(u32*)(unit + 0xe8)));
#else
        next = *(u8**)(unit + 0xe8);
#endif
        item = (UnitItem*)(unit + 0x1bc);
        changed = 0;
        for (i = 0; i < 7; i++, item++) {
            if (item == NULL || item->data == NULL) {
                break;
            }
            if (key == item->data) {
                itemSlotClear(item);
                found = 1;
                changed = 1;
            }
        }
        if (changed) {
            unitCompactItems(unit);
        }
        unit = next;
    }
    return found;
}

#if TARGET_PC   /* Wii layout: 32-bit slot, MWCC bit order (first field = MSB) */
typedef struct ItemList {
    int count;
    FE10_P32(UnitItem) items;
} ItemList;
#else
typedef struct ItemList {
    int count;
    UnitItem* items;
} ItemList;
#endif

int scriptDelItemsFromCurrentWarehouse(void* x)
{
    void* key = itemRecordByName(x);
    ItemList* list;
    UnitItem* item;
    int found;
    int i;
    if (key == NULL) {
        return 0;
    }
    if (!gameDataHasConvoy(&lbl_803CAB38)) {
        return 0;
    }
#if TARGET_PC
    list = (ItemList *)convoyListForCurrentArmy();
#else
    list = convoyListForCurrentArmy();
#endif
    if (list == NULL) {
        return 0;
    }
    found = 0;
    for (i = 0; i < list->count; i++) {
        item = &list->items[i];
        if (item != NULL && item->data != NULL && key == item->data) {
            itemSlotClear(item);
            found = 1;
        }
    }
    return found;
}

u8 scriptUnitGetTeam(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return unit[0x117];
}

int scriptUnitSetTeam(int id, int v)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    unitSetTeamByte(unit, v);
    return 1;
}

int scriptUnitGetTeamCommander(int v)
{
    u8 mask[16];
    int i;
    u8* unit;
    if (v == 0) {
        return -1;
    }
    armyRelationTableBuild(mask, 3);
    for (i = 1; i <= 0xfe; i++) {
        unit = GetUnit(i);
#if TARGET_PC
        if (*(int*)(unit + 0xec) != 0 && mask[(((u8*)fe10_p32(*(uint32_t*)(unit + 0xf4))))[8]] && unitIsScriptMovable(unit) &&
#else
        if (*(int*)(unit + 0xec) != 0 && mask[(*(u8**)(unit + 0xf4))[8]] && unitIsScriptMovable(unit) &&
#endif
            (*(u32*)(unit + 0x10c) & 0x4000000) && !(*(u32*)(unit + 0x10c) & 8) && v == unit[0x117]) {
            return unit[0xfc];
        }
    }
    return -1;
}

int scriptUnitGetTeamCount(int v)
{
    u8 mask[16];
    int count = 0;
    int i;
    u8* unit;
    if (v <= 0) {
        return -1;
    }
    armyRelationTableBuild(mask, 3);
    for (i = 1; i <= 0xfe; i++) {
        unit = GetUnit(i);
#if TARGET_PC
        if (*(int*)(unit + 0xec) != 0 && mask[(((u8*)fe10_p32(*(uint32_t*)(unit + 0xf4))))[8]] && unitIsScriptMovable(unit) &&
#else
        if (*(int*)(unit + 0xec) != 0 && mask[(*(u8**)(unit + 0xf4))[8]] && unitIsScriptMovable(unit) &&
#endif
            v == unit[0x117] && !(UNIT_FLAGS(unit) & 8)) {
            count++;
        }
    }
    return count;
}

int scriptUnitAddSkill(int id, int v) {
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
#if TARGET_PC
    skillTableAddByName(unit + 0x12c, fe10_i2p(v), 2, 0);
#else
    skillTableAddByName(unit + 0x12c, v, 2, 0);
#endif
    return 1;
}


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

int scriptUnitTstSkill(int id, void* x)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return skillTableHasKey(unit + 0x12c, skillRecordByName(x));
}

int scriptUnitClrSkill(int id, s8* name)
{
    u8* unit = GetUnit(id);
    SkillEntry* e;
    int i;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    if (name == NULL || *name == 0) {
        e = (SkillEntry*)(unit + 0x12c);
        for (i = 0; i < 18; i++, e++) {
            if (e != NULL && e->skill != NULL && e->kind == 2) {
                skillTableRemoveKey(unit + 0x12c, e->skill);
            }
        }
    } else {
        skillTableRemoveKey(unit + 0x12c, skillRecordByName(name));
    }
    skillTableCompact(unit + 0x12c);
    return 1;
}

int scriptUnitReorderSkill(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    skillTableCompact(unit + 0x12c);
    return 1;
}

u16 scriptItemGetIndex(void* x)
{
#if TARGET_PC
    u8* item = (u8 *)itemRecordByName(x);
#else
    u8* item = itemRecordByName(x);
#endif
    if (item == NULL) {
        return 0;
    }
    return *(u16*)(item + 0xe);
}

u8 scriptMapGetTerrain(s8 x, s8 y)
{
    return mapCellTerrainId(lbl_803EC898, x, y);
}

u8 scriptMapGetSight(s8 x, s8 y)
{
    return (lbl_803EC898 + 0x200d)[x + y * 64];
}

int scriptUnitGetMoveCost(int id, int i)
{
    u8* unit = GetUnit(id);
    int d;
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    mapMoveCostGridBuildForUnit(lbl_803EC898, unit);
    d = ((s16*)(lbl_803EC898 + 0x15294))[i];
    if (d > 30000) {
        d = -1;
    }
    return d;
}

u32 scriptGCST(void)
{
    return lbl_804CB700;
}

u32 scriptGetBattleType(void)
{
    return *(u32*)(lbl_803C8E80 + 0x15ec);
}

int scriptSysGetRound(void)
{
    return saveGetRoundCount(saveSystemBlockAddress()) + 1;
}

int scriptSysGetEventFlag(void)
{
    return 1;
}

u8 scriptGameGetRound(void)
{
    return ((u8*)saveGameBlockAddress())[0x34];
}


u32 scriptCpClrNoMoveFlag(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL || *(int*)(unit + 0xec) == 0) {
        return 0;
    }
    return *(u32*)(unit + 0x3b4) &= ~0x7000000;
}

int scriptGetLanguage(void)
{
    return *(s8*)((u8*)saveSystemBlockAddress() + 0x1bc8);
}
