#include "game/names.h"
#include "game/rG_800A3D88/types.h"
extern "C" {
#if TARGET_PC
struct Rec { int x, y, w, h; u32 color; u8 mtx[0x30]; FE10_P32(void) res; int idx; int prio; u8 flag; u8 p51[3]; };
#else
struct Rec { int x, y, w, h; u32 color; u8 mtx[0x30]; void* res; int idx; int prio; u8 flag; u8 p51[3]; };
#endif
extern Rec lbl_803E5130[];
extern int lbl_804CB6C8;
extern const f32 lbl_804CD560, lbl_804CD568;
#if TARGET_PC
struct FD { FE10_BP32(void) res; u8 p4[0x1E]; FE10_BES16 m22; };   /* face data record: big-endian file data */
#else
struct FD { void* res; u8 p4[0x1E]; s16 m22; };
#endif
#if TARGET_PC
struct FX { u8 p[0x30]; FE10_P32(void) m30; FE10_P32(FD) m34; u8 p38[0x10]; u32 m48; };
#else
struct FX { u8 p[0x30]; void* m30; FD* m34; u8 p38[0x10]; u32 m48; };
#endif
#if TARGET_PC   /* face data record: big-endian file data */
struct FR { u8 p[0x2C]; FE10_BES16 m2c; };
#else
struct FR { u8 p[0x2C]; s16 m2c; };
#endif
void gfxStateBegin();
void gfxStateEnd();
#if TARGET_PC
FE10_PROTO void renderTextureLoadFromTable(void*, p32arg, int, int);
#else
void renderTextureLoadFromTable(void*, int, int, int);
#endif
void gfxSetAlphaScale(int);
void* sheetCacheAcquire(void*);
void sheetCacheRelease(void*);
void gfxDrawBegin(int);
void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxSetQuadUvRect(f32, f32, f32, f32);
void drawStateQuadFinish(int);
void gfxQuadFlipU();
void gfxDrawEnd();
#if TARGET_PC
FE10_PROTO void* drawStateMatrixGet(p32arg);
#else
void* drawStateMatrixGet(int);
#endif
void fn_80312344(void*, void*);
#if TARGET_PC
void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSet(void (*)(void*), void*);
#endif
void texturedQuadTintDraw(void*);
FR* residentSymbolFind(const char*);
extern char lbl_80365E0C[];
static inline FR* FontGet(const char* name) {
    FR* r = residentSymbolFind(name);
    if (r != NULL) return r;
    return residentSymbolFind(lbl_80365E0C + 0x3A);
}
void faceMiniIconDraw(int x, int y, int col, FX* f, int prio) {
    gfxStateBegin();
    int idx;
    FD* d = f->m34;
    idx = d->m22;
    if (idx == 0xFFFF) idx = 0;
    renderTextureLoadFromTable(sheetCacheAcquire(d->res), idx, 0, 0x11);
    sheetCacheRelease(d->res);
    gfxSetAlphaScale((u8)col);
    gfxStateEnd();
    if (prio == 0) {
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(x, y, lbl_804CD560, lbl_804CD560, lbl_804CD568, lbl_804CD568);
        drawStateQuadFinish(0);
        if ((f->m48 & 1) == 1) gfxQuadFlipU();
        gfxDrawEnd();
    } else {
        Rec* r = &lbl_803E5130[lbl_804CB6C8];
        r->x = x; r->y = y; r->w = 0x40; r->h = 0x40; r->color = col;
        fn_80312344(drawStateMatrixGet(0), r->mtx);
        r->res = f->m30;
        r->idx = f->m34->m22;
        r->prio = prio;
        if ((f->m48 & 1) == 1) r->flag = 1; else r->flag = 0;
        lbl_804CB6C8++;
        if (lbl_804CB6C8 >= 100) lbl_804CB6C8 = 0;
        gfxDrawBegin(0xB);
        drawStateCallbackSet(texturedQuadTintDraw, r);
        gfxDrawEnd();
    }
}
void faceMiniIconDrawByName(void* tex, const char* name, int x, int y, int col, int prio) {
    FR* fr = FontGet(name);
    if (fr == NULL || fr->m2c < 0) return;
    gfxStateBegin();
#if TARGET_PC
    renderTextureLoadFromTable(tex, (int)fr->m2c, 0, 0x11);
#else
    renderTextureLoadFromTable(tex, fr->m2c, 0, 0x11);
#endif
    gfxSetAlphaScale((u8)col);
    gfxStateEnd();
    if (prio == 0) {
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(x, y, lbl_804CD560, lbl_804CD560, lbl_804CD568, lbl_804CD568);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    } else {
        Rec* r = &lbl_803E5130[lbl_804CB6C8];
        r->x = x; r->y = y; r->w = 0x40; r->h = 0x40; r->color = col;
        fn_80312344(drawStateMatrixGet(0), r->mtx);
        r->res = tex;
        r->idx = fr->m2c;
        r->prio = prio;
        lbl_804CB6C8++;
        if (lbl_804CB6C8 >= 100) lbl_804CB6C8 = 0;
        gfxDrawBegin(0xB);
        drawStateCallbackSet(texturedQuadTintDraw, r);
        gfxDrawEnd();
    }
}
void faceMiniIconDrawByNameSized(void* tex, const char* name, int x, int y, int w, int h, int col, int prio) {
    FR* fr = FontGet(name);
    gfxStateBegin();
#if TARGET_PC
    renderTextureLoadFromTable(tex, (int)fr->m2c, 0, 0x11);
#else
    renderTextureLoadFromTable(tex, fr->m2c, 0, 0x11);
#endif
    gfxSetAlphaScale((u8)col);
    gfxStateEnd();
    if (prio == 0) {
        gfxDrawBegin(1);
        gfxSetQuadRect(x, y, w, h);
        gfxSetQuadUvRect(lbl_804CD560, lbl_804CD560, lbl_804CD568, lbl_804CD568);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    } else {
        Rec* r = &lbl_803E5130[lbl_804CB6C8];
        r->x = x; r->y = y; r->w = w; r->h = h; r->color = col;
        fn_80312344(drawStateMatrixGet(0), r->mtx);
        r->res = tex;
        r->idx = fr->m2c;
        r->prio = prio;
        lbl_804CB6C8++;
        if (lbl_804CB6C8 >= 100) lbl_804CB6C8 = 0;
        gfxDrawBegin(0xB);
        drawStateCallbackSet(texturedQuadTintDraw, r);
        gfxDrawEnd();
    }
}
}
