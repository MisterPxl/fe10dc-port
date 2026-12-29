#include "game/names.h"
#include "game/rB_8002E1C4/range.h"

int unitOutweighsByTwo(MapUnit* u, MapUnit* r);

void sameArmyOutweighsPartnerDispatch(Functor* self, MapUnit* t)
{
    if (self->u->xf4 != t->xf4) return;
    if (t->x10c & 6) return;
    if (unitOutweighsByTwo(t, self->u->xf8) == 0) return;
    markT(t, self->u->xf8->xfc);
}

extern u8 lbl_803EC898[];
extern u8 lbl_803CB770[];
s16 mapTileMoveCostForUnit(void* map, s8 x, s8 y);
void* mapObjFindAt(void* p, s8 x, s8 y, u8 n);

void emptyCellNoObjectDispatch(Functor* self, s8 x, s8 y)
{
    u8* m = lbl_803EC898;
    int idx = x + (y << 6);
    if ((m + idx)[0xd] != 0) return;
    if ((m + idx)[0x300d] & 1) return;
    if (mapTileMoveCostForUnit(m, x, y) > 30000) return;
    if ((s8)(m + idx)[0xf18e] != 0) return;
    if (mapObjFindAt(lbl_803CB770, x, y, 0xc) != 0) return;
    recordListAppendInit(lbl_803E7320, x, y, 0, 0);
}

void sameTeamOutweighedFreeDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) == 1) return;
    if (unitOutweighsByTwo(self->u, t) == 0) return;
    if (t->x10c & 6) return;
    markT(t, 0);
}

int unitIsBoss(MapUnit* t);
int unitCanTackleAlly(MapUnit* u, MapUnit* t);

void hostileNonBossTackleDispatch(Functor* self, MapUnit* t)
{
    if (sameSide(self, t) != 1) return;
    if (unitIsBoss(t) != 0) return;
    if (unitCanTackleAlly(self->u, t) == 0) return;
    if (t->x10c & 6) return;
    markT(t, 0);
}

typedef struct FunctorN {
    void* vt;
    MapUnit* u;
    int n;
} FunctorN;

int unitCanSmiteEnemy(MapUnit* u, MapUnit* t);
int mapCellTerrainId(void* map, s8 x, s8 y);
void mapMoveCostGridBuildForUnit(void* map, MapUnit* t);
int mapTilesAdjacentOpen(void* map, s8 a, s8 b, s8 c, s8 d);

#pragma use_lmw_stmw on
/* shove / push check: the tiles behind the target must be free */
void smiteTargetDispatch(FunctorN* self, MapUnit* t)
{
    u8* m;
    int cx, cy;
    s8 dx, dy, tx, ty;
    int i;
    if (unitCanSmiteEnemy(self->u, t) == 0) return;
    if ((u8)mapCellTerrainId(lbl_803EC898, t->x, t->y) == 0x73) return;
    tx = t->x;
    dx = tx - self->u->x;
    ty = t->y;
    dy = ty - self->u->y;
    mapMoveCostGridBuildForUnit(lbl_803EC898, t);
    m = lbl_803EC898;
    cx = tx + dx;
    cy = ty + dy;
    for (i = 0; i < self->n; i++) {
        s8 x = cx;
        s8 y = cy;
        u8* p = (y << 6) + (m + x);
        if (p[0xd] != 0) return;
        if (p[0x300d] & 1) return;
        if (mapTileMoveCostForUnit(m, x, y) > 30000) return;
        if (mapTilesAdjacentOpen(m, tx, ty, cx, cy) == 0) return;
        if ((s8)p[0xf18e] != 0) return;
        if (mapObjFindAt(lbl_803CB770, cx, cy, 0xc) != 0) return;
        cx += dx;
        tx += dx;
        cy += dy;
        ty += dy;
    }
    markT(t, 0);
}
#pragma use_lmw_stmw reset

int unitPairNotInRelationList(MapUnit* u, MapUnit* t);

void armyRelationOneDispatch(Functor* self, MapUnit* t)
{
    if (unitPairNotInRelationList(self->u, t) == 0) return;
    if (sameSide(self, t) != 1) return;
    markT(t, 0);
}

typedef struct MapThing { s8 x; s8 y; u8 b2; u8 b3; u8 x4; } MapThing;

void cellEntryLookupDispatch(Functor* self, s8 x, s8 y)
{
#if TARGET_PC   /* compiled as C++ */
    MapThing* p = (MapThing*)mapObjFindAt(lbl_803CB770, x, y, 4);
#else
    MapThing* p = mapObjFindAt(lbl_803CB770, x, y, 4);
#endif
    if (p == 0) return;
    if (p->x4 == 0) return;
    recordListAppendInit(lbl_803E7320, p->x, p->y, 0, 4);
}
