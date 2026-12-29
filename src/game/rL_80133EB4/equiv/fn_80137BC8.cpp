#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. sceneryLoadTerrainGrid: (a) local `...rodata.0` is lbl_80369450 (0x78 bytes
   equal). See docs/SCHED_REVIEW.md. */
/* sceneryLoadTerrainGrid (0x438): functionally equal at `sched` level (tools/check_regs.py, round 20). Copy of
 * wip/r18_fn_80137BC8.cpp; the round 18 header below predates the `sched` class. Moved instructions (dd.py):
 *   - `li r22,0` one slot earlier in the original (before the `addi` of the map base);
 *   - tile copy: the address temporaries (`add`, `addis`, `addi +3`, `slwi`) and the `lha`/`sth` pair of the second
 *     corner height are interleaved differently. Each `sth` goes to a different array of lbl_803EC898 and each
 *     `lha` reads the node, so loads and stores don't overlap.
 * Caveat: the .rodata in front (six Vecs of sceneryUpdateVisibility) is only there to place the string base.
 */
/* sceneryLoadTerrainGrid (round 18): other. From wip/near3.cpp with the eight corner-height stores written back in and the real .rodata values in front (the six Vecs of sceneryUpdateVisibility). Same size; 20 masked lines differ: scheduling of the address temporaries in the tile copy (volatile register dependent) and one li/addi swap. */
/* ===== sceneryLoadTerrainGrid: 23 words: volatile registers in the tile copy ===== */
#include "game/rL_80133EB4/types.h"
struct MM { u8 pad[0x4C]; u8 x4c, x4d; u8 pad4e[0x8A - 0x4E]; char name[1]; };
#if TARGET_PC
struct N { s16 v[4]; FE10_P32(void) x8; };
#else
struct N { s16 v[4]; void* x8; };
#endif
struct Map { u8 p[0x20000]; };
extern "C" {
extern const char lbl_803694D4[];
extern u8 lbl_803EC898[];
extern void fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(char*);
#else
extern int residentSymbolFind(char*);
#endif
extern void* residentDataFindByName(char*);
extern u8 databaseTerrainIdFind(void*);
extern f32 mapGridCornerHeightChecked(void*, int, int, int);
extern void mapFlagGridSet(void*, int, int);
extern void mapFlagGridClear(void*, int, int);
extern void fn_8031356C(Vec*, Vec*, Vec*);
extern void fn_803134C4(Vec*, Vec*);
extern f32 fn_8031354C(Vec*, Vec*);
/* The six Vecs used by sceneryUpdateVisibility come first in this file's .rodata (real values). */
static const Vec sF0 = {10000.0f, 10000.0f, 10000.0f};
static const Vec sF1 = {-10000.0f, -10000.0f, -10000.0f};
static const Vec sF2 = {-0.25f, -0.25f, 0.0f};
static const Vec sF3 = {0.25f, 0.25f, 0.0f};
static const Vec sF4 = {-1.0f, -1.0f, 0.0f};
static const Vec sF5 = {1.0f, 1.0f, 0.0f};
static const Vec sA = {1.0f, 0.0f, 0.0f};
static const Vec sB = {0.0f, 1.0f, 0.0f};
static const Vec sC = {-1.0f, 0.0f, 0.0f};
static const Vec sD = {0.0f, -1.0f, 0.0f};
struct Mp { u8 p[0x15422]; s16 h[0x4005]; s16 l[1]; };
static inline void Put(Mp* g, int idx, s16 a, s16 b) {
    u8* p = (u8*)g + idx * 2;
    *(s16*)(p + 0x15422) = a;
    *(s16*)(p + 0x1D42C) = b;
}
void sceneryLoadTerrainGrid(MM* mm) {
    char path[0x40];
/*P*/
    Mp* g;
    int ofs;
    int y2;
    u8* row;
    int x2;
    N* base;
    N* extra;
    u16* a;
    u16* bb;
    int x;
    int y;
    N* n1;
    N* n2;
    const char* s;
    u16* b;
/*E*/
    base = 0;
    a = 0;
    fn_80290DDC(path, lbl_803694D4 + 0x104, mm->name);
    if (residentSymbolFind(path)) base = (N*)residentDataFindByName(path);
    fn_80290DDC(path, lbl_803694D4 + 0x113, mm->name);
    if (residentSymbolFind(path)) a = (u16*)residentDataFindByName(path);
    s = lbl_803694D4;
    fn_80290DDC(path, s + 0x121, mm->name);
    if (residentSymbolFind(path)) {
        extra = (N*)residentDataFindByName(path);
        fn_80290DDC(path, s + 0x12E, mm->name);
        b = (u16*)residentDataFindByName(path);
    } else {
        extra = base;
        b = a;
    }
    if (base) {
        bb = b;
        y = 0;
        g = (Mp*)lbl_803EC898;
        for (; y < mm->x4d; y++) {
            ofs = (s8)y * 0x40;
            row = (u8*)g + ofs;
            for (x = 0; x < mm->x4c; x++) {
                n1 = &base[*a++];
                n2 = &extra[*bb++];
                u8 m = databaseTerrainIdFind(n1->x8);
                int xx = (s8)x;
                int i;
                u8* rr;
                rr = row + xx;
                i = xx + ofs;
                rr[0x100D] = m;
#define H(e) (*(s16*)((u8*)g + (e) * 2 + 0x15422))
#define L(e) (*(s16*)((u8*)g + (e) * 2 + 0x1D42C))
                H(i * 4 + 0) = n1->v[0];
                L(i * 4 + 0) = n2->v[0];
                H(i * 4 + 1) = n1->v[1];
                L(i * 4 + 1) = n2->v[1];
                H(i * 4 + 2) = n1->v[2];
                L(i * 4 + 2) = n2->v[2];
                H(i * 4 + 3) = n1->v[3];
                L(i * 4 + 3) = n2->v[3];
            }
        }
        for (y2 = 0; y2 < mm->x4d; y2++) {
            for (x2 = 0; x2 < mm->x4c; x2++) {
                f32 h[4];
                h[0] = mapGridCornerHeightChecked(lbl_803EC898, (s8)x2, (s8)y2, 0);
                h[1] = mapGridCornerHeightChecked(lbl_803EC898, (s8)x2, (s8)y2, 1);
                h[2] = mapGridCornerHeightChecked(lbl_803EC898, (s8)x2, (s8)y2, 2);
                h[3] = mapGridCornerHeightChecked(lbl_803EC898, (s8)x2, (s8)y2, 3);
                if (h[0] == h[1] && h[1] == h[2] && h[2] == (f32)(f64)h[3]) {
                    mapFlagGridSet(lbl_803EC898, (s8)x2, (s8)y2);
                } else {
                    Vec p0 = *(Vec*)&sA; p0.z = h[1] - h[0];
                    Vec p1 = *(Vec*)&sB; p1.z = h[2] - h[0];
                    Vec n0;
                    Vec q0 = *(Vec*)&sC; q0.z = h[2] - h[3];
                    Vec q1 = *(Vec*)&sD; q1.z = h[1] - h[3];
                    Vec nn;
                    fn_8031356C(&p0, &p1, &n0);
                    fn_8031356C(&q0, &q1, &nn);
                    fn_803134C4(&n0, &n0);
                    fn_803134C4(&nn, &nn);
                    f32 d = fn_8031354C(&n0, &nn);
                    if (d < 1.001f && d > 0.999f) {
                        mapFlagGridSet(lbl_803EC898, (s8)x2, (s8)y2);
                    } else {
                        mapFlagGridClear(lbl_803EC898, (s8)x2, (s8)y2);
                    }
                }
            }
        }
    }
}
}

