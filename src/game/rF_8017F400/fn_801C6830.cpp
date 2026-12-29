#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
typedef struct ActState {
    FE10_P32(u8) unit;  FE10_P32(u8) x4;
    u8 pad8[0xC - 8];
    u8 xC;
    u8 xD;
    u8 xE;
    u8 padF[0x13 - 0xF];
    u8 x13;
    u8 x14;
    u8 x15, x16, x17;
    int x18;
} ActState;
#else
typedef struct ActState {
    u8* unit;  /* 0x00 */
    u8* x4;
    u8 pad8[0xC - 8];
    u8 xC;
    u8 xD;
    u8 xE;
    u8 padF[0x13 - 0xF];
    u8 x13;
    u8 x14;
    u8 x15, x16, x17;
    int x18;
} ActState;
#endif
extern ActState lbl_803CA870;
extern u8 lbl_803C8E80[0x1648];
extern struct { int n; u8 pad[0x20]; } lbl_803E7320;
extern char lbl_8036E538[];
extern u8 lbl_8038AA20[];
extern char lbl_8036E6D8[];
extern u8 lbl_8038AB70[];
extern u8 lbl_8038AB9C[];
extern u8 lbl_803CB770[];
extern u8 lbl_803CAB38[];
extern u8 lbl_803EC898[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA504;
#else
extern u8 lbl_804CA504[4];
#endif
extern u8* lbl_804CB810;
extern u8 lbl_804CB830;
extern void reachScanFromCell(void*, int);
extern void reachScanForWounded(void*, void*);
extern void reachScanForAfflicted(void*, void*);
extern void reachScanHostileNotRelated(void*, void*);
extern void reachScanHitRate(void*, void*);
extern void adjacentScanFriendlyTarget(void*, void*);
extern void staffRangeTargetsScan(void*, void*);
extern void adjacentScanItemSlots(void*, void*);
extern void doorOrChestTargetsScan(void*, void*);
#if TARGET_PC
extern FE10_PROTO BOOL skillTableHasName(void*, p32arg);
#else
extern BOOL skillTableHasName(void*, u32);
#endif
extern void weaponRangeUnitsVisit(void*, void*);
extern void residentSymbolAdd(const char*, void*);
extern void itemUseEffectsRegisterKeys(void);
extern void itemUseEffectsRegisterStat(void);
extern void battleInitDuelFromTemplates(void*, void*, void*);
extern void battleInitFromTableWithUnit(void*, void*, int);
extern void weaponSlotSetAndDispatch(void*, int);
extern void battleSequenceInit(void*, int);
#if TARGET_PC   /* the unit's item record: its first word is the 32-bit item data pointer */
extern ptr32<void>* selectedItemSlotAddress(void*);
#else
extern void** selectedItemSlotAddress(void*);
#endif
extern int unitEffectiveMagic(void*);
extern int itemHealAmount(void*);
extern void battleHpChangeSecond(void*, int);
extern void battleStaffExpAward(void*);
#if TARGET_PC
extern FE10_PROTO void itemApplyUseEffect(void*, void*, ptr32<const void>);
#else
extern void itemApplyUseEffect(void*, void*, void*);
#endif
extern void supportPointsAwardPairAlt(void*, void*, int);
extern void* recordListAt(void*, int);
extern u8* armyUnitRecordFromIndex(void*);
extern void unitSetHp(void*, int);
extern u8 unitStaffHitRate(void*, void*);
extern BOOL randPercentCheck(int);
extern BOOL unitIsBoss(void*);
extern void unitStatusSetSlotC(void*, void*, int);
extern void unitStatusSetSlotB(void*, void*, int);
extern void unitStatusClearAll(void*, void*, int);
extern void eventPushHitOrMiss(void*, int);
extern void battleSlotsClear(void);
extern void* spriteCreateActive(void*, void*);
extern void armyRelationTableBuild(void*, int);
extern s16 unitEffectiveMaxHp(void*);
extern BOOL unitStatusAnyActive(void*);
extern void unitStatusClearKeepItemTimers(void*);
extern u8 unitLightStatusBelowMax(void*);
extern f32 unitBiorhythmPeakPhase(void*);
extern void actionDoorChestChoiceStore(void*, void*);

#define HASTARGETS() (lbl_803E7320.n != 0)
BOOL itemCanUseCard(u8* u, void* b) {
#if TARGET_PC
    if (skillTableHasName(u + 0x12C, lbl_804CA504)) return 0; /* the SID pointer, not its text */
#else
    if (skillTableHasName(u + 0x12C, *(u32*)lbl_804CA504)) return 0;
#endif
    weaponRangeUnitsVisit(u, b);
    return HASTARGETS();
}
BOOL itemCanUseBarrier(void* a) { reachScanFromCell(a, 0xC); return HASTARGETS(); }
BOOL itemCanUseFreyrBomb(void* a) { reachScanFromCell(a, 0xD); return HASTARGETS(); }
BOOL itemCanUseHealStaff(void* a, void* b) { reachScanForWounded(a, b); return HASTARGETS(); }
BOOL itemCanUseRest(void* a, void* b) { reachScanForAfflicted(a, b); return HASTARGETS(); }
BOOL itemCanUseHostileStaff(void* a, void* b) { reachScanHostileNotRelated(a, b); return HASTARGETS(); }
BOOL itemCanUseRescue(void* a, void* b) { reachScanHitRate(a, b); return HASTARGETS(); }
BOOL itemCanUseAdjacentFriendlyStaff(void* a, void* b) { adjacentScanFriendlyTarget(a, b); return HASTARGETS(); }
BOOL itemCanUseMatrona(void* a, void* b) { staffRangeTargetsScan(a, b); return HASTARGETS(); }
BOOL itemCanUseHammerne(void* a, void* b) { adjacentScanItemSlots(a, b); return HASTARGETS(); }

#pragma use_lmw_stmw on
static inline int HealTo(u8* u, void* it) {
    int b = unitEffectiveMagic(u);
    return b + itemHealAmount(it);
}
static inline s16 HealTo2(u8* u, void* it) {
    s16 a = unitEffectiveMagic(u);
    return a + itemHealAmount(it);
}
int itemUseHealStaffBattleRun(void* p) {
    u8* u;
    void* it;
    int a;
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.x4);
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8)lbl_803CA870.xE);
    u = lbl_803CA870.unit;
    it = *selectedItemSlotAddress(&lbl_803CA870);
    a = unitEffectiveMagic(u);
    battleHpChangeSecond(lbl_803C8E80, (s16)(int)((char*)itemHealAmount(it) + a));
    battleStaffExpAward(lbl_803C8E80);
    itemApplyUseEffect(*selectedItemSlotAddress(&lbl_803CA870), p, 0);
    supportPointsAwardPairAlt(lbl_803CA870.unit, lbl_803CA870.x4, 3);
    return 0;
}
int itemUseReserve(void* p) {
    u8* u = lbl_803CA870.unit;
    void* it = *selectedItemSlotAddress(&lbl_803CA870);
    int h = (s16)unitEffectiveMagic(u);
    int b = itemHealAmount(it);
    int v = b + h;
    int i;
    int k;
    reachScanForWounded(u, it);
    for (i = 0; i < lbl_803E7320.n; i++) {
        u8* t = armyUnitRecordFromIndex(recordListAt(&lbl_803E7320, i));
        unitSetHp(t, v + *(s8*)(t + 0x114));
    }
    battleInitFromTableWithUnit(lbl_803C8E80, lbl_803CA870.unit, -1);
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8)lbl_803CA870.xE);
    battleStaffExpAward(lbl_803C8E80);
    itemApplyUseEffect(*selectedItemSlotAddress(&lbl_803CA870), p, 0);
    for (k = 0; k < lbl_803E7320.n; k++) {
        u8* a = lbl_803CA870.unit;
        supportPointsAwardPairAlt(a, armyUnitRecordFromIndex(recordListAt(&lbl_803E7320, k)), 3);
    }
    return 0;
}
int itemUseMatrona(void* p) {
    u8* u;
    void* it;
    int a;
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.x4);
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8)lbl_803CA870.xE);
    u = lbl_803CA870.unit;
    it = *selectedItemSlotAddress(&lbl_803CA870);
    a = unitEffectiveMagic(u);
    battleHpChangeSecond(lbl_803C8E80, (s16)(int)((char*)itemHealAmount(it) + a));
    battleStaffExpAward(lbl_803C8E80);
    *(s16*)(lbl_803CA870.x4 + 0x37C) = unitBiorhythmPeakPhase(lbl_803CA870.x4);
    itemApplyUseEffect(*selectedItemSlotAddress(&lbl_803CA870), p, 0);
    supportPointsAwardPairAlt(lbl_803CA870.unit, lbl_803CA870.x4, 3);
    return 1;
}
#pragma use_lmw_stmw off
int itemUseRest(void* p) {
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.x4);
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8)lbl_803CA870.xE);
    battleStaffExpAward(lbl_803C8E80);
    itemApplyUseEffect(*selectedItemSlotAddress(&lbl_803CA870), p, (void*)battleSlotsClear);
    supportPointsAwardPairAlt(lbl_803CA870.unit, lbl_803CA870.x4, 3);
    return 0;
}
#define STAT3(NAME, FN, K) \
int NAME(void* p) { \
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.x4); \
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8)lbl_803CA870.xE); \
    if (randPercentCheck(unitStaffHitRate(lbl_803CA870.unit, lbl_803CA870.x4)) && !unitIsBoss(lbl_803CA870.x4)) { \
        FN(lbl_803C8E80 + 0x5B0, lbl_803C8E80 + 0x4A0, K); \
        eventPushHitOrMiss(lbl_803C8E80, 1); \
    } else { \
        eventPushHitOrMiss(lbl_803C8E80, 0); \
    } \
    battleStaffExpAward(lbl_803C8E80); \
    itemApplyUseEffect(*selectedItemSlotAddress(&lbl_803CA870), p, 0); \
    return 0; \
}
STAT3(itemUseSleepStaff, unitStatusSetSlotC, 5)
STAT3(itemUseSilenceStaff, unitStatusSetSlotB, 5)
#if TARGET_PC
extern void fe10_enrage(void*, void*, int); /* fn_8010889C.cpp */
STAT3(itemUseBerserkStaff, fe10_enrage, 5)
#else
STAT3(itemUseBerserkStaff, unitStatusClearAll, 0)
#endif
void* procWarpSeqSpawn(void* p) { return spriteCreateActive(lbl_8038AB70, p); }
void* procHamSeqSpawn(void* p) { return spriteCreateActive(lbl_8038AB9C, p); }
int itemUseHammerne(void* p) {
    u8* s = lbl_803CA870.x4 + lbl_803CA870.x18 * 0x28;
#if TARGET_PC
    u8* it = ((u8*)fe10_p32(*(u32*)(s + 0x1BC)));
#else
    u8* it = *(u8**)(s + 0x1BC);
#endif
    u8 v;
    if (it) v = it[0x1B]; else v = 0;
    s[0x1C0] = v;
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.x4);
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8)lbl_803CA870.xE);
    battleStaffExpAward(lbl_803C8E80);
    itemApplyUseEffect(*selectedItemSlotAddress(&lbl_803CA870), p, 0);
    return 0;
}
static inline BOOL ModeOK(void) {
    BOOL t = 1;
    if (lbl_804CB830 != 1 && lbl_804CB830 != 2) t = 0;
    return t;
}
u8 itemCanUseTorch(void) {
    if (ModeOK() == 0) return 0;
    return unitLightStatusBelowMax(lbl_803CA870.unit + 0x110);
}
BOOL itemCanUseUnlock(void) {
    u8 c[4];
    u8 d[4];
    c[0] = 0x43;
    actionDoorChestChoiceStore(&lbl_803CA870, c);
    d[0] = lbl_803CA870.x17;
    doorOrChestTargetsScan(lbl_803CA870.unit, d);
    return HASTARGETS();
}
static inline u8* UnitAt(int id) {
    u8 i = id;
    if (i) return lbl_804CB810 + (i - 1) * 0x3F0;
    return 0;
}
#pragma use_lmw_stmw on
BOOL itemCanUseGoddessRod(void) {
    u8 m[0x10];
    u8* mm;
    u8* u;
    int hp;
    int r = 0;
    int i;
    armyRelationTableBuild(m, 2);
    for (i = 1; i <= 0xFE; i++) {
        u = UnitAt(i);
#if TARGET_PC
        if (*(int*)(u + 0xEC) && m[*(u8*)(((u8*)fe10_p32(*(u32*)(u + 0xF4))) + 8)])
#else
        if (*(int*)(u + 0xEC) && m[*(u8*)(*(u8**)(u + 0xF4) + 8)])
#endif
        {
            hp = *(s8*)(u + 0x114);
            if (hp < unitEffectiveMaxHp(u) || unitStatusAnyActive(u + 0x110)) {
                r = 1;
                break;
            }
        }
    }
    return r;
}
#pragma use_lmw_stmw off
void itemGoddessRodRestoreArmy(void) {
    u8 m[0x14];
    int i;
    armyRelationTableBuild(m, 2);
    for (i = 1; i <= 0xFE; i++) {
        u8* u = UnitAt(i);
#if TARGET_PC
        if (*(int*)(u + 0xEC) && m[*(u8*)(((u8*)fe10_p32(*(u32*)(u + 0xF4))) + 8)])
#else
        if (*(int*)(u + 0xEC) && m[*(u8*)(*(u8**)(u + 0xF4) + 8)])
#endif
        {
            unitSetHp(u, unitEffectiveMaxHp(u));
            unitStatusClearKeepItemTimers(u + 0x110);
            supportPointsAwardPairAlt(lbl_803CA870.unit, u, 3);
        }
    }
    unitSetHp(lbl_803C8E80, unitEffectiveMaxHp(lbl_803C8E80));
    unitStatusClearKeepItemTimers(lbl_803C8E80 + 0x110);
}

