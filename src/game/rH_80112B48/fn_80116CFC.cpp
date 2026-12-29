#include "game/names.h"
/* Map: terrain lookup with wrap-around, ranges and move strings, 80115CD8..80118280. */
#include "game/rH_80112B48/map.h"
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_804CB84C;
extern s8 lbl_804CB84D;
extern s8 lbl_804CB84E;
extern u32 lbl_804CB700;
extern int terrainTypeGroupBase(int);
extern void* terrainRecordById(int);
extern BOOL unitIsScriptMovable(Unit*);

static inline u8 MapTer(Map* m, s8 x, s8 y) {
    if (x < 0 || m->w <= x || y < 0 || m->h <= y) {
        return 0;
    }
    if (lbl_804CB84C) {
        x = (lbl_804CB84D + x + m->w) % m->w;
        y = (lbl_804CB84E + y + m->h) % m->h;
    }
    return m->ter[1][x + (y << 6)];
}

s16 mapTileMoveCostForUnit(Map* m, s8 x, s8 y) {
    s16 c = m->costTbl[MapTer(m, x, y)];
    u8 id = m->ter[0][x + (y << 6)];
    if (id) {
        Unit* v = UnitGet(id);
        if (m->team[v->team[8]]) {
            return 0x7fff;
        }
    }
    return c;
}

int mapRouteCopy(u8* s, u8* d) {
    int n;
    if (d == 0) {
        return 0;
    }
    if (s == 0) {
        *d = 0x40;
        return 0;
    }
    n = 0;
    while (*s != 0x40) {
        n++;
        *d++ = *s++;
    }
    *d = 0x40;
    return n;
}

int mapRouteLength(u8* s) {
    int n = 0;
    if (s) {
        while (*s != 0x40) {
            n++;
            s++;
        }
    }
    return n;
}

u8 mapCellTerrainId(Map* m, s8 x, s8 y) {
    return MapTer(m, x, y);
}

u8 mapCellTerrainGroup(Map* m, s8 x, s8 y) {
    return terrainTypeGroupBase(MapTer(m, x, y));
}

void* mapCellTerrainRecord(Map* m, s8 x, s8 y) {
    return terrainRecordById(MapTer(m, x, y));
}

void* mapUnitTerrainRecord(Map* m, Unit* u) {
    if (lbl_804CB700 & 0x80000) {
        return 0;
    }
    if (!unitIsScriptMovable(u)) {
        return 0;
    }
    s8 y = u->y; s8 x = u->x; return terrainRecordById(MapTer(m, x, y));
}

}
