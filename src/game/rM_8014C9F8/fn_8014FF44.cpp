#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* Message log draw, messageLogWindowDraw. */
/* Message log: load a script into the text ring, messageLogBuildFromText. */
#include "game/rM_8014C9F8/types.h"
struct Color { u8 r,g,b,a; };
#if TARGET_PC
struct Msg {
    char names[0x10][0x20]; /* 0x0000 */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;        /* 0x4200 */
    int last;       /* 0x4204 */
    char cur[0x18]; /* 0x4208 */
    u8 pad4220[0xC];
    int cnt;        /* 0x422C */
    int line;       /* 0x4230 */
    int col;        /* 0x4234 */
    u8 fresh;       /* 0x4238 */
    u8 pad4239;
    s16 h423A;      /* 0x423A */
    s16 scroll;     /* 0x423C */
    s8 dir;         /* 0x423E */
    s8 speed;       /* 0x423F */
    s16 alpha;      /* 0x4240 */
    s16 dalpha;     FE10_P32(void) obj;      /* 0x4244 */
    u8 b4248;       /* 0x4248 */
};
#else
struct Msg {
    char names[0x10][0x20]; /* 0x0000 */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;        /* 0x4200 */
    int last;       /* 0x4204 */
    char cur[0x18]; /* 0x4208 */
    u8 pad4220[0xC];
    int cnt;        /* 0x422C */
    int line;       /* 0x4230 */
    int col;        /* 0x4234 */
    u8 fresh;       /* 0x4238 */
    u8 pad4239;
    s16 h423A;      /* 0x423A */
    s16 scroll;     /* 0x423C */
    s8 dir;         /* 0x423E */
    s8 speed;       /* 0x423F */
    s16 alpha;      /* 0x4240 */
    s16 dalpha;     /* 0x4242 */
    void* obj;      /* 0x4244 */
    u8 b4248;       /* 0x4248 */
};
#endif
#if TARGET_PC
struct CE { FE10_P32(const char) key; int col; };
#else
struct CE { const char* key; int col; };
#endif
struct CT { CE e[0x2F]; };
extern "C" {
extern char lbl_80369FE8[];
extern CT lbl_80369E70;
extern Color lbl_80386D90[];
extern void messageLogSetScissor(void);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxDrawEnd(void);
extern void gfxSetAlphaScale(u8);
extern void gfxStateLoadTexture(void*, int);
extern void gfxSetQuadCorners(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void (*)(void), void*);
#endif
extern void gfxSetQuadPos(f32, f32);
extern Color* textColourGet(int);
extern void gfxSetColourPacked(Color);
extern char* fn_80291314(const char*, int);
extern int fn_80290DDC(char*, const char*, ...);
extern void gfxAppendText(const char*);
extern void gfxClearStateCallback(void);
extern void scrollbarSetAlpha(void*, int);
extern void scrollbarSetScrollRow(void*, int);
extern void scrollGaugeDraw(void*);
extern int fn_80291188(const char*, const char*);
extern char* portraitNameForKey(const char*);
#if TARGET_PC
extern FE10_PROTO void renderTextureLoadFromTable(p32arg, p32arg, int, int);
#else
extern void renderTextureLoadFromTable(int, int, int, int);
#endif
extern int textWidthEscaped(const char*, int, f32);
extern void gfxSetQuadCorner1Y(f32);
#define LINE(m, n) ((m)->lines[((n) + 0x100) & 0xFF])

static inline int FindCol(CT& t, const char* s) {
    if (s == 0) {
        return -1;
    }
    CE* e;
    for (e = t.e; e->key; e++) {
        if (fn_80291188(s, e->key) == 0) {
            return e - t.e;
        }
    }
    return -1;
}

void messageLogWindowDraw(Msg* m) {
    
    int i;
    char* s;
    int y;
    int k;
    int d;
    f32 w;
    
    m->alpha += m->dalpha;
    if (m->alpha > 0xFF) {
        m->alpha = 0xFF;
    }
    if (m->alpha < 0) {
        m->alpha = 0;
    }
#if TARGET_PC
    fe10_menu_begin(m, m, FE10_MESSAGE_LOG);
#endif
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 17.0f, 1.0f);
    gfxStateLoadTexture(NULL, 0x10);
    gfxSetAlphaScale(m->alpha);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorners(16.0f, 43.0f, 592.0f, 434.0f);
    gfxSetColour(0, 0, 0, 0xE0);
    gfxDrawEnd();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 16.0f, 1.0f);
    gfxStateLoadTexture(NULL, 0x13);
    gfxSetStateCallback(messageLogSetScissor, NULL);
    gfxStateEnd();
    for (i = 0; i < 0x13; i++) {
        int n = m->line - i - m->scroll / 25;
        if (n < 0) {
            break;
        }
        s = LINE(m, n);
        y = m->scroll % 25 + (0x191 - i * 25);
        if (s[0] == '-') {
            if (s[1] == 'F') {
                CT t = lbl_80369E70;
                char buf[0x1C];
                k = FindCol(t, s + 3);
                if (k >= 0) {
                    gfxStateBegin();
                    renderTextureLoadFromTable(*(int*)(m->pad4220 + 8), k, 0, 0x10);
                    gfxStateEnd();
                    gfxDrawBegin(1);
                    gfxSetQuadRect(48.0f, y + 0x16, 64.0f, 64.0f);
                    gfxDrawEnd();
                    gfxStateBegin();
                    gfxStateLoadTexture(NULL, 0x13);
                    gfxStateEnd();
                }
                fn_80290DDC(buf, lbl_80369FE8 + 0x11, fn_80291314(s, '*') + 1);
                w = 0.4f * (f32)textWidthEscaped(portraitNameForKey(buf), -1, 1.0f);
                gfxDrawBegin(5);
                gfxSetQuadPos(80.0f - w, y + 0x56);
                gfxSetColourPacked(*textColourGet(0xD));
                gfxSetQuadCorner1Y(0.8f);
                gfxAppendText(portraitNameForKey(buf));
                gfxDrawEnd();
            }
        } else {
            d = 0;
#if TARGET_PC   /* the text starts with "#F01" (font 1): characters, not a host number */
            if (fe10_ld32(s + 1) == 0x23463031)
#else
            if (*(u32*)(s + 1) == 0x23463031)
#endif
            {
                d = -4;
            }
            gfxDrawBegin(6);
            gfxSetColourPacked(lbl_80386D90[(s8)s[0] - 0x30]);
            gfxSetQuadPos(128.0f, y + d);
            gfxAppendText(s + 1);
            gfxDrawEnd();
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    if (m->obj != NULL) {
        scrollbarSetAlpha(m->obj, (u8)m->alpha);
        scrollbarSetScrollRow(m->obj, m->h423A - m->scroll);
        scrollGaugeDraw(m->obj);
    }
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
