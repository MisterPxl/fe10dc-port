#include "game/names.h"
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
extern "C" {
void residentFileReleaseRef(void*);
int unitSupportIndexOfUnit(Unit*, Unit*);
u8 unitSupportRankAt(Unit*, int);
void unitSupportRankSeenSet(Unit*, int, int);
void soundBgmVolumeRamp(int, f32, f32);
void stealItemPlayerNotice(void*, void*, Unit*);
void stealItemEnemyNotice(void*, void*, Unit*);
void unitExperienceAwardWithGrowth(void*, Unit*, int, void*, int);
void unitAddItemAndEquip(Unit*, void*);
void unitRemoveItemSlot(Unit*, int);
void battleResultsWriteBack(void*);
int unitHpIsZero(void*);
void unitAnimRecordStartOrReset(void*, int);
Cell* recordListAt(void*, int);
Unit* armyUnitRecordFromIndex(Cell*);
void unitStatusClearKeepItemTimers(void*);
void* itemRecordByName(const char*);
void reachScanForAfflicted(Unit*, void*);
void reachScanForWounded(Unit*, void*);
void battleInitFromTableWithUnit(void*, Unit*, int);
void battleInitDuelFromTemplates(void*, Unit*, Unit*);
void battleActionPrepare(void*);
#if TARGET_PC
FE10_PROTO void unitExperienceAward(ptr32<const void>, int);
#else
void unitExperienceAward(void*, int);
#endif
void boonEffect(void*, void*);
void blessingEffect(void*, void*);
void chantEffect(void*, void*);
void blissEffect(void*, void*);
void chantHitEffect(void*, void*);
void blissHitEffect(void*, void*);
void unitHealHpIfNotFull(Unit*, int);
u8 unitEffectiveMagic(Unit*);
void unitStatusSetSlotA(void*, Unit*, int);
#if TARGET_PC
FE10_PROTO void boonCureEffectStart(ptr32<const void>);
FE10_PROTO void blessingHealEffectStart(ptr32<const void>);
#else
void boonCureEffectStart(void*);
void blessingHealEffectStart(void*);
#endif
void pairListInit(void*);
#if TARGET_PC
FE10_PROTO void recordListAppendInit(void*, int, int, int, p32arg);
#else
void recordListAppendInit(void*, int, int, int, u32);
#endif
Cell* recordListFindByPair(void*, int, int);
void adjacentDispatchOwnTeamFlagged(Unit*);
void adjacentDispatchFriendly(Unit*);
f32 unitBiorhythmPeakPhase(Unit*);
f32 unitBiorhythmTroughPhase(Unit*);

void sorrowHitEffect(void*, void*);
void braveHitEffect(void*, void*);
void healHitEffect(void*, void*);
void unitSetTransformGauge(Unit*, int);
s16 unitEffectiveMaxHp(Unit*);
void unitSetHp(Unit*, int);
Cell* battleUnitForFlaggedSide(void*);
Cell* battleDownedCombatant(void*);
#if TARGET_PC
FE10_PROTO void classChangeSpawnKind0(void*, p32arg);
#else
void classChangeSpawnKind0(void*, int);
#endif
int unitFigureIsShown(Unit*);
int unitCanJoinParty(Unit*);
#if TARGET_PC
FE10_PROTO void muRunAwaySpawn(Unit*, p32arg);
FE10_PROTO void procMuDeadSpawn(Unit*, p32arg);
#else
void muRunAwaySpawn(Unit*, int);
void procMuDeadSpawn(Unit*, int);
#endif
#if TARGET_PC
int eventStateIsBattle(void*);
#else
int eventStateIsBattle(int);
#endif
#if TARGET_PC
int kind9NodeSpawn(void*);
#else
int kind9NodeSpawn(int);
#endif
#if TARGET_PC
FE10_PROTO void unitTurnTowardUnit(Unit*, Unit*, int, int, p32arg);
#else
void unitTurnTowardUnit(Unit*, Unit*, int, int, int);
#endif
void spriteCreateActive(void*, void*);
extern char lbl_8037AF80[];
extern u8 lbl_803CB770[];
struct Tile { u8 pad[4]; u8 b4; u8 b5; };
Tile* mapObjFindAt(void*, int, int, int);
void itemSlotClearReturnSelf(Item*);
void itemSlotDtor(Item*, int);
void* itemRecordById(int);
void itemSlotInit(Item*, void*);
void battleInitFromTable(void*, Unit*, Item*);
int fn_8028DB44(int);
void stoneProcSpawn(void*);
void equipFlagsCheckAndSet(void*, Item*);
void battleSequenceRunCommand(void*, int, int);
void battleExpAwardForUnit(void*);
void battleTransformGaugeAdvanceBoth(void*);
void eventListEnd(void*);
void kind5NodeSpawn(void*, int, int, int);
void procScriptGotoState(void*, int);
void battleHpChangeFirst(void*, int);
#if TARGET_PC
FE10_PROTO void attackEffectProcSpawnForStep(void*, p32arg);
#else
void attackEffectProcSpawnForStep(void*, int);
#endif
void battleHpTransferToSecond(void*, int);
void battleExpPushEventForDuel(void*, int);
#if TARGET_PC
FE10_PROTO void healingHandHealEffect(void*, p32arg);
#else
void healingHandHealEffect(void*, int);
#endif
int unitIsBoss(Unit*);
u8 unitSkillBiorhythmRate(Unit*, Unit*);
#if TARGET_PC
FE10_PROTO ptr32<void> battleRandomRollOrForced(u8);
#else
void* battleRandomRollOrForced(u8);
#endif
#if TARGET_PC
FE10_PROTO void eventPushHitOrMiss(void*, ptr32<const void>);
#else
void eventPushHitOrMiss(void*, void*);
#endif
void evilEyeEffect(void*, void*);
void battleEvilEyeHitStatusReset(void*);
void unitSwapToAlternateClass(Unit*);
u8 itemMaxRangeWithSkill(void*, Unit*);
void procWholeAtkSpawn(void*);
void unitHandleZeroHp(Unit*);
void procWholeCondAtkSpawn(void*);
void* saveGameBlockAddress(void);
u32 streamReadU8(void*);
u32 streamReadU32Be(void*);
void streamReadBytes(void*, int, void*);
extern u8* lbl_804CB810;

void supportConvoWindowDestroy(void** p) {
    int r;
#if TARGET_PC   /* Yell a/b (Wii 0x30/0x34): 32-bit slots */
    { u32* w = (u32*)p; if (w[0xc]) residentFileReleaseRef(fe10_p32(w[0xc])); if (w[0xd]) residentFileReleaseRef(fe10_p32(w[0xd])); }
#else
    if (p[0xc]) residentFileReleaseRef(p[0xc]);
    if (p[0xd]) residentFileReleaseRef(p[0xd]);
#endif
    r = (s8)unitSupportIndexOfUnit(lbl_803CA870.unit, lbl_803CA870.unit2);
    unitSupportRankSeenSet(lbl_803CA870.unit, r, unitSupportRankAt(lbl_803CA870.unit, r));
    soundBgmVolumeRamp(6, 1.0f, 1000.0f);
}

void stealNoticeShowForActive(u8* p) {
#if TARGET_PC
    void* q = ((void*)fe10_p32(*(u32*)(p + 0x54)));
#else
    void* q = *(void**)(p + 0x54);
#endif
    if (lbl_803CA870.unit->f4[8] != 1) {
        stealItemPlayerNotice(q, p, lbl_803CA870.unit);
    } else {
        stealItemEnemyNotice(q, p, lbl_803CA870.unit);
    }
}

void activeUnitExperienceAwardTen(void* p) {
    unitExperienceAwardWithGrowth(lbl_803C8E80, lbl_803CA870.unit, 0xa, p, 1);
}

static inline u8* section(int i) {
    switch (i) {
    case 0: return lbl_803C8E80;
    case 1: return lbl_803C8E80 + 0x4a0;
    case 2: return lbl_803C8E80 + 0x940;
    }
    return 0;
}

void stealItemMoveFinish(u8* p) {
    int i;
#if TARGET_PC
    u8* s = ((u8*)fe10_p32(*(u32*)(p + 0x54)));
#else
    u8* s = *(u8**)(p + 0x54);
#endif
    Unit* u = lbl_803CA870.unit;
    Unit* u2 = lbl_803CA870.unit2;
    s[5] &= ~0x40;
    s[5] &= ~0xC;
    unitAddItemAndEquip(u, s);
    unitRemoveItemSlot(u2, (s8)lbl_803CA870.item);
    battleResultsWriteBack(lbl_803C8E80);
    for (i = 0; i < 2; i++) {
        u8* q = section(i);
#if TARGET_PC
        if (unitHpIsZero(q) == 0 && ((void*)fe10_p32(*(uint32_t*)(q + 0x3f0))))
#else
        if (unitHpIsZero(q) == 0 && *(void**)(q + 0x3f0))
#endif
        {
#if TARGET_PC
            unitAnimRecordStartOrReset(((void*)fe10_p32(*(u32*)(q + 0x3f0))), 0x10);
#else
            unitAnimRecordStartOrReset(*(void**)(q + 0x3f0), 0x10);
#endif
        }
    }
}

void boonCureClearStatuses(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        unitStatusClearKeepItemTimers(armyUnitRecordFromIndex(recordListAt(lbl_803E7320, i))->x110);
    }
}

