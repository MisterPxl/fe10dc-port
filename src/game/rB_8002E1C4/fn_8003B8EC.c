#include "game/names.h"
#include "game/rB_8002E1C4/range.h"

void friendlyHurtOrStatusDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) == 1) return;
    {
        int hp = t->x114;
        if (hp >= unitEffectiveMaxHp(t) && unitStatusAnyActive(&t->x110) == 0) return;
    }
    markT(t, 0);
}

extern void* lbl_804CA4E8;

void friendlyAnimalizeOwnerDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) == 1) return;
    if (skillTableHasName(t->x12c, lbl_804CA4E8) == 0) return;
    markT(t, 0);
}

extern void* lbl_804CA4F8;
extern void* lbl_804CA4FC;

void hostileNonBossDispatchAlt(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) != 1) return;
    if (skillTableHasName(t->x12c, lbl_804CA4F8) != 0) return;
    if (skillTableHasName(t->x12c, lbl_804CA4FC) != 0) return;
    markT(t, 0);
}

void friendlyDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) == 1) return;
    markT(t, 0);
}

void ownTeamFlaggedDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) != 0) return;
    if (!(t->x10c & 1)) return;
    markT(t, 0);
}

void hostileNonBossDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) != 1) return;
    if (skillTableHasName(t->x12c, lbl_804CA4F8) != 0) return;
    if (skillTableHasName(t->x12c, lbl_804CA4FC) != 0) return;
    markT(t, 0);
}

void itemSlotsDispatch(Functor* self, MapUnit* t)
{
    int i;
    Item* s;
    if (sameSide(self, t) == 1) return;
    for (i = 0; i < 7; i++) {
        s = &t->items[i];
        if (s == 0) return;
        if (s->data == 0) return;
        if (itemSlotRepairable(s)) {
            markT(t, i);
            return;
        }
    }
}

void friendlyTargetDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) == 1) return;
    markT(t, 0);
}

typedef struct MapPos { u8 x0; u8 x; u8 y; } MapPos;
#if TARGET_PC
FE10_PROTO int kind5NodeExists(int id, s8 x, s8 y);
#else
void* kind5NodeExists(int id, s8 x, s8 y);
#endif
void* sceneryRootGet(void);
MapPos* sceneryFindEntryByFlags(void* p, s8 x, s8 y, u32 mask, int n);
void* mapObjFindAt(void* p, s8 x, s8 y, u8 n);
extern u8 lbl_803CB770[];

void nodeKind3BCellWithObjectDispatch(Functor* self, s8 x, s8 y)
{
    void* p;
    MapPos* q;
    if (kind5NodeExists(0x3b, x, y) == 0) return;
    p = sceneryRootGet();
    if (p != 0) {
        q = sceneryFindEntryByFlags(p, x, y, 0x10000000, 0);
        if (q != 0) {
            x = q->x;
            y = q->y;
        }
    }
    if (mapObjFindAt(lbl_803CB770, x, y, 6) == 0) return;
    recordListAppendInit(lbl_803E7320, x, y, 0, 0);
}

void emptyCellNodeKind37Dispatch(Functor* self, s8 x, s8 y)
{
    void* p;
    MapPos* q;
    if (kind5NodeExists(0x37, x, y) == 0) return;
    p = sceneryRootGet();
    if (p != 0) {
        q = sceneryFindEntryByFlags(p, x, y, 0x10000000, 0);
        if (q != 0) {
            x = q->x;
            y = q->y;
        }
    }
    if (mapObjFindAt(lbl_803CB770, x, y, 6) != 0) return;
    recordListAppendInit(lbl_803E7320, x, y, 0, 0);
}

typedef struct FunctorF {
    void* vt;
    u8 x4;
} FunctorF;

void twoPassFlagScan(FunctorF* self, s8 x, s8 y)
{
    if ((self->x4 & 2) && kind5NodeExists(0xb, x, y) != 0)
        recordListAppendInit(lbl_803E7320, x, y, 0, 2);
    if ((self->x4 & 1) && kind5NodeExists(0xc, x, y) != 0)
        recordListAppendInit(lbl_803E7320, x, y, 0, 1);
}

int unitStaffHitRate(MapUnit* u, MapUnit* t);

