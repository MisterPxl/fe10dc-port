#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* Title-card banner draw, procFaceNameDraw. */
#include "game/rM_8014C9F8/types.h"
struct Banner : Proc {
    char str[0x20];  /* 0x30 */
    u32 id;          /* 0x50 */
    s16 x;           /* 0x54 */
    s16 y;           /* 0x56 */
    u8 fadeFrom;     /* 0x58 */
    u8 fadeTo;       /* 0x59 */
    u8 fadeCur;      /* 0x5A */
    u8 fadeLen;      /* 0x5B */
    u8 alpha;        /* 0x5C */
    u8 width;        /* 0x5D */
};
struct Color { u8 r, g, b, a; };
struct Tx { u8 obj[0x20]; u16 w; u16 h; };
extern "C" {
extern u32 lbl_804CB700;
extern f32 easeValue(int, f32, f32, f32, f32);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(u8);
extern void* talkTplGet(void);
extern void tplGetTextureObject(void*, void*, int);
extern u16 fn_80305DF8(void*);
extern u16 fn_80305E0C(void*);
extern void gfxStateLoadTexture(void*, int);
extern int widescreenFlagGet(void);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxDrawEnd(void);
extern void gfxDepthAdd(f32);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetColourPacked(Color);
extern void* textColourGet(int);
extern void gfxTextSetOffsetXColour(int, void*, f32);
extern void gfxSetQuadCorner1Y(f32);
extern void gfxAppendText(const char*);
static const Color kc = {0, 0, 0, 0xB4};

#pragma inline_max_size(4000)
static inline void F_i(Banner* b) {
    
    Tx t;
    f32 s;
    s16 x;

    if (lbl_804CB700 & 3) {
        return;
    }
    x = b->x;
    if (x >= 1000) {
        x -= 1000;
    }
    if (x > 0x1F8) {
        x = 0x1F8;
    }
    if (x < 0x68) {
        x = 0x68;
    }
    b->alpha = easeValue(0, b->fadeFrom, b->fadeTo, b->fadeCur, b->fadeLen);
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 70.0f, 1.0f);
    gfxSetAlphaScale(b->alpha);
    gfxStateEnd();
    tplGetTextureObject(talkTplGet(), &t, 1);
    t.w = fn_80305DF8(&t);
    t.h = fn_80305E0C(&t);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x10);
    gfxStateEnd();
    if (widescreenFlagGet()) {
        t.w = 608.0f * t.w / 796.0f;
    }
    gfxDrawBegin(1);
    gfxSetQuadRect(x - (int)((u32)t.w >> 1), b->y - 0xC, t.w, t.h);
    gfxDrawEnd();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 70.0f, 1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    s = 0.85f;
    gfxDrawBegin(5);
    gfxSetQuadPos((int)((f32)x - (f32)b->width * s / 2.0f), b->y - 7);
    gfxSetColourPacked(kc);
    gfxTextSetOffsetXColour(1, textColourGet(0x29), 1.0f);
    gfxSetQuadCorner1Y(s);
    gfxAppendText(b->str);
    gfxDrawEnd();
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}
void procFaceNameDraw(Banner* b) {
#if TARGET_PC
    fe10_menu_begin(b, b, FE10_SPEAKER);
#endif
    F_i(b);
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