void restTargetsScanAndSetup(Unit** p, void* proc) {
    Unit* u = *p;
    reachScanForAfflicted(u, itemRecordByName(lbl_803619D0 + 0x22));
    if (*(int*)lbl_803E7320) {
        battleInitFromTableWithUnit(lbl_803C8E80, lbl_803CA870.unit, -1);
        battleActionPrepare(lbl_803C8E80);
        boonEffect(proc, boonCureEffectStart);
    }
}

void blessingHealListedUnits(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Cell* c = recordListAt(lbl_803E7320, i);
        unitHealHpIfNotFull(armyUnitRecordFromIndex(c), c->b);
    }
}

void actionSkyBlessingStart(Unit** p, void* proc) {
    Unit* u = *p;
    Cell* c;
    u32 d;
    u8 e;
    u8 b;
    int i;
    reachScanForWounded(u, itemRecordByName(lbl_803619D0 + 0x2b));
    if (*(int*)lbl_803E7320) {
        for (i = 0; i < *(int*)lbl_803E7320; i++) {
            c = recordListAt(lbl_803E7320, i);
            d = c->d;
            e = c->c;
            b = unitEffectiveMagic(*p);
            c->a = 3;
            c->b = b;
            c->c = e;
            c->d = d;
        }
        battleInitFromTableWithUnit(lbl_803C8E80, lbl_803CA870.unit, -1);
        battleActionPrepare(lbl_803C8E80);
        blessingEffect(proc, blessingHealEffectStart);
    }
}

