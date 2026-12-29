#include "game/names.h"
/* NEAR MISS: 14 of 115 words. Stack, templates and code order are right. Only a0 (wants r30) and lv (wants r29) swap, plus the low temporaries a/b/h448/h44a. */
/* Battle-preview style commands: both build two descriptors on the stack and call battleInitFromBlocks inside a guard. */
#include "game/rC2_8005259C/base.h"
struct AUnit { u8 pad[0x102]; s8 x; s8 y; };
#if TARGET_PC
struct Ctx { FE10_P32(AUnit) p0; u8 pad4[8]; u8 bc; u8 pad[4]; s8 b11; s8 b12; u8 p13[3]; s8 b16; u8 p17; int x18; int x1c; int x20; };
#else
struct Ctx { AUnit* p0; u8 pad4[8]; u8 bc; u8 pad[4]; s8 b11; s8 b12; u8 p13[3]; s8 b16; u8 p17; int x18; int x1c; int x20; };
#endif
struct SubU { u8 pad[0x44a]; s16 h44a; };
struct Big { u8 pad[0x448]; s16 h448; u8 p[0x4a0 - 0x44a]; SubU sub; };
#if TARGET_PC
struct Desc1 { FE10_P32(AUnit) u; s8 x; s8 y; u8 z; u8 k; int w; u8 m; };
#else
struct Desc1 { AUnit* u; s8 x; s8 y; u8 z; u8 k; int w; u8 m; };
#endif
#if TARGET_PC
struct Desc2 { FE10_P32(AUnit) u; s8 x; s8 y; s8 z; u8 k; FE10_P32(void) g; u8 m; };
#else
struct Desc2 { AUnit* u; s8 x; s8 y; s8 z; u8 k; void* g; u8 m; };
#endif
struct Gd { u8 pad[0x28]; };
struct Lv { u8 pad[4]; int x4; };
extern "C" {
extern Ctx lbl_803CA870;
extern Big lbl_803C8E80;
extern u8 lbl_803E7320[];
extern const int lbl_804CA348;
Lv* recordListCurrent(void*);
AUnit* armyUnitRecordFromIndex(Lv* c);
void* battleUnitUsableWeaponSlotOrDefault(Big*);
void itemSlotCopyFull(Gd*, void*);
void itemSlotDtor(Gd*, int);
u8 unitEquippedWeaponIndex(AUnit*);
void battleInitFromBlocks(Big*, Desc2*, Desc1*);
void battleSequenceRunWithVantageRoll(Big*, int);
s16 unitEffectiveMaxHp(SubU*);
void battleHpChangeSecond(Big*, s16);
#if TARGET_PC
FE10_PROTO void attackEffectProcSpawnForUnit(void*, p32arg);
#else
void attackEffectProcSpawnForUnit(void*, int);
#endif
void battleActionPrepare(Big*);
u8 unitStaffHitRate(AUnit*, AUnit*);
int randPercentCheck(int);
int unitIsBoss(AUnit*);
void unitStatusSetSlotB(void*, SubU*, int);
void unitStatusSetSlotA(void*, SubU*, int);
void eventPushHitOrMiss(Big*, int);
}
static inline const int& minR(const int& a, const int& b) { return a < b ? a : b; }
static inline const int& maxR(const int& a, const int& b) { return a < b ? b : a; }

static inline void fire(AUnit* u, AUnit* a0, Gd* g) {
    Desc1 d1 = {u, u->x, u->y, unitEquippedWeaponIndex(u), 1, 0, 1};
    Desc2 d2 = {a0, lbl_803CA870.b11, lbl_803CA870.b12, -1, 0, g, 1};
    battleInitFromBlocks(&lbl_803C8E80, &d2, &d1);
}

#pragma use_lmw_stmw on
extern "C" void wholeAttackHitApply(void* p) {
    Gd g;
    AUnit* a0;
    Lv* lv = recordListCurrent(lbl_803E7320);
    a0 = lbl_803CA870.p0;
    AUnit* u = armyUnitRecordFromIndex(lv);
    itemSlotCopyFull(&g, battleUnitUsableWeaponSlotOrDefault(&lbl_803C8E80));
    fire(u, a0, &g);
    battleSequenceRunWithVantageRoll(&lbl_803C8E80, 0xf);
    {
        SubU* s = &lbl_803C8E80.sub;
        int d = lbl_803C8E80.h448 - s->h44a;
        int c;
        int b;
        int a = lbl_803CA870.x20;
        b = lv->x4;
        c = minR(a, b) - lbl_803CA870.x18;
        d -= lbl_803CA870.x1c * maxR(c, lbl_804CA348);
        if (d > unitEffectiveMaxHp(s)) {
            d = unitEffectiveMaxHp(s);
        }
        if (d < 0) {
            d = 0;
        }
        battleHpChangeSecond(&lbl_803C8E80, -d);
    }
    attackEffectProcSpawnForUnit(p, 0);
    itemSlotDtor(&g, -1);
}
#pragma use_lmw_stmw off

extern "C" void wholeCondAttackHitApply(void) {
    Gd g;
    AUnit* a0;
    AUnit* u;
    int k;
    Lv* c = recordListCurrent(lbl_803E7320);
    a0 = lbl_803CA870.p0;
    u = armyUnitRecordFromIndex(c);
    itemSlotCopyFull(&g, battleUnitUsableWeaponSlotOrDefault(&lbl_803C8E80));
    fire(u, a0, &g);
    battleActionPrepare(&lbl_803C8E80);
    {
        int b = lbl_803CA870.x18;
        SubU* s = &lbl_803C8E80.sub;
        int c = unitStaffHitRate(a0, u);
        int t = c + b;
        if (t > 0x64) t = 0x64;
        if (t < 0) t = 0;
        k = 0;
        if (randPercentCheck(t) && !unitIsBoss(u)) {
            k = 1;
        }
        if (k) {
            switch (lbl_803CA870.bc) {
            case 0x5b:
            case 0x5d:
                unitStatusSetSlotB((u8*)s + 0x110, s, 5);
                break;
            case 0x5c:
                unitStatusSetSlotA((u8*)s + 0x110, s, 5);
                break;
            default:
                itemSlotDtor(&g, -1);
                return;
            }
        }
    }
    eventPushHitOrMiss(&lbl_803C8E80, k);
    itemSlotDtor(&g, -1);
}
