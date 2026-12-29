#include "game/names.h"
/* Round 20 draft, NOT at a counted level (check_regs.py: other): screenFadeNodesCreate. Self-contained, complete source. Instruction count ours 33 orig 33. What differs: same instructions except the first proc script argument: the original has lis/addi of lbl_80382930 in r30 and addi r3,r30,0 (pooled file statics in .data: scripts at +0, +0x40, +0x58, +0x80 with a jump table between them), ours splits lis and addi. Needs the real pooled data definitions. */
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
void* procCreate(void*, int);
void nodeTableDestroyByScript(void*);
void* procFindByScript(void*);
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadTexture(int, int);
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
void fadeOverlayStartMapped(int a, int b);

BOOL flashIsRunning();

void wipeStartClose(int t);

void wipeStartOpen(int t);

void wipeClearState();

BOOL wipeIsRunning();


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
void fadeOverlaySnapshotCapture(Holder54* h);

void forceFadeStart(int a, int b);

u32 transitionBusy();

BOOL fadeStateIsBlackHolding();

BOOL fadeStateIsWhiteHolding();

u16 forceFadeGetState();

void drawFullScreenQuad();

BOOL scriptSetWhiteBackdrop();

BOOL scriptRemoveBackdrop();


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
void nodeDropHoldIfHeld(void* p);

void pauseRelease(BlurP* p);

void pauseFadeLevelUpdate(BlurP* p);

void pauseToggle();

void gxTevStage0SetDefault();

void gxTevRasColourTexAlpha();

int tileSpritePictureIndex();

int tileSpritePaletteNameZero();

void systemFontPreloadBootCall();


} // extern "C"


#pragma use_lmw_stmw off
/* ---- from rG_800A3D88/wip/fn_800C9084.cpp ---- */
extern "C" {
// 13/33: base gets r31, z r30; want reversed.
void screenFadeNodesCreate() {
    int z;
    u8* base = lbl_80382930;
    lbl_804CB6D4 = (FadeG*)procCreate(base, 8);
    z = 0;
    lbl_804CB6D4->m48 = (void*)z;
    lbl_804CB6D0 = (FadeG*)procCreate(base + 0x80, 8);
    lbl_804CB6D8 = (FadeG*)procCreate(base + 0x40, 8);
    lbl_804CB6D8->m32 = z;
    lbl_804CB6DC = (FadeS*)procCreate(base + 0x58, 8);
    lbl_804CB6DC->m32 = z;
}
}
