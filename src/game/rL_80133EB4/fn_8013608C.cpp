#include "game/names.h"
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

int sceneryLoadMapInst(MapModel* mm) {
    char path[0x48];
    u8* p;
    Mesh* m;
    int i;
    fn_80290DDC(path, lbl_803694D4 + 0xA4, mm->name);
    if (residentSymbolFind(path) == 0) return 0;
    p = residentDataFindByName(path);
    if (mm->nMesh > 0) {
        mm->mesh = (Mesh*)heapAllocMain(mm->nMesh * 0xD0);
    } else {
        mm->mesh = 0;
    }
    m = mm->mesh;
    for (i = 0; i < mm->nMesh; i++, m++) {
        p = sceneryEntryRead(m, p);
    }
    return 1;
}

void sceneryLoadMapData(MapModel* mm) {
    char path[0x48];
    u8* r;
    u8 ver;
    fn_80290DDC(path, lbl_803694D4 + 0xAF, mm->name);
    if (residentSymbolFind(path)) {
        r = residentDataFindByName(path);
        mm->version = ver = bufReadU8(&r);
        if (ver >= 2) {
            bufReadU8(&r);
            mm->x4c = bufReadU8(&r);
            mm->x4d = bufReadU8(&r);
            mm->nGroup = bufReadBE16(&r);
            mm->nMesh = bufReadBE16(&r);
            mm->xc4 = 1.0f / bufReadF32(&r);
            mm->xab = bufReadU8(&r);
            mm->xac = bufReadU8(&r);
            mm->xad = bufReadU8(&r);
            mm->xae = bufReadU8(&r);
            mm->xaf = bufReadU8(&r);
            mm->xb0 = bufReadU8(&r);
            lbl_804CA734 = bufReadU8(&r);
            bufReadU8(&r);
            mm->flags = 0;
            mm->flags |= bufReadBE32Unchecked(&r);
            mm->xbb = bufReadU8(&r);
            mm->xb8 = bufReadU8(&r);
            mm->xb9 = bufReadU8(&r);
            mm->xba = bufReadU8(&r);
            lbl_804CB84C = bufReadU8(&r);
            lbl_804CB84F = bufReadU8(&r);
            lbl_804CB850 = bufReadU8(&r);
            lbl_804CB851 = bufReadU8(&r);
            lbl_804CB852 = 0;
            if (mm->version >= 3) {
                mm->x4e = affinityIndexFromName(bufReadBE32(&r));
                if (mm->version >= 4) {
                    mm->xc8 = bufReadF32(&r);
                }
            }
            sceneryPickSightAndWeather(mm);
        }
    }
}

static inline void SetColor(Color* d, Color c) { *d = c; }

void sceneryLoadLight(MapModel* mm) {
    char path[0x48];
    Color c;
    u8* r;
    int i;
    fn_80290DDC(path, lbl_803694D4 + 0xBA, mm->name);
    if (residentSymbolFind(path)) {
        r = residentDataFindByName(path);
        bufReadU8(&r);
        bufReadU8(&r);
        lbl_804CB840 = bufReadBE16(&r);
        lbl_804CB842 = bufReadBE16(&r);
        lbl_804CB844 = bufReadBE16(&r);
        for (i = 0; i < 4; i++) {
            c.r = bufReadU8(&r);
            c.g = bufReadU8(&r);
            c.b = bufReadU8(&r);
            SetColor(&lbl_80413BF8[i], c);
            c.r = bufReadU8(&r);
            c.g = bufReadU8(&r);
            c.b = bufReadU8(&r);
            SetColor(&lbl_80413BE8[i], c);
        }
    }
}

static inline void SetFog(u8 mode, u8 start, u8 end, Color c) {
    lbl_804CB839 = mode;
    lbl_804CB83A = start;
    lbl_804CB83B = end;
    lbl_804CB83C = c;
}

void sceneryLoadFog(MapModel* mm) {
    char path[0x48];
    u8* r;
    fn_80290DDC(path, lbl_803694D4 + 0xC6, mm->name);
    if (residentSymbolFind(path)) {
        u8 on;
        u8 mode;
        u8 st;
        u8 en;
        Color c;
        r = residentDataFindByName(path);
        bufReadU8(&r);
        on = bufReadU8(&r);
        {
            u8 a = bufReadU8(&r);
            mode = on ? (u8)(a + 1) : 0;
        }
        st = bufReadU8(&r);
        en = bufReadU8(&r);
        c.r = bufReadU8(&r);
        c.g = bufReadU8(&r);
        c.b = bufReadU8(&r);
        c.a = 0;
        SetFog(mode, st, en, c);
    } else {
        Color z = {0, 0, 0, 0};
        SetFog(0, 0, 0, z);
    }
}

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

void sceneryReloadLinks(MapModel* mm, int b) {
    mapGridBuildFromScenery(lbl_803EC898);
    sceneryLoadLinks(mm);
    mapGridEdgeFlagsBuild(lbl_803EC898);
    mapGridEdgeFlagsSet(lbl_803EC898);
    if (b) mapGridRangeBorderFlagsSet(lbl_803EC898);
}

} /* extern "C" */
