#include "game/names.h"
#include "game/rB_8002E1C4/battle.h"

/* Status effect strike, and the battle stat recalculation. */
struct ItemF { u32 hi, lo; };
extern void* lbl_804CA6A0;
extern "C" {
void eventPushValue(void* log, int code, int v);
void eventBeginSlot(void* log, int k);
void eventFinishSlot(void* log);
void battleStatsPrepare(Battle* b, BU* a, BU* d, int k);
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
s16 unitEffectiveStrength(BU* p);
void unitStatusSetSlotA(void* p, BU* u, int k);
void unitStatusSetSlotG0(void* p, BU* u, int k);
int skillTableHasName(void* list, void* key);
ItemF* itemSlotAttrsPtr(Slot* s);
void battleResolveHit(Battle* b, BU* a, BU* d, int dmg, int code, int heal);
void weaponTriangleBonus(Battle* b, BU* a, BU* d);
void battleBowRangeModCompute(Battle* b, BU* a, BU* d);
void battleHeightAdvantageCompute(Battle* b, BU* a, BU* d);
void battleForecastCompute(BU* a, BU* d);
void unitSupportBonusApply(BU* a);
void battleStatsAffinityBonusFill(BU* a);
void battleFinalHitCritCompute(BU* a, BU* d);
void battleFinalHitCritAdjust(BU* a, BU* d);
void hitAndCritClamp(BU* a);
int unitEffectiveMaxHp(BU* a);
void battleStatsHpSnapshot(BU* a);
#define BT ((Battle*)lbl_803C8E80)

#if TARGET_PC
int fe10_scripts_counter(void* battle, void* attacker, void* defender, int damage, int kind); /* port/mods */
#endif
void battleCounterBlowResolve(Battle* b, BU* a, BU* d) {
    if (a->x486 == 0) return;
    if (a->x486 == 0x64) {
        if (a->x488 < 2) return;
        if (battleUnitUsableWeaponSlotOrDefault(d)->data == 0) return;
    }
    eventPushValue(b->log, 0x24, 0);
    eventPushValue(b->log, 0x28, 0);
    battleStatsPrepare(b, a, d, 0);
    eventBeginSlot(b->log, 0x74);
    switch (a->x486) {
    case 0x64:
        eventPushValue(b->log, 0x64, 0);
        a->x488 /= 2;
        break;
    case 0x69:
        eventPushValue(b->log, 0x69, 0);
        a->x488 /= 2;
        break;
    case 0x58:
    case 0x5a:
        eventPushValue(b->log, (u8)a->x486, 0);
        { s16 v = a->x44a; a->x488 = unitEffectiveStrength(d) - v; }
        break;
    case 0x57:
        eventPushValue(b->log, 0x57, 0);
        eventPushValue(b->log, 0x82, 0);
        unitStatusSetSlotA(a->u.x110, a, 1);
        a->x488 = 0;
        break;
    case 0x59:
        eventPushValue(b->log, 0x59, 0);
        eventPushValue(b->log, 0x87, 0);
        unitStatusSetSlotG0(a->u.x110, a, 1);
        a->x488 = 0;
        break;
    }
    if (a->x488 < 0) a->x488 = 0;
    if (a->x488 > 0x7f) a->x488 = 0x7f;
#if TARGET_PC
    a->x488 = (s16)fe10_scripts_counter(b, d, a, a->x488, a->x486); /* d answers a; before Mercy's cap */
#endif
    if (skillTableHasName(d->u.x12c, lbl_804CA6A0) && !(itemSlotAttrsPtr(battleUnitUsableWeaponSlotOrDefault(d))->lo & 0x4000) && a->x488 > a->u.s114 - 1) {
        a->x488 = a->u.s114 - 1;
    }
    if (a->x488 == 0) eventPushValue(b->log, 0x6d, 0);
    eventFinishSlot(b->log);
    b->f15e4 = (b->f15e4 ^ 1) != 0;
    eventBeginSlot(b->log, 0x75);
    battleResolveHit(b, d, a, a->x488, 0x6e, 0);
    eventFinishSlot(b->log);
    eventPushValue(b->log, 0x2a, 0);
}

static inline int ne(int a, int b) { return a != b; }
#define DIFF(U, c0, c1, c2, c3, c4, c5) \
    { int c = (s16)unitEffectiveMaxHp(U) != U->x468; if (c) { int m = unitEffectiveMaxHp(U); eventPushValue(b->log, c0, (s16)m); } } \
    if (U->x46a != U->u.s114) eventPushValue(b->log, c1, U->u.s114); \
    if (U->x46c != U->x448) eventPushValue(b->log, c2, U->x448); \
    if (U->x46e != U->x44a) eventPushValue(b->log, c3, U->x44a); \
    if (U->x470 != U->x452) eventPushValue(b->log, c4, U->x452); \
    if (U->x472 != U->x458) eventPushValue(b->log, c5, U->x458);

#if TARGET_PC
void fe10_scripts_forecast(void* b, void* a, void* d);   /* script mods (port/mods) */
/* The weapons of a campaign that pierce or halve (port/editor/campaign_host.cpp). The value makes it a definition: the host link takes a common symbol for a missing one. */
void (*fe10_weapon_effects)(void* a, void* d) = 0;
/* What an item of a campaign has raised for a turn: the critical rate and the avoid before the final rates, then attack and defense. */
void (*fe10_raised_numbers)(void* a, void* d, int final) = 0;
#endif
void battleStatsPrepare(Battle* b, BU* a, BU* d, int quiet) {
    if (!(b->f15ec & 1)) {
        weaponTriangleBonus(b, a, d);
        battleBowRangeModCompute(b, a, d);
        battleHeightAdvantageCompute(b, a, d);
    }
    battleForecastCompute(a, d);
    if (!(b->f15ec & 1)) battleForecastCompute(d, a);
    if (!(a->u.f108 & 0x800)) {
        unitSupportBonusApply(a);
        if (!(b->f15ec & 1)) unitSupportBonusApply(d);
        battleStatsAffinityBonusFill(a);
        if (!(b->f15ec & 1)) battleStatsAffinityBonusFill(d);
    }
#if TARGET_PC
    if (d && !(b->f15ec & 1) && fe10_raised_numbers) fe10_raised_numbers(a, d, 0);
#endif
    if (!(b->f15ec & 1)) {
        battleFinalHitCritCompute(a, d);
        battleFinalHitCritCompute(d, a);
        battleFinalHitCritAdjust(a, d);
        battleFinalHitCritAdjust(d, a);
        hitAndCritClamp(a);
        hitAndCritClamp(d);
    }
    if (BT->f15ec & 0x100) {
        a->x452 = 100;
        a->x458 = 0;
    }
#if TARGET_PC
    if (d) fe10_scripts_forecast(b, a, d);   /* the stats are final here (preview, battle start, every exchange) */
    if (d && !(b->f15ec & 1) && fe10_raised_numbers) fe10_raised_numbers(a, d, 1);
    if (d && fe10_weapon_effects) fe10_weapon_effects(a, d); /* whatever the rules of a script made of them */
#endif
    if (quiet == 0) {
        eventBeginSlot(b->log, 0x73);
        DIFF(a, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e)
        if (!(b->f15ec & 1)) {
            DIFF(d, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95)
            battleStatsHpSnapshot(d);
        }
        battleStatsHpSnapshot(a);
        eventFinishSlot(b->log);
    }
}
}
