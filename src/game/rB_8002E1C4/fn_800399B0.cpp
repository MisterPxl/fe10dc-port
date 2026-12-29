#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* Map-range functors. A functor is a stack object {vtable, unit, arg};
 * slot +8 visits a unit and slot +0xC visits a tile. */

#if TARGET_PC
struct MapUnit {
    u8 pad[0xf4];
    FE10_P32(void) xf4;
    FE10_P32(MapUnit) xf8;
    u8 xfc;
    u8 padfd[0x102 - 0xfd];
    s8 x;
    s8 y;
    u8 pad104[0x10c - 0x104];
    u32 x10c;
};
#else
struct MapUnit {
    u8 pad[0xf4];
    void* xf4;
    MapUnit* xf8;
    u8 xfc;
    u8 padfd[0x102 - 0xfd];
    s8 x;
    s8 y;
    u8 pad104[0x10c - 0x104];
    u32 x10c;
};
#endif

class RangeFunctor {
public:
    virtual void visitUnit(MapUnit* u);
    virtual void visitTile(s8 x, s8 y);
    MapUnit* u;
};

struct FObjB {
    void* vt;
    MapUnit* u;
    s8 x10;
};
struct FObjU {
    void* vt;
    MapUnit* u;
};
struct FObjI {
    void* vt;
    MapUnit* u;
    int x10;
};

struct MapState {
    int w;
    int h;
    u8 pad8[5];
    u8 grid[64 * 64];
    u8 pad100d[0x508e - 0x100d];
    u16 x508e[64 * 64];
    u8 pad[0x15190 - 0x508e - 0x2000];
#if TARGET_PC
    FE10_P32(s16) dist;   /* 32-bit slot (Map::cur) */
#else
    s16* dist;
#endif
};

extern "C" {
extern u8 lbl_803E7320[];
extern MapState lbl_803EC898;
void pairListInit(void* layer);
#if TARGET_PC
FE10_PROTO void recordListAppendInit(void* layer, s8 x, s8 y, u8 v, p32arg);
#else
void recordListAppendInit(void* layer, s8 x, s8 y, u8 v, int mode);
#endif
void neighbourUnitsOpenVisit(void* f, s8 x, s8 y);
int unitInventoryIsEmpty(MapUnit* u);
int mapCellTerrainId(MapState* m, s8 x, s8 y);
void mapMoveCostGridBuildForUnit(MapState* m, MapUnit* u);
extern u8 lbl_80379718[];

void adjacentScanTradePartners(MapUnit* u, s8 n)
{
    FObjB f;
    f.vt = lbl_80379718;
    f.u = u;
    f.x10 = n;
    pairListInit(lbl_803E7320);
    neighbourUnitsOpenVisit(&f, u->x, u->y);
    if (u->x10c & 2) ((RangeFunctor*)&f)->visitUnit(u->xf8);
}

void tradeTargetDispatch(RangeFunctor* self, MapUnit* t)
{
    if (t->xf4 == self->u->xf4) {
        if (unitInventoryIsEmpty(self->u) == 0 || unitInventoryIsEmpty(t) == 0)
            recordListAppendInit(lbl_803E7320, t->x, t->y, t->xfc, 0);
    }
    if (t->x10c & 2) self->visitUnit(t->xf8);
}
}