void targetStatusSetAndFlagActor(void) {
    Unit* u2 = lbl_803CA870.unit2;
    unitStatusSetSlotA(u2->x110, u2, 1);
    FLAGS(lbl_803CA870.unit) |= 0x1000ULL;
}

void chantClearListedUnitFlags(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Unit* u = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, i));
#if TARGET_PC
        FLAGS(u) &= ~1ULL;   /* fe10_wii_u64: low word at +0x10C */
#else
        *(u64*)&u->f108 &= ~1ULL;
#endif
    }
}

void chantBattleSetupAndEffect(void* proc) {
    battleInitFromTableWithUnit(lbl_803C8E80, lbl_803CA870.unit, -1);
    battleActionPrepare(lbl_803C8E80);
    unitExperienceAward(lbl_803C8E80, 0xa);
    chantHitEffect(proc, chantClearListedUnitFlags);
}


void blissApplyToTargets(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Unit* u = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, i));
        u->f37c = unitBiorhythmPeakPhase(u);
    }
}

void blissSongApply(void* proc) {
    battleInitFromTableWithUnit(lbl_803C8E80, lbl_803CA870.unit, -1);
    battleActionPrepare(lbl_803C8E80);
    unitExperienceAward(lbl_803C8E80, 0xa);
    blissHitEffect(proc, blissApplyToTargets);
}

#define WRAP(name, inner, tail) \
void name(void* proc) { \
    battleInitFromTableWithUnit(lbl_803C8E80, lbl_803CA870.unit, -1); \
    battleActionPrepare(lbl_803C8E80); \
    unitExperienceAward(lbl_803C8E80, 0xa); \
    tail(proc, inner); \
}

