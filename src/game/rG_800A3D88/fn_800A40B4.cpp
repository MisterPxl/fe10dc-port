#include "game/names.h"
/* tutorialArrowBobUpdate: exact (round m3). From equiv/fn_800A40B4.cpp: both int-to-float conversions as named locals, y computed before x, declaration order searched. Self-contained (parent fn_800B5D14.cpp with exported bodies removed). */
#include "game/rG_800A3D88/chr.h"
extern "C" {
struct FG { s16 x, y, fl; };
extern FG lbl_803E50F0[];
extern const f64 lbl_804CD550;
struct F43 { u8 p[0x38]; f32 m38, m3c; u8 p40[3]; s8 m43; u8 p44[4]; u32 m48; };
int screenXWidescreenAdjust(int);

f32 gAnimGetTime(Mdl*);
int fxEntityAnimEndFrame(Chr*);
static inline f32 Frame(Chr* c) { if (c->mdl == NULL) return 0.0f; return gAnimGetTime(c->mdl); }
int fxEntityAnimDone(Chr* c);

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct WB_m18 { u8 p[0x40]; f32 x, y; };
struct WB { u8 p[0x18]; FE10_P32(WB_m18) m18; u8 p1c[0x14]; f32 m30, m34, m38; int m38i; };
#else
struct WB { u8 p[0x18]; struct { u8 p[0x40]; f32 x, y; }* m18; u8 p1c[0x14]; f32 m30, m34, m38; int m38i; };
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct WC_m18 { u8 p[0x40]; f32 x, y; };
struct WC { u8 p[0x18]; FE10_P32(WC_m18) m18; u8 p1c[0x14]; f32 m30, m34; int m38; f32 m3c, m40, m44; };
#else
struct WC { u8 p[0x18]; struct { u8 p[0x40]; f32 x, y; }* m18; u8 p1c[0x14]; f32 m30, m34; int m38; f32 m3c, m40, m44; };
#endif
f64 fn_80295CF0(f64);
int timeCycleMs(int, int);
f64 fn_80295940(f64);
extern const f32 lbl_804CD270, lbl_804CD280;
struct T18 { u8 p[0x40]; f32 x, y; };

#if TARGET_PC
struct Ef { u8 p[0x38]; FE10_P32(void) m38; int m3c; u8 p40[4]; s16 m44; u16 m46; f32 m48, m4c, m50; };
#else
struct Ef { u8 p[0x38]; void* m38; int m3c; u8 p40[4]; s16 m44; u16 m46; f32 m48, m4c, m50; };
#endif
extern u8 lbl_803825A8[];
extern char lbl_80365B64[];
extern const f32 lbl_804CD470;
void nodeDestroyChildrenWithScript(Ef*, void*);
f32 battleSetupValue(const char*);
Ef* procCreate(void*, Ef*);
void fxWeaponModelLoad(Ef*);
void fxWeaponFadeIn(Ef*, int);
#pragma use_lmw_stmw on

void fxWeaponChildrenRebuild(Ef* e, int n, int k);

void fxWeaponChildrenRebuildCharged(Ef* e, int n, int k);

#pragma use_lmw_stmw off
extern FG lbl_dummy;
struct FadeG { u8 pad[0x32]; u16 m32; u8 m34, m35, m36, m37; s16 m38, m3a, m3c, m3e; };
extern FadeG* lbl_804CB6D8;
extern const f32 lbl_804CD5C8;
void colourFlashStart(u8 r, u8 g, u8 b, int t0, int t1);

class VO {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* v9();
    virtual void* v10();
    virtual int v11();
    virtual int v12();
    void* m4;
};
#if TARGET_PC
FE10_PROTO void tplGetCiTextureAndPalette(void*, void*, void*, ptr32<const void>, ptr32<const void>);
#else
void tplGetCiTextureAndPalette(void*, void*, void*, void*, void*);
#endif
void fn_80305DB4(void*, int, int);
void gfxLoadTextureObjectCached(void*, int);
#if TARGET_PC
FE10_PROTO void fn_80306054(void*, ptr32<const void>);
#else
void fn_80306054(void*, void*);
#endif
void fn_8031292C(void*, f32, f32, f32);
void fn_80307F10(void*, int, int);
extern const f32 lbl_804CD610;
void objectTextureLoad(VO* o);


}

#pragma use_lmw_stmw off
/* ---- from rG_800A3D88/wip/fn_800B5D14.cpp ---- */
extern "C" {
void tutorialArrowBobUpdate(WC* w) {
    T18* t = (T18*)w->m18;
    f32 len = fn_80295CF0(w->m40 * w->m40 + w->m44 * w->m44);
    f32 nx = w->m40 / len;
    f32 ny = w->m44 / len;
    f32 r;
    f32 d;
    f32 s;
    f32 a;
    f32 x;
    f32 y;
    r = (f32)timeCycleMs(0, w->m38);
    d = (f32)w->m38;
    s = fn_80295940(lbl_804CD270 * (r / d));
    a = w->m3c * s - lbl_804CD280 * w->m3c;
    y = a * ny + w->m34;
    x = a * nx + w->m30;
    t->x = x;
    t->y = y;
}

}
