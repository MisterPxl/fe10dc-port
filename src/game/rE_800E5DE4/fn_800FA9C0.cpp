#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off
typedef f32 Mtx34[3][4];
typedef f32 Mtx44[4][4];
extern "C" {
extern void* lbl_804CB730;
extern u8* lbl_804CB810;
extern u8 lbl_803CAB38[];
extern u8 lbl_803EC898[];
extern void tplGetTextureObject(void*, void*, int);
extern void gfxLoadTextureObjectCached(void*, int);
extern void gfxSetCullModeCached(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void gfxSetNumChansCached(int);
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void fn_803128AC(f32*, f32, f32, f32);
extern f32* sharedCameraViewMtx(void);
extern void fn_80312378(f32*, f32*, f32*);
extern void fn_80307E48(f32*, int);
extern void gfxSetCurrentMatrixCached(int);
extern void gfxSetDepthModeCached(int, int, int);
extern void gfxSetBlendModeCached(int, int, int, int);
extern void gfxSetAlphaCompareCached(int, int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern u8* gLightAt(int);
extern u8* gLightFindByKind(u8*, int);
extern void armyRelationTableBuild(u8*, int);
extern void unitShadowDraw(MapUnit*, int, int, int);
extern void gSceneDrawPassSet(int);
extern void gfxSetChannelAmbientColorCached(int, GXColor);
extern int mapCellIsOutside(void*, int, int);
extern void unitMarkerOverlayDrawOne(MapUnit*, int);

static inline MapUnit* UnitAt(u8 id) {
    return id ? (MapUnit*)(lbl_804CB810 + (id - 1) * 0x3F0) : 0;
}
static inline int Vis(MapUnit* m) {
    if (m->flags2 & 0x40100009CULL) return 0;
    if ((m->flags2 & 0x240) == 0x40) return 0;
    if ((m->flags & 0x22U) != 2) return 0;
    return m->unk33 != 0;
}
void unitMarkerOverlayRender(void) {
    u8 seen[0x10];
    u8 tex[0x20];
    f32 b[3][4];
    f32 a[3][4];
    tplGetTextureObject(lbl_804CB730, tex, 1);
    gfxLoadTextureObjectCached(tex, 0);
    gfxSetCullModeCached(2);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(0, 1, 0, 1, 0, 0, 2);
    gfxSetChannelControlCached(2, 0, 1, 1, 0, 0, 2);
    u8* c = gLightAt(1);
    int r = c[2];
    int g = c[3];
    int bl = c[4];
    u8* e = gLightFindByKind(c, 1);
    if (e) {
        r += e[4];
        g += e[5];
        bl += e[6];
    } else {
        r <<= 1;
        g <<= 1;
        bl <<= 1;
    }
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (bl > 255) bl = 255;
    {
        int av = (r + g + bl) / 3;
        GXColor t = {av, av, av, 255};
        gfxSetChannelAmbientColorCached(4, t);
    }
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetTextureGeneratorCountCached(1);
    fn_803128AC(&a[0][0], 0.0f, 0.0f, -0.025f);
    fn_80312378(sharedCameraViewMtx(), &a[0][0], &b[0][0]);
    fn_80307E48(&b[0][0], 0);
    gfxSetCurrentMatrixCached(0);
    gfxSetDepthModeCached(1, 3, 0);
    gfxSetBlendModeCached(1, 4, 5, 7);
    gfxSetAlphaCompareCached(7, 0, 1, 7, 0);
    gfxSetCombinerOpCached(0, 0);
    armyRelationTableBuild(seen, 3);
    for (int i = 1; i <= 254; i++) {
        MapUnit* m = UnitAt(i);
        if (m->tbl && seen[m->unkF4->unk8]) {
            f32 x = m->x;
            f32 y = m->y;
            if (!mapCellIsOutside(lbl_803EC898, (s8)x, (s8)y) && Vis(m) && (m->flags & 0x80) && lbl_803CAB38[m->unkF4->unk8 + 0x14]) {
                unitMarkerOverlayDrawOne(m, -1);
            }
        }
    }
    gSceneDrawPassSet(-1);
}
}