void sorrowApplyToTargets(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Unit* u = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, i));
        u->f37c = unitBiorhythmTroughPhase(u);
    }
}

WRAP(sorrowSongApply, sorrowApplyToTargets, sorrowHitEffect)

void valiantApplyToTargets(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        unitSetTransformGauge(armyUnitRecordFromIndex(recordListAt(lbl_803E7320, i)), 0x1e);
    }
}

WRAP(valiantSongApply, valiantApplyToTargets, braveHitEffect)

void fullRecoverApplyToTargets(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Unit* u = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, i));
        unitSetHp(u, unitEffectiveMaxHp(u));
        unitStatusClearKeepItemTimers(u->x110);
    }
}

WRAP(fullRecoverSongApply, fullRecoverApplyToTargets, healHitEffect)

void battleSideClearUnitFlags(void) {
    int i;
    for (i = 0; i < 2; i++) {
#if TARGET_PC
        Unit* u = ((Unit*)fe10_p32(*(u32*)(section(i) + 0x3f0)));
#else
        Unit* u = *(Unit**)(section(i) + 0x3f0);
#endif
        if (u) FLAGS(u) &= ~0x10000000ULL;
    }
}

#if TARGET_PC
int battleClassChangeStartForFlaggedSide(s8 *a) /* host: the running Proc* (process-script callback) */
#else
int battleClassChangeStartForFlaggedSide(int a)
#endif
{
    Cell* c = battleUnitForFlaggedSide(lbl_803C8E80);
    if (c == 0) return 0;
#if TARGET_PC
    classChangeSpawnKind0(((void*)fe10_p32(*(u32*)((u8*)c + 0x3f0))), a);
#else
    classChangeSpawnKind0(*(void**)((u8*)c + 0x3f0), a);
#endif
    return 1;
}

#if TARGET_PC
void battleDownedAnimStart(s8 *a) /* host: the running Proc* (process-script callback) */
#else
void battleDownedAnimStart(int a)
#endif
{
    Cell* c = battleDownedCombatant(lbl_803C8E80);
    if (c) {
#if TARGET_PC
        Unit* u = ((Unit*)fe10_p32(*(u32*)((u8*)c + 0x3f0)));
#else
        Unit* u = *(Unit**)((u8*)c + 0x3f0);
#endif
        if (u && unitFigureIsShown(u)) {
            if (unitCanJoinParty(u)) {
                muRunAwaySpawn(u, a);
            } else {
                procMuDeadSpawn(u, a);
            }
        }
    }
}

#if TARGET_PC
void kind9NodeSpawnIfNotBattle(s8 *a) /* host: the running Proc* (process-script callback) */
#else
void kind9NodeSpawnIfNotBattle(int a)
#endif
{
    if (eventStateIsBattle(a) == 0 && kind9NodeSpawn(a)) {
#if TARGET_PC
        Unit* u1 = ((Unit*)fe10_p32(*(u32*)(lbl_803C8E80 + 0x3f0)));
#else
        Unit* u1 = *(Unit**)(lbl_803C8E80 + 0x3f0);
#endif
#if TARGET_PC
        Unit* u2 = ((Unit*)fe10_p32(*(u32*)(lbl_803C8E80 + 0x890)));
#else
        Unit* u2 = *(Unit**)(lbl_803C8E80 + 0x890);
#endif
        if (u1 && u2) {
            unitTurnTowardUnit(u1, u2, 0x18, 0, a);
            unitTurnTowardUnit(u2, u1, 0x18, 0, a);
        }
    }
}

void procBattleSeqSpawn(void* proc) {
    spriteCreateActive(lbl_8037AF80, proc);
}

