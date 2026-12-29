#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

/* current actor state for event commands */
#if TARGET_PC
typedef struct ActState {
    FE10_P32(u8) unit;  /* 0x00 */
    u8 pad4[0xC - 4];
    u8 xC;
    u8 xD;
    u8 xE;
    u8 padF[0x13 - 0xF];
    u8 x13;
    u8 x14;
} ActState;
#else
typedef struct ActState {
    u8* unit;  /* 0x00 */
    u8 pad4[0xC - 4];
    u8 xC;
    u8 xD;
    u8 xE;
    u8 padF[0x13 - 0xF];
    u8 x13;
    u8 x14;
} ActState;
#endif

typedef struct BattleSys {
    u8 pad[0x110];
    u8 x110[0x15EC - 0x110];
    u32 flags; /* 0x15EC */
} BattleSys;

extern ActState lbl_803CA870;
extern BattleSys lbl_803C8E80;
extern char lbl_8036E500[];
extern char lbl_8036E538[];
extern u8 lbl_8038AA08[];
extern u8 lbl_8038AA20[];
extern u8 lbl_8038AA38[];
extern u8 lbl_804CB830;
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E8;
FE10_PROTO extern void *lbl_804CA4EC;
FE10_PROTO extern void *lbl_804CA5E0;
#else
extern int lbl_804CA4E8;
extern int lbl_804CA4EC;
extern int lbl_804CA5E0;
#endif
extern void kind5NodeSpawn(void* a, u8 b, int c, int d);
extern void unitConsumeItemUse(u8* u, int a);
extern void residentSymbolAdd(const char* s, void* a);
extern s16 unitEffectiveMaxHp(u8* u);
extern void battleInitFromTableWithUnit(BattleSys* b, u8* u, int a);
#if TARGET_PC
extern FE10_PROTO void * itemRecordByName(const char* s);
#else
extern int itemRecordByName(const char* s);
#endif
#if TARGET_PC
extern FE10_PROTO s8 itemHealAmount(p32arg);
#else
extern s8 itemHealAmount(int a);
#endif
extern void battleSequenceRunHpChange(BattleSys* b, int a, int c);
extern void battleSequenceRunGaugeChange(BattleSys* b, int a, int c);
extern void battleSequenceInit(BattleSys* b, int a);
#if TARGET_PC
extern FE10_PROTO void useSceneHerbSpawnProc(void* p, p32arg);
extern FE10_PROTO void useSceneVulnerary(void* p, p32arg);
extern FE10_PROTO void useSceneConcoctionSpawnProc(void* p, p32arg);
extern FE10_PROTO void useSceneElixir(void* p, p32arg);
extern FE10_PROTO void useSceneOlivi(void* p, p32arg);
extern FE10_PROTO void useSceneDetoxDrug(void* p, p32arg);
extern FE10_PROTO void useSceneDetoxDrugSpawnProc(void* p, p32arg);
extern FE10_PROTO void useSceneHolyWater(void* p, p32arg);
extern FE10_PROTO void useSceneJackLight(void* p, p32arg);
#else
extern void useSceneHerbSpawnProc(void* p, int a);
extern void useSceneVulnerary(void* p, int a);
extern void useSceneConcoctionSpawnProc(void* p, int a);
extern void useSceneElixir(void* p, int a);
extern void useSceneOlivi(void* p, int a);
extern void useSceneDetoxDrug(void* p, int a);
extern void useSceneDetoxDrugSpawnProc(void* p, int a);
extern void useSceneHolyWater(void* p, int a);
extern void useSceneJackLight(void* p, int a);
#endif
extern void procGrowSeqSpawn(void* p);
#if TARGET_PC
extern FE10_PROTO int skillTableHasName(u8* a, p32arg);
#else
extern int skillTableHasName(u8* a, int b);
#endif
extern s8 unitGetTransformGauge(u8* u);
extern void unitStatusClearTopThree(void* p);
extern void unitStatusClearKeepItemTimers(void* p);
extern u8 unitStatusAnyActive(void* p);
extern u8 unitHolyWaterStatusBelowMax(void* p);
extern u8 unitLightStatusBelowMax(void* p);
extern void unitHolyWaterStatusSet(void* p, void* b, int a);
extern void unitLightStatusSet(void* p, void* b, int a);
#if TARGET_PC
extern FE10_PROTO p32ret muTransformSpawn(u8* u, p32arg);
#else
extern u8 muTransformSpawn(u8* u, int a);
#endif
extern u8 unitSwapToAlternateClass(u8* u);
extern void* spriteCreateActive(void* cls, void* parent);

int unitKeyItemActionApply(void* a) {
    s8 t;
    kind5NodeSpawn(a, lbl_803CA870.xC, (s8)lbl_803CA870.x13, (s8)lbl_803CA870.x14);
    t = lbl_803CA870.xE;
    if (t < 0) {
        return 1;
    }
    unitConsumeItemUse(lbl_803CA870.unit, t);
    lbl_803C8E80.flags |= 0x2000;
    return 1;
}

void itemUseEffectsRegisterKeys(void) {
    residentSymbolAdd(lbl_8036E500, lbl_8038AA08);
    residentSymbolAdd(lbl_8036E500 + 0x14, lbl_8038AA08);
    residentSymbolAdd(lbl_8036E500 + 0x24, lbl_8038AA08);
}

static inline BOOL IsAbove(u8* u) {
    int v = *(s8*)(u + 0x114);
    return v < unitEffectiveMaxHp(u);
}

BOOL itemCanUseHerb(u8* u) {
    return IsAbove(u);
}

