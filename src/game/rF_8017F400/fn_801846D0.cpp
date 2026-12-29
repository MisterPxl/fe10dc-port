#include "game/names.h"
/* achieveScreenDrawTotal: per-chapter score list. */
#include "game/rF_8017F400/types.h"
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "%6d";
    p[1] = "MS_ACH_GOUKEI";
    p[2] = "P";
}
typedef struct TexH { u16 x0, x2; } TexH;
extern void* tplGetEntry(void*, int);
extern u8* textColourGet(int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxSetRgbScale(int);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void tplEntryQuadDraw(void* a, int b, GXColor c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern void gfxDrawBegin(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxSetColourPacked(GXColor);
extern void drawStateQuadFinish(int);
extern void gfxSetQuadCorner1Y(f32);
extern void gfxAppendText(const char*);
extern int widescreenFlagGet(void);
extern int fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
typedef struct BoxD { u8 pad[0x38]; int x38[5]; int x4c; u8 pad50[0x60-0x50]; FE10_P32(void) arch; } BoxD;
#else
typedef struct BoxD { u8 pad[0x38]; int x38[5]; int x4c; u8 pad50[0x60-0x50]; void* arch; } BoxD;
#endif
typedef struct BD { u8 pad[0x124]; int n; } BD;
extern BD* achieveStateAddr(void);
#if TARGET_PC
extern FE10_PROTO const char* achieveEntryTextAt(p32arg, int);
#else
extern const char* achieveEntryTextAt(BD*, int);
#endif
extern void textDrawPulsedAt(int, const char*, f32, f32);
extern char* messageTextResolve(const char*);
extern void gfxTextSetOffsetXColour(int, void*, f32);
static inline GXColor mk(const u8* p, u8 a) { GXColor c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = a; return c; }
static inline void DrawC(void* arch, int tile, GXColor c, f32 x, f32 y, f32 w, f32 h) {
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(arch, tile, c, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void Tile(void* arch, int tile, f32 x, f32 y) {
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    DrawC(arch, tile, mk(textColourGet(1), 0xFF), x, y, w, h);
}
static inline void Num(int v, int x, int y) {
    char buf[0x10];
    fn_80290DDC(buf, "%6d", v);
    gfxSelectScreenMatrix();
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    gfxSetColour(0, 0x61, 0, 0xff);
    gfxTextSetOffsetXColour(1, textColourGet(0x2a), 2.0f);
    gfxAppendText(buf);
    gfxDrawEnd();
}
void achieveScreenDrawTotal(BoxD* p, f32 x, f32 y) {
    /*P*/
    BD* d;
    int i;
    int ofs;
    f32 ry;
    /*E*/
    d = achieveStateAddr();
    gfxDepthAddInState(-1.0f);
    Tile(p->arch, 1, x, y);
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    for (i = 0; i < d->n; i++) {
        ry = 84.0f + y + i * 0x20;
        textDrawPulsedAt(8, achieveEntryTextAt(d, i), 40.0f + x, ry);
        if (widescreenFlagGet() == 0) Num(p->x38[i], 380.0f + x, ry);
        else Num(p->x38[i], 395.0f + x, ry);
    }
    textDrawPulsedAt(8, messageTextResolve("MS_ACH_GOUKEI"), 324.0f + x, 264.0f + y);
    if (widescreenFlagGet() == 0) Num(p->x4c, 380.0f + x, 264.0f + y);
    else Num(p->x4c, 395.0f + x, 264.0f + y);
    textDrawPulsedAt(8, "P", 464.0f + x, 264.0f + y);
    gfxDepthAddInState(2.0f);
}
}