void ballistaFireAndBattleStart(Act* q, void* proc) {
    Item it;
    Tile* t = mapObjFindAt(lbl_803CB770, (s8)lbl_803CA870.cx, (s8)lbl_803CA870.cy, 7);
    t->b5--;
    itemSlotClearReturnSelf(&it);
    itemSlotInit(&it, itemRecordById(t->b4));
    if (q->action == 0x32) {
        battleInitFromTable(lbl_803C8E80, q->u1, &it);
        *(int*)(lbl_803C8E80 + 0x15e8) = fn_8028DB44(q->x - q->cx) + fn_8028DB44(q->y - q->cy);
        stoneProcSpawn(proc);
        itemSlotDtor(&it, -1);
    } else {
        battleInitDuelFromTemplates(lbl_803C8E80, q->u1, q->u2);
        equipFlagsCheckAndSet(lbl_803C8E80, &it);
        battleSequenceRunCommand(lbl_803C8E80, q->action, 0);
        battleExpAwardForUnit(lbl_803C8E80);
        battleTransformGaugeAdvanceBoth(lbl_803C8E80);
        eventListEnd(lbl_803C8E80 + 0xde0);
        spriteCreateActive(lbl_8037AF80, proc);
        itemSlotDtor(&it, -1);
    }
}

void defenderDefeatedSquareEventStart(void* a) {
    if ((s8)lbl_803C8E80[0x5b4] == 0) {
        kind5NodeSpawn(a, 0, (s8)lbl_803CA870.x, (s8)lbl_803CA870.y);
    }
}

void procListedUnitNext(u8* p) {
    if (*(int*)(p + 0x30) >= *(int*)lbl_803E7320) {
        procScriptGotoState(p, 0x63);
    } else {
        Unit* u;
        u = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, (*(int*)(p + 0x30))++));
#if TARGET_PC
        *(u32*)(p + 0x34) = fe10_c32((const void*)(u));
#else
        *(Unit**)(p + 0x34) = u;
#endif
        battleInitFromTableWithUnit(lbl_803C8E80, u, -1);
        battleActionPrepare(lbl_803C8E80);
        battleHpChangeFirst(lbl_803C8E80, -0xa);
        attackEffectProcSpawnForStep(p, 0);
    }
}

static inline const int& minRef(const int& a, const int& b) {
    return b < a ? b : a;
}

void battleHealingHandStart(void* proc) {
    int a, b, s;
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.unit2);
    battleActionPrepare(lbl_803C8E80);
    a = lbl_803CA870.unit->s114 - 1;
    s = lbl_803CA870.unit2->s114;
    b = unitEffectiveMaxHp(lbl_803CA870.unit2) - s;
    a = minRef(a, b);
    battleHpTransferToSecond(lbl_803C8E80, (s16)a);
    unitStatusClearKeepItemTimers(lbl_803C8E80 + 0x5b0);
    battleExpPushEventForDuel(lbl_803C8E80, 0xa);
    eventListEnd(lbl_803C8E80 + 0xde0);
    healingHandHealEffect(proc, 0);
}

void battleEvilEyeStart(void* proc) {
    void* r;
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.unit2);
    battleActionPrepare(lbl_803C8E80);
    r = 0;
    if (unitIsBoss(lbl_803CA870.unit2) == 0) {
        r = battleRandomRollOrForced(unitSkillBiorhythmRate(lbl_803CA870.unit, lbl_803CA870.unit2));
    }
    eventPushHitOrMiss(lbl_803C8E80, r);
    battleExpPushEventForDuel(lbl_803C8E80, r ? 0xa : 1);
    eventListEnd(lbl_803C8E80 + 0xde0);
    evilEyeEffect(proc, battleEvilEyeHitStatusReset);
}

void unitSwapAltClassAndFlagSet(void) {
    unitSwapToAlternateClass(lbl_803CA870.unit);
    switch (lbl_803CA870.f18) {
    case 0:
        break;
    case 1:
        FLAGS(lbl_803CA870.unit) |= 0x08000000ULL;
        break;
    case 2:
        FLAGS(lbl_803CA870.unit) &= ~0x08000000ULL;
        FLAGS(lbl_803CA870.unit) &= ~0x100000000ULL;
        break;
    }
}

#define GIVE(off) itemSlotInit(&it, itemRecordByName(lbl_803619D0 + off))

static inline u32 itemVal(Item* it, Unit* u) {
    return it->data ? itemMaxRangeWithSkill(it->data, u) : 0;
}

