#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "MIR_NAVI_SELECT"; p[1] = "\x81H\x81H\x81H\x81H\x81H\x81H";
}
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
#if TARGET_PC
typedef struct IEnt { FE10_P32(void) a; FE10_P32(const char) b; } IEnt;
#else
typedef struct IEnt { void* a; const char* b; } IEnt;
#endif
#if TARGET_PC
typedef struct IG {
    FE10_P32(void) res0; FE10_P32(void) res4; FE10_P32(void) res8; int xC;
    s16 x10, x12, x14, x16, x18, x1A, x1C, x1E;
    u8 x20; u8 pad21; s16 x22; f32 x24; s16 x28, x2A, x2C, x2E;
    FE10_P32(IEnt) x30; char x34[0x60]; FE10_P32(void) x94;
} IG;
#else
typedef struct IG {
    void* res0; void* res4; void* res8; int xC;
    s16 x10, x12, x14, x16, x18, x1A, x1C, x1E;
    u8 x20; u8 pad21; s16 x22; f32 x24; s16 x28, x2A, x2C, x2E;
    IEnt* x30; char x34[0x60]; void* x94;
} IG;
#endif
extern IG* lbl_804CB94C;
extern s8 lbl_804CB950;
extern s16 lbl_804CB958[4];
extern void illustRoomScissorSetRect(void* p, void* arg);
extern f32 easeValue(int a, f32 x, f32 y, f32 t, f32 d);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void* tplGetEntry(void*, int);
extern const u8* textColourGet(int);
#if TARGET_PC
extern FE10_PROTO void tplEntryQuadDraw(void* a, int b, fe10_rgba, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_801BC88C(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) tplEntryQuadDraw(a0, a1, *(const fe10_rgba*)(a2), a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)  /* FE10_PROTO */
#else
extern void tplEntryQuadDraw(void* a, int b, C4* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
#endif
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxClearStateCallback(void);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void (*)(void*, void*), s16*);
#endif
extern const char* messageTextResolve(const char*);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxDrawEnd(void);
extern void windowFrameDrawFull(f32, f32, f32, f32);
extern void infoCardFrameDraw(int, int, int, int);
extern u32 dictionaryFlagTest(void*);
extern void** glossaryPersonEntryFindByFlagName(void*);
extern void* residentSymbolFind(void*);
extern const char* personDisplayName(void*);
extern int widescreenFlagGet(void);
extern void cursorArrowBounceDraw(int, int, int);
extern void captionLabelDraw(int, int, int, int, int, int, int);
extern void textDrawWithShadowThunk(char*, int, int, int);
extern void scrollbarSetRect(void*, int, int, int);
extern void scrollbarSetScrollRow(void*, int);
extern void scrollbarSetTotalRows(void*, int);
extern void scrollbarSetPageRows(void*, int);
extern void scrollbarSetDepth(void*, f32);
extern void scrollGaugeDraw(void*);

static inline void Spr(int tile, f32 x, f32 y) {
    C4 c;
    C4 t;
    const u8* cp = textColourGet(1);
    c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = 0xFF;
    TexH* q = *(TexH**)tplGetEntry(lbl_804CB94C->res0, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(lbl_804CB94C->res0, tile, &t, 0x11, 0, x, y, x + tw, y + th, 0.0f, 0.0f, tw, th);
}
static inline int Rows(IG* g) {
    int r = g->x20 / 3;
    if (g->x20 % 3 > 0) r++;
    return r;
}

void illustRoomDrawNavi(void) {
    IG* g = lbl_804CB94C;
/*P*/
    int y;
    int t;
    const char* s;
    int i;
    int h;
    int x;
    int idx;
    u16 w;
    u16 hh;
    int off;
    IEnt* ents;
    int o;
/*E*/
    if (g->x16 > 0) {
        int k = 4;
        g->x16--;
        t = k - lbl_804CB94C->x16;
        lbl_804CB94C->x12 = (int)easeValue(k, lbl_804CB94C->x18, lbl_804CB94C->x1C, t, k);
        lbl_804CB94C->x14 = (int)easeValue(k, lbl_804CB94C->x1A, lbl_804CB94C->x1E, t, k);
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    Spr(0, 0.0f, 0.0f);
    gfxDepthAddInState(-1.0f);
    if (lbl_804CB94C->xC & 2) {
        if (!lbl_804CB950) lbl_804CB950 = 1;
        h = g->x22;
        lbl_804CB958[0] = 0;
        lbl_804CB958[1] = 0x98;
        lbl_804CB958[2] = 0x260;
        lbl_804CB958[3] = h - 0x2E;
        if (g->x2C > 0) {
            g->x2C--;
            g->x24 = easeValue(0, g->x28, g->x2A, g->x2E - g->x2C, g->x2E);
        }
        Spr(2, 0.0f, 62.0f);
        gfxDepthAddInState(-1.0f);
        s = messageTextResolve("MIR_NAVI_SELECT");
        gfxSelectScreenMatrix();
        textDrawFormattedSized(0.8f, 0.0f, 0x130 - textWidthEscaped(s, -1, 0.8f) / 2, 0x43, 0x3E, 0, 0, s);
        Spr(1, 17.0f, 14.0f);
        gfxDepthAddInState(-1.0f);
        gfxStateBegin();
        gfxStateLoadTexture(0, 0x12);
        gfxStateEnd();
        gfxDrawBegin(1);
        {
        int a = 0x3F, b = 0x82, c = 0x1E2;
        gfxSetQuadRect(a, b, c, h - 4);
        }
        gfxSetColour(0, 0, 0, 0x99);
        gfxDrawEnd();
        gfxDepthAddInState(-1.0f);
        {
        int a = 0x3B, b = 0x80, c = 0x1EA;
        windowFrameDrawFull(a, b, c, h);
        }
        {
        int k3 = 3;
        int y0 = 0x98;
        for (i = 0; i < 0x1B; i++) {
            idx = (int)((f32)k3 * (g->x24 - 1.0f) + (f32)i);
            if (idx < 0 || idx >= g->x20) continue;
            ents = g->x30;
            o = idx * 8;
#if TARGET_PC
            if (((void*)fe10_p32(*(u32*)((u8*)ents + o))) == 0) break;
#else
            if (*(void**)((u8*)ents + o) == 0) break;
#endif
            x = (s16)((idx % 3) * 0x92 + 0x4D);
            y = (int)(28.0f * ((f32)(idx / 3) - g->x24) + (f32)y0);
            gfxStateBegin();
            gfxSetStateCallback(illustRoomScissorSetRect, lbl_804CB958);
            gfxStateEnd();
            infoCardFrameDraw(x + 6, (s16)y + 0x14, 0x7E, 0x80);
            gfxDepthAddInState(-5.0f);
            gfxSelectScreenMatrix();
#if TARGET_PC
            if (dictionaryFlagTest(((void*)fe10_p32(*(u32*)((u8*)ents + o)))) == 1)
#else
            if (dictionaryFlagTest(*(void**)((u8*)ents + o)) == 1)
#endif
            {
#if TARGET_PC
                textDrawFormattedSized(1.0f, 0.0f, x + 0xC, y, 1, 1, 0, personDisplayName(residentSymbolFind(fe10_p32(fe10_ld32(glossaryPersonEntryFindByFlagName(((void*)fe10_p32(*(u32*)((u8*)ents + o))))))))   /* Dict14.name: big-endian */);
#else
                textDrawFormattedSized(1.0f, 0.0f, x + 0xC, y, 1, 1, 0, personDisplayName(residentSymbolFind(*glossaryPersonEntryFindByFlagName(*(void**)((u8*)ents + o)))));
#endif
            } else {
                textDrawFormattedSized(1.0f, 0.0f, x + 0xC, y, 0, 1, 0, "\x81H\x81H\x81H\x81H\x81H\x81H");
            }
            gfxDepthAddInState(5.0f);
            gfxStateBegin();
            gfxClearStateCallback();
            gfxStateEnd();
        }
        }
        gfxDepthAddInState(3.0f);
    }
    if (lbl_804CB94C->xC & 4) {
        C4 c;
        TexH* q = *(TexH**)tplGetEntry(lbl_804CB94C->res4, 0);
        w = q->x2;
        hh = q->x0;
        off = widescreenFlagGet() ? 0x66 : 0x28;
        {
        const u8* cp = textColourGet(1);
        c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = cp[3];
        tplEntryQuadDraw(lbl_804CB94C->res4, 0, &c, 0x11, 0, off, 24.0f, off + w, hh + 0x18, 0.0f, 0.0f, w, hh);
        }
    }
    if (lbl_804CB94C->xC & 1) {
        gfxDepthAddInState(-10.0f);
        cursorArrowBounceDraw(lbl_804CB94C->x12, lbl_804CB94C->x14, 1);
        gfxDepthAddInState(5.0f);
        captionLabelDraw(lbl_804CB94C->x12 + 0x45, lbl_804CB94C->x14 + 0xE, 0x88, 0x17, 0x19, 0x4B, 1);
        gfxDepthAddInState(-5.0f);
        gfxDepthAddInState(10.0f);
    }
    if (lbl_804CB94C->x34[0]) textDrawWithShadowThunk(lbl_804CB94C->x34, 0xFF, 0xFF, 0);
    gfxDepthAddInState(1.0f);
    {
    IG* d = lbl_804CB94C;
    if (d->xC & 2) {
        if (Rows(g) > 7) {
            scrollbarSetRect(d->x94, 0x20F, 0x88, 0xE0);
            scrollbarSetScrollRow(lbl_804CB94C->x94, (int)g->x24);
            scrollbarSetTotalRows(lbl_804CB94C->x94, Rows(g));
            scrollbarSetPageRows(lbl_804CB94C->x94, 7);
            scrollbarSetDepth(lbl_804CB94C->x94, 95.0f);
            scrollGaugeDraw(lbl_804CB94C->x94);
        }
    }
    }
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}
}
