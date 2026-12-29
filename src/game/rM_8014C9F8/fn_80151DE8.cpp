#include "game/names.h"
/* Round 23 (r23b), exact: procMessWaitSpawn. From equiv/fn_80151DE8.cpp with the two flag copies declared `u32 f, s;`
   (was `u32 s, f;`). The equiv header's port caveat (VOL double loads) still applies. */
/* Round 20, functionally equal (check_regs.py: regs): procMessWaitSpawn. Self-contained. fn_80150AC0.cpp with exported bodies removed plus the function. Port caveats: the original loads lbl_804CB878 and lbl_804CB700 twice each, back to back (one copy for the first test, one for the later test); reproduced with extra reads through a volatile cast (VOL). The beq/b pair after the (flags & 3) test is written as a switch with default first. Plain source: wip/near.cpp (if (has(0x200)) return; if (has(3)) return; ...). */
/* Talk window: text lines, fades, page advance. 80150AC0..801520C0. */
#include "game/rM_8014C9F8/win.h"
#if TARGET_PC
#include "fe10/mods.h"   /* mod menu text switches (port/rvl-extra/gameplay.cpp) */
#endif
#pragma auto_inline off

extern "C" {

extern void* fn_80079150(int);
extern void fn_80079210(void*);
extern void heapFreeMainTwin(void*);
extern void fn_80081194b(void*);
extern u8 lbl_80386DF0[];
extern u8 lbl_80386E00[];
extern u8 lbl_80386E1C[];
extern u8 lbl_80386E38[];
extern u8 lbl_80386E50[];
extern u8 lbl_80386E68[];
extern u8 lbl_80386E80[];
extern u8 lbl_803CAB38[];
extern char lbl_8036A080[];
extern void* lbl_804CB8A8;
extern Proc* procChildSpawnByPriority(void*, void*);
extern u32* gameDataSettingsPtr(void*);
extern void* menuObjectSpawn(void*, void*);
extern void rectFadeProcSpawnIn(void*, int);
extern void rectFadeOut(void*, int);
extern void soundSfxStart(char*, f32);
extern void fn_803080DC(int, int, int, int);
extern void gfxSetScissorScaled(int, int, int, int);
extern void messageLogWindowSpawn(void*);
extern void DCFlushRange(void*, u32);

#if TARGET_PC
class Pad5B8 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad5B8 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual u32 v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 v48();
};
#endif
extern Pad5B8* lbl_804CB5B8;
void talkWindowSetPos(Win* w, s16 x, s16 y);

void talkWindowSetLineHeight(Win* w, s8 v);

void talkWindowSetLineCount(Win* w, s8 v);

void talkWindowSetTextWidth(Win* w, s16 v);

void talkWindowSetScrollFrames(Win* w, u8 v);

void talkWindowSetKeyMarker(Win* w, void* o, s16 x, s16 y);

void talkWindowSetKeyMarkerPos(Win* w, int x, int y);

void talkWindowSetTextEffect(Win* w, u8 v);

void talkWindowDefaultsInit(Win* w);

Win* talkWindowLinesAlloc(Win* w);

void talkLinesFree(Win* w);

void talkWindowSetScissor(void* unused, s16* r);

void talkWindowPushChar(Win* w, u8 c);

void talkWindowCursorLineAdvance(Win* w);

BOOL talkLinesFull(Win* w);

void procTalkWindowSpawn(void* p);

void procTalkFaderUpdate(WinFade* f);


static inline void WinClear(Win* w) {
    int i;
    for (i = 0; i < w->rows; i++) {
        if (w->lines[i] != NULL) {
            w->lines[i]->clear();
        }
    }
    w->head = 0;
    w->tail = 0;
    w->reveal = 0;
}
void procTalkFaderStep(WinFade* f);

void messageCmdClearLines(Win* w, void* parent);


static inline void WinNext(Win* w) {
    TLine* l = w->lines[w->head % w->rows];
    l->clear();
    w->head++;
    w->reveal = 0;
}
void talkWindowClearOrScroll(WinFade* f);

void talkTextScrollLine(Win* w, void* parent);

void messageCmdScrollLines(Win* w, void* parent);

void procTalkKeyWait2Update(WinFade* f);

void messageCmdKeyWaitFade(Win* w, void* parent, int arg);

void procTWinFaderUpdate(WinFade* f);