void actionApplyWholeAttackItem(Act* q, void* proc) {
    Item it;
    u32 v;
    itemSlotClearReturnSelf(&it);
    switch (q->action) {
    case 0x50: GIVE(0xb3); break;
    case 0x51: GIVE(0xbe); break;
    case 0x52: GIVE(0xc9); break;
    case 0x5e: GIVE(0xd4); break;
    case 0x5f: GIVE(0xe8); break;
    default:
        itemSlotDtor(&it, -1);
        return;
    }
    battleInitFromTable(lbl_803C8E80, q->u1, &it);
    v = itemVal(&it, q->u1);
    *(u32*)(lbl_803C8E80 + 0x15e8) = v;
    *(u32*)(lbl_803C8E80 + 0x15ec) |= 0x20000;
    procWholeAtkSpawn(proc);
    itemSlotDtor(&it, -1);
}

void actionApplyBossSingleTargetItem(Act* q, void* proc) {
    Item it;
    itemSlotClearReturnSelf(&it);
    switch (q->action) {
    case 0x53: GIVE(0xf8); break;
    case 0x54: GIVE(0x103); break;
    case 0x55: GIVE(0x10e); break;
    case 0x60: GIVE(0x119); break;
    default:
        itemSlotDtor(&it, -1);
        return;
    }
    battleInitDuelFromTemplates(lbl_803C8E80, q->u1, q->u2);
    equipFlagsCheckAndSet(lbl_803C8E80, &it);
    battleSequenceRunCommand(lbl_803C8E80, 0xf, 0);
    battleExpAwardForUnit(lbl_803C8E80);
    battleTransformGaugeAdvanceBoth(lbl_803C8E80);
    eventListEnd(lbl_803C8E80 + 0xde0);
    spriteCreateActive(lbl_8037AF80, proc);
    itemSlotDtor(&it, -1);
}

void activeUnitKill(void) {
    unitSetHp(lbl_803CA870.unit, 0);
    unitHandleZeroHp(lbl_803CA870.unit);
}

void actionApplyWholeCondAttackItem(Act* q, void* proc) {
    Item it;
    itemSlotClearReturnSelf(&it);
    switch (q->action) {
    case 0x5b: GIVE(0x129); break;
    case 0x5c: GIVE(0x136); break;
    case 0x5d: GIVE(0x144); break;
    default:
        itemSlotDtor(&it, -1);
        return;
    }
    battleInitFromTable(lbl_803C8E80, q->u1, &it);
    *(u32*)(lbl_803C8E80 + 0x15e8) = itemVal(&it, q->u1);
    procWholeCondAtkSpawn(proc);
    itemSlotDtor(&it, -1);
}

static inline Unit* unitAt(u8 id) {
    return id ? (Unit*)(lbl_804CB810 + (id - 1) * 0x3f0) : 0;
}

#if TARGET_PC
struct Saved {
    FE10_P32(Unit) a;
    FE10_P32(Unit) b;
    u8 pad8[4];
    u8 c[11];
    u8 d;
    u32 e;
    u32 f;
    u8 pad20[8];
    u8 g;
};
#else
struct Saved {
    Unit* a;
    Unit* b;
    u8 pad8[4];
    u8 c[11];
    u8 d;
    u32 e;
    u32 f;
    u8 pad20[8];
    u8 g;
};
#endif

void saveReadActionRecord(Saved* s, void* r) {
    u8* h = (u8*)saveGameBlockAddress();
    u8 id;
    id = streamReadU8(r);
    if (id) s->a = unitAt(id); else s->a = 0;
    id = streamReadU8(r);
    if (id) s->b = unitAt(id); else s->b = 0;
    s->c[0] = streamReadU8(r);
    s->c[1] = streamReadU8(r);
    s->c[2] = streamReadU8(r);
    s->c[3] = streamReadU8(r);
    s->c[4] = streamReadU8(r);
    s->c[5] = streamReadU8(r);
    s->c[6] = streamReadU8(r);
    s->c[7] = streamReadU8(r);
    s->c[8] = streamReadU8(r);
    s->c[9] = streamReadU8(r);
    s->c[10] = streamReadU8(r);
    streamReadBytes(r, 1, &s->d);
    if (*(u32*)(h + 0xc) < 10) {
        s->e = streamReadU32Be(r);
        s->f = streamReadU32Be(r);
    } else {
        streamReadBytes(r, 0x10, &s->e);
    }
    streamReadBytes(r, 1, &s->g);
}
}
