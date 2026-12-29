#include "game/names.h"
#include "game/rC2_8005259C/base.h"
struct MU { u8 pad[0x102]; s8 x; s8 y; u8 p104[0x28]; u8 a12c[1]; };
struct GD { u8 pad[0x92c]; u8 b92c; };
extern "C" {
extern MU* lbl_803CA870[];
extern GD lbl_803CAB38;
extern u8 lbl_803EC898[];
extern void* lbl_804CA500;
extern void* lbl_804CA520;
u8* moveTrailOf(void*);
#if TARGET_PC
FE10_PROTO void cursorPathToDirectionsThunk(ptr32<const void>);
#else
void cursorPathToDirectionsThunk(u8* grid);
#endif
int skillTableHasName(void*, void*);
#if TARGET_PC
FE10_PROTO u8 mapPathFindBest(void*, s8*, s8*, int, p32arg);
#else
u8 mapPathFindBest(void*, s8*, s8*, int, int);
#endif
void mapCursorSetTilePos(GD*, f32, f32);
void actionStateSet(void*, int);
#if TARGET_PC
FE10_PROTO void mapUnitWarpStart(MU*, int, p32arg, p32arg, void*);
#else
void mapUnitWarpStart(MU*, int, int, int, void*);
#endif
void muWalkSpawnForTrail(MU*, void*);
}

extern "C" void unitMoveAlongPathStart(void* p) {
    MU* u;
    s8 x, y;
    lbl_803CAB38.b92c = 0;
#if TARGET_PC
    u = (MU*)fe10_p32(*(u32*)lbl_803CA870); /* 32-bit slot */
#else
    u = lbl_803CA870[0];
#endif
    u8* grid = moveTrailOf(lbl_803EC898);
    cursorPathToDirectionsThunk(grid);
    {
    int r = skillTableHasName(u->a12c, lbl_804CA500);
    x = u->x;
    y = u->y;
    switch (mapPathFindBest(lbl_803EC898, &x, &y, r, 0)) {
    case 1:
        mapCursorSetTilePos(&lbl_803CAB38, x, y);
        actionStateSet(lbl_803CA870, 0x25);
        break;
    case 2:
        mapCursorSetTilePos(&lbl_803CAB38, x, y);
        actionStateSet(lbl_803CA870, 0x2e);
        break;
    }
    }
    if (skillTableHasName(u->a12c, lbl_804CA520)) {
        mapUnitWarpStart(u, 0, x, y, p);
    } else {
        muWalkSpawnForTrail(u, p);
    }
}
