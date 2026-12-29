#include "game/names.h"
/* Model viewport proc: place and draw the model */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

extern char lbl_80373720[];
f32 battleParamValue(void* p, const char* s);
void fn_80312654(void* m, int axis, f32 a);
void fn_8031292C(void* m, f32 a, f32 b, f32 c);
void fn_803128AC(void* m, f32 a, f32 b, f32 c);
void fn_80312378(void* a, void* b, void* c);
void fn_80312344(void* a, void* b);
void gActorSetAlpha(void* m, int a);
void gAnimClockAdvance(void* m);
void gActorPoseUpdateNoSkin(void* m);
void fxEntityBoneVisibilityUpdate(void* p);
void gActorSkinVerticesCompute(void* m);
void* modelChildSlotGet(void* p, int a);
void fxWeaponPoseUpdate(void* o);
#if TARGET_PC
void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSet(void* f, void* p);
#endif
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4* c);
#endif
void unitModelPreviewDrawLit(void* p);

static const C4 kc = {0, 0, 0, 0x40};

#if TARGET_PC
struct View {
    u8 pad[0x30];
    FE10_P32(u8) mdl;
    u8 pad34[0x44];
    FE10_P32(void) m78;
    u8 pad7C[0x28];
    s16 x, y, w, h, z;
    u8 aE;
    u8 fade;
};
#else
struct View {
    u8 pad[0x30];
    u8* mdl;
    u8 pad34[0x44];
    void* m78;
    u8 pad7C[0x28];
    s16 x, y, w, h, z;
    u8 aE;
    u8 fade;
};
#endif

static inline void col(C4 c) { gfxSetColourPacked(&c); }

void unitModelPreviewDraw(View* v) {
    u8 m[0x30];
    u8 ms[0x30];
    u8 mt[0x30];
    u8 mrx0[0x30];
    u8 mrx[0x30];
    u8 mry[0x30];
    u8 mrz[0x30];
    if (v->m78 != 0 && v->mdl != 0) {
    {
        const char* s = lbl_80373720;
        f32 px = (f32)(v->x + v->w / 2);
        f32 k = battleParamValue(v->m78, s + 5);
        f32 d = (f32)v->h * k / 100.0f;
        f32 py = (f32)v->y + d;
        f32 pz = (f32)v->z;
        f32 rx = 10.0f;
        f32 ry = 3.6f * battleParamValue(v->m78, s + 0xE);
        f32 rz = 0.0f;
        f32 sc = battleParamValue(v->m78, s + 0x17);
        fn_80312654(mrx0, 0x78, 3.1415927f);
        fn_80312654(mrx, 0x78, 0.017453292f * rx);
        fn_80312654(mry, 0x79, 0.017453292f * ry);
        fn_80312654(mrz, 0x7A, 0.017453292f * rz);
        fn_8031292C(ms, sc, sc, sc);
        fn_803128AC(mt, px, py, pz);
        fn_80312378(mrx0, ms, m);
        fn_80312378(mrz, m, m);
        fn_80312378(mry, m, m);
        fn_80312378(mrx, m, m);
        fn_80312378(mt, m, m);
    }
    fn_80312344(m, v->mdl + 0x10);
    gActorSetAlpha(v->mdl, v->aE);
    gAnimClockAdvance(v->mdl);
    gActorPoseUpdateNoSkin(v->mdl);
    fxEntityBoneVisibilityUpdate(v);
    gActorSkinVerticesCompute(v->mdl);
    {
        void* o = modelChildSlotGet(v, -1);
        if (o != 0) {
            fxWeaponPoseUpdate(o);
        }
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, v->z, 1.0f);
    gfxStateLoadTexture(0, 0x410);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(0xB);
    drawStateCallbackSet((void*)unitModelPreviewDrawLit, v);
    gfxDrawEnd();
    if (v->fade != 0) {
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 900.0f, 1.0f);
        gfxStateLoadTexture(0, 0x12);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRect(v->x, v->y, v->w, v->h);
        col(kc);
        gfxDrawEnd();
    }
    }
}

}
