#include "game/names.h"
/* r20 wip, self-contained (wip/fn_801C6830.cpp + declarations of fn_801C6830.cpp via mkself.py), still `other`:
   six instructions short (148 of 154); not analysed this round. */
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
extern void** selectedItemSlotAddress(void*);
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

BOOL itemCanUseCard(u8* u, void* b);

BOOL itemCanUseBarrier(void* a);

BOOL itemCanUseFreyrBomb(void* a);

BOOL itemCanUseHealStaff(void* a, void* b);

BOOL itemCanUseRest(void* a, void* b);

BOOL itemCanUseHostileStaff(void* a, void* b);

BOOL itemCanUseRescue(void* a, void* b);

BOOL itemCanUseAdjacentFriendlyStaff(void* a, void* b);

BOOL itemCanUseMatrona(void* a, void* b);

BOOL itemCanUseHammerne(void* a, void* b);


#pragma use_lmw_stmw on
static inline int HealTo(u8* u, void* it) {
    int b = unitEffectiveMagic(u);
    return b + itemHealAmount(it);
}
static inline s16 HealTo2(u8* u, void* it) {
    s16 a = unitEffectiveMagic(u);
    return a + itemHealAmount(it);
}
int itemUseHealStaffBattleRun(void* p);

int itemUseReserve(void* p);

int itemUseMatrona(void* p);

#pragma use_lmw_stmw off

int itemUseRest(void* p);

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

void* procWarpSeqSpawn(void* p);

void* procHamSeqSpawn(void* p);

int itemUseHammerne(void* p);

static inline BOOL ModeOK(void) {
    BOOL t = 1;
    if (lbl_804CB830 != 1 && lbl_804CB830 != 2) t = 0;
    return t;
}
u8 itemCanUseTorch(void);

BOOL itemCanUseUnlock(void);

static inline u8* UnitAt(int id) {
    u8 i = id;
    if (i) return lbl_804CB810 + (i - 1) * 0x3F0;
    return 0;
}
#pragma use_lmw_stmw on

BOOL itemCanUseGoddessRod(void);

#pragma use_lmw_stmw off

void itemGoddessRodRestoreArmy(void);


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

BOOL itemCanUseBonusBoosterWeightMove(u8* u, u8* it);

#pragma use_lmw_stmw off
static inline u8 ItT(ItemS* it) { return it ? it->x12 : 0x13; }
BOOL itemCanRaiseWeaponRank(u8* u);

int itemUseRaiseWeaponRank(void* p);

typedef struct Mask8 { u8 b; } Mask8;
BOOL unitKeyItemAdjacentTargets(u8* u, void* job);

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
void xinfoUnitSlideOutStep(BProc2* p);

extern u8 lbl_8038A8A8[];
typedef struct PA { u8 pad[0x34]; int x34, x38, x3C, x40; } PA;
PA* procXinfoSpawn(int a, void* parent, int b, int c, int d);

typedef struct GXC { u8 r, g, b, a; } GXC;
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern u8* textColourGet(int);
extern void gfxSetColourPacked(GXC);
extern void gfxTextSetOffsetXColour(int, void*, f32);
extern void gfxAppendText(const char*);
extern void gfxDrawEnd(void);
void textDrawPulsedAt(int col, const char* s, f32 x, f32 y);

extern char* strcpy(char*, const char*);
extern char* fn_80291110(char*, const char*);
extern BOOL widescreenFlagGet(void);
extern u8* gameDataSettingsPtr(void*);
extern char lbl_8036E118[];
void pathBuildLanguage(const char* a, const char* b, char* out);

}

/* ---- from rF_8017F400/wip/fn_801C6830.cpp ---- */
extern "C" {


BOOL unitStatBonusesWouldStick(u8* u, u8* it) {
    int a0, a1, a2, a3, a4, a5, a6, a7;
    s8 b7, b6, b5, b4, b3, b2, b1, b0;
    a0 = (s8)u[0x119]; a1 = (s8)u[0x11A]; a2 = (s8)u[0x11B]; a3 = (s8)u[0x11C]; a4 = (s8)u[0x11D]; a5 = (s8)u[0x11E]; a6 = (s8)u[0x11F]; a7 = (s8)u[0x120];
    b0 = a0 + it[0x22]; b1 = a1 + it[0x23]; b2 = a2 + it[0x24]; b3 = a3 + it[0x25]; b4 = a4 + it[0x26]; b5 = a5 + it[0x27]; b6 = a6 + it[0x28]; b7 = a7 + it[0x29];
    if (b0 > unitCapRoomMaxHp(u)) b0 = unitCapRoomMaxHp(u);
    if (b1 > unitCapRoomStrength(u)) b1 = unitCapRoomStrength(u);
    if (b2 > unitCapRoomMagic(u)) b2 = unitCapRoomMagic(u);
    if (b3 > unitCapRoomSkill(u)) b3 = unitCapRoomSkill(u);
    if (b4 > unitCapRoomSpeed(u)) b4 = unitCapRoomSpeed(u);
    if (b5 > unitCapRoomLuck(u)) b5 = unitCapRoomLuck(u);
    if (b6 > unitCapRoomDefense(u)) b6 = unitCapRoomDefense(u);
    if (b7 > unitCapRoomResistance(u)) b7 = unitCapRoomResistance(u);
    {
    BOOL same;
    if (a0 != b0) same = 0;
    else if (a1 != b1) same = 0;
    else if (a2 != b2) same = 0;
    else if (a4 != b4) same = 0;
    else if (a3 != b3) same = 0;
    else if (a5 != b5) same = 0;
    else if (a6 != b6) same = 0;
    else same = a7 == b7;
    return !same;
    }
}
}
