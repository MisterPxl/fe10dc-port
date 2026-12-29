#include "game/names.h"
#include "game/rF_8017F400/drawinl.h"
#pragma auto_inline off
extern "C" {
extern char lbl_8036D68C[];

typedef struct PmE { u8 flag; u8 alpha; u8 pad[2]; s16 x, y; s16 t; s16 fx, fy, tx, ty; } PmE;
#if TARGET_PC
typedef struct PmD {
    FE10_P32(void) arch;
    PmE e[2];
    u8 pad28[0x60];
    u8 mode; s8 cur; s8 last; u8 pad8B;
    s16 alpha; s16 dim; f32 k;
    u8 nlist; u8 nline; u8 pad96[2];
    FE10_P32(const char) list[12];
    u8 xC8[6];
    char line[5][0x40];
} PmD;
#else
typedef struct PmD {
    void* arch;
    PmE e[2];
    u8 pad28[0x60];
    u8 mode; s8 cur; s8 last; u8 pad8B;
    s16 alpha; s16 dim; f32 k;
    u8 nlist; u8 nline; u8 pad96[2];
    const char* list[12];
    u8 xC8[6];
    char line[5][0x40];
} PmD;
#endif
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern f32 easeValue(int, f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetColour(int, int, int, int);
extern void cursorArrowBounceDraw(int, int, int);
extern void captionLabelDraw(int, int, int, int, int, int, int);
extern void* chapterDataFind(int);
extern const char* chapterVictoryConditionGet(void*, int);
extern void textDrawWithShadowThunk(void*, int, int, int);
static inline void Pic(void) {
    s16 x = 0xE2;
    s16 y = 0x6E;
    gfxSetQuadCorner0(x, y, 0.0f, 0.0f);
    {
    s16 x2 = 0x24A;
    s16 y2 = 0x17C;
    gfxSetQuadCorner1(x2, y2, 360.0f, 270.0f);
    }
}
static inline void TI(PmD* d, int tile, u32 fl, f32 x, f32 y) {
    u8* p = textColourGet(1);
    GXColor2 c;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    {
    TexH** t = (TexH**)tplGetEntry(d->arch, tile);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(d->arch, tile, c, 0x11, fl, x, y, x + tw, y + th, 0.0f, 0.0f, tw, th);
    }
}
void trialMenuDrawNavi(void* proc) {
    int y;
    PmD* d;
    PmD* q;
    PmE* e;
    char* p2;
    int i;
    int mx;
    int yy;
    int w;
    char* s;
    int j2;
    int k;
    void* m;
    int j;
    int n;
    int j1;
#if TARGET_PC
    d = ((PmD*)fe10_p32(*(u32*)((u8*)proc + 0x30)));
#else
    d = *(PmD**)((u8*)proc + 0x30);
#endif
    if ((s8)d->mode == 0) {
        d->dim -= 0x1E;
        if (d->dim < 0) d->dim = 0;
        d->k -= 0.2f;
        if (d->k < 0.0f) d->k = 0.0f;
    }
    if ((int)d->mode == 1) {
        d->dim += 0x1E;
        if (d->dim > 0x80) d->dim = 0x80;
        d->k += 0.2f;
        if (d->k > 1.0f) d->k = 1.0f;
    }
    d->alpha += 0x14;
    if (d->alpha > 0xFF) d->alpha = 0xFF;
    e = d->e;
    for (i = 0; i < 2; i++, e++) {
        if (e->t > 0) {
            e->t--;
            k = 4 - e->t;
            n = 4;
            e->x = easeValue(n, e->fx, e->tx, k, n);
            e->y = easeValue(n, e->fy, e->ty, k, n);
        }
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    if (d->last != -1) {
        gfxStateBegin();
        gfxStateLoadSheetTexture(d->arch, d->last + 4, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        Pic();
        gfxSetAlpha(0xFF);
        gfxDrawEnd();
    }
    gfxDepthAddInState(-1.0f);
    gfxStateBegin();
    gfxStateLoadSheetTexture(d->arch, d->cur + 4, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    Pic();
    gfxSetAlpha((u8)d->alpha);
    gfxDrawEnd();
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    {
    q = d;
    j = 0;
    yy = 0x78;
    for (; j < d->nlist; j++) {
        textDrawFormattedSized(1.0f, 0.0f, 0x38, yy, 1, 1, 0, messageTextResolve(q->list[0]));
        q = (PmD*)((u8*)q + 4);
        yy += 0x18;
    }
    }
    gfxDepthAddInState(1.0f);
    gfxDepthAddInState(-5.0f);
    if (d->e[0].flag != 0) {
        cursorArrowBounceDraw(d->e[0].x, d->e[0].y, d->e[0].alpha);
        captionLabelDraw(d->e[0].x + 0x50, d->e[0].y + 0xE, 0xA0, 0x17, 0x19, 0x64, d->e[0].alpha);
    }
    gfxDepthAddInState(-5.0f);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
    gfxSetQuadCorner1(604.0f, 448.0f, 0.0f, 0.0f);
    gfxSetColour(0, 0, 0, (u8)d->dim);
    gfxDrawEnd();
    gfxDepthAddInState(-1.0f);
    gfxDepthAddInState(-2.0f);
    TI(d, 0, 0, 23.0f, 18.0f);
    gfxDepthAddInState(-1.0f);
    TI(d, 1, 0, 39.0f, 26.0f);
    gfxDepthAddInState(2.0f);
    gfxDepthAddInState(-1.0f);
    TI(d, 2, 0, 0.0f, 47.0f);
    TI(d, 2, 1, 304.0f, 47.0f);
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    if ((s8)d->mode == 0) {
        textDrawFormattedSized(1.0f, 0.0f, 0xF0, 0x3D, 2, 0, 0, messageTextResolve(lbl_8036D68C));
    }
    if ((int)d->mode == 1) {
        textDrawFormattedSized(1.0f, 0.0f, 0x8C, 0x3D, 2, 0, 0, messageTextResolve(lbl_8036D68C + 0x10));
        textDrawFormattedSized(1.0f, 0.0f, 0x1C2, 0x3D, 2, 0, 0, messageTextResolve(lbl_8036D68C + 0x1C));
        textDrawFormattedSized(1.0f, 0.0f, 0x1FE, 0x3D, 2, 0, 0, messageTextResolve(lbl_8036D68C + 0x24));
    }
    gfxDepthAddInState(2.0f);
    gfxDepthAddInState(-5.0f);
    if (d->e[1].flag != 0) {
        cursorArrowBounceDraw(d->e[1].x, d->e[1].y, d->e[1].alpha);
        captionLabelDraw(d->e[1].x + 0x1C, d->e[1].y + 0xC, 0x50, 0x18, 0x19, 0x4B, d->e[1].alpha);
    }
    gfxDepthAddInState(8.0f);
    if (0.0f != d->k) {
        gfxStateBegin();
        transformSetTranslateScale(304.0f, 244.0f, 50.0f, d->k);
        gfxStateEnd();
        {
        int tx = -0xE8, ty = -0x88;
        TI(d, 3, 0, tx, ty);
        }
        gfxDepthAddInState(-1.0f);
        { s16 w1; w1 = textWidthEscaped(messageTextResolve(d->list[*(s16*)((u8*)d + 6)]), -1, 1.0f);
        textDrawFormattedSized(1.0f, 0.0f, -6 - w1 / 2, -0x68, 2, 0, 0, messageTextResolve(d->list[*(s16*)((u8*)d + 6)])); }
        m = chapterDataFind(*((u8*)d + 0xC8 + *(s16*)((u8*)d + 6)) + 0x5B);
        if (chapterVictoryConditionGet(m, 0) != 0) textDrawFormattedSized(1.0f, 0.0f, -0x50, -0x42, 2, 0, 0, messageTextResolve(chapterVictoryConditionGet(m, 0)));
        if (chapterVictoryConditionGet(m, 1) != 0) textDrawFormattedSized(1.0f, 0.0f, 0x28, -0x42, 2, 0, 0, messageTextResolve(chapterVictoryConditionGet(m, 1)));
        s = (char*)d + 0xCE;
        mx = 0;
        {
        p2 = s;
        j1 = 0;
        for (; j1 < d->nline; p2 += 0x40, j1++) {
            w = textWidthEscaped(p2, -1, 1.0f);
            if (w > mx) mx = w;
        }
        }
        mx = 0x1D0 - mx;
        n = -0xE8;
        j2 = 0;
        y = -0x16;
        for (; j2 < d->nline; s += 0x40, y += 0x18, j2++) {
            textDrawFormattedSized(1.0f, 0.0f, 0.5f * mx + n, y, 0xF, 0, 0, s);
        }
        gfxDepthAddInState(1.0f);
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 50.0f, 1.0f);
    gfxStateEnd();
    textDrawWithShadowThunk((u8*)d + 0x28, 0xFF, 0xFF, 0);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

#if TARGET_PC
extern FE10_PROTO void timeDecompose(long long, p32arg, u32*, u32*);
#else
extern void timeDecompose(u32, u32, u32*, u32*, u32*);
#endif
extern u8* saveSystemBlockAddress(void);
extern u8 lbl_803CAB38[];
extern u32 chapterGradeByTurns(void*);
extern u32 chapterGradeByLosses(void*);
extern u32 chapterGradeFromKills(void*);
extern u32 chapterGradeOverall(void*);
extern const char* fn_800D0864_x(const char*);
#if TARGET_PC
typedef struct TrD { u8 pad[8]; u32 tlo, thi; FE10_P32(void) arch; } TrD;
#else
typedef struct TrD { u8 pad[8]; u32 tlo, thi; void* arch; } TrD;
#endif
#define T1(col, sc, X, Y, ...) textDrawFormattedSized(sc, 0.0f, X, Y, col, 1, 0, __VA_ARGS__)
static inline void Rate(const char* key, u32 v, f32 x, f32 y) {
    textDrawFormattedSized(1.2f, 0.0f, x + textWidthEscaped(messageTextResolve(key), -1, 1.0f) + 32.0f, y, 6, 1, 0, lbl_8036D68C + 0x241, v);
}
static inline void TI0(TrD* d, f32 x, f32 y) {
    GXColor2 c = mk(textColourGet(1), 0xFF);
    TexH** t = (TexH**)tplGetEntry(d->arch, 0);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(d->arch, 0, c, 0x11, 0, x, y, x + tw, y + th, 0.0f, 0.0f, tw, th);
}
}
