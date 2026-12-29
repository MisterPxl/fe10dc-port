#include "game/names.h"
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
extern u8 lbl_803EC898[];
extern u8 lbl_803CB770[];
extern u8 lbl_803CAB38[];
extern char lbl_803697B4[];
extern MapModel* sceneryRootGet(void);
extern Mesh* sceneryFindAtFlagged(MapModel*, int, int, u32, u32);
extern Mesh* sceneryFindEntryByFlags(MapModel*, int, int, u32, u32);
extern void procBuildBrightSpawn(Mesh*, void*, int, int);
extern u8 mapCellTerrainGroup(void*, int, int);
extern void mapTileSoundPlay(void*, int, int, const char*);
extern void* sceneryFindSoundSlotByEntry(MapModel*, Mesh*);
extern void sceneryEntrySoundVolumeSet(void*, f32);
extern void sceneryEntrySetAlpha(Mesh*, int);
extern void sceneryEntrySetVisible(Mesh*, int);
extern void sceneryEntryShow(Mesh*, void*, int);
extern void mapObjFindOrInsert(void*, int, int, int, int);
extern s8* fn_800661A0_(void*, int, int, int, int);
extern void mapObjRemoveAt(void*, int, int, int);
extern void* effectNodeCreateByName(const char*, void*);
#if TARGET_PC   /* sceneryEntryCenter returns its struct by value on the host (arm64: registers / x8, not an out pointer) */
#ifndef FE10_SRET_fn_801CA5D4
#define FE10_SRET_fn_801CA5D4
struct fe10_ret_fn_801CA5D4 { f32 x, y, z; };
extern "C" fe10_ret_fn_801CA5D4 fe10_sret_fn_801CA5D4(Mesh*) FE10_ASM_SYM("fn_801CA5D4");
#define fn_801CA5D4(o, ...) ((void)(*(fe10_ret_fn_801CA5D4*)(o) = fe10_sret_fn_801CA5D4(__VA_ARGS__)))
#endif
#else
extern void sceneryEntryCenter(Vec*, Mesh*);
#endif
extern void effectSetPositionFromVec(void*, Vec*);

s8* Mark(void);
void fireSceneryStart(int x, int y, s8 a, int t, void* proc) {
    Mesh* r;
    MapModel* mm = sceneryRootGet();
    if (mm) {
        Mesh* m = sceneryFindAtFlagged(mm, x, y, 0x10000000, 0x10);
        if (m) {
            procBuildBrightSpawn(m, proc, 0xFF, t);
            x = m->tx;
            y = m->ty;
            if (t > 0) {
                switch (mapCellTerrainGroup(lbl_803EC898, x, y)) {
                case 0x2C:
                    mapTileSoundPlay(lbl_803EC898, x, y, lbl_803697B4 + 0xAD);
                    break;
                case 0xAA:
                    mapTileSoundPlay(lbl_803EC898, x, y, lbl_803697B4 + 0xC1);
                    break;
                case 0x80:
                    mapTileSoundPlay(lbl_803EC898, x, y, lbl_803697B4 + 0xD7);
                    break;
                }
            }
            {
                void* e = sceneryFindSoundSlotByEntry(mm, m);
                if (e) sceneryEntrySoundVolumeSet(e, 1.0f);
            }
            {
                r = sceneryFindEntryByFlags(mm, x, y, 0x40000000, 0x10);
                if (r) {
                    sceneryEntrySetAlpha(r, 0);
                    sceneryEntrySetVisible(r, 1);
                    sceneryEntryShow(r, proc, t);
                    mapObjFindOrInsert(lbl_803CB770, x, y, 0x13, 0);
                }
            }
        }
        {
            s8* q = ((s8*(*)(void*, int, int, int, int))mapObjFindOrInsert)(lbl_803CB770, (s8)x, (s8)y, 6, 0);
            q[0] = x;
            q[1] = y;
            q[2] = 6;
            q[3] = a;
            q[4] = a;
        }
    }
}

