#include "game/names.h"
/* Map wall flags and terrain heights, 801135C0..80114A44. */
#include "game/rH_80112B48/map.h"
#pragma auto_inline off

extern "C" {

extern void wordFill8(void*, int, int);
extern void copyDoubleWords(void*, void*, int);
extern int armyRelationById(int, int);
extern void* heapAllocFileCacheMode(int, char*, int);
extern void gameHeapFree(void*);
extern char lbl_80368760[];
extern char lbl_803CB770[];
extern Map lbl_803EC898;
#if TARGET_PC
extern FE10_PROTO struct Trap * mapObjFindAt(void*, int, int, int);
#else
extern int mapObjFindAt(void*, int, int, int);
#endif
extern void mapGridFlagOrWithNeighbours(Map*, s8, s8, u32);
#if TARGET_PC
extern FE10_PROTO void mapRangeFillFrom(Map*, int, int, ptr32<const void>, ptr32<const void>);
#else
extern void mapRangeFillFrom(Map*, int, int, void*, void*);
#endif
#if TARGET_PC
extern FE10_PROTO u8* mapPathDownhillWalk(Map*, u8*, int, int, int);
#else
extern void mapPathDownhillWalk(Map*, u8*, int, int, int);
#endif
#if TARGET_PC
extern FE10_PROTO u8* mapPathDownhillWalkBounded(Map*, u8*, int, int);
#else
extern void mapPathDownhillWalkBounded(Map*, u8*, int, int);
#endif

void mapGridEdgeFlagsSet(Map* m) {
    int i;
    for (i = 0; i < m->w; i++) {
        m->flags[(s8)i] = (m->flags[(s8)i] & ~0x808) | 0x80;
        m->flags[(s8)i + ((s8)(m->h - 1) << 6)] = (m->flags[(s8)i + ((s8)(m->h - 1) << 6)] & ~0x404) | 0x40;
    }
    for (i = 0; i < m->h; i++) {
        m->flags[(s8)i << 6] = (m->flags[(s8)i << 6] & ~0x101) | 0x10;
        m->flags[(s8)(m->w - 1) + ((s8)i << 6)] = (m->flags[(s8)(m->w - 1) + ((s8)i << 6)] & ~0x202) | 0x20;
    }
}

static inline u16* FlagAt(Map* m, s8 x, s8 y) {
    return &m->flags[x + (y << 6)];
}

static inline void FlagOr(Map* m, s8 x, s8 y, u32 f) {
    *FlagAt(m, x, y) |= f;
}

static inline void FlagClr(Map* m, s8 x, s8 y, u32 f) {
    *FlagAt(m, x, y) &= ~f;
}

f32 mapGridCornerHeightScaled(Map* m, s8 x, s8 y, int k) {
    return m->scale * (f32)m->hgt[k + (x + (y << 6)) * 4];
}

f32 mapGridCellHeightChecked(Map* m, s8 x, s8 y) {
    int i;
    if (x < 0 || x >= m->w || y < 0 || y >= m->h) {
        return -100.0f;
    }
    i = (x + (y << 6)) * 4;
    return m->scale * (f32)((m->hgt[i] + m->hgt[i + 1] + m->hgt[i + 2] + m->hgt[i + 3]) >> 2);
}

f32 mapGridCornerHeightChecked(Map* m, s8 x, s8 y, int k) {
    if (x < 0 || x >= m->w || y < 0 || y >= m->h) {
        return -100.0f;
    }
    return m->scale * (f32)m->hgt2[k + (x + (y << 6)) * 4];
}

f32 mapGridCellHeightAverage(Map* m, s8 x, s8 y) {
    int i;
    if (x < 0 || x >= m->w || y < 0 || y >= m->h) {
        return -100.0f;
    }
    i = (x + (y << 6)) * 4;
    return m->scale * (f32)((m->hgt2[i] + m->hgt2[i + 1] + m->hgt2[i + 2] + m->hgt2[i + 3]) >> 2);
}

int mapFlagGridTest(Map* m, s8 x, s8 y) {
    return m->bits[(x + (y << 6)) >> 3] & (1 << (x & 7));
}

void mapFlagGridSet(Map* m, s8 x, s8 y) {
    m->bits[(x + (y << 6)) >> 3] |= (1 << (x & 7));
}

void mapFlagGridClear(Map* m, s8 x, s8 y) {
    m->bits[(x + (y << 6)) >> 3] &= ~(1 << (x & 7));
}

void mapPlaneSelect(Map* m, int k) {
    switch (k) {
    case 6:
        m->cur = m->cost;
        break;
    case 7:
        m->cur = m->cost2;
        break;
    case 12:
        break;
    }
}

void scoreTablePtrSet(Map* m, u16* p) {
    m->cur = p;
}

int mapPlaneByteSize(Map* m, u32 k) {
    int r = 0;
    switch (k) {
    case 0:
        r = 0x1000;
        break;
    case 1:
        r = 0x1000;
        break;
    case 2:
        r = 0x1000;
        break;
    case 3:
        r = 0x1000;
        break;
    case 5:
        r = 0x2000;
        break;
    case 6:
        r = 0x2000;
        break;
    case 7:
        r = 0x2000;
        break;
    case 8:
        r = 0x2000;
        break;
    case 9:
        r = 0x2000;
        break;
    case 4:
        break;
    }
    return r;
}

void mapPlaneCopyOut(Map* m, u32 k, void* d) {
    int n = mapPlaneByteSize(m, k);
    switch (k) {
    case 0:
        copyDoubleWords(d, m->ter[0], n);
        break;
    case 1:
        copyDoubleWords(d, m->ter[1], n);
        break;
    case 2:
        copyDoubleWords(d, m->ter[2], n);
        break;
    case 3:
        copyDoubleWords(d, m->ter[3], n);
        break;
    case 5:
        copyDoubleWords(d, m->flags, n);
        break;
    case 6:
        copyDoubleWords(d, m->cost, n);
        break;
    case 7:
        copyDoubleWords(d, m->cost2, n);
        break;
    case 8:
        copyDoubleWords(d, m->g3, n);
        break;
    case 9:
        copyDoubleWords(d, m->g4, n);
        break;
    }
}

void mapPlaneCopyIn(Map* m, u32 k, void* d) {
    int n = mapPlaneByteSize(m, k);
    switch (k) {
    case 0:
        copyDoubleWords(m->ter[0], d, n);
        break;
    case 1:
        copyDoubleWords(m->ter[1], d, n);
        break;
    case 2:
        copyDoubleWords(m->ter[2], d, n);
        break;
    case 3:
        copyDoubleWords(m->ter[3], d, n);
        break;
    case 5:
        copyDoubleWords(m->flags, d, n);
        break;
    case 6:
        copyDoubleWords(m->cost, d, n);
        break;
    case 7:
        copyDoubleWords(m->cost2, d, n);
        break;
    case 8:
        copyDoubleWords(m->g3, d, n);
        break;
    case 9:
        copyDoubleWords(m->g4, d, n);
        break;
    }
}

static inline void Fill8(void* p, u8 v, int n) {
    wordFill8(p, (v + (v << 8)) + ((v << 24) + (v << 16)), n);
}

static inline void Fill16(void* p, u16 v, int n) {
    wordFill8(p, v + (v << 16), n);
}

void mapPlaneFill(Map* m, u32 k, int v) {
    switch (k) {
    case 0:
        Fill8(m->ter[0], v, 0x1000);
        return;
    case 1:
        Fill8(m->ter[1], v, 0x1000);
        return;
    case 2:
        Fill8(m->ter[2], v, 0x1000);
        return;
    case 4:
        Fill8(m->ter[4], v, 0x1000);
        return;
    case 3:
        Fill8(m->ter[3], v, 0x1000);
        return;
    case 6:
        Fill16(m->border2, v, 0x2080);
        return;
    case 7:
        Fill16(m->border3, v, 0x2080);
        return;
    case 12:
        if (m->cur == m->cost) {
            mapPlaneFill(m, 6, v);
            return;
        }
        if (m->cur == m->cost2) {
            mapPlaneFill(m, 7, v);
            return;
        }
        Fill16(m->cur, v, 0x2000);
        return;
    case 8:
        Fill16(m->g3, v, 0x2000);
        return;
    case 9:
        Fill16(m->g4, v, 0x2000);
        return;
    case 10:
        Fill16(m->g7, v, 0x2000);
        return;
    case 5:
    case 11:
        return;
    }
}

void mapMoveCostSetEntry(Map* m, int i, s8 v) {
    m->costTbl[i] = v;
    if (v < 0) {
        m->costTbl[i] = 0x7fff;
    }
}

static inline u8 IsAlly(int a, int b) {
    return (u8)armyRelationById(a, b) == 1;
}

void mapMoveCostArmyFlagsSet(Map* m, u8* u) {
    if (u == 0) {
        m->team[0] = 0;
        m->team[1] = 0;
        m->team[2] = 0;
        m->team[3] = 0;
    } else {
        u8 a = u[8];
        m->team[0] = IsAlly(a, 0);
        m->team[1] = IsAlly(a, 1);
        m->team[2] = IsAlly(a, 2);
        m->team[3] = IsAlly(a, 3);
    }
}

#pragma push
#pragma use_lmw_stmw on
void mapRangeFillThroughObjects(Map* m, s8 sx, s8 sy, void* a, void* b) {
    void* p = heapAllocFileCacheMode(-mapPlaneByteSize(&lbl_803EC898, 5), lbl_80368760, 0);
    int y;
    int x;
    mapPlaneCopyOut(&lbl_803EC898, 5, p);
    for (y = m->y0; y < m->y1; y++) {
        for (x = m->x0; x < m->x1; x++) {
            if (mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 4)) {
                mapGridFlagOrWithNeighbours(m, (s8)x, (s8)y, 0xf00);
            }
        }
    }
    mapRangeFillFrom(m, sx, sy, a, b);
    mapPlaneCopyIn(&lbl_803EC898, 5, p);
    gameHeapFree(p);
}
#pragma pop

void
#if TARGET_PC
*
#endif
mapPathDownhillWalkFrom(Map* m, s8 x, s8 y) {
    m->padC = 1;
#if TARGET_PC
    return mapPathDownhillWalk(m, m->buf, x, y, 0x100);
#else
    mapPathDownhillWalk(m, m->buf, x, y, 0x100);
#endif
}

void
#if TARGET_PC
*
#endif
mapPathDownhillWalkBoundedFrom(Map* m, s8 x, s8 y) {
#if TARGET_PC
    return mapPathDownhillWalkBounded(m, m->buf, x, y);
#else
    mapPathDownhillWalkBounded(m, m->buf, x, y);
#endif
}

u8* moveTrailOf(Map* m) {
    return m->buf;
}

u8* moveTrailReset(Map* m) {
    u8* b = m->buf;
    *b = 0x40;
    return b;
}

}
