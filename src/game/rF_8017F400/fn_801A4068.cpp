#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
/* (not force_active, and a name of its own: MWLD strips it, and the global name does not clash with the
   other files' StringPool scaffolding in the link) */
#pragma push
#pragma force_active off
void StringPool_801A4068(const char** p) {
    p[0] = "%7d"; p[1] = "%s%s %s%s"; p[2] = "MD_TOMAP"; p[3] = "MD_LEADER"; p[4] = "MD_CUR"; p[5] = "MD_RTN";
}
#pragma pop
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
#if TARGET_PC
typedef struct OData {
    u8 p0[8]; s8 x8; u8 p9; s16 xA; FE10_P32(void) arch; u8 p10[0x310]; FE10_P32(void) x320; int x324; s16 x328, x32A, x32C, x32E, x330, x332;
    u8 p334[4]; u8 x338; u8 x339; u8 p33A[6]; s16 x340;
} OData;
#else
typedef struct OData {
    u8 p0[8]; s8 x8; u8 p9; s16 xA; void* arch; u8 p10[0x310]; void* x320; int x324; s16 x328, x32A, x32C, x32E, x330, x332;
    u8 p334[4]; u8 x338; u8 x339; u8 p33A[6]; s16 x340;
} OData;
#endif
extern OData* lbl_804CB964;
extern u8 lbl_803CAB38[];
extern int timeCycleMs(int, int);
extern double fn_80295940(double);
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
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern const char* messageTextResolve(const char*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(u8);
extern f32 easeValue(int a, f32 x, f32 y, f32 t, f32 d);
extern void jyokyoMapOverviewDraw(u8, f32, f32);
extern void labelTripleDraw(f32, f32);
extern int gameDataMoneyGet(u8*);
extern void playTimeDraw(f32, f32);
extern void playthroughMarksDraw(f32, f32);
extern void jyokyoPartyPanelsDraw(void);
#if TARGET_PC
extern FE10_PROTO char * controlGlyphA(void);
extern FE10_PROTO char * controlGlyphB(void);
extern FE10_PROTO char * controlGlyphBar(void);
#else
extern int controlGlyphA(void);
extern int controlGlyphB(void);
extern int controlGlyphBar(void);
#endif
extern int fn_80290DDC(char*, const char*, ...);
extern void textDrawWithShadowThunk(char*, int, int, int);
extern void cursorArrowBounceDraw(int, int, int);
extern void chapterConditionsDraw(f32, f32);
extern void jyokyoModelDraw(f32, f32);

static inline void Bg(int tile, f32 x, f32 y, f32 sx, f32 sy) {
    C4 t;
    C4 c;
    const u8* cp = textColourGet(1);
    c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = 0xFF;
    TexH* q = *(TexH**)tplGetEntry(lbl_804CB964->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(lbl_804CB964->arch, tile, &t, 0x11, 0, x, y, tw * sx + x, th * sy + y, x, y, tw, th);
}

static inline int Mode(void) { return *(u8*)&lbl_804CB964->x8; }
static inline void Win(f32 v, f32 k) { }
void jyokyoScreenDraw(void) {
    char buf[0x80];
    lbl_804CB964->x340 = (int)(126.0f * (f32)fn_80295940(3.141592f * (2.0f * (f32)timeCycleMs(0, 1000)) / 1000.0f) + 128.0f);
    gfxStateBegin();
    gfxSetAlphaScale(lbl_804CB964->x338);
    transformSetTranslateScale(0.0f, 0.0f, 150.0f, 1.0f);
    gfxStateEnd();
    Bg(0, 0.0f, 0.0f, 1.0f, 1.0f);
    lbl_804CB964->x339 = (int)easeValue(0, 0.0f, 255.0f, lbl_804CB964->xA, 6.0f);
    jyokyoMapOverviewDraw(0xFF - ((u32)lbl_804CB964->x339 >> 1), 242.0f, 72.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF - lbl_804CB964->x339);
    gfxStateEnd();
    gfxStateBegin();
    gfxSetAlphaScale(lbl_804CB964->x338);
    gfxStateEnd();
    labelTripleDraw(0.0f, 0.0f);
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    textDrawFormattedSized(0.8f, 0.0f, 0x148, 0x180, 1, 1, 0, "%7d", *(s16*)(lbl_803CAB38 + 0x12));
    textDrawFormattedSized(0.8f, 0.0f, 0x1E8, 0x180, 1, 1, 0, "%7d", gameDataMoneyGet(lbl_803CAB38));
    gfxDepthAddInState(1.0f);
    playTimeDraw(472.0f, 28.0f);
    playthroughMarksDraw(377.0f, 54.0f);
    jyokyoPartyPanelsDraw();
    switch (lbl_804CB964->x8) {
    case 0: case 1:
        fn_80290DDC(buf, "%s%s %s%s", controlGlyphB(), messageTextResolve("MD_TOMAP"), controlGlyphA(), messageTextResolve("MD_LEADER"));
        break;
    case 2: case 3:
        fn_80290DDC(buf, "%s%s %s%s", controlGlyphBar(), messageTextResolve("MD_CUR"), controlGlyphB(), messageTextResolve("MD_RTN"));
        break;
    }
    gfxDepthAddInState(-8.0f);
    textDrawWithShadowThunk(buf, 0xFF, 0xFF, 0);
    gfxDepthAddInState(8.0f);
    if (Mode() == 2) {
        gfxDepthAddInState(-50.0f);
        if (lbl_804CB964->x320) {
            if (lbl_804CB964->x324 > 0) {
                int k = 6;
                int t;
                lbl_804CB964->x324--;
                t = k - lbl_804CB964->x324;
                lbl_804CB964->x328 = (int)easeValue(4, lbl_804CB964->x32C, lbl_804CB964->x330, t, k);
                lbl_804CB964->x32A = (int)easeValue(4, lbl_804CB964->x32E, lbl_804CB964->x332, t, k);
            }
            cursorArrowBounceDraw(lbl_804CB964->x328, lbl_804CB964->x32A, 1);
        }
        gfxDepthAddInState(50.0f);
    }
    if (lbl_804CB964->x8 != 0) {
        gfxDepthAddInState(-25.0f);
        gfxStateBegin();
        gfxSetAlphaScale(lbl_804CB964->x339);
        gfxStateEnd();
        { f32 v = easeValue(4, -100.0f, 0.0f, lbl_804CB964->xA, 6.0f); chapterConditionsDraw(252.0f, 17.0f + v); }
        { f32 v = easeValue(4, 100.0f, 0.0f, lbl_804CB964->xA, 6.0f); jyokyoModelDraw(252.0f, 219.0f + v); }
        gfxStateBegin();
        gfxSetAlphaScale(lbl_804CB964->x338);
        gfxStateEnd();
        gfxDepthAddInState(25.0f);
    }
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}
}
