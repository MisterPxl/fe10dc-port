#include "game/names.h"
/* mapGridRangeBorderFlagsSet: exact (round m10). Marks the border of the playable area in the wall-flag grid.
 * Lever: in the second loop the column is a named function-level `int x` used for both statements
 * (`x = m->x0;` ... `x = (s8)(m->x1 - 1);`): the named local takes r5 and is sign-extended in place, the
 * (s8)j temporary takes r0. Kept apart from fn_801135C0.cpp, which holds the following functions. */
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
extern int mapObjFindAt(void*, int, int, int);
extern void mapGridFlagOrWithNeighbours(Map*, s8, s8, u32);
extern void mapRangeFillFrom(Map*, int, int, void*, void*);
extern void mapPathDownhillWalk(Map*, u8*, int, int, int);
extern void mapPathDownhillWalkBounded(Map*, u8*, int, int);
void mapGridEdgeFlagsSet(Map* m);


static inline u16* FlagAt(Map* m, s8 x, s8 y) {
    return &m->flags[x + (y << 6)];
}

static inline void FlagOr(Map* m, s8 x, s8 y, u32 f) {
    *FlagAt(m, x, y) |= f;
}

static inline void FlagClr(Map* m, s8 x, s8 y, u32 f) {
    *FlagAt(m, x, y) &= ~f;
}
f32 mapGridCornerHeightScaled(Map* m, s8 x, s8 y, int k);

f32 mapGridCellHeightChecked(Map* m, s8 x, s8 y);

f32 mapGridCornerHeightChecked(Map* m, s8 x, s8 y, int k);

f32 mapGridCellHeightAverage(Map* m, s8 x, s8 y);

int mapFlagGridTest(Map* m, s8 x, s8 y);

void mapFlagGridSet(Map* m, s8 x, s8 y);

void mapFlagGridClear(Map* m, s8 x, s8 y);

void mapPlaneSelect(Map* m, int k);

void scoreTablePtrSet(Map* m, u16* p);

int mapPlaneByteSize(Map* m, u32 k);

void mapPlaneCopyOut(Map* m, u32 k, void* d);

void mapPlaneCopyIn(Map* m, u32 k, void* d);


static inline void Fill8(void* p, u8 v, int n) {
    wordFill8(p, (v + (v << 8)) + ((v << 24) + (v << 16)), n);
}

static inline void Fill16(void* p, u16 v, int n) {
    wordFill8(p, v + (v << 16), n);
}
void mapPlaneFill(Map* m, u32 k, int v);

void mapMoveCostSetEntry(Map* m, int i, s8 v);


static inline u8 IsAlly(int a, int b) {
    return (u8)armyRelationById(a, b) == 1;
}
void mapMoveCostArmyFlagsSet(Map* m, u8* u);


#pragma push
#pragma use_lmw_stmw on

void mapRangeFillThroughObjects(Map* m, s8 sx, s8 sy, void* a, void* b);

#pragma pop

void mapPathDownhillWalkFrom(Map* m, s8 x, s8 y);

void mapPathDownhillWalkBoundedFrom(Map* m, s8 x, s8 y);

u8* moveTrailOf(Map* m);

u8* moveTrailReset(Map* m);


}

/* ---- from build/tmp/r19hpbs/frag_h35c0.cpp ---- */
extern "C" {
void mapGridRangeBorderFlagsSet(Map* m) {
    int x;
    int t;
    int i;
    int j;
    for (i = m->x0; i < m->x1; i++) {
        m->flags[(s8)i + (m->y0 << 6)] = (m->flags[(s8)i + (m->y0 << 6)] & ~0x808) | 0x80;
        m->flags[(s8)i + ((s8)(m->y1 - 1) << 6)] = (m->flags[(s8)i + ((s8)(m->y1 - 1) << 6)] & ~0x404) | 0x40;
    }
    for (j = m->y0; j < m->y1; j++) {
        x = m->x0;
        t = (s8)j << 6;
        m->flags[x + t] = (m->flags[x + t] & ~0x101) | 0x10;
        x = (s8)(m->x1 - 1);
        m->flags[x + t] = (m->flags[x + t] & ~0x202) | 0x20;
    }
}
}
