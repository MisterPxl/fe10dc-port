#include "game/names.h"
/* Cloud layer scroll step, then queues its draw callback. */
#include "game/rL_80133EB4/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration keeps its tempo in turbo */
#endif
struct WeatherP {
    u8 pad0[0x30];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33[0x6C - 0x33];
    f32 x6c, x70;
};
#if TARGET_PC
struct DP2 {
    u8 pad0[0x34];
    f32 a0, a1;
    f32 b0, b1;
    Vec cam;
    FE10_P32(void) tex;
};
#else
struct DP2 {
    u8 pad0[0x34];
    f32 a0, a1;
    f32 b0, b1;
    Vec cam;
    void* tex;
};
#endif
extern "C" {
extern u8 lbl_80386540[];
extern WeatherP* procFindByScript(void*);
extern int mapVisualizeIsUnheld(void);
extern u8* gCameraGetActive(void);
#if TARGET_PC
extern FE10_PROTO void gCameraProjectPoint(p32arg, Vec*, Vec*);
#else
extern void gCameraProjectPoint(int, Vec*, Vec*);
#endif
extern void gfxStateBegin(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxStateEnd(void);
extern void gfxDrawBegin(int);
extern void sandStormLayersDraw(DP2*);
#if TARGET_PC
extern void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
extern void drawStateCallbackSet(void (*)(DP2*), DP2*);
#endif
extern void gfxDrawEnd(void);
void sandStormLayersUpdate(DP2* p) {
    WeatherP* w = procFindByScript(lbl_80386540);
    if (w->x30) {
        Vec a = {0.0f, 0.0f, 0.0f};
        Vec b = {0.0f, 0.0f, 0.0f};
        if (w->x32 == 0) {
            u8* cam;
            if (mapVisualizeIsUnheld() == 0) return;
            cam = gCameraGetActive();
            gCameraProjectPoint(0, (Vec*)(cam + 0xE0), &a);
            gCameraProjectPoint(0, &p->cam, &b);
            a.x -= b.x;
            a.y -= b.y;
            p->cam = *(Vec*)(cam + 0xE0);
        }
        {
            f32 k;
            k = 1.0f;
            int i;
            for (i = 0; i < 2; i++) {
#if TARGET_PC
                (&p->a0)[i] += w->x6c * k * fe10_calm_tick() - a.x;   /* a: camera movement */
                (&p->b0)[i] += w->x70 * k * fe10_calm_tick() - a.y;
#else
                (&p->a0)[i] += w->x6c * k - a.x;
                (&p->b0)[i] += w->x70 * k - a.y;
#endif
                (&p->a0)[i] -= (int)((&p->a0)[i] / 128.0f) << 7;
                (&p->b0)[i] -= (int)((&p->b0)[i] / 128.0f) << 7;
                k *= 1.5f;
            }
        }
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 800.0f, 1.0f);
        gfxStateLoadSheetTexture(p->tex, 5, 0x411);
        gfxStateEnd();
        gfxDrawBegin(0xB);
        drawStateCallbackSet(sandStormLayersDraw, p);
        gfxDrawEnd();
    }
}

}
