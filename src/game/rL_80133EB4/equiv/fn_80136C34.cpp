#include "game/names.h"
/* sceneryLoadLinks: functionally equal (regs level per tools/check_regs.py; registers differ from the original). .maplink loaders: three tile link tables. From wip/near2.cpp with the declarations of fn_8013608C.cpp (bodies stripped). */
/* Map model: loading of the per-map data files (.mapinst, .mapdata, .maplight, .mapfog, .mapshader, .maplink). */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

struct Color { u8 r, g, b, a; };

extern char lbl_803694D4[];
extern u8 lbl_803EC898[];
extern u8 lbl_804CB830;
extern u8 lbl_804CB838;
extern u8 lbl_804CB839;
extern u8 lbl_804CB83A;
extern u8 lbl_804CB83B;
extern Color lbl_804CB83C;
extern u8 lbl_804CB83D;
extern u8 lbl_804CB83E;
extern u8 lbl_804CB83F;
extern s16 lbl_804CB840;
extern s16 lbl_804CB842;
extern s16 lbl_804CB844;
extern u8 lbl_804CB84C;
extern u8 lbl_804CB84F;
extern u8 lbl_804CB850;
extern u8 lbl_804CB851;
extern u8 lbl_804CB852;
extern u8 lbl_804CA734;
extern Color lbl_80413BE8[4];
extern Color lbl_80413BF8[4];

extern void fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(char*);
#else
extern int residentSymbolFind(char*);
#endif
extern u8* residentDataFindByName(char*);
extern void* heapAllocMain(u32);
extern u8* sceneryEntryRead(Mesh*, u8*);
extern u8 bufReadU8(u8**);
extern u16 bufReadBE16(u8**);
extern u32 bufReadBE32Unchecked(u8**);
extern f32 bufReadF32(u8**);
#if TARGET_PC
extern FE10_PROTO ptr32<char> bufReadBE32(u8**);
#else
extern char* bufReadBE32(u8**);
#endif
extern u8 affinityIndexFromName(char*);
extern void sceneryPickSightAndWeather(MapModel*);
extern void sceneryLoadLinks(MapModel*);

int sceneryLoadMapInst(MapModel* mm);

void sceneryLoadMapData(MapModel* mm);

static inline void SetColor(Color* d, Color c) { *d = c; }

void sceneryLoadLight(MapModel* mm);

static inline void SetFog(u8 mode, u8 start, u8 end, Color c) {
    lbl_804CB839 = mode;
    lbl_804CB83A = start;
    lbl_804CB83B = end;
    lbl_804CB83C = c;
}

void sceneryLoadFog(MapModel* mm);

#if TARGET_PC
extern FE10_PROTO void gFogSetRecord(p32arg);
#else
extern void gFogSetRecord(int);
#endif
extern u8* gFogGetRecord(void);
extern void gFogClearMode(void);
extern void gFogApplyBackgroundColour(void);

extern u8* postEffectCreate(u8, void*);
extern const Color lbl_804CDE8C;

extern void mapGridBuildFromScenery(void*);
extern void mapGridEdgeFlagsBuild(void*);
extern void mapGridEdgeFlagsSet(void*);
extern void mapGridRangeBorderFlagsSet(void*);

void sceneryReloadLinks(MapModel* mm, int b);

} /* extern "C" */

/* ---- sceneryLoadLinks ---- */
struct ML { u8 pad[0x508E]; u16 link[0x1000]; };
#define L(i) ((ML*)lbl_803EC898)->link[i]
#define HDR(off) fn_80290DDC(path, lbl_803694D4 + off, mm->name); if (residentSymbolFind(path)) { r = residentDataFindByName(path); bufReadU8(&r); bufReadU8(&r);
extern "C" {
void sceneryLoadLinks(MapModel* mm) {
    char path[0x48];
    u8* r = 0;
    /*P*/
    int x1;
    int y1;
    int n1;
    int n3;
    int x2;
    int y2;
    int n2;
    int i2;
    int x3;
    int y3;
    int i1;
    int i3;
/*E*/
    HDR(0xDD)
        n1 = bufReadBE16(&r);
        for (i1 = 0; i1 < n1; i1++) {
            u8 v;
            x1 = (s8)bufReadU8(&r);
            y1 = (s8)bufReadU8(&r);
            v = bufReadU8(&r);
            L(x1 + y1 * 0x40) = v;
        }
    }
    HDR(0xE8)
        n2 = bufReadBE16(&r);
        for (i2 = 0; i2 < n2; i2++) {
            u8 v;
            x2 = (s8)bufReadU8(&r);
            y2 = (s8)bufReadU8(&r);
            v = bufReadU8(&r);
            L(x2 + y2 * 0x40) = (L(x2 + y2 * 0x40) & ~0xF00) | (v << 8);
        }
    }
    HDR(0xF5)
        n3 = bufReadBE16(&r);
        for (i3 = 0; i3 < n3; i3++) {
            u8 v;
            x3 = (s8)bufReadU8(&r);
            y3 = (s8)bufReadU8(&r);
            v = bufReadU8(&r);
            L(x3 + y3 * 0x40) = v + (~v & 0xF) * 0x10;
        }
    }
}
}
