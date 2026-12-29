#include "game/names.h"
#include "game/rules.h"
#include "game/rB_8002E1C4/battle.h"

struct Rec7 { u8 a, b, c, d, e; s8 f; u8 g; };
struct Roll {
    u8 x0[0x20];
    s16 x20[0x20];
    s16 x60[0x20];
    u8 xa0, xa1, xa2, xa3, xa4;
    s8 xa5;
    u8 xa6;
    u8 padA7[0xc8 - 0xa7];
    u32 xc8, xcc;
};
struct GS { u8 pad[0x11]; u8 x11; };
struct Vec3 { f32 x, y, z; };
extern Roll lbl_803C8DA0;

extern u8 lbl_803CAB38[];
extern u8 lbl_803EC898[];
extern void* lbl_804CA698;
extern void* lbl_804CA5A0;
extern void* lbl_804CA5A4;
extern "C" {
void battleStatsPrepare(Battle* b, BU* a, BU* d, int k);
void battleCommandSequencer(Battle* b, int a, int k);
f32 unitBiorhythmValue(BU* p);
Rec7 unitBiorhythmBonus(BU* p, f32 bio);
int skillTableHasName(void* list, void* key);
void skillTableRemoveByName(void* list, void* key);
void skillTableCompact(void* list);
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
s16 unitEffectiveSkill(BU* p);
int randPercentCheck(int n);
void eventPushValue(void* log, int code, int v);
void eventReplaceType(void* log, int code, int k, int v);
GS* gameDataSettingsPtr(void* p);
Slot* battleUnitSecondSlotPtr(BU* p);
ItemD* itemSlotAttrsPtr(Slot* it);
void weaponTriangleLookup(u8 a, u8 d, s16* p, s16* q);
int unitEffectiveMaxHp(BU* p);
void blowCountDecide(Battle* b, BU* a, BU* d, int k, int n);
void battleScriptedPairFlagsSet(Battle* b);
#if TARGET_PC
void fe10_scripts_triangle(void* b, void* a, void* d, int ta, int td);   /* script mods (port/mods) */
#endif
#if TARGET_PC
FE10_PROTO void * mapPathDownhillWalkBoundedFrom(void* m, s8 x, s8 y);
#else
int mapPathDownhillWalkBoundedFrom(void* m, s8 x, s8 y);
#endif
f32 mapTileEdgeSlope(void* m, s8 x, s8 y, u8 d);

static inline int rollP(int n) {
    if (((Battle*)lbl_803C8E80)->f15ec & 0x4000) {
        if (lbl_803C8DA0.xa3) return 1;
        return 0;
    }
    return randPercentCheck(n);
}

void battleSequenceRunWithVantageRoll(Battle* b, int a) {
    battleStatsPrepare(b, &b->a, &b->b, 0);
    battleCommandSequencer(b, a, 1);
    b->f15e4 = 0;
    battleStatsPrepare(b, &b->a, &b->b, 0);
    f32 bioA = unitBiorhythmValue(&b->a);
    unitBiorhythmBonus(&b->a, bioA);
    f32 bioB = unitBiorhythmValue(&b->b);
    {
    Rec7 r = unitBiorhythmBonus(&b->b, bioB);
    s8 f = r.f;
    if (skillTableHasName(b->b.u.x12c, lbl_804CA698)) {
        if (battleUnitUsableWeaponSlotOrDefault(&b->b)->data) {
            if (rollP(f + unitEffectiveSkill(&b->b))) {
                eventReplaceType(b->log, 0x3e, 0x3f, 0);
            } else {
                eventReplaceType(b->log, 0x3e, 0x9b, 0);
                skillTableRemoveByName(b->b.u.x12c, lbl_804CA698);
                skillTableCompact(b->b.u.x12c);
            }
        }
    }
    }
    eventPushValue(b->log, 0x72, 0);
}

static inline u8 wtype(BU* u) {
    Slot* s = battleUnitSecondSlotPtr(u);
    return s->data ? ((ItemD*)s->data)->x13 : 0x13;
}
static inline void neg(BU* u) {
    u->x476 -= u->x476 * 2;
    u->x474 -= u->x474 * 2;
}

void weaponTriangleBonus(Battle* b, BU* a, BU* d) {
    a->x474 = 0;
    a->x476 = 0;
    d->x474 = 0;
    d->x476 = 0;
    if (FE10_IS_HARD(gameDataSettingsPtr(lbl_803CAB38)->x11, FE10_HELP_TRIANGLE)) return;
    if (battleUnitSecondSlotPtr(a)->data == 0) return;
    if (battleUnitSecondSlotPtr(d)->data == 0) return;
    if (a->x47b || a->x47d) return;
    if (d->x47b || d->x47d) return;
    if (itemSlotAttrsPtr(battleUnitSecondSlotPtr(a))->flags & 0x80) return;
    if (itemSlotAttrsPtr(battleUnitSecondSlotPtr(d))->flags & 0x80) return;
    weaponTriangleLookup(wtype(a), wtype(d), &a->x474, &a->x476);
    weaponTriangleLookup(wtype(d), wtype(a), &d->x474, &d->x476);
    if (itemSlotAttrsPtr(battleUnitSecondSlotPtr(a))->flags & 0x400) {
        neg(a);
        neg(d);
    }
    if (itemSlotAttrsPtr(battleUnitSecondSlotPtr(d))->flags & 0x400) {
        neg(d);
        neg(a);
    }
#if TARGET_PC
    fe10_scripts_triangle(b, a, d, wtype(a), wtype(d));   /* fe10.battle on_triangle: x474/x476 of both */
#endif
}

void battleInit(Battle* b) {
    battleStatsPrepare(b, &b->a, 0, 0);
    { int m = unitEffectiveMaxHp(&b->b); eventPushValue(b->log, 0xe, (s16)m); }
    eventPushValue(b->log, 0xf, b->b.u.s114);
    eventPushValue(b->log, 0x72, 0);
    b->f15e4 = 0;
    blowCountDecide(b, &b->a, &b->b, 0x25, 0);
    lbl_803C8DA0.xa1 = 0;
    lbl_803C8DA0.xa2 = 0;
    lbl_803C8DA0.xa3 = 0;
    lbl_803C8DA0.xa4 = 0;
    lbl_803C8DA0.xa0 = 0;
    for (int i = 0; i < 0x20; i++) {
        lbl_803C8DA0.x0[i] = 0;
        lbl_803C8DA0.x20[i] = 0;
        lbl_803C8DA0.x60[i] = 0x3039;
    }
    lbl_803C8DA0.xa5 = -1;
    lbl_803C8DA0.xa6 = 0;
    lbl_803C8DA0.xc8 = 0;
    lbl_803C8DA0.xcc = 0;
    battleScriptedPairFlagsSet(b);
}

void battleFacingFlagsCompute(Battle* b) {
    u32 f = b->f15ec;
    if (f & 1) return;
    if (b->b.u.ec == 0) return;
    if (!(f & 0x80000000)) {
        if (skillTableHasName(b->a.u.u3f0->x12c, lbl_804CA5A0)) {
            b->f15ec |= 0x400000;
            goto A;
        }
        if (skillTableHasName(b->b.u.u3f0->x12c, lbl_804CA5A0)) {
            b->f15ec |= 0x400000;
            goto B;
        }
        if (skillTableHasName(b->a.u.u3f0->x12c, lbl_804CA5A4)) {
            b->f15ec |= 0x800000;
            goto A;
        }
        if (skillTableHasName(b->b.u.u3f0->x12c, lbl_804CA5A4)) {
            b->f15ec |= 0x800000;
            goto B;
        }
    }
    {
        Vec3 pa = *(Vec3*)(b->a.u.u3f0->pad0 + 0x1c);
        Vec3 pb = *(Vec3*)(b->b.u.u3f0->pad0 + 0x1c);
        if (pa.x < pb.x) goto B;
    }
    goto A;
B:
    b->a.x48b = 1;
    b->b.x48b = 0;
    return;
A:
    b->a.x48b = 0;
    b->b.x48b = 1;
}

int tileTriangleContains(Unit** v, Unit* u) {
    int c[3];
    s8 x = u->x102;
    s8 y = u->y103;
    int* o = c;
    int i;
    for (i = 0; i < 3; i++) {
        Unit* a = v[i];
        s8 ay = a->y103;
        s8 ax = a->x102;
        s8 ex, ey;
        Unit* n = v[(i + 1) % 3];
        ey = n->y103 - ay;
        ex = n->x102 - ax;
        *o++ = (s8)(y - ay) * ex - (s8)(x - ax) * ey;
    }
    if (c[0] == 0 && c[1] == 0) return 0;
    if (c[0] <= 0 && c[1] <= 0 && c[2] <= 0) return 1;
    if (c[0] >= 0 && c[1] >= 0 && c[2] >= 0) return 1;
    return 0;
}

#pragma use_lmw_stmw on
int triangleFromCandidates(Unit** v, int n, Unit* u) {
    switch (n) {
    case 2:
        break;
    case 3:
        return tileTriangleContains(v, u);
    case 4: {
        Unit* t[4];
        int j = 0, k = 1;
        for (; k < n; k++) {
            int i;
            for (i = 0; i < n; i++) {
                if (k != i) t[j++] = v[i];
            }
            if (tileTriangleContains(t, u)) {
                v[0] = t[0];
                v[1] = t[1];
                v[2] = t[2];
                return 1;
            }
        }
        break;
    }
    }
    return 0;
}
#pragma use_lmw_stmw reset
}
