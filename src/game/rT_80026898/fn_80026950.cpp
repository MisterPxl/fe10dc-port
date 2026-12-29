#include "game/names.h"
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
typedef struct BU {
    Unit u;
    u8 pad3f4[0x448 - 0x3f4];
    s16 f448;
    s16 f44a;
    u8 pad44c[0x492 - 0x44c];
    u8 f492;
    u8 pad493[0x4a0 - 0x493];
} BU;
typedef struct Battle {
    BU a;     /* 0x000 */
    BU b;     /* 0x4A0 */
    BU c;     /* 0x940 */
    u8 log[0x15e4 - 0xde0]; /* 0xDE0 */
    u8 f15e4;
    u8 pad15e5[3];
    int f15e8;
    u32 f15ec;
    u32 f15f0;
    u32 f15f4;
    u32 f15f8;
    s8 f15fc;
    u8 pad15fd[0x1604 - 0x15fd];
    u8 f1604;
} Battle;
#if TARGET_PC
struct Spec {
    FE10_P32(Unit) u;
    s8 x, y;
    s8 f6, f7;
    FE10_P32(void) item;
    u8 fc;
    u8 fd, fe, ff;
};
#else
struct Spec {
    Unit* u;
    s8 x, y;
    s8 f6, f7;
    void* item;
    u8 fc;
    u8 fd, fe, ff;
};
#endif
extern "C" {
extern u8 lbl_803EC898[];
extern u8 lbl_803CB770[];
extern void* lbl_804CA698;
u8 randPercentCheck(int);
void eventPushValue(void*, int, int);
void eventReplaceType(void*, int, int, int);
void battleStatsPrepare(Battle*, BU*, BU*, int);
void battleCommandSequencer(Battle*, int, int);
f32 unitBiorhythmValue(BU*);
void unitBiorhythmBonus(BU*, f32);
int skillTableHasName(void*, void*);
void skillTableRemoveByName(void*, void*);
void skillTableCompact(void*);
Slot* battleUnitUsableWeaponSlotOrDefault(BU*);
s16 unitEffectiveSkill(BU*);
void unitSetHp(void*, int);
s16 unitEffectiveMaxHp(void*);
void battleFighterWriteBack(BU*);
void battleFighterWriteBackExp(BU*);
void battleTransformGaugeWriteBack(BU*);
u8* mapObjFindAt(void*, int, int, int);
void mapObjRemoveAt(void*, int, int, int);
s16 clampStepWithin(int, int, int);
void battleFacingFlagsCompute(Battle*);
void unitSetTilePosition(void*, int, int);
void weaponSlotSet(Battle*, int);
void battleWeaponExpAward(Battle*, Slot*);
#if TARGET_PC
FE10_PROTO void battleWeaponUseDecrement(Battle*, p32arg, int);
#else
void battleWeaponUseDecrement(Battle*, int, int);
#endif
void battleSequenceHookNop(Battle*);
void battleTransformGaugeChange(Battle*, int);
void itemSlotClear(Slot*);
void equipClearIfFlaggedAlt(BU*, Battle*);
#if TARGET_PC
FE10_PROTO int battleBlowCountForSide(Battle*, BU*, BU*);
#else
void battleBlowCountForSide(Battle*, BU*, BU*);
#endif
int unitIsHiddenInFog(Unit*);
int unitSideFromFlags(BU*);

void battleResolveHit(Battle* bt, BU* a, BU* d, int dmg, int code, int heal) {
    int n;
    s8 c;
    s16 h;
    if (dmg == -0x8000) {
        dmg = (s16)(a->f448 - d->f44a);
        if (dmg < 0) dmg = 0;
    }
    if (dmg != 0) a->f492 = 1;
    n = d->u.s114 - dmg;
    if (n < 0) n = 0;
    dmg = (s16)(d->u.s114 - n);
    unitSetHp(d, n);
    heal += a->u.s114;
    if (heal > unitEffectiveMaxHp(a)) heal = unitEffectiveMaxHp(a);
    c = a->u.s114;
    heal = (s16)(heal - c);
    if (heal > dmg) heal = dmg;
    h = heal;
    heal = h + c;
    if (h != 0) eventPushValue(bt->log, 0x8f, h);
    unitSetHp(a, heal);
    eventPushValue(bt->log, 0x96, (s16)-dmg);
    eventPushValue(bt->log, code, 0);
}

void battleResultsWriteBack(Battle* b) {
    battleFighterWriteBack(&b->a);
    if (!(b->f15ec & 1)) battleFighterWriteBack(&b->b);
    battleFighterWriteBackExp(&b->a);
    if (!(b->f15ec & 1)) battleFighterWriteBackExp(&b->b);
    battleTransformGaugeWriteBack(&b->a);
    if (!(b->f15ec & 1)) battleTransformGaugeWriteBack(&b->b);
    if (b->f15ec & 0x100) {
        u8* t = mapObjFindAt(lbl_803CB770, b->b.u.x102, (s8)*(u8*)&b->b.u.y103, 4);
        t[4] = b->b.u.s114;
        if (b->b.u.s114 == 0) {
            mapObjRemoveAt(lbl_803CB770, b->b.u.x102, (s8)*(u8*)&b->b.u.y103, 4);
        }
    }
}

void battleHpChangeSecond(Battle* b, int a) {
    int c = b->b.u.s114;
    a = clampStepWithin(c, unitEffectiveMaxHp(&b->b), a);
    unitSetHp(&b->b, a + b->b.u.s114);
    eventPushValue(b->log, 0x24, 0);
    eventPushValue(b->log, 0x25, 0);
    eventPushValue(b->log, 0x14, a);
    eventPushValue(b->log, 0x6e, 0);
    eventPushValue(b->log, 0x2a, 0);
}

void battleHpChangeFirst(Battle* b, int a) {
    int c = b->a.u.s114;
    a = clampStepWithin(c, unitEffectiveMaxHp(&b->a), a);
    unitSetHp(&b->a, a + b->a.u.s114);
    eventPushValue(b->log, 0x24, 0);
    eventPushValue(b->log, 0x25, 0);
    eventPushValue(b->log, 9, a);
    eventPushValue(b->log, 0x6e, 0);
    eventPushValue(b->log, 0x2a, 0);
    if (b->a.u.s114 <= 0) eventPushValue(b->log, 0xb, 0);
}

void battleHpTransferToSecond(Battle* b, int a) {
    int c = b->b.u.s114;
    a = clampStepWithin(c, unitEffectiveMaxHp(&b->b), a);
    unitSetHp(&b->a, b->a.u.s114 - a);
    unitSetHp(&b->b, a + b->b.u.s114);
    eventPushValue(b->log, 0x24, 0);
    eventPushValue(b->log, 0x25, 0);
    eventPushValue(b->log, 0x14, a);
    eventPushValue(b->log, 9, (s16)-a);
    eventPushValue(b->log, 0x6e, 0);
    eventPushValue(b->log, 0x2a, 0);
    if (b->a.u.s114 <= 0) eventPushValue(b->log, 0xb, 0);
    if (b->b.u.s114 <= 0) eventPushValue(b->log, 0x16, 0);
    battleFacingFlagsCompute(b);
}

void weaponSlotSetAndDispatch(Battle* b, s8 a) {
    b->f15ec |= 4;
    weaponSlotSet(b, a);
    battleStatsPrepare(b, &b->a, &b->b, 0);
    eventPushValue(b->log, 0x72, 0);
    battleWeaponExpAward(b, battleUnitUsableWeaponSlotOrDefault(&b->a));
    battleWeaponUseDecrement(b, 0, 1);
}

void battleActionPrepare(Battle* b) {
    b->f15ec |= 4;
    battleStatsPrepare(b, &b->a, &b->b, 0);
    eventPushValue(b->log, 0x72, 0);
}

void battleSequenceRunHpChange(Battle* b, s8 a, int v) {
    int c;
    b->f15ec |= 8;
    weaponSlotSet(b, a);
    battleStatsPrepare(b, &b->a, &b->b, 0);
    eventPushValue(b->log, 0x72, 0);
    battleSequenceHookNop(b);
    c = b->a.u.s114;
    v = (s8)clampStepWithin(c, unitEffectiveMaxHp(&b->a), (s8)v);
    unitSetHp(&b->a, v + b->a.u.s114);
    eventPushValue(b->log, 0x24, 0);
    eventPushValue(b->log, 0x25, 0);
    eventPushValue(b->log, 9, v);
    eventPushValue(b->log, 0x6e, 0);
    eventPushValue(b->log, 0x2a, 0);
    eventPushValue(b->log, 0x2b, 0);
    battleWeaponUseDecrement(b, 0, 1);
}

void battleSequenceRunGaugeChange(Battle* b, s8 a, s8 v) {
    b->f15ec |= 8;
    weaponSlotSet(b, a);
    battleStatsPrepare(b, &b->a, &b->b, 0);
    eventPushValue(b->log, 0x72, 0);
    battleSequenceHookNop(b);
    battleTransformGaugeChange(b, v);
    eventPushValue(b->log, 0x24, 0);
    eventPushValue(b->log, 0x25, 0);
    eventPushValue(b->log, 0x6e, 0);
    eventPushValue(b->log, 0x2a, 0);
    eventPushValue(b->log, 0x2b, 0);
    battleWeaponUseDecrement(b, 0, 1);
}

void battleSequenceInit(Battle* b, s8 a) {
    b->f15ec |= 8;
    weaponSlotSet(b, a);
    battleStatsPrepare(b, &b->a, &b->b, 0);
    eventPushValue(b->log, 0x72, 0);
    battleSequenceHookNop(b);
    eventPushValue(b->log, 0x24, 0);
    eventPushValue(b->log, 0x25, 0);
    eventPushValue(b->log, 0x6e, 0);
    eventPushValue(b->log, 0x2a, 0);
    eventPushValue(b->log, 0x2b, 0);
    battleWeaponUseDecrement(b, 0, 1);
}

void battleUnitWeaponSlotSetAndClear(Battle* b, s8 a) {
    b->f15ec |= 0x8000;
    weaponSlotSet(b, a);
    itemSlotClear(battleUnitUsableWeaponSlotOrDefault(&b->b));
    equipClearIfFlaggedAlt(&b->b, b);
}

#if TARGET_PC
int battleBlowCountOfSide(Battle* b, int f) {
    if (f == 0) {
        return battleBlowCountForSide(b, &b->a, &b->b);
    } else {
        return battleBlowCountForSide(b, &b->b, &b->a);
    }
}
#else
void battleBlowCountOfSide(Battle* b, int f) {
    if (f == 0) {
        battleBlowCountForSide(b, &b->a, &b->b);
    } else {
        battleBlowCountForSide(b, &b->b, &b->a);
    }
}
#endif

int battleEffectAttackerSideSelect(Battle* b) {
    BU* s;
    if (b->a.u.u3f0 && unitIsHiddenInFog(b->a.u.u3f0)) return 2;
    s = 0;
    if (b->a.u.u3f0 && b->a.u.f4[8] == 0) s = &b->a;
    if (b->b.u.u3f0 && b->b.u.f4[8] == 0) s = &b->b;
    if (s) return unitSideFromFlags(s);
    if (b->a.u.u3f0) return unitSideFromFlags(&b->a);
    return 2;
}

extern u8 lbl_803C8DA0[0xe0];

u8 battleRandomRollOrForced(int n) {
    Battle* b = (Battle*)lbl_803C8E80;
    if (b->f15ec & 0x4000) {
        u8* p = lbl_803C8DA0;
        return p[0xa3];
    }
    return randPercentCheck(n);
}

static inline int rollP(int n) {
    if (lbl_803C8E80[0x15ec] & 0x40) {
        return lbl_803C8E80[0xc3] ? 1 : 0;
    }
    return randPercentCheck(n);
}


void battleInitFromBlocks(Battle*, const Spec*, const Spec*);


void battleFieldsReset(BU*);
void eventClearBuffer(void*);
void battleUnitCopy(Battle*, Unit*);
void unitStandInInit(BU*);
void mapPlaneSelect(void*, int);
#if TARGET_PC
FE10_PROTO void mapRangeFillThroughObjects(void*, int, int, p32arg, p32arg);
#else
void mapRangeFillThroughObjects(void*, int, int, int, int);
#endif
void weaponSlotSetByRange(Battle*, int, int);
void battleTerrainBonusSet(Battle*);
u8 mapCellTerrainGroup(void*, int, int);

struct Pos {
    s8 x, y;
    u8 pad[2];
    u8 f4;
    u8 f5;
};



}