extern u8 fn_801196F0x;
extern void* unitEquippedWeaponSlot(void*);
extern int unitWeaponRankFor(void*, int);
extern int unitWeaponRankAdjust(void*, int, int);
extern int weaponExpToRankFloor(int);
extern void unitRaiseWeaponRank(void*, int);
extern void unitConsumeItemUse(void*, int);
extern void unitGrantClassWeapon(void*);
extern void weaponLevelUpNotice(int, void*, int, int, int);
extern void keyItemOpenFlags(void*, void*);
extern void doorChestFlagsExpandAll(void*);
extern char lbl_8036E3E0[];
extern u8 lbl_8038A990[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E8;
FE10_PROTO extern void *lbl_804CA5C0;
#else
extern u32 lbl_804CA4E8;
extern u32 lbl_804CA5C0;
#endif
extern s16 unitCapRoomMaxHp(void*), unitCapRoomStrength(void*), unitCapRoomMagic(void*), unitCapRoomSkill(void*), unitCapRoomSpeed(void*), unitCapRoomLuck(void*), unitCapRoomDefense(void*), unitCapRoomResistance(void*);
extern s8 unitCapRoomMovement(void*), unitCapRoomWeight(void*);
typedef struct ItemS { u8 pad[0x12]; u8 x12; } ItemS;
#pragma use_lmw_stmw on
BOOL itemCanUseBonusBoosterWeightMove(u8* u, u8* it) {
    u8 a = u[0x116];
    u8 b = u[0x115];
    s8 c = a + it[0x2A];
    s8 d = b + it[0x2B];
    if (c > unitCapRoomMovement(u)) c = unitCapRoomMovement(u);
    if (d > unitCapRoomWeight(u)) d = unitCapRoomWeight(u);
    if (c == (s8)a && d == (s8)b) return 0;
    return 1;
}
#pragma use_lmw_stmw off
static inline u8 ItT(ItemS* it) { return it ? it->x12 : 0x13; }
BOOL itemCanRaiseWeaponRank(u8* u) {
#if TARGET_PC   /* unit item slot: its first word is a 32-bit pointer */
    FE10_P32(ItemS)* s = (FE10_P32(ItemS)*)unitEquippedWeaponSlot(u);
#else
    ItemS** s = (ItemS**)unitEquippedWeaponSlot(u);
#endif
    if (skillTableHasName(u + 0x12C, lbl_804CA4E8)) return 0;
    if (s == NULL || *s == NULL) return 0;
    if (ItT(*s) >= 0xC) return 0;
    {
    int a = unitWeaponRankFor(u, ItT(*s));
    int b = unitWeaponRankAdjust(u, ItT(*s), 0x14B);
    int pa = weaponExpToRankFloor((s16)a);
    int pb = weaponExpToRankFloor((s16)b);
    if ((s16)pa == (s16)pb) return 0;
    return 1;
    }
}
int itemUseRaiseWeaponRank(void* p) {
    u8* u = lbl_803CA870.unit;
#if TARGET_PC   /* unit item slot: its first word is a 32-bit pointer */
    FE10_P32(ItemS)* s = (FE10_P32(ItemS)*)unitEquippedWeaponSlot(u);
#else
    ItemS** s = (ItemS**)unitEquippedWeaponSlot(u);
#endif
    unitRaiseWeaponRank(u, ItT(*s));
    unitConsumeItemUse(u, *(s8*)&lbl_803CA870.xE);
    *(u32*)(lbl_803C8E80 + 0x15EC) |= 0x2000;
    if (skillTableHasName(u + 0x12C, lbl_804CA4E8)) unitGrantClassWeapon(u);
    weaponLevelUpNotice((s8)ItT(*s), p, -1, -1, -1);
    return 1;
}
typedef struct Mask8 { u8 b; } Mask8;
BOOL unitKeyItemAdjacentTargets(u8* u, void* job) {
    Mask8 m[4];
    Mask8 d[4];
    keyItemOpenFlags(m, job);
    if (skillTableHasName(u + 0x12C, lbl_804CA5C0)) doorChestFlagsExpandAll(m);
    d[0].b = m[0].b;
    doorOrChestTargetsScan(u, d);
    if (lbl_803E7320.n) return 1;
    return 0;
}
#pragma use_lmw_stmw on
#pragma use_lmw_stmw off

extern void fn_8017F68C_(void);

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Vec2 { f32 x, y; } Vec2;
extern void mapObjRemoveAt(void*, int, int, int);
extern u8* mapObjFindOrInsert(void*, int, int, int, u8);
extern u8 itemSlotMight(void*);
extern void mapObjEffectSpawn(void*, int);
extern Vec3 mapCellCentrePoint(void*, int, int);
extern void soundSfxStartAt(const char*, Vec3*, f32);
typedef struct BData2 { u8 pad[8]; s16 t; u8 pad0A[6]; int dir; u8 pad14[4]; f32 x18, x1C; u8 pad20[4]; f32 x, y; } BData2;
#if TARGET_PC
typedef struct BProc2 { u8 pad[0x30]; FE10_P32(BData2) d; } BProc2;
#else
typedef struct BProc2 { u8 pad[0x30]; BData2* d; } BProc2;
#endif
extern f32 easeValue(int a, f32 x, f32 y, f32 t, f32 d);
extern void nodeUnblock(void*);
void xinfoUnitSlideOutStep(BProc2* p) {
    BData2* d = p->d;
    d->t--;
    if (d->dir == 1) {
        d->x1C = easeValue(4, 0.0f, -100.0f, 7 - d->t, 7.0f);
        d->y = 170.0f;
    } else {
        d->x1C = easeValue(4, 0.0f, 100.0f, 7 - d->t, 7.0f);
        d->y = 170.0f;
    }
    d->x18 = 0.0f;
    d->x = 16.0f;
    if (d->t <= 0) nodeUnblock(p);
}
extern u8 lbl_8038A8A8[];
typedef struct PA { u8 pad[0x34]; int x34, x38, x3C, x40; } PA;
PA* procXinfoSpawn(int a, void* parent, int b, int c, int d) {
    PA* r = (PA*)spriteCreateActive(lbl_8038A8A8, parent);
    r->x38 = a;
    r->x34 = b;
    r->x3C = c;
    r->x40 = d;
    return r;
}
typedef struct GXC { u8 r, g, b, a; } GXC;
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern u8* textColourGet(int);
extern void gfxSetColourPacked(GXC);
extern void gfxTextSetOffsetXColour(int, void*, f32);
extern void gfxAppendText(const char*);
extern void gfxDrawEnd(void);
void textDrawPulsedAt(int col, const char* s, f32 x, f32 y) {
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    gfxSetColourPacked(*(GXC*)textColourGet((u8)col));
    gfxTextSetOffsetXColour(1, textColourGet(0x2A), 1.0f);
    gfxAppendText(s);
    gfxDrawEnd();
}
extern char* strcpy(char*, const char*);
extern char* fn_80291110(char*, const char*);
extern BOOL widescreenFlagGet(void);
extern u8* gameDataSettingsPtr(void*);
extern char lbl_8036E118[];
void pathBuildLanguage(const char* a, const char* b, char* out) {
    char buf[0x80];
    gameDataSettingsPtr(lbl_803CAB38);
    strcpy(buf, a);
    fn_80291110(buf, lbl_8036E118 + 0x2BC);
    if (widescreenFlagGet()) fn_80291110(buf, lbl_8036E118 + 0x2C0);
    fn_80291110(buf, b);
    strcpy(out, buf);
}
}
