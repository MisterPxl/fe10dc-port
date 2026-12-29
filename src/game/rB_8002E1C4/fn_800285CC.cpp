#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
typedef unsigned long long u64;
struct Rec7 { u8 a, b, c, d, e; s8 f; u8 g; };
struct Roll {
    u8 x0[0x20];
    u16 x20[0x20];
    s16 x60[0x20];
    u8 xa0, xa1, xa2, xa3, xa4;
};
#if TARGET_PC   /* Wii-order words (fe10/endian.h fe10_wii_u64) */
struct ItemD { fe10_wii_u64 flags; };
#else
struct ItemD { u64 flags; };
#endif
#if TARGET_PC
struct Slot { FE10_P32(ItemD) data; u8 x4; u8 x5; };
#else
struct Slot { ItemD* data; u8 x4; u8 x5; };
#endif
struct BU {
    u8 pad0[0x108];
#if TARGET_PC   /* unit flags: native words in Wii order (fe10/endian.h) */
    fe10_wii_u64 x108;
#else
    u64 x108;
#endif
    u8 pad110[0x114 - 0x110];
    s8 x114;
    u8 pad115[0x119 - 0x115];
    u8 s[8];
    u8 pad121[0x12c - 0x121];
    u8 x12c[0x445 - 0x12c];
    u8 x445;
    u8 pad446[2];
    s16 x448;
    s16 x44a;
    u8 pad44c[0x458 - 0x44c];
    s16 x458;
    u8 pad45a[0];
    s16 x45a;
    s16 x45c;
    u8 pad45e[0x4a0 - 0x45e];
};
struct Battle {
    BU a, b, c;
    u8 log[0x15e4 - 0xde0];
};
extern Roll lbl_803C8DA0;
extern void* lbl_804CA684;
extern void* lbl_804CA688;
extern void* lbl_804CA6AC;
extern "C" {
f32 unitBiorhythmValue(BU* p);
Rec7 unitBiorhythmBonus(BU* p, f32 bio);
s16 unitEffectiveMaxHp(BU* p);
void eventPushValue(void* log, int code, int v);
void eventBeginSlot(void* log, int code);
void eventFinishSlot(void* log);
int skillTableHasName(void* list, void* key);
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
ItemD* itemSlotAttrsPtr(Slot* s);
void battleStatsPrepare(Battle* b, BU* a, BU* d, int k);
int combatOutcomeCode(BU* a);
void skillsResolveAndAmendDamage(Battle* b, BU* a, BU* d, int f);
void battleResolveHit(Battle* b, BU* a, BU* d, int v, u8 k, int w);
void battleWeaponUseDecrement(BU* a, void* log, int n);
void battleSceneCounterInc(Roll* r);
#define R(m) (lbl_803C8DA0.x20[lbl_803C8DA0.xa0] & (m))
#if TARGET_PC
int fe10_scripts_strike(void* battle, void* attacker, void* defender, int damage, int result); /* port/mods */
/* A weapon of a campaign that may strike its user instead (port/editor/campaign_host.cpp): 1 when this strike does. */
int (*fe10_weapon_strike)(void* a, void* d) = 0;
#endif
#define LOW(u, k) ((f32)(s8)(u)->x114 / (f32)unitEffectiveMaxHp(u) <= k)
void battleBlowResolve(Battle* b, BU* a, BU* d, int f) {
    /*P*/
    u8 a1, a2, a3, a4, a5, a6, a7, a8;
    u8 d1, d2, d3, d4, d5, d6, d7, d8;
    int fa, fd, fb;
    int hp;
    /*E*/
    f32 bioA = unitBiorhythmValue(a);
    unitBiorhythmBonus(a, bioA);
    f32 bioB = unitBiorhythmValue(d);
    unitBiorhythmBonus(d, bioB);
    a1 = a->s[0];
    a2 = a->s[1];
    a3 = a->s[2];
    a4 = a->s[3];
    a5 = a->s[4];
    a6 = a->s[5];
    a7 = a->s[6];
    a8 = a->s[7];
    d1 = d->s[0];
    d2 = d->s[1];
    d3 = d->s[2];
    d4 = d->s[3];
    d5 = d->s[4];
    d6 = d->s[5];
    d7 = d->s[6];
    d8 = d->s[7];
    fa = 0;
    fd = 0;
    fb = 0;
    if (skillTableHasName(a->x12c, lbl_804CA684)) {
        hp = a->x114;
        if ((f32)hp / (f32)unitEffectiveMaxHp(a) <= 0.5f) {
            fa = 1;
            a->x108 |= 0x8000000000ULL;
        }
    }
    if (skillTableHasName(d->x12c, lbl_804CA684)) {
        hp = d->x114;
        if ((f32)hp / (f32)unitEffectiveMaxHp(d) <= 0.5f) {
            fd = 1;
            d->x108 |= 0x8000000000ULL;
        }
    }
    battleStatsPrepare(b, a, d, 0);
    if (skillTableHasName(a->x12c, lbl_804CA688)) {
        hp = a->x114;
        if ((f32)hp / (f32)unitEffectiveMaxHp(a) <= 0.3f) {
            if (!skillTableHasName(d->x12c, lbl_804CA6AC) && battleUnitUsableWeaponSlotOrDefault(a)->data && !(itemSlotAttrsPtr(battleUnitUsableWeaponSlotOrDefault(a))->flags & 0x8000ULL)) {
                a->x458 = a->x458 + 0x32;
                if (a->x458 > 0x64) a->x458 = 0x64;
            }
            fb = 1;
        }
    }
    a->x45a = a->x448 - d->x44a;
    if (a->x45a < 0) a->x45a = 0;
    a->x45c = 0;
    a->x445 = combatOutcomeCode(a);
    if ((u8)a->x445 == 0x6f && R(1)) a->x445 = 0x6e;
    switch (a->x445) {
    case 0x70:
        a->x45a = 0;
        break;
    case 0x6f:
        a->x45a = a->x45a * 3;
        break;
    }
    if (lbl_803C8DA0.x60[lbl_803C8DA0.xa0] != 0x3039) a->x45a = lbl_803C8DA0.x60[lbl_803C8DA0.xa0];
    eventBeginSlot(b->log, 0x74);
    skillsResolveAndAmendDamage(b, a, d, f);
    if (fa) eventPushValue(b->log, 0x46, 0);
    if (fd) eventPushValue(b->log, 0x47, 0);
    if (fb) eventPushValue(b->log, 0x49, 0);
#if TARGET_PC
    if (fe10_weapon_strike && fe10_weapon_strike(a, d)) eventPushValue(b->log, 0x6d, 0); /* no damage; battleCounterBlowResolve gives it back */
    a->x45a = (s16)fe10_scripts_strike(b, a, d, a->x45a, a->x445); /* every strike, its skill logs written */
#endif
    eventFinishSlot(b->log);
    eventBeginSlot(b->log, 0x75);
    battleResolveHit(b, a, d, a->x45a, a->x445, a->x45c);
    battleWeaponUseDecrement(a, b->log, 1);
    eventFinishSlot(b->log);
    a->x108 &= ~0x8000000000ULL;
    d->x108 &= ~0x8000000000ULL;
    a->s[0] = a1;
    a->s[1] = a2;
    a->s[2] = a3;
    a->s[3] = a4;
    a->s[4] = a5;
    a->s[5] = a6;
    a->s[6] = a7;
    a->s[7] = a8;
    d->s[0] = d1;
    d->s[1] = d2;
    d->s[2] = d3;
    d->s[3] = d4;
    d->s[4] = d5;
    d->s[5] = d6;
    d->s[6] = d7;
    d->s[7] = d8;
    battleSceneCounterInc(&lbl_803C8DA0);
}
}
