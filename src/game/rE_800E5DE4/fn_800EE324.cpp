#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

#if TARGET_PC
typedef struct Popup {
    u8 pad[0x30];
    FE10_P32(void) font;   /* 0x30 */
    Vec pos;      /* 0x34 */
    u8 pad40[8];
    f32 f48;      /* 0x48 */
    u8 pad4C[4];
    s32 alpha;    /* 0x50 */
    s32 y;        /* 0x54 */
    s32 n;        /* 0x58 */
} Popup;
#else
typedef struct Popup {
    u8 pad[0x30];
    void* font;   /* 0x30 */
    Vec pos;      /* 0x34 */
    u8 pad40[8];
    f32 f48;      /* 0x48 */
    u8 pad4C[4];
    s32 alpha;    /* 0x50 */
    s32 y;        /* 0x54 */
    s32 n;        /* 0x58 */
} Popup;
#endif

extern "C" {
extern const f32 lbl_804CD9B8;
#if TARGET_PC
extern FE10_PROTO void gCameraProjectPoint(p32arg, Vec*, Vec*);
#else
extern void gCameraProjectPoint(int, Vec*, Vec*);
#endif
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);
extern void numberDrawDigits(int, int, int, GXColor*, int, int, int, int, int, int);

static const GXColor kc0 = {0xFF, 0xA0, 0xA0, 0xFF};
static const GXColor kc1 = {0xA0, 0xFF, 0xA0, 0xFF};
static const GXColor kc2 = {0xFF, 0xFF, 0xFF, 0xFF};

static inline void Set(GXColor& o, GXColor v) { o = v; }
static inline void Set2(GXColor& o, GXColor v) { Set(o, v); }
static inline void Body(Popup* p, int n, const Vec& v, GXColor c) {
    if (n < 0) {
        n -= n * 2;
        Set(c, kc0);
    } else {
        Set2(c, kc1);
    }
    gfxStateBegin();
    transformSetTranslateScale(v.x, v.y + p->f48, (f32)p->y, lbl_804CD9B8);
    gfxStateLoadSheetTexture(p->font, 0x1B, 0x11);
    gfxSetAlphaScale(p->alpha);
    gfxStateEnd();
    numberDrawDigits(0, 0, 2, &c, 0, 0, 0x18, 0x20, 0x10, n);
    gfxResetState();
}
void numberPopupDraw(Popup* p) {
    int n = p->n;
    Vec v;
    gCameraProjectPoint(0, &p->pos, &v);
#if TARGET_PC
    fe10_menu_begin(p, p, FE10_NUMBER);
#endif
    Body(p, n, v, kc2);
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
