#include "game/names.h"
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
extern char lbl_803699B0[];
extern u8 lbl_804CB84C;
extern MapModel* sceneryRootGet(void);
#if TARGET_PC
extern FE10_PROTO MapGroup* sceneryEntriesSetHookByFlags(MapModel*, const char*, void*, u32, u32, p32arg);
extern FE10_PROTO int entryNodeOverrideSetByName(MapGroup*, const char*, void*, p32arg);
#else
extern MapGroup* sceneryEntriesSetHookByFlags(MapModel*, const char*, void*, u32, u32, int);
extern int entryNodeOverrideSetByName(MapGroup*, const char*, void*, int);
#endif
extern int sceneryAnyEntryHasFlags(MapModel*, u32);
extern u32 fn_8030585C(int, int, int, int, int);
extern void* heapAllocFileCacheMode(u32, const char*, int);
extern void DCFlushRange(void*, u32);
extern void mapCursorOverlayDraw(void*, void*, void*, void*);
extern void mapGroundScrollTexOffsetSet(void*, void*, void*);
extern void mapOverheadTextureStageSetup(void*, void*, void*, void*);
extern void mapSeeThroughMaterialSetup(void);
extern void mapProjectedLayersMaterialSetup(void*, void*, void*, void*);
extern void mapWaterReflectionStageSetup(void*);
extern void mapFieldProjectedTextureSetup(void*, void*, void*, void*);
#if TARGET_PC
extern FE10_PROTO void mapWarpMaterialSetup(void*, void*, ptr32<const void>, ptr32<const void>);
#else
extern void mapWarpMaterialSetup(void*, void*, void*, void*);
#endif
extern void mapFieldLightSwapAmbient(void);
extern void mapFieldLightsUpload(void);
extern void mapWarpStageAddIfEnabled(void);
extern void mapTintStageSetup(void);
#if TARGET_PC
struct FxP { u8 pad[0x30]; FE10_P32(void) x30; f32 x34; FE10_P32(void) x38; FE10_P32(void) x3c; FE10_P32(void) x40; FE10_P32(void) x44; FE10_P32(void) x48; FE10_P32(void) x4c; FE10_P32(void) x50; FE10_P32(void) x54; FE10_P32(void) x58; FE10_P32(void) x5c; };
#else
struct FxP { u8 pad[0x30]; void* x30; f32 x34; void* x38; void* x3c; void* x40; void* x44; void* x48; void* x4c; void* x50; void* x54; void* x58; void* x5c; };
#endif
extern void mapWaterRippleBufferCreate(FxP*);
#define MB(mm, o) (((u8*)(mm))[o])
static inline void Capture(FxP* p) {
    u32 sz = fn_8030585C(0x130, 0x1C0, 4, 0, 0);
    p->x38 = heapAllocFileCacheMode(sz, lbl_803699B0, 0);
    DCFlushRange(p->x38, sz);
    {
        void* q = p->x38;
        p->x40 = 0;
        p->x3c = q;
    }
}
void mapShaderHooksInstall(FxP* p) {
    MapModel* mm;
    MapGroup* g2;
    int off;
    const char* s;
    int i;
    p->x30 = 0;
    p->x34 = 0.0f;
    p->x38 = 0;
    p->x3c = 0;
    p->x40 = 0;
    p->x44 = 0;
    p->x48 = 0;
    p->x4c = 0;
    p->x50 = 0;
    p->x54 = 0;
    p->x58 = 0;
    p->x5c = 0;
    mm = sceneryRootGet();
    if (mm == 0) return;
    switch (mm->xb1) {
    case 0:
        sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 1, (void*)mapCursorOverlayDraw, 0, 0, 1);
        sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0xA, (void*)mapCursorOverlayDraw, 0, 0, 1);
        if (lbl_804CB84C) sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0x13, (void*)mapGroundScrollTexOffsetSet, 0, 0, 2);
        if (mm->flags & 4) sceneryEntriesSetHookByFlags(mm, 0, (void*)mapOverheadTextureStageSetup, 0x110, 0, 2);
        if (mm->flags & 0x10) {
            for (i = 0, off = 0; i < mm->nGroup; off += 0xC0, i++) {
                g2 = (MapGroup*)((u8*)mm->group + off);
                if ((g2->flags & 0x2000) && entryNodeOverrideSetByName(g2, lbl_803699B0 + 0x1C, (void*)mapSeeThroughMaterialSetup, 2) == 0) {
                    entryNodeOverrideSetByName(g2, 0, (void*)mapSeeThroughMaterialSetup, 2);
                }
            }
        }
        if ((mm->flags & 0x20) && sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0x26, (void*)mapProjectedLayersMaterialSetup, 0, 0, 1)) {
            if (MB(mm, 0x56) && sceneryAnyEntryHasFlags(mm, 0x8000000)) {
                sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0x26, (void*)mapWaterReflectionStageSetup, 0, 0, 1);
                Capture(p);
            }
            if (MB(mm, 0x60)) mapWaterRippleBufferCreate(p);
        }
        break;
    case 1:
    case 2:
    case 3:
    {
        MapGroup* g;
        sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 1, (void*)mapCursorOverlayDraw, 0, 0, 1);
        sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0xA, (void*)mapCursorOverlayDraw, 0, 0, 1);
        if ((mm->flags & 4) && sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0x30, (void*)mapFieldProjectedTextureSetup, 0x110, 0, 2) == 0) {
            sceneryEntriesSetHookByFlags(mm, 0, (void*)mapFieldProjectedTextureSetup, 0x110, 0, 2);
        }
        s = lbl_803699B0 + 0x39;
        g = sceneryEntriesSetHookByFlags(mm, s, (void*)mapWarpMaterialSetup, 0, 0, 1);
        if (g == 0) {
            s = lbl_803699B0 + 0x26;
            g = sceneryEntriesSetHookByFlags(mm, s, (void*)mapProjectedLayersMaterialSetup, 0, 0, 1);
        }
        if (g) {
            if (MB(mm, 0x56) && sceneryAnyEntryHasFlags(mm, 0x8000000)) {
                sceneryEntriesSetHookByFlags(mm, s, (void*)mapWaterReflectionStageSetup, 0, 0, 1);
                Capture(p);
            }
            if (MB(mm, 0x60)) mapWaterRippleBufferCreate(p);
        } else if (MB(mm, 0x56) && sceneryAnyEntryHasFlags(mm, 0x8000000) && sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0x41, (void*)mapWaterReflectionStageSetup, 0, 0, 2)) {
            Capture(p);
        }
        break;
    }
    }
    sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0x47, (void*)mapFieldLightSwapAmbient, 0, 0, 2);
    sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0x47, (void*)mapFieldLightsUpload, 0, 0, 4);
    if (MB(mm, 0x60) && sceneryEntriesSetHookByFlags(mm, lbl_803699B0 + 0x51, (void*)mapWarpStageAddIfEnabled, 0, 0, 2)) mapWaterRippleBufferCreate(p);
    switch (MB(mm, 0x64)) {
    case 2:
        sceneryEntriesSetHookByFlags(mm, 0, (void*)mapTintStageSetup, 0, 0x80000, 2);
        break;
    default:
        break;
    }
}
}
