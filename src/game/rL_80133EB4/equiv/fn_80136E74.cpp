#include "game/names.h"
/* sceneryOverlayBuild: functionally equal (regs level per tools/check_regs.py; registers differ from the original). From wip/near4.cpp. */
/* ===== sceneryOverlayBuild (0x8B0): masked diff is 0, 100 lines of register ranks. The parameter must rank near the bottom (r22, wanted) but always takes r31 here, and hoisted 0, 6 and the map pointer must then move up. Wrappers, inlines and named copies do not move it. ===== */
/* Builds the display list of the terrain outline from the tile heights. */
#include "game/rL_80133EB4/types.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
#pragma use_lmw_stmw off

struct TileDef { u8 pad0[7]; u8 x7; u8 pad8[0x14 - 8]; s8 x14[23]; };
#if TARGET_PC
struct Tile { u8 pad0[8]; FE10_BP32(TileDef) def; };   /* TerrainData record: big-endian file data */
#else
struct Tile { u8 pad0[8]; TileDef* def; };
#endif
struct Map {
    u8 pad0[8];
    s8 x0, y0, x1, y1;
    u8 padc[0x100 - 0xC];
};
#if TARGET_PC
struct Obj {
    u8 pad0[0xBC];
    FE10_P32(void) dl;
    u32 dlSize;
};
#else
struct Obj {
    u8 pad0[0xBC];
    void* dl;
    u32 dlSize;
};
#endif
extern "C" {
extern Map lbl_803EC898;
extern char lbl_803694D4[];
extern void* heapAllocFileCacheMode(int, char*, int);
extern void* heapAllocActive(u32, char*, int);
extern void gameHeapFree(void*);
extern Tile* mapCellTerrainRecord(Map*, int, int);
extern f32 mapGridCornerHeightChecked(Map*, int, int, int);
extern void DCInvalidateRange(void*, u32);
extern void DCFlushRange(void*, u32);
extern void fn_803079FC(void*, u32);
extern u32 fn_80307AAC(void);
extern void fn_80304314(int, int, int);
extern void* memcpy(void*, const void*, u32);

static inline void V(int x, int y, f32 h) {
#if TARGET_PC
    auto* fifo = &fe10_wgpipe.f32;
#else
    volatile f32* fifo = (volatile f32*)0xCC008000;
#endif
    *fifo = (f32)x;
    *fifo = (f32)y;
    *fifo = h;
}
static inline s16 Lv(TileDef* d, int j) {
    s8 v = d->x14[j];
    return v < 0 ? 0x7FFF : v;
}

void sceneryOverlayBuild(Obj* o) {
    /*P*/
    int k2;
    int xx;
    int yy;
    u8* b;
    u8* q;
    int x;
    u8* p;
    int ky;
    u8* d;
    int y;
    Map* m2;
    Map* map;
/*E*/
    b = (u8*)heapAllocFileCacheMode(-0x4000, lbl_803694D4 + 0x103, 0);
    map = &lbl_803EC898;
    f32 lim = 0.01f;
    y = map->y0;
    ky = y * 0x80;
    for (; y < map->y1; y++) {
        x = map->x0;
        p = x + (b + ky);
        for (; x < map->x1; x++) {
            *p = 0;
            TileDef* t = mapCellTerrainRecord(&lbl_803EC898, (s8)x, (s8)y)->def;
            if ((t->x7 & 1) == 0) {
                for (int j = 0; j < 23; j++) {
                    if (Lv(t, j) != 0x7FFF) goto F;
                }
                goto N;
                F:
                    {
                        *p = 6;
                        if (x == map->x0) {
                            *p |= 1;
                        } else if (p[-1] == 0) {
                            *p |= 1;
                        } else {
                            f32 a = mapGridCornerHeightChecked(map, (s8)(x - 1), (s8)y, 1);
                            f32 dx = mapGridCornerHeightChecked(map, (s8)x, (s8)y, 0) - a;
                            a = mapGridCornerHeightChecked(map, (s8)(x - 1), (s8)y, 3);
                            f32 dy = mapGridCornerHeightChecked(map, (s8)x, (s8)y, 2) - a;
                            if (dx * dx + dy * dy >= lim) *p |= 1;
                        }
                        if (y == map->y0) {
                            *p |= 8;
                        } else if (p[-0x80] == 0) {
                            *p |= 8;
                        } else {
                            f32 a = mapGridCornerHeightChecked(map, (s8)x, (s8)(y - 1), 2);
                            f32 dx = mapGridCornerHeightChecked(map, (s8)x, (s8)y, 0) - a;
                            a = mapGridCornerHeightChecked(map, (s8)x, (s8)(y - 1), 3);
                            f32 dy = mapGridCornerHeightChecked(map, (s8)x, (s8)y, 1) - a;
                            if (dx * dx + dy * dy >= lim) *p |= 8;
                        }
                    }
                N: ;
            }
            p++;
        }
        ky += 0x80;
    }
    d = (u8*)heapAllocFileCacheMode(-0x40000, lbl_803694D4 + 0x103, 0);
    DCInvalidateRange(d, 0x40000);
    fn_803079FC(d, 0x40000);
    {
    yy = map->y0;
    m2 = &lbl_803EC898;
    k2 = yy * 0x80;
    for (; yy < m2->y1; yy++) {
        xx = m2->x0;
        q = xx + (b + k2);
        for (; xx < m2->x1; xx++) {
            if (*q) switch (*q) {
            case 6:
                fn_80304314(0xB0, 0, 3);
                V(xx + 1, yy, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 1));
                V(xx + 1, yy + 1, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 3));
                V(xx, yy + 1, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 2));
                break;
            case 7:
                fn_80304314(0xB0, 0, 4);
                V(xx + 1, yy, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 1));
                V(xx + 1, yy + 1, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 3));
                V(xx, yy + 1, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 2));
                V(xx, yy, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 0));
                break;
            case 14:
                fn_80304314(0xB0, 0, 4);
                V(xx, yy, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 0));
                V(xx + 1, yy, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 1));
                V(xx + 1, yy + 1, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 3));
                V(xx, yy + 1, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 2));
                break;
            case 15:
                fn_80304314(0xB0, 0, 5);
                V(xx, yy, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 0));
                V(xx + 1, yy, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 1));
                V(xx + 1, yy + 1, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 3));
                V(xx, yy + 1, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 2));
                V(xx, yy, mapGridCornerHeightChecked(&lbl_803EC898, (s8)xx, (s8)yy, 0));
                break;
            }
            q++;
        }
        k2 += 0x80;
    }
    }
    u32 n = fn_80307AAC();
    if (o->dl) {
        gameHeapFree(o->dl);
        o->dl = 0;
    }
    o->dl = heapAllocActive(n, lbl_803694D4 + 0x103, 0);
    o->dlSize = n;
    DCFlushRange(o->dl, n);
    memcpy(o->dl, d, n);
    DCFlushRange(o->dl, n);
    gameHeapFree(d);
    gameHeapFree(b);
}
}

