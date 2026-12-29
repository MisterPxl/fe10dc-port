#include "game/names.h"
#include "game/rT_80026898/types.h"

/* Battle unit stat calculation: attack, defence, speed, hit, avoid, crit, dodge. */
struct ItemF { u32 hi, lo; u8 pad8[0x12 - 8]; u8 x12; u8 x13; };
struct Rec7 { s8 a, b, c, d, e, f, g; };
#if TARGET_PC
struct WU {
    u8 pad0[0xec];
    FE10_P32(u8) ec;
    u8 padf0[0x108 - 0xf0];
    u32 f108;
    u32 f10c;
    u16 x110;
    u16 x112;
    u8 pad114[0x12c - 0x114];
    u8 x12c[0x3f0 - 0x12c];
    FE10_P32(WU) u3f0;
    Slot item;   /* 0x3f4 */
    Slot base;   /* 0x41c */
    u8 x444, x445, x446, x447;
    s16 x448, x44a, x44c, x44e, x450, x452, x454, x456, x458, x45a, x45c;
    u16 x45e;
    u32 x460;
    s8 x464, x465, x466;
    u8 pad467[0x474 - 0x467];
    s16 x474, x476, x478;
    u8 pad47a[2];
    s8 x47c;
    u8 x47d;
    s8 x47e;
    u8 pad47f[0x48a - 0x47f];
    u8 x48a;
    u8 pad48b[0x4a0 - 0x48b];
    u8* f4() { return (u8*)fe10_p32(*(u32*)((u8*)this + 0xf4)); }   /* 32-bit team slot (0xF8 is the carried unit) */
};
#else
struct WU {
    u8 pad0[0xec];
    u8* ec;
    u8 padf0[0x108 - 0xf0];
    u32 f108;
    u32 f10c;
    u16 x110;
    u16 x112;
    u8 pad114[0x12c - 0x114];
    u8 x12c[0x3f0 - 0x12c];
    WU* u3f0;
    Slot item;   /* 0x3f4 */
    Slot base;   /* 0x41c */
    u8 x444, x445, x446, x447;
    s16 x448, x44a, x44c, x44e, x450, x452, x454, x456, x458, x45a, x45c;
    u16 x45e;
    u32 x460;
    s8 x464, x465, x466;
    u8 pad467[0x474 - 0x467];
    s16 x474, x476, x478;
    u8 pad47a[2];
    s8 x47c;
    u8 x47d;
    s8 x47e;
    u8 pad47f[0x48a - 0x47f];
    u8 x48a;
    u8 pad48b[0x4a0 - 0x48b];
    u8* f4() { return *(u8**)((u8*)this + 0xf4); }
};
#endif
extern Slot lbl_803EC368;
extern void* lbl_804CA57C;
extern void* lbl_804CA584;
extern void* lbl_804CA5D8;
extern void* lbl_804CA5D4;
extern void* lbl_804CA5D0;
extern void* lbl_804CA5CC;
extern void* lbl_804CA5C8;
extern void* lbl_804CA638;
extern void* lbl_804CA634;
extern "C" {
int unitClassAbilityMaskMatches(WU* o, u16* p);
int weaponKindIsTome(int k);
u8 itemSlotMight(Slot* w);
u8 itemSlotHit(Slot* w);
u8 itemSlotCrit(Slot* w);
u8 itemSlotWeight(Slot* w);
ItemF* itemSlotAttrsPtr(Slot* w);
s16 unitEffectiveMagic(WU* u);
s16 unitEffectiveStrength(WU* u);
int skillTableHasName(void* l, void* k);
s16 unitEffectiveDefense(WU* u);
s16 unitEffectiveResistance(WU* u);
s16 unitEffectiveSpeed(WU* u);
f32 unitBiorhythmValue(WU* u);
Rec7 unitBiorhythmBonus(WU* u, f32 bio);
s16 unitEffectiveSkill(WU* u);
int unitEffectiveLuck(WU* u);
s8 bondCritBonusSumNearby(WU* u, int k);
int difficultyCritRiseBonus(int k);
#if TARGET_PC
FE10_PROTO int unitFindNearbyDaunters(WU* u, p32arg);
#else
int unitFindNearbyDaunters(WU* u, int k);
#endif
WU* unitFindGroupLeader(WU* u);

static inline Slot* weapon(WU* u) {
    if (u->x47c <= 0) return &lbl_803EC368;
    if (u->x47d != 0) return &lbl_803EC368;
    return &u->item;
}
static inline u8 k12(Slot* s) {
    if (s->data) return ((ItemF*)s->data)->x12;
    return 0x13;
}
static inline int k13(Slot* s) {
    if (s->data) return ((ItemF*)s->data)->x13;
    return 0x13;
}

void battleForecastCompute(WU* u, WU* o) {
    int mag = 0;
    if (o && o->ec && unitClassAbilityMaskMatches(o, &u->x45e)) u->x446 = 1;
    if (o && o->ec && weaponKindIsTome(k13(weapon(o)))) mag = 1;
    if (weapon(u)->data) {
        Slot* w0 = weapon(u);
        s16 t = u->x474;
        { int v = itemSlotMight(w0); u->x448 = v + t; }
        if (u->x446) u->x448 = u->x448 * 4 - u->x448;
        if (u->x47e > 0) u->x448 += 2;
        if (!(itemSlotAttrsPtr(weapon(u))->lo & 0x4000) && k12(weapon(u)) != 0xd) {
            if (weaponKindIsTome(k13(weapon(u)))) u->x448 += unitEffectiveMagic(u);
            else u->x448 += unitEffectiveStrength(u);
        }
        if (o && skillTableHasName(o->x12c, lbl_804CA57C) && !(itemSlotAttrsPtr(weapon(u))->hi & 0x2000)) {
            u->x448 = 0;
            u->x48a = 1;
        } else {
            u->x48a = 0;
        }
    } else {
        u->x448 = 0;
    }
    if (u->x448 < 0) u->x448 = 0;
    if (mag == 0) {
        u->x44a = u->x464 + unitEffectiveDefense(u);
        if (u->x110 & 1) u->x44a += 10;
    } else {
        u->x44a = u->x465 + unitEffectiveResistance(u);
    }
    if (u->x44a < 0) u->x44a = 0;
    {
        int over;
        mag = itemSlotWeight(&u->base);
        over = mag - unitEffectiveStrength(u);
        if (over < 0) over = 0;
        u->x44c = unitEffectiveSpeed(u) - over;
        if (u->x44c < 0) u->x44c = 0;
    }
    f32 bioA = unitBiorhythmValue(u);
    {
    Rec7 r = unitBiorhythmBonus(u, bioA);
    {
        Slot* w = weapon(u);
        u->x44e = itemSlotHit(w) + unitEffectiveSkill(u) * 2;
        s16 t476 = u->x476;
        s16 t478 = u->x478;
        u->x44e += unitEffectiveLuck(u) + (t478 + t476);
        u->x44e += r.c;
    }
    if (u->x112 >> 10 & 3) u->x44e /= 2;
    if (u->x47e > 0) u->x44e += 0x32;
    else if (u->x47e < 0) u->x44e -= 0x32;
    {
        s16 t = u->x44c;
        u->x450 = u->x466 + (int)((char*)unitEffectiveLuck(u) + t * 2); /* the cast only fixes the add operand order */
        u->x450 += r.d;
    }
    if (u->x110 >> 7 & 7) u->x450 = 0;
    {
        mag = itemSlotCrit(weapon(u));
        { int h = unitEffectiveSkill(u) / 2; s16 w = h + mag; u->x454 = w + r.e; }
    }
    }
    if (!(u->f108 & 0x800)) {
        u->x454 += bondCritBonusSumNearby(u->u3f0, 0);
        if (o && o->u3f0) u->x454 -= bondCritBonusSumNearby(o->u3f0, 0);
    }
    {
        int k = skillTableHasName(u->x12c, lbl_804CA584);
        if (k) u->x454 += difficultyCritRiseBonus(k);
    }
    if (skillTableHasName(u->x12c, lbl_804CA5D8)) u->x454 += 0x19;
    if (skillTableHasName(u->x12c, lbl_804CA5D4)) u->x454 += 0x14;
    if (skillTableHasName(u->x12c, lbl_804CA5D0)) u->x454 += 0xf;
    if (skillTableHasName(u->x12c, lbl_804CA5CC)) u->x454 += 0xa;
    if (skillTableHasName(u->x12c, lbl_804CA5C8)) u->x454 += 5;
#if TARGET_PC   /* item flags: Wii-order words (fe10_wii_u64) */
    if ((u64)*(fe10_wii_u64*)itemSlotAttrsPtr(weapon(u)) & 0x8000ULL) u->x454 = 0;
#else
    if (*(u64*)itemSlotAttrsPtr(weapon(u)) & 0x8000ULL) u->x454 = 0;
#endif
    u->x456 = unitEffectiveLuck(u);
    if (!(u->f108 & 0x800)) {
        if (skillTableHasName(u->x12c, lbl_804CA638)) {
            u->x450 += 0x14;
            u->x456 += 0x14;
        }
        if (skillTableHasName(u->x12c, lbl_804CA634)) u->x44e += 0x14;
        {
            int a = 0;
            int b = 0;
            int c = 0;
            int k = unitFindNearbyDaunters(u, 0);
            if (k > 0) {
                a = -(k * 5);
                c = a;
            }
            switch (u->f4()[8]) {
            case 5:
            case 6:
                break;
            default: {
                WU* m = unitFindGroupLeader(u);
                if (m) {
                    b = (s8)m->ec[0x21] * 5;
                    a += b;
                }
                break;
            }
            }
            u->x44e += a;
            u->x450 += b;
            u->x454 += c;
            if (u->x44e < 0) u->x44e = 0;
            if (u->x450 < 0) u->x450 = 0;
            if (u->x454 < 0) u->x454 = 0;
        }
    }
}
}
