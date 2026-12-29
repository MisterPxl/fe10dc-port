#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Screen fade / colour fade / filter processes and their globals (lbl_804CB6D0..DC).

#pragma auto_inline off

extern "C" {

extern const f32 lbl_804CD59C;
extern const f32 lbl_804CD5A0;
extern const f32 lbl_804CD5A4;
extern const f32 lbl_804CD5A8;
extern const f32 lbl_804CD5C8;
extern const f32 lbl_804CD600;
extern u8 lbl_80382930[];
extern u8 lbl_803829C8[];
extern u8 lbl_803829D8[];
extern u32 lbl_804CB700;

#if TARGET_PC
struct FadeG {
    u8 pad[0x30];
    u8 m30;
    u8 m31;
    u16 m32;
    u8 m34, m35, m36, m37;
    s16 m38, m3a, m3c, m3e;
    u8 pad40[8];
    FE10_P32(void) m48;
};
#else
struct FadeG {
    u8 pad[0x30];
    u8 m30;
    u8 m31;
    u16 m32;
    u8 m34, m35, m36, m37;
    s16 m38, m3a, m3c, m3e;
    u8 pad40[8];
    void* m48;
};
#endif

struct FadeS {
    u8 pad[0x32];
    u16 m32;
    s16 m34;
    s16 m36;
};

extern FadeG* lbl_804CB6D0;
extern FadeG* lbl_804CB6D4;
extern FadeG* lbl_804CB6D8;
extern FadeS* lbl_804CB6DC;

void fadeOverlayStart(FadeG*, int, int);
void fn_803047B0(int, int, int, int);
void fn_80304814(int, int, int, int);
void fn_80305020(void*, int);
void fn_80303D74();
void fn_803061BC();
#if TARGET_PC
FE10_PROTO void* procCreate(void*, p32arg);
#else
void* procCreate(void*, int);
#endif
void nodeTableDestroyByScript(void*);
void* procFindByScript(void*);
void gfxStateBegin();
void gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxDrawBegin(int);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxDrawEnd();
void nodeTableForEachLive(void (*)(void*));
int procHoldCountGet(void*);
void procHoldCountInc(void*);
void procHoldCountDec(void*);
void heapFreeAligned(void*);
f32 easeValue(int, f32, f32, f32, f32);
void gfxSetTextureCoordGenCached(int, int, int, int);
void gfxSetCombinerOpCached(int, int);
void gfxSetCombinerOrderCached(int, int, int, int);
void gfxSetCombinerColorInputCached(int, int, int, int, int);
void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
void systemFontPreload(int);

void fadeOverlayStartMapped(int a, int b) {
    if (lbl_804CB700 & 0x8001) {
        switch (a) {
        case 2:
            a = 0;
            break;
        case 3:
            a = 1;
            break;
        case 5:
            a = 0;
            break;
        case 6:
            a = 4;
            break;
        case 7:
        case 8:
        case 9:
            a = 0;
            break;
        }
        b = 0;
    }
    fadeOverlayStart(lbl_804CB6D4, a, b);
}

BOOL flashIsRunning() {
    FadeG* f = lbl_804CB6D8;
    if (f->m32 == 1 || f->m32 == 2) {
        return 1;
    }
    return 0;
}

void wipeStartClose(int t) {
    FadeS* s = lbl_804CB6DC;
    s->m32 = 1;
    s->m34 = 0;
    s->m36 = t / lbl_804CD5C8;
}

void wipeStartOpen(int t) {
    FadeS* s = lbl_804CB6DC;
    s->m32 = 3;
    s->m34 = 0;
    s->m36 = t / lbl_804CD5C8;
}

void wipeClearState() {
    lbl_804CB6DC->m32 = 0;
}

BOOL wipeIsRunning() {
    FadeS* f = lbl_804CB6DC;
    if (f->m32 == 1 || f->m32 == 3) {
        return 1;
    }
    return 0;
}

#if TARGET_PC
struct Holder54 {
    u8 pad[0x54];
    FE10_P32(FadeG) m54;
};
#else
struct Holder54 {
    u8 pad[0x54];
    FadeG* m54;
};
#endif

void fadeOverlaySnapshotCapture(Holder54* h) {
    FadeG* g = h->m54;
    fn_803047B0(0, 0, 0x260, 0x1C0);
    fn_80304814(0x260, 0x1C0, 4, 0);
    fn_80305020(g->m48, 0);
    fn_80303D74();
    fn_803061BC();
}

void forceFadeStart(int a, int b) {
    fadeOverlayStart(lbl_804CB6D0, a, b);
}

u32 transitionBusy() {
    return lbl_804CB6D0->m32 & 1;
}

BOOL fadeStateIsBlackHolding() {
    BOOL r = 0;
    u16 v = lbl_804CB6D0->m32;
    if ((v & 2) && (v & 4)) {
        r = 1;
    }
    return r;
}

BOOL fadeStateIsWhiteHolding() {
    BOOL r = 0;
    u16 v = lbl_804CB6D0->m32;
    if ((v & 2) && (v & 8)) {
        r = 1;
    }
    return r;
}

u16 forceFadeGetState() {
    return lbl_804CB6D0->m32;
}

void drawFullScreenQuad() {
    gfxStateBegin();
    transformSetTranslateScale(lbl_804CD5A0, lbl_804CD5A0, lbl_804CD5A0, lbl_804CD59C);
    gfxStateLoadTexture(0, 0x800);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(lbl_804CD5A0, lbl_804CD5A0, lbl_804CD5A8, lbl_804CD5A4);
    gfxDrawEnd();
}

BOOL scriptSetWhiteBackdrop() {
    procCreate(lbl_803829C8, 4);
    return 1;
}

BOOL scriptRemoveBackdrop() {
    nodeTableDestroyByScript(lbl_803829C8);
    return 1;
}

#if TARGET_PC
struct BlurP {
    u8 pad[0x28];
    s16 m28;
    u8 pad2a[6];
    u8 m30;
    u8 pad31[3];
    s16 m34;
    u8 pad36[2];
    f32 m38, m3c;
    u8 pad40[8];
    FE10_P32(void) m48;
};
#else
struct BlurP {
    u8 pad[0x28];
    s16 m28;
    u8 pad2a[6];
    u8 m30;
    u8 pad31[3];
    s16 m34;
    u8 pad36[2];
    f32 m38, m3c;
    u8 pad40[8];
    void* m48;
};
#endif

void nodeDropHoldIfHeld(void* p) {
    if (procHoldCountGet(p) != 0) {
        procHoldCountDec(p);
    }
}

void pauseRelease(BlurP* p) {
    nodeTableForEachLive(nodeDropHoldIfHeld);
    if (p->m48 != NULL) {
        heapFreeAligned(p->m48);
        p->m48 = NULL;
    }
}

void pauseFadeLevelUpdate(BlurP* p) {
    p->m34 = easeValue(0, p->m38, p->m3c, 6 - p->m28, lbl_804CD600);
}

void pauseToggle() {
    if (procFindByScript(lbl_803829D8) != NULL) {
        BlurP* p = (BlurP*)procFindByScript(lbl_803829D8);
        p->m30 = 0x7B;
    } else {
        procCreate(lbl_803829D8, 5);
    }
}

void gxTevStage0SetDefault() {
    gfxSetTextureCoordGenCached(0, 1, 4, 0x21);
    gfxSetCombinerOpCached(0, 0);
    gfxSetCombinerOrderCached(0, 0, 1, 4);
}

void gxTevRasColourTexAlpha() {
    gfxSetTextureCoordGenCached(0, 1, 4, 0x1E);
    gfxSetCombinerColorInputCached(0, 0xF, 0xF, 0xF, 0xA);
    gfxSetCombinerColorOpCached(0, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(0, 7, 4, 5, 7);
    gfxSetCombinerAlphaOpCached(0, 0, 0, 0, 1, 0);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
}

int tileSpritePictureIndex() {
    return 0;
}

int tileSpritePaletteNameZero() {
    return 0;
}

void systemFontPreloadBootCall() {
    systemFontPreload(0);
}

} // extern "C"