void talkWindowFadeIn(Win* w, void* parent);

void talkWindowFadeOut(Win* w, void* parent);

void talkWaitForAdvance(Proc* p);

void talkTimedWaitUpdate(Proc* p);

void messageCmdTimedWait(void* a, void* parent, s16 t);





#if TARGET_PC
struct Dissolve : Proc {   /* Wii layout: spriteCreateActive allocates the Wii size */
    FE10_P32(u8) tex;    /* 0x30 */
    FE10_P32(s16) order; /* 0x34 */
    int left;   /* 0x38 */
    int pos;    /* 0x3C */
};
#else
struct Dissolve : Proc {
    u8* tex;    /* 0x30 */
    s16* order; /* 0x34 */
    int left;   /* 0x38 */
    int pos;    /* 0x3C */
};
#endif

#pragma push
#pragma use_lmw_stmw on

void screenShuffleRevealStep(Dissolve* d);


#pragma pop

void screenShuffleFree(Dissolve* d);


extern u8 lbl_80386E8C[];
extern void* heapAllocMain(int);
extern int scriptGetRnd(int);




extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerSwapModeCached(int, int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void fn_80312D2C(f32, f32, f32, f32, f32, f32, f32, f32, void*);
extern void fn_80307F10(void*, int, int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxSetBlendModeCached(int, int, int, int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerColorInputCached(int, int, int, int, int);
extern void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
extern void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
extern void fn_80306FD8(int, int, int, int, int);
extern void fn_80305A40(void*, void*, int, int, int, int, int, int);
extern void fn_80305C94(void*, f32, f32, f32, int, int, int, int, int);
extern void gfxLoadTextureObjectCached(void*, int);
void talkWindowCombinerSetup(u32 flag);


extern void* faceSlotFindById(int);
extern u8 talkBackgroundDimAmount(void);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void drawStateWidescreenSqueeze(int);
extern void gfxSetAlphaScale(u8);
extern void gfxSetRgbScale(u8);
extern void gfxStateLoadTexture(void*, int);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
extern FE10_PROTO void gfxSetStateCallbackAround(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void*, void*);
extern void gfxSetStateCallbackAround(void*, void*);
#endif
extern void windowBarGradientDraw(int, int, int, const Color&, const Color&);
extern void gfxDrawBegin(int);
extern void gfxTextSetOffsetX(int, f32);
extern void gfxTextSetOffsetY(int, f32);
extern void gfxTextSetOffsetXColour(int, void*, f32);
extern void* textColourGet(int);
extern int screenXWidescreenAdjust(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetColour(u8, u8, u8, u8);
extern void gfxAppendText(const char*);
extern void gfxDrawEnd(void);
extern void gfxResetState(void);
extern Color lbl_804CA7A0;
extern Color lbl_804CA7A4;

static inline Color WA(u8 r, u8 g, u8 b, u8 a) {
    Color c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

static inline void Rect4(s16* r, s16 x, s16 y, s16 x2, s16 y2) {
    r[0] = x;
    r[1] = y;
    r[2] = x2;
    r[3] = y2;
}



}

#pragma use_lmw_stmw off
/* ---- from build/tmp/r20small/rM/frag_fn_80151DE8.cpp ---- */
extern "C" {
#define VOL(x) (*(volatile u32*)&(x))
static inline BOOL Busy(void) { return 0; }
void procMessWaitSpawn(void* a, void* parent, int t) {
    Proc* p;
    u32 f, s;
    s = VOL(lbl_804CB878);
    if (lbl_804CB878.has(0x200)) {
        return;
    }
    f = VOL(lbl_804CB700);
    switch (lbl_804CB700.has(3)) { default: return; case 0: break; }
    if (!(f & 0x6000) && !(s & 0x40000)) {
        if ((*gameDataSettingsPtr(lbl_803CAB38) >> 27 & 3) == 3) {
            return;
        }
#if TARGET_PC   /* mod menu text.instant = Message Speed Max */
        if (fe10_text_instant()) return;
#endif
    }
    if (((s8*)gameDataSettingsPtr(lbl_803CAB38))[0x23] != 0) {
        t = t * ((s8*)gameDataSettingsPtr(lbl_803CAB38))[0x23] / 4;
        if (t == 0) {
            t = 1;
        }
    }
    p = spriteCreateActive(lbl_80386E68, parent);
    p->sleep = t;
    
}

}
