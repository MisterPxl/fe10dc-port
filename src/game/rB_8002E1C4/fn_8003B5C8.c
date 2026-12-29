#include "game/names.h"
/* NEAR MISS: 11 words, registers for x/path swapped (x wants r30, path r28). */
#include "game/rB_8002E1C4/types.h"

/* Map-range highlight functor callbacks: visit(self, target) marks the
 * target's tile in the highlight layer lbl_803E7320 when it qualifies. */

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct MapUnit {
    u8 pad[0xf4];
    FE10_P32(void) xf4;  /* 0x0f4 faction / army */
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
#else
typedef struct MapUnit {
    u8 pad[0xf4];
    void* xf4;  /* 0x0f4 faction / army */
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
#endif

typedef struct Functor {
    void* vt;
    MapUnit* u;
} Functor;

extern u8 lbl_803E7320[];
void pairListInit(void* map);
#if TARGET_PC
FE10_PROTO void recordListAppendInit(void* layer, s8 x, s8 y, u8 v, void *);
#else
void recordListAppendInit(void* layer, s8 x, s8 y, u8 v, int mode);
#endif
MapUnit* unitFindAtTile(s8 x, s8 y);
int armyRelation(void* a, void* b);
s16 unitEffectiveMaxHp(MapUnit* u);
int unitStatusAnyActive(void* p);

static inline int dirX(u8 c)
{
    switch (c) {
    case 1: return -1;
    case 2: return 1;
    }
    return 0;
}

static inline int dirY(u8 c)
{
    switch (c) {
    case 4: return 1;
    case 8: return -1;
    }
    return 0;
}

/* mark every unit along a move path (direction bytes, 0x40 = end) */
void unitLineTargetsCollect(s8 x0, s8 y0, u8* p0)
{
    s8 x;
    s8 y;
    MapUnit* u;
    u8* path;

    x = x0; y = y0; path = p0;
    pairListInit(lbl_803E7320);
    for (;;) {
        u = unitFindAtTile(x, y);
        if (u != 0) recordListAppendInit(lbl_803E7320, u->x, u->y, u->xfc, 0);
        if (*path == 0x40) break;
        x += dirX(*path);
        y += dirY(*path);
        path++;
    }
}