void sameTeamHitRateDispatch(Functor* self, MapUnit* t)
{
    u8 v;
    s8 y;
    s8 x;
    if (sameSide(self, t) == 1) return;
    v = t->xfc;
    y = t->y;
    x = t->x;
    recordListAppendInit(lbl_803E7320, x, y, v, (u8)unitStaffHitRate(self->u, t));
}

int unitPairNotInRelationList(MapUnit* u, MapUnit* t);

void hostileUnrelatedDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) != 1) return;
    if (unitPairNotInRelationList(self->u, t) == 0) return;
    markT(t, 0);
}

void sameTeamStatusDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) == 1) return;
    if (unitStatusAnyActive(&t->x110) == 0) return;
    markT(t, 0);
}

f32 unitBiorhythmPeakPhase(MapUnit* t);

void friendlyHpOrBiorhythmDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) == 1) return;
    {
        int hp = t->x114;
        if (hp == unitEffectiveMaxHp(t)) {
            u16 v = t->x37c;
            if ((f32)v == unitBiorhythmPeakPhase(t)) return;
        }
    }
    markT(t, 0);
}

void sameTeamWoundedDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) == 1) return;
    {
        int hp = t->x114;
        if (hp == unitEffectiveMaxHp(t)) return;
    }
    markT(t, 0);
}

int unitIsFasterThan(MapUnit* u, MapUnit* t);
int unitInventoryIsEmpty(MapUnit* t);
int unitCanStealItem(MapUnit* u, Item* s);

void hostileStealTargetDispatch(Functor* self, MapUnit* t)
{
    int i;
    Item* s;
    if (sameSide(self, t) != 1) return;
    if (unitIsFasterThan(self->u, t) == 0) return;
    if (unitInventoryIsEmpty(t) != 0) return;
    for (i = 0; i < 7; i++) {
        s = &t->items[i];
        if (s == 0 || s->data == 0) return;
        if (unitCanStealItem(self->u, s)) break;
    }
    markT(t, 0);
}

#if TARGET_PC
FE10_PROTO int unitPairBothFreeToAct(MapUnit* t, void *);
#else
int unitPairBothFreeToAct(MapUnit* t, int n);
#endif
void* unitGetSupportTarget(MapUnit* u);
int unitSupportIndexOfUnit(MapUnit* u, MapUnit* t);
int unitSupportRankAt(MapUnit* u, s8 a);
int unitSupportRankSeenTest(MapUnit* u, s8 a, u8 b);

void supportPartnerDispatch(Functor* self, MapUnit* t)
{
    void* j;
    int a;
    int b;
    if (unitPairBothFreeToAct(t, 0) == 0) return;
    j = t->xec;
    if (unitGetSupportTarget(self->u) != j) return;
    a = unitSupportIndexOfUnit(self->u, t);
    b = (u8)unitSupportRankAt(self->u, a);
    if (b < 1) return;
    if (unitSupportRankSeenTest(self->u, a, b) != 0) return;
    markT(t, b);
}

#if TARGET_PC   /* Wii layout (CmdState lbl_803CA870) */
typedef struct RangeState { FE10_P32(MapUnit) unit; u32 x4; u8 pad[0x130 - 8]; } RangeState;
#else
typedef struct RangeState { MapUnit* unit; u32 x4; u8 pad[0x130 - 8]; } RangeState;
#endif
extern RangeState lbl_803CA870;
int kind8NodePairExists(RangeState* s);

void unitPairNodeDispatch(Functor* self, MapUnit* t)
{
    if (unitPairBothFreeToAct(t, 0) == 0) return;
    lbl_803CA870.x4 = (u32)t;
    if (kind8NodePairExists(&lbl_803CA870) == 0) return;
    markT(t, 0);
}

int unitOutweighsByTwo(MapUnit* u, MapUnit* r);

void sameArmyCarrierOutweighedDispatch(Functor* self, MapUnit* t)
{
    if (self->u->xf4 != t->xf4) return;
    if (!(t->x10c & 2)) return;
    if (t->x10c & 0x100000) return;
    if (unitOutweighsByTwo(self->u, t->xf8) == 0) return;
    markT(t, t->xf8->xfc);
}
