#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

/* object with its vptr at +0x28 */
#if TARGET_PC
class VWin {
public:
    u8 pad[0x28];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void destroy(int del) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, del); } /* vtable +0x14 */
};
#else
class VWin {
public:
    u8 pad[0x28];
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void destroy(int del); /* vtable +0x14 */
};
#endif

#if TARGET_PC
typedef struct TGlobal {
    FE10_P32(void) res0; FE10_P32(void) res4; FE10_P32(void) res8; /* 0x8 */
    u8 padc[0x94 - 0xC];
    FE10_P32(VWin) win;  /* 0x94 */
} TGlobal;
#else
typedef struct TGlobal {
    void* res0; /* 0x0 */
    void* res4; /* 0x4 */
    void* res8; /* 0x8 */
    u8 padc[0x94 - 0xC];
    VWin* win;  /* 0x94 */
} TGlobal;
#endif

#if TARGET_PC
typedef struct TProc {
    u8 pad[0x30];
    FE10_P32(TGlobal) g; /* 0x30 */
} TProc;
#else
typedef struct TProc {
    u8 pad[0x30];
    TGlobal* g; /* 0x30 */
} TProc;
#endif

typedef struct TDraw {
    u8 pad[0x338];
    u8 alpha;  /* 0x338 */
    u8 pad339[0x340 - 0x339];
    s16 x340;  /* 0x340 */
} TDraw;

extern TGlobal* lbl_804CB94C;
extern TProc* lbl_804CB948;
extern TDraw* lbl_804CB964;
extern u8 lbl_80388D50[];
extern const char lbl_8036D10C[];
extern void glossaryDictionaryRelease(void);
extern void tplRelease(void* handle);
extern void gameHeapFree(void* p);
extern void* heapAllocActive(u32 size, const char* tag, int arg);
extern void* spriteCreateActive(void* cls, void* parent);
extern void gfxSetZCompLocCached(int x);
extern void gfxSetAlphaCompareCached(int a, int b, int c, int d, int e);
extern void gModelDrawAllLayers(void* p);
extern int timeCycleMs(int a, int b);
extern double fn_80295940(double x); /* sin */
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxSetAlphaScale(int a);
extern void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 w);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int b);
#else
extern void gfxStateLoadTexture(int a, int b);
#endif
extern void gfxDrawBegin(int x);
extern void gfxSetQuadRect(f32 x0, f32 y0, f32 x1, f32 y1);
extern void gfxSetColour(int r, int g, int b, int a);
extern void gfxDrawEnd(void);
extern void jyokyoMapOverviewDraw(int a, f32 x, f32 y);

void illustRoomTearDown(void)
{
    glossaryDictionaryRelease();
    if (lbl_804CB94C->res4 != NULL) {
        tplRelease(&lbl_804CB94C->res4);
        lbl_804CB94C->res4 = NULL;
    }
    if (lbl_804CB94C->res8 != NULL) {
        tplRelease(&lbl_804CB94C->res8);
        lbl_804CB94C->res8 = NULL;
    }
    tplRelease(lbl_804CB94C);
    if (lbl_804CB94C->win != NULL) {
        lbl_804CB94C->win->destroy(1);
    }
    gameHeapFree(lbl_804CB94C);
    lbl_804CB94C = NULL;
}

void illustRoomSpawn(void* parent)
{
    lbl_804CB948 = (TProc*)spriteCreateActive(lbl_80388D50, parent);
    lbl_804CB948->g = (TGlobal*)heapAllocActive(0x98, lbl_8036D10C + 0xED, 0);
    lbl_804CB94C = lbl_804CB948->g;
}

void drawAllLayersBlended(void* p)
{
    gfxSetZCompLocCached(0);
    gfxSetAlphaCompareCached(6, 0x80, 1, 0, 0);
    gModelDrawAllLayers(p);
    gfxSetZCompLocCached(1);
    gfxSetAlphaCompareCached(7, 0, 1, 7, 0);
}

void procJyokyoMapDraw(void)
{
    lbl_804CB964->x340 = 126.0f * (f32)fn_80295940(3.141592f * (2.0f * timeCycleMs(0, 1000)) / 1000.0f) + 128.0f;
    gfxStateBegin();
    gfxSetAlphaScale(lbl_804CB964->alpha);
    transformSetTranslateScale(0.0f, 0.0f, 300.0f, 1.0f);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(0.0f, 0.0f, 608.0f, 480.0f);
    gfxSetColour(0, 0, 0, 0x80);
    gfxDrawEnd();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 150.0f, 1.0f);
    gfxStateEnd();
    jyokyoMapOverviewDraw(0xFF, 124.0f, 149.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

}
