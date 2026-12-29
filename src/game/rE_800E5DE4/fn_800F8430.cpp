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
#if TARGET_PC
extern FE10_PROTO void gCameraSetViewport(p32arg, f32, f32, f32, f32);
extern FE10_PROTO void gCameraSetScissorBox(p32arg, int, int, int, int);
extern FE10_PROTO void gCameraSetScreenSpace(p32arg);
extern FE10_PROTO void screenRectDrawColourAtDepth(int, int, int, int, p32arg, f32);
#else
extern void gCameraSetViewport(int, f32, f32, f32, f32);
extern void gCameraSetScissorBox(int, int, int, int, int);
extern void gCameraSetScreenSpace(int);
extern void screenRectDrawColourAtDepth(int, int, int, int, int, f32);
#endif
extern u8 lbl_804CB73F;
extern void* lbl_804CB738;
#if TARGET_PC
/* Host: C++ does not allow a type defined in a return type. MWCC allocates bitfields from the
   MSB (b = bit 3), clang from the LSB: bitfield order is still to be fixed (P2 bitfield audit). */
struct Opt44B { u32 pad:28; u32 b:1; };
extern Opt44B* gameDataSettingsPtr(void*);
#else
extern struct { u32 pad:28; u32 b:1; }* gameDataSettingsPtr(void*);
#endif
extern void gfxSetCombinerColorInputCached(int, int, int, int, int);
extern void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
extern void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
#if TARGET_PC
extern FE10_PROTO void gCameraResetScreenRect(p32arg);
extern FE10_PROTO void gCameraSetPerspective(p32arg);
#else
extern void gCameraResetScreenRect(int);
extern void gCameraSetPerspective(int);
#endif
extern void minimapUnitMarkerDraw(MapUnit*, f32);
extern void minimapCursorSpotDraw(f32);
extern int mapCursorPlacedGet(void);
extern void mapCursorPlacedSet(int);
extern void screenRectCopyToTexture(int, int, int, int, int, int, void*, int, int);
void minimapPaneRender(void) {
    u8 seen[0x10];
    u8 tex[0x20];
    gCameraSetViewport(0, 0.0f, 0.0f, 152.0f, 112.0f);
    gCameraSetScissorBox(0, 0, 0, 0x98, 0x70);
    gCameraSetScreenSpace(0);
    screenRectDrawColourAtDepth(0, 0, 0x98, 0x70, 0, 0.0f);
    if (lbl_804CB73F && !gameDataSettingsPtr(lbl_803CAB38)->b) {
        tplGetTextureObject(lbl_804CB730, tex, 2);
        gfxLoadTextureObjectCached(tex, 0);
        fn_803031CC();
        fn_80302B80(9, 1);
        fn_80302B80(0xB, 1);
        fn_80302B80(0xD, 1);
        fn_80303200(0, 9, 1, 4, 0);
        fn_80303200(0, 0xB, 1, 5, 0);
        fn_80303200(0, 0xD, 1, 4, 0);
        gfxSetTextureGeneratorCountCached(1);
        gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
        gfxSetNumChansCached(1);
        gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
        gfxSetCombinerStageCountCached(1);
        gfxSetCombinerOrderCached(0, 0, 0, 4);
        gfxSetCullModeCached(0);
        gfxSetCombinerColorInputCached(0, 0xF, 8, 0xA, 0xF);
        gfxSetCombinerColorOpCached(0, 0, 0, 0, 1, 0);
        gfxSetCombinerAlphaInputCached(0, 7, 7, 7, 6);
        gfxSetCombinerAlphaOpCached(0, 0, 0, 0, 1, 0);
        gfxSetBlendModeCached(1, 1, 1, 0);
        gfxSetDepthModeCached(0, 3, 0);
        gCameraResetScreenRect(0);
        gCameraSetViewport(0, 0.0f, 0.0f, 152.0f, 112.0f);
        gCameraSetScissorBox(0, 0, 0, 0x98, 0x70);
        gCameraSetPerspective(0);
        armyRelationTableBuild(seen, 3);
        for (int i = 1; i <= 254; i++) {
            MapUnit* m = UnitAt(i);
            if (m->tbl && seen[m->unkF4->unk8] && Vis(m)) {
                minimapUnitMarkerDraw(m, 0.5f);
            }
        }
        if (mapCursorPlacedGet()) {
            minimapCursorSpotDraw(1.0f);
            mapCursorPlacedSet(0);
        }
    }
    screenRectCopyToTexture(0, 0, 0x98, 0x70, 0x98, 0x70, lbl_804CB738, 0x20, 1);
    gCameraResetScreenRect(0);
    gSceneDrawPassSet(-1);
}
}
