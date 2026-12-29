#include "game/names.h"
#include "game/rC2_8005259C/base.h"
#if TARGET_PC
struct MU { u8 pad[0xc4]; s16 hc4; u8 p[0x108 - 0xc6]; fe10_wii_u64 flags; };
#else
struct MU { u8 pad[0xc4]; s16 hc4; u8 p[0x108 - 0xc6]; u64 flags; };
#endif
struct Tile { s8 x; u8 y; };
struct Map { u8 pad[0xd]; u8 id[1]; };
extern "C" {
extern Map lbl_803EC898;
extern int lbl_803E7320[];
void mapUnitsAndFogRefresh(Map*);
#if TARGET_PC
FE10_PROTO void procMapSightChangedSpawn(p32arg);
#else
void procMapSightChangedSpawn(int);
#endif
Tile* recordListAt(void*, int);
MU* unitFindGroupLeader(MU*);
void unitSetTilePosition(MU*, int, int);
void unitMapPositionRefresh(MU*);
}

extern "C" int unitDeployToggle(void* a, MU* u) {
    Tile* t;
    int r = 0;
    if (!(u->flags & 0x10000dcULL)) {
        if (u->flags & 0x10000ULL) {
            return 0;
        }
        u->flags |= 0x10000dcULL;
        mapUnitsAndFogRefresh(&lbl_803EC898);
        procMapSightChangedSpawn(0);
        r = 1;
    } else {
        int i;
        if (u->flags & 0x200000ULL) {
            return 0;
        }
        for (i = 0; i < lbl_803E7320[0]; i++) {
            t = recordListAt(lbl_803E7320, i);
            if (lbl_803EC898.id[t->x + (s8)t->y * 0x40] == 0) {
                MU* o;
                u->flags &= ~0x10000dcULL;
                o = unitFindGroupLeader(u);
                unitSetTilePosition(u, t->x, (s8)t->y);
                if (o) {
                    u->hc4 = 64.0f * (0.015625f * o->hc4);
                }
                unitMapPositionRefresh(u);
                mapUnitsAndFogRefresh(&lbl_803EC898);
                procMapSightChangedSpawn(0);
                r = 1;
                break;
            }
        }
    }
    return r;
}