static inline void SetPos(void* e, const Vec& p) {
    Vec t = p;
    effectSetPositionFromVec(e, &t);
}
struct W3 { u32 a, b, c; };
void fireSceneryStop(int x, int y, int t, void* proc) {
    Vec a1;
    Vec a2;
    MapModel* mm = sceneryRootGet();
    if (mm) {
        Mesh* m = sceneryFindAtFlagged(mm, x, y, 0x10000000, 0x10);
        if (m) {
            procBuildBrightSpawn(m, proc, 0, t);
            x = m->tx;
            y = m->ty;
            if (t > 0) {
                switch (mapCellTerrainGroup(lbl_803EC898, x, y)) {
                case 0x2C:
                    mapTileSoundPlay(lbl_803EC898, x, y, lbl_803697B4 + 0xEB);
                    break;
                case 0x80:
                {
                    void* e = effectNodeCreateByName(lbl_803697B4 + 0x100, proc);
                    if (e) {
                        Vec t;
                        sceneryEntryCenter(&t, m);
                        *(W3*)&a1 = *(W3*)&t;
                        Vec c = a1;
                        effectSetPositionFromVec(e, &c);
                    }
                    break;
                }
                case 0x20:
                {
                    void* e = effectNodeCreateByName(lbl_803697B4 + 0x112, proc);
                    if (e) {
                        Vec t;
                        sceneryEntryCenter(&t, m);
                        *(W3*)&a2 = *(W3*)&t;
                        Vec c = a2;
                        effectSetPositionFromVec(e, &c);
                    }
                    break;
                }
                }
            }
            {
                void* e = sceneryFindSoundSlotByEntry(mm, m);
                if (e) sceneryEntrySoundVolumeSet(e, 0.0f);
            }
        }
        mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 6);
    }
}

struct Cl4 { u8 r, g, b, a; };
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void gfxSetNumChansCached(int);
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerOpCached(int, int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxSetCullModeCached(int);
extern void fn_803128AC(void*, f32, f32, f32);
extern void* sharedCameraViewMtx(void);
extern void fn_80312378(void*, void*, void*);
extern void fn_80307E48(void*, int);
extern void gfxSetCurrentMatrixCached(int);
extern u8* gameDataCurrentChapterRecord(void*);
extern void gfxSetBlendModeCached(int, int, int, int);
extern void fn_80306EA0(int, Cl4);
extern void gfxSetCombinerKColorSelCached(int, int);
extern void gfxSetCombinerKAlphaSelCached(int, int);
extern void gfxSetCombinerColorInputCached(int, int, int, int, int);
extern void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
extern void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
void mapTileQuadDrawSetup(void) {
    u8 m[0x30];
    u8* o;
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 0, 1, 0, 0, 2);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOpCached(0, 4);
    gfxSetCombinerOrderCached(0, 0xFF, 0xFF, 4);
    gfxSetTextureGeneratorCountCached(0);
    gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
    gfxSetCullModeCached(0);
    fn_803128AC(m, 0.0f, 0.0f, -0.0125f);
    fn_80312378(sharedCameraViewMtx(), m, m);
    fn_80307E48(m, 0);
    gfxSetCurrentMatrixCached(0);
    o = gameDataCurrentChapterRecord(lbl_803CAB38);
    if (o && (o[0x8E] & 0x80)) {
        Cl4 c = {0xC0, 0xC0, 0xC0, 0x60};
        fn_80306EA0(0, c);
        gfxSetCombinerKColorSelCached(0, 0xC);
        gfxSetCombinerKAlphaSelCached(0, 0x1C);
        gfxSetCombinerColorInputCached(0, 0xF, 0xA, 0xE, 0xF);
        gfxSetCombinerColorOpCached(0, 0, 0, 1, 1, 0);
        gfxSetCombinerAlphaInputCached(0, 7, 5, 6, 7);
        gfxSetCombinerAlphaOpCached(0, 0, 0, 1, 1, 0);
        gfxSetBlendModeCached(1, 4, 5, 0);
    } else {
        gfxSetBlendModeCached(1, 4, 1, 0);
    }
}
extern int mapVisualizeIsUnheld(void);
extern void mapTileQuadDraw(f32, int, int, void*);
extern void gSceneDrawPassSet(int);

struct MapG {
    int w, h;
    u8 pad8[0x200D - 8];
    u8 x200d[0x40][0x40];
    u8 pad300d[0x710E - 0x300D];
    s16 x710e[0x40][0x40];
    u8 padb10e[0xD18E - 0x910E];
    u16 xd18e[0x40][0x40];

    s8 xf18e[0x40][0x40];
};
struct EP { u8 pad[0x34]; f32 x34; };
}
