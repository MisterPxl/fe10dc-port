#include "game/names.h"
/* AI: move the unit along its route toward a named destination (names guessed). */
#include "game/rQ_80163178/common.h"
struct P34 { u8 pad[0x34]; u8 b34; };
extern "C" {
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA500;
FE10_PROTO extern void *lbl_804CA520;
#else
extern u32 lbl_804CA500;
extern u32 lbl_804CA520;
#endif
extern u8 lbl_803CAB38[];
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
#if TARGET_PC
FE10_PROTO void mapUnitWarpStart(Unit*, int, p32arg, p32arg, void*);
#else
void mapUnitWarpStart(Unit*, int, int, int, void*);
#endif
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
void mapPathDownhillWalkFrom(Map*, int, int);
u8 mapPathFindBest(Map*, s8*, s8*, int, u8*);
void mapCursorSetTilePos(void*, f32, f32);
void actionStateSet(AiAct*, int);
void muWalkSpawnForTrail(Unit*, void*);
void muWalkSpawnForPath(Unit*, u8*, int, void*);

static inline void Step(AiAct* a, s8& x, s8& y, int k) {
    mapCursorSetTilePos(lbl_803CAB38, x, y);
    actionStateSet(a, k);
    a->y = y;
    a->x = x;
}

void aiMoveUnitAlongRoute(P34* p) {
    AiAct* a = &lbl_803CA870;
    Unit* u = a->unit;
    int k = skillTableHasName(u->skills, lbl_804CA500);
    s8 x = u->x;
    s8 y = u->y;
    if (u->m3D0[0] == 0x40) {
        if (skillTableHasName(u->skills, lbl_804CA520)) {
            if (p->b34 && (a->x0 != a->x || a->y0 != a->y)) {
                mapUnitWarpStart(u, 0x10, a->x, a->y, p);
            }
            return;
        }
        aiBuildMoveRangeOwnArmy(u, 6, -1);
        mapPathDownhillWalkFrom(&lbl_803EC898, a->x, (s8)*(u8*)&a->y);
        switch (mapPathFindBest(&lbl_803EC898, &x, &y, k, 0)) {
        case 1:
            Step(a, x, y, 0x25);
            break;
        case 2:
            Step(a, x, y, 0x2E);
            break;
        }
        if (p->b34 && (a->x0 != a->x || a->y0 != a->y)) {
            muWalkSpawnForTrail(u, p);
        }
    } else {
        switch (mapPathFindBest(&lbl_803EC898, &x, &y, k, u->m3D0)) {
        case 1:
            Step(a, x, y, 0x25);
            break;
        case 2:
            Step(a, x, y, 0x2E);
            break;
        }
        if (p->b34 && (a->x0 != a->x || a->y0 != a->y)) {
            muWalkSpawnForPath(u, u->m3D0, 0x40, p);
        }
    }
}
}
