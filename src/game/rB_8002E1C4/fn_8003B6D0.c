#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* Map-range highlight functor callbacks: visit(self, target) marks the
 * target's tile in the highlight layer lbl_803E7320 when it qualifies. */

typedef struct MapUnit {
    u8 pad[0xf4];
#if TARGET_PC   /* compiled as C++ (host_cxx_c.txt): 32-bit slot */
    FE10_P32(void) xf4;  /* 0x0f4 faction / army */
#else
    void* xf4;  /* 0x0f4 faction / army */
#endif
    u8 padf8[0xfc - 0xf8];
    u8 xfc;     /* 0x0fc */
    u8 padfd[0x102 - 0xfd];
    s8 x;       /* 0x102 */
    s8 y;       /* 0x103 */
    u8 pad104[0x10c - 0x104];
    u32 x10c;
    u16 x110;
    u8 pad112[2];
    s8 x114;    /* current HP */
    u8 pad115[0x12c - 0x115];
    u8 x12c[0x1bc - 0x12c]; /* skills */
} MapUnit;

typedef struct Functor {
    void* vt;
    MapUnit* u;
} Functor;

extern u8 lbl_803E7320[];
void pairListInit(void* map);
#if TARGET_PC
FE10_PROTO void recordListAppendInit(void* layer, s8 x, s8 y, u8 v, void *);
#define fn_800CFC50(l, x, y, v, m) recordListAppendInit(l, x, y, v, (void*)(uintptr_t)(m))   /* C++: int argument in a pointer slot */
#else
void recordListAppendInit(void* layer, s8 x, s8 y, u8 v, int mode);
#endif
MapUnit* unitFindAtTile(s8 x, s8 y);
int armyRelation(void* a, void* b);
s16 unitEffectiveMaxHp(MapUnit* u);
int unitStatusAnyActive(void* p);

void hostileUnitUnflaggedDispatch(Functor* self, MapUnit* t)
{
    if ((u8)armyRelation(self->u->xf4, t->xf4) == 1 && !(t->x110 & 1))
        recordListAppendInit(lbl_803E7320, t->x, t->y, t->xfc, 0);
}

void friendlyHpOrStatusDispatch(Functor* self, MapUnit* t)
{
    if ((u8)armyRelation(self->u->xf4, t->xf4) == 1) return;
    {
        int hp = t->x114;
        if (hp == unitEffectiveMaxHp(t) && unitStatusAnyActive(&t->x110) == 0) return;
    }
    recordListAppendInit(lbl_803E7320, t->x, t->y, t->xfc, 0);
}

extern u8 lbl_803EC898[];
extern u8 lbl_803CB770[];
s16 mapTileMoveCostForUnit(void* map, s8 x, s8 y);
void* mapObjFindAt(void* p, s8 x, s8 y, u8 n);

typedef struct Functor8 {
    void* vt;
    MapUnit* u;
    u8 x8;
} Functor8;

#pragma use_lmw_stmw on
void emptyCellRangeDispatch(Functor8* self, s8 x, s8 y)
{
    u8* m = lbl_803EC898;
    int idx = x + (y << 6);
    if ((m + idx)[0xd] != 0) return;
    if ((m + idx)[0x300d] & 1) return;
    if (mapTileMoveCostForUnit(m, x, y) > 30000) return;
    if (mapObjFindAt(lbl_803CB770, x, y, self->x8) != 0) return;
    if ((s8)(m + idx)[0xf18e] != 0) return;
    recordListAppendInit(lbl_803E7320, x, y, 0, self->x8);
}
#pragma use_lmw_stmw reset
