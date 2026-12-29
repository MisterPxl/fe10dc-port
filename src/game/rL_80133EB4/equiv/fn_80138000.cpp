#include "game/names.h"
/* sceneryLoadRoofPanel: functionally equal (regs level per tools/check_regs.py; registers differ from the original). Tile height refresh over a rectangle. From wip/near3.cpp with the declarations of fn_8013B74C.cpp (bodies stripped). */
/* symcheck: (a) block 7: r0/r3 used the other way round as temporaries; the leftover in r3 only looks live because r3 counts as a return value and the function is void (clean with --ret=none). */
#include "game/rL_80133EB4/map3d.h"
#pragma use_lmw_stmw on
#if TARGET_PC
struct N { FE10_BES16 v[4]; FE10_BP32(void) x8; };   /* map terrain records: big-endian file data */
#else
struct N { s16 v[4]; void* x8; };
#endif
struct Mp { u8 p[0x20000]; };
#if TARGET_PC
struct Rain { u8 pad[0x44]; FE10_P32(u8) x44; FE10_P32(u8) x48; FE10_P32(u8) x4c; FE10_P32(f32) x50; FE10_P32(f32) x54; FE10_P32(f32) x58; FE10_P32(f32) x5c; };
#else
struct Rain { u8 pad[0x44]; u8* x44; u8* x48; u8* x4c; f32* x50; f32* x54; f32* x58; f32* x5c; };
#endif
extern "C" {
extern const char lbl_803694D4[];
extern Mp lbl_803EC898;
extern u8 lbl_803699B0[];
extern void fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(char*);
#else
extern int residentSymbolFind(char*);
#endif
extern void* residentDataFindByName(char*);
extern u8 databaseTerrainIdFind(void*);
extern Mesh* sceneryNthEntryByFlags(MapModel*, int, u32, u32);
extern void sceneryEntrySetLampLevel(Mesh*, int, int);
extern void sceneryEntrySoundVolumeSet(void*, f32);
extern int fn_8030585C(int, int, int, int, int);
extern u8* heapAllocFileCacheMode(u32, void*, int);
extern void DCFlushRange(void*, u32);
extern void wordFill8(void*, int, u32);
extern u32 randStir(void);

#define H(q) (*(s16*)((u8*)(q) + 0x15422))
#define L(q) (*(s16*)((u8*)(q) + 0x1D42C))
#pragma use_lmw_stmw off
static inline MapEntry18* FindE(MapModel* mm, Mesh* m) {
    if (m) {
        MapEntry18* e = mm->lights;
        for (int i = 0; i < 16; e++, i++) {
#if TARGET_PC
            if (((Mesh*)fe10_p32(*(u32*)((u8*)e + 0x14))) == m) return &mm->lights[i];
#else
            if (*(Mesh**)((u8*)e + 0x14) == m) return &mm->lights[i];
#endif
        }
    }
    return 0;
}
int sceneryLampsLightPercent(MapModel* mm, int pct);
u32 mapWaterRippleBufferCreate(Rain* r);
}


#pragma use_lmw_stmw on
/* ---- sceneryLoadRoofPanel ---- */
extern "C" {
/* ===== sceneryLoadRoofPanel: 45 words, lis base must take r18 below the params ===== */
void sceneryLoadRoofPanel(MapModel* mm, int x0, int y0, int x1, int y1, int both) {
    char path[0x40];
/*P*/
    u16* ids;
    N* nodes;
    int ofs;
    u8* row;
    u16* q;
    int x;
    N* n;
/*E*/
    u8* base = (u8*)lbl_803694D4;
    fn_80290DDC(path, (char*)base + 0x13B, mm->name);
    if (residentSymbolFind(path)) {
        nodes = (N*)residentDataFindByName(path);
        fn_80290DDC(path, (char*)base + 0x148, mm->name);
        ids = (u16*)residentDataFindByName(path);
        base = (u8*)&lbl_803EC898;
        for (; y0 <= y1; y0++) {
            ofs = (s8)y0 * 0x40;
            row = base + ofs;
            x = x0;
            q = &ids[x0 + y0 * mm->x4c];
            for (; x <= x1; x++) {
#if TARGET_PC   /* tile index map: big-endian u16 */
                n = &nodes[fe10_ld16(q)]; q++;
                u8 m = databaseTerrainIdFind((void*)n->x8);
#else
                n = &nodes[*q++];
                u8 m = databaseTerrainIdFind(n->x8);
#endif
                int xx = (s8)x;
                row[0x100D + xx] = m;
                u8* b = base + (xx + ofs) * 8;
                s16 v = n->v[0];
                H(b) = v;
                if (both) L(b) = v;
                u8* b1 = b + 2;
                v = n->v[1];
                H(b1) = v;
                if (both) L(b1) = v;
                u8* b2 = b + 4;
                v = n->v[2];
                H(b2) = v;
                if (both) L(b2) = v;
                u8* b3 = b + 6;
                v = n->v[3];
                H(b3) = v;
                if (both) L(b3) = v;
            }
        }
    }
}
}
