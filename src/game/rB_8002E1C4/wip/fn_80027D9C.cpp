#include "game/names.h"
/* NEAR MISS: blowCountDecide. Structure is right (317 of 321 words before register fixes); saved-register ranking is wrong: wants n r31, got r30, uses r29, params r24..r28, f r20. Wrapping the body in an inline moves the params down, but a head-level s8 f pushes them back up. */
#include "game/rB_8002E1C4/battle.h"

/* One combatant's strike sequence, repeated for Astra, Adept and doubling skills. */
struct Rec7 { s8 a, b, c, d, e, f, g; };
struct ItemF { u32 hi, lo; };
struct Roll {
    u8 x0[0x20];
    u16 x20[0x40];
    u8 xa0, xa1, xa2, xa3;
};
extern Roll lbl_803C8DA0;
extern void* lbl_804CA580;
extern void* lbl_804CA5E8;
extern void* lbl_804CA5E4;
extern void* lbl_804CA690;
extern "C" {
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
int unitStatusBlocksAttack(void* p);
int skillTableHasName(void* l, void* k);
ItemF* itemSlotAttrsPtr(Slot* s);
f32 unitBiorhythmValue(BU* p);
Rec7 unitBiorhythmBonus(BU* p, f32 bio);
s16 unitEffectiveSkill(BU* p);
s16 unitEffectiveSpeed(BU* p);
int randPercentCheck(int n);
void eventMarkFiveReady(Roll* r, int k);
void eventMarkEntry(Roll* r, int k);
void blowFlagsMarkRange(Roll* r, int k);
void battleWeaponExpAward(BU* p, Slot* s);
void battleSceneCounterInc(Roll* r);
void eventPushValue(void* log, int code, int v);
void battleBlowResolve(Battle* b, BU* a, BU* d, int i);
void battleCounterBlowResolve(Battle* b, BU* a, BU* d);
#if TARGET_PC
int fe10_scripts_strikes(void* b, void* a, void* d, int n, int forecast);   /* script mods (port/mods) */
#endif
#define BT ((Battle*)lbl_803C8E80)

static inline int rollP(int n) {
    if (BT->f15ec & 0x4000) {
        if (lbl_803C8DA0.xa3) return 1;
        return 0;
    }
    return randPercentCheck(n);
}
#if TARGET_PC
int fe10_scripts_proc(void* battle, void* unit, void* skill, int rate, int proc);   /* fe10.battle on_proc */
static inline int fe10_roll(BU* a, void* skill, int n) {
    int r = rollP(n);   /* drawn first: the random state is the same with a handler */
    return fe10_scripts_proc(BT, a, skill, n, r);
}
#define PROC(skill, n) fe10_roll(a, skill, n)
#else
#define PROC(skill, n) rollP(n)
#endif
static inline int over(Battle* b) {
    if (b->a.u.s114 == 0) return 1;
    return b->b.u.s114 == 0;
}

#pragma use_lmw_stmw on
static inline void fn_80027D9C_b(Battle* b, BU* a, BU* d, u8 code, int follow) {
    a->x482 = 0;
    if (battleUnitUsableWeaponSlotOrDefault(a)->data && !unitStatusBlocksAttack(a->u.x110) && !skillTableHasName(a->u.x12c, lbl_804CA580)) {
    {
    int n = 1;
    if (itemSlotAttrsPtr(battleUnitUsableWeaponSlotOrDefault(a))->lo & 0x100) n = 2;
#if TARGET_PC
    n = fe10_scripts_strikes(b, a, d, n, 0);   /* fe10.battle on_strikes: before Astra, Adept and the doubling skill */
#endif
    {
    int got = 0;
    int uses = 0;
    if (battleUnitUsableWeaponSlotOrDefault(a)->data) uses = battleUnitUsableWeaponSlotOrDefault(a)->uses;
    f32 bioA = unitBiorhythmValue(a);
    Rec7 r = unitBiorhythmBonus(a, bioA);
    s8 f = r.f;
    f32 bioB = unitBiorhythmValue(d);
    unitBiorhythmBonus(d, bioB);
    {
        int i;
        for (i = 0; i < n; i++) {
            int k = i + got;
            if (!(lbl_803C8DA0.x20[lbl_803C8DA0.xa0 + k] & 1)) {
                if (!skillTableHasName(a->u.x12c, lbl_804CA5E8)) continue;
                if (b->f15ec & 0x100) continue;
                if (a->x48a) continue;
                if (!PROC(lbl_804CA5E8, f + unitEffectiveSkill(a) / 2)) continue;
                if (uses < k + 5) continue;
            }
            eventMarkFiveReady(&lbl_803C8DA0, k);
            got += 4;
        }
    }
    if (got > 0) {
        n += got;
    } else {
        int i;
        for (i = 0; i < n; i++) {
            int k = i + got;
            if (!(lbl_803C8DA0.x20[lbl_803C8DA0.xa0 + k] & 0x4000)) {
                if (!skillTableHasName(a->u.x12c, lbl_804CA5E4)) continue;
                if (b->f15ec & 0x100) continue;
                if (a->x48a) continue;
                if (!PROC(lbl_804CA5E4, f + unitEffectiveSkill(a) / 2)) continue;
                if (uses < k + 2) continue;
            }
            eventMarkEntry(&lbl_803C8DA0, k);
            got += 1;
        }
        if (got > 0) {
            n += got;
        } else if ((lbl_803C8DA0.x20[lbl_803C8DA0.xa0] & 8)
                   || (skillTableHasName(a->u.x12c, lbl_804CA690) && PROC(lbl_804CA690, f + unitEffectiveSpeed(a)) && uses >= n * 2)) {
            blowFlagsMarkRange(&lbl_803C8DA0, n);
            n *= 2;
        }
    }
    }
    battleWeaponExpAward(a, battleUnitUsableWeaponSlotOrDefault(a));
    a->x486 = 0;
    a->x488 = 0;
    {
        int i;
        for (i = 0; i < n; i++) {
            u8 c = lbl_803C8DA0.x0[lbl_803C8DA0.xa0];
            if (c & 8) return;
            if (c & 0x10) {
                battleSceneCounterInc(&lbl_803C8DA0);
            } else {
                eventPushValue(b->log, 0x24, 0);
                eventPushValue(b->log, code, 0);
                if (follow) eventPushValue(b->log, 0x29, 0);
                battleBlowResolve(b, a, d, i);
                eventPushValue(b->log, 0x2a, 0);
                if (over(b)) return;
                if (battleUnitUsableWeaponSlotOrDefault(a)->data == 0) break;
            }
        }
    }
    battleCounterBlowResolve(b, a, d);
    }
    } else {
        eventPushValue(b->log, 0x24, 0);
        eventPushValue(b->log, code, 0);
        if (follow) eventPushValue(b->log, 0x29, 0);
        eventPushValue(b->log, 0x71, 0);
        eventPushValue(b->log, 0x2a, 0);
    }
}
void blowCountDecide(Battle* b, BU* a, BU* d, u8 code, int follow) {
    fn_80027D9C_b(b, a, d, code, follow);
}
#pragma use_lmw_stmw reset
}
