#include "game/names.h"
/* achieveScreenDraw, achieveScreenSetup: achievement window draw and init. */
#include "game/rF_8017F400/types.h"
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "%6d";
    p[1] = "MS_ACH_GOUKEI";
    p[2] = "P";
    p[3] = "window/achieve/achieve";
    p[4] = ".cms";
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
typedef struct BD { u8 pad[0x100]; int x100[9]; int n; } BD;
#if TARGET_PC
typedef struct BP { u8 pad[0x30]; int st; int t; int cur[6]; int x50; s16 inc[6]; u8 pad60[0x60-0x60]; FE10_P32(void) arch; } BP;
#else
typedef struct BP { u8 pad[0x30]; int st; int t; int cur[6]; int x50; s16 inc[6]; u8 pad60[0x60-0x60]; void* arch; } BP;
#endif
extern void gfxClearStateCallback(void);
extern void pathBuildLanguage(const char*, const char*, char*);
extern int fileTableIsReady(const char*);
extern void filePreloadByName(const char*, int);
extern void tplLoadAndBind(void*, const char*);
extern void achieveScreenDrawTotal(BP*, f32, f32);
extern void panelFrameDraw(BP*, f32, f32);
extern BD* achieveStateAddr(void);
extern int achievementWorthTotal(BD*);
extern int achievementWorthTotalWithExtra(BD*);
extern void soundFinishAllVoices(f32);
extern double fn_80295CF0(double);
static inline void Sprite(void* arch, int tile, f32 x, f32 y, f32 w, f32 h) {
    u8* p = textColourGet(1);
    GXColor c;
    TexH** t;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    t = (TexH**)tplGetEntry(arch, tile);
    {
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(arch, tile, c, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
    }
}
static inline void Tile(void* arch, int tile, f32 x, f32 y) {
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 h, w;
    w = (*t)->x2;
    h = (*t)->x0;
    Sprite(arch, tile, x, y, w, h);
}
void achieveScreenDraw(BP* p) {
    char path[0x80];
    pathBuildLanguage("window/achieve/achieve", ".cms", path);
    if (fileTableIsReady(path)) {
        if (p->arch == 0) tplLoadAndBind(&p->arch, path);
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 30.0f, 1.0f);
        gfxSetAlphaScale(0xff);
        gfxClearStateCallback();
        gfxStateEnd();
        Tile(p->arch, 0, 0.0f, 0.0f);
        achieveScreenDrawTotal(p, 48.0f, 25.0f);
        panelFrameDraw(p, 246.0f, 356.0f);
        gfxStateBegin();
        gfxSetAlphaScale(0xff);
        gfxStateEnd();
    }
}
void achieveScreenSetup(BP* p) {
    /*P*/
    int i;
    BD* d;
    /*E*/
    char path[0x80];
    d = achieveStateAddr();
    soundFinishAllVoices(1000.0f);
    p->arch = 0;
    p->st = 0;
    p->t = 0;
    for (i = 0; i < 6; i++) {
        p->cur[i] = 0;
        p->inc[i] = (int)fn_80295CF0(d->x100[i]);
        if (p->inc[i] < 1) p->inc[i] = 1;
    }
    p->x50 = achievementWorthTotalWithExtra(d) - achievementWorthTotal(d);
    pathBuildLanguage("window/achieve/achieve", ".cms", path);
    filePreloadByName(path, 0);
}
}
