#include "game/names.h"
/* sceneryLoadTerrainGrid (0x438): exact (round m6). From equiv/fn_80137BC8.cpp (round 18 draft).
   Levers:
   - no local for the map base: the tile-copy loop uses (Mp*)lbl_803EC898 directly (`#define g`), so the
     hoisted address is lis r4 / addi r30,r4 with `li r22,0` (y = 0) in between;
   - the four corner-height copies are a constant loop `for (k = 0; k < 4; k++) { H(i*4+k) = ...; L(i*4+k) = ...; }`
     that the compiler unrolls; that gives the original's address temporaries and interleaving.
   Caveat: the .rodata in front (six Vecs of sceneryUpdateVisibility) is only there to place the string base; the local
   `...rodata.0` is lbl_80369450 (0x78 bytes equal). */
#include "game/rL_80133EB4/types.h"
struct MM { u8 pad[0x4C]; u8 x4c, x4d; u8 pad4e[0x8A - 0x4E]; char name[1]; };
#if TARGET_PC
struct N { FE10_BES16 v[4]; FE10_BP32(void) x8; };   /* map terrain records: big-endian file data */
#else
struct N { s16 v[4]; void* x8; };
#endif
struct Map { u8 p[0x20000]; };
extern "C" {
extern const char lbl_803694D4[];
extern u8 lbl_803EC898[];
extern void fn_80290DDC(char*, const char*, ...);
extern int residentSymbolFind(char*);
extern void* residentDataFindByName(char*);
extern u8 databaseTerrainIdFind(void*);
extern f32 mapGridCornerHeightChecked(void*, int, int, int);
extern void mapFlagGridSet(void*, int, int);
extern void mapFlagGridClear(void*, int, int);
extern void fn_8031356C(Vec*, Vec*, Vec*);
extern void fn_803134C4(Vec*, Vec*);
extern f32 fn_8031354C(Vec*, Vec*);
/* The six Vecs used by sceneryUpdateVisibility come first in this file's .rodata (real values). */
/* lbl_80369450 / lbl_8036945C are named: sceneryQuadNodeReset and sceneryQuadTreeBuild read them. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
static const Vec sF0 = {10000.0f, 10000.0f, 10000.0f};
static const Vec sF1 = {-10000.0f, -10000.0f, -10000.0f};
#else
extern Vec lbl_80369450;
extern Vec lbl_8036945C;
__declspec(section ".rodata") Vec lbl_80369450 = {10000.0f, 10000.0f, 10000.0f};
__declspec(section ".rodata") Vec lbl_8036945C = {-10000.0f, -10000.0f, -10000.0f};
#endif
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
#define g ((Mp*)lbl_803EC898)
        for (; y < mm->x4d; y++) {
            ofs = (s8)y * 0x40;
            row = (u8*)g + ofs;
            for (x = 0; x < mm->x4c; x++) {
#if TARGET_PC   /* tile index maps: big-endian u16 */
                n1 = &base[fe10_ld16(a)]; a++;
                n2 = &extra[fe10_ld16(bb)]; bb++;
                u8 m = databaseTerrainIdFind((void*)n1->x8);
#else
                n1 = &base[*a++];
                n2 = &extra[*bb++];
                u8 m = databaseTerrainIdFind(n1->x8);
#endif
                int xx = (s8)x;
                int i;
                u8* rr;
                rr = row + xx;
                i = xx + ofs;
                rr[0x100D] = m;
#define H(e) (*(s16*)((u8*)g + (e) * 2 + 0x15422))
#define L(e) (*(s16*)((u8*)g + (e) * 2 + 0x1D42C))
                for (int k = 0; k < 4; k++) { H(i * 4 + k) = n1->v[k]; L(i * 4 + k) = n2->v[k]; }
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
/* the body's macros end here (the build's merged TU keeps no text after the function) */
#undef g
#undef H
#undef L
}
}