int itemUseHerb(void* p) {
    u8 e;
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    e = lbl_803CA870.xE;
    battleSequenceRunHpChange(&lbl_803C8E80, (s8)e, itemHealAmount(itemRecordByName(lbl_8036E538)));
    useSceneHerbSpawnProc(p, 0);
    return 1;
}

BOOL itemCanUseVulnerary(u8* u) {
    return IsAbove(u);
}

int itemUseVulnerary(void* p) {
    u8 e;
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    e = lbl_803CA870.xE;
    battleSequenceRunHpChange(&lbl_803C8E80, (s8)e, itemHealAmount(itemRecordByName(lbl_8036E538 + 0x9)));
    useSceneVulnerary(p, 0);
    return 1;
}

BOOL itemCanUseConcoction(u8* u) {
    return IsAbove(u);
}

int itemUseConcoction(void* p) {
    u8 e;
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    e = lbl_803CA870.xE;
    battleSequenceRunHpChange(&lbl_803C8E80, (s8)e, itemHealAmount(itemRecordByName(lbl_8036E538 + 0x17)));
    useSceneConcoctionSpawnProc(p, 0);
    return 1;
}

BOOL itemCanUseElixir(u8* u) {
    return IsAbove(u);
}

int itemUseElixir(void* p) {
    u8 e;
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    e = lbl_803CA870.xE;
    battleSequenceRunHpChange(&lbl_803C8E80, (s8)e, itemHealAmount(itemRecordByName(lbl_8036E538 + 0x26)));
    useSceneElixir(p, 0);
    return 1;
}

BOOL itemCanUseOlivi(u8* u) {
    if (skillTableHasName(u + 0x12C, lbl_804CA4E8) != 0) {
        return unitGetTransformGauge(u) < 0x1E;
    }
    return FALSE;
}

int itemUseOlivi(void* p) {
    u8 e;
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    e = lbl_803CA870.xE;
    battleSequenceRunGaugeChange(&lbl_803C8E80, (s8)e, itemHealAmount(itemRecordByName(lbl_8036E538 + 0x31)));
    useSceneOlivi(p, 0);
    procGrowSeqSpawn(p);
    return 1;
}

#if TARGET_PC
typedef struct UBits {
    u8 pad[0x110];
    u16 : 13;
    u16 x : 3;
} UBits;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct UBits {
    u8 pad[0x110];
    u16 x : 3;
} UBits;
#endif

BOOL itemCanUseDetoxDrug(UBits* u) {
    return u->x != 0;
}

int itemUseDetoxDrug(void* p) {
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    battleSequenceInit(&lbl_803C8E80, (s8)lbl_803CA870.xE);
    unitStatusClearTopThree(lbl_803C8E80.x110);
    useSceneDetoxDrug(p, 0);
    return 1;
}

u8 itemCanUsePanax(u8* u) {
    return unitStatusAnyActive(u + 0x110);
}

int itemUsePanax(void* p) {
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    battleSequenceInit(&lbl_803C8E80, (s8)lbl_803CA870.xE);
    unitStatusClearKeepItemTimers(lbl_803C8E80.x110);
    useSceneDetoxDrugSpawnProc(p, 0);
    return 1;
}

u8 itemCanUseHolyWater(void) {
    return unitHolyWaterStatusBelowMax(lbl_803CA870.unit + 0x110);
}

int itemUseHolyWater(void* p) {
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    battleSequenceInit(&lbl_803C8E80, (s8)lbl_803CA870.xE);
    unitHolyWaterStatusSet(lbl_803C8E80.x110, &lbl_803C8E80, 7);
    useSceneHolyWater(p, 0);
    return 1;
}

static inline BOOL Is1(void) { return lbl_804CB830 == 1; }
static inline BOOL Is2(void) { return lbl_804CB830 == 2; }

static inline BOOL Check12(void) { return Is1() || Is2(); }

u8 itemCanUseJackLight(void) {
    if (Check12() == FALSE) {
        return 0;
    } else {
        return unitLightStatusBelowMax(lbl_803CA870.unit + 0x110);
    }
}

int itemUseJackLight(void* p) {
    battleInitFromTableWithUnit(&lbl_803C8E80, lbl_803CA870.unit, -1);
    battleSequenceInit(&lbl_803C8E80, (s8)lbl_803CA870.xE);
    unitLightStatusSet(lbl_803C8E80.x110, &lbl_803C8E80, 4);
    useSceneJackLight(p, 0);
    return 1;
}

BOOL unitCanUseChangeStone(u8* u) {
    if (skillTableHasName(u + 0x12C, lbl_804CA4E8) == 0) {
        return FALSE;
    }
    if (skillTableHasName(u + 0x12C, lbl_804CA4EC) != 0) {
        return FALSE;
    }
    return skillTableHasName(u + 0x12C, lbl_804CA5E0) == 0;
}

#if TARGET_PC
u8 activeUnitSwapClassThunk(s8 *a) /* host: the running Proc* (process-script callback) */
#else
u8 activeUnitSwapClassThunk(int a)
#endif
{
    return muTransformSpawn(lbl_803CA870.unit, a);
}

u8 activeUnitSwapToAlternateClass(void) {
    return unitSwapToAlternateClass(lbl_803CA870.unit);
}

int itemUseChangeStone(void* parent) {
    unitConsumeItemUse(lbl_803CA870.unit, *(s8*)&lbl_803CA870.xE);
    lbl_803C8E80.flags |= 0x2000;
    spriteCreateActive(lbl_8038AA20, parent);
    return 1;
}

int itemUseChangeGem(void* parent) {
    unitConsumeItemUse(lbl_803CA870.unit, *(s8*)&lbl_803CA870.xE);
    lbl_803C8E80.flags |= 0x2000;
    spriteCreateActive(lbl_8038AA38, parent);
    return 1;
}

}
