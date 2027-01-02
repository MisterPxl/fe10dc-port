#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* symcheck: r21 review, flag was an artefact. talkWindowDraw: (a) `slots`: colour temporary and its two copies in
   permuted slots, same bytes. See docs/SCHED_REVIEW.md. */
/* Round 20, functionally equal (check_regs.py: slots): talkWindowDraw. Self-contained. fn_80150AC0.cpp with exported bodies removed plus the fragment from wip/near.cpp, completed: W1 (colour from four bytes) written out, the window colours lbl_804CA7A0..A6 declared as six separate u8 globals (the original loads each through its own sda21 symbol), windowBarGradientDraw taking its two colours by value. Differs only in the stack slots of the first colour pair (temporaries at 0x8/0xc and argument copies at 0x14/0x10 here; 0x14/0xc and 0x10/0x8 in the original). kC0/kC1 are the constants at lbl_804CE2BC (.sdata2, not reference-checked). */
/* Talk window: text lines, fades, page advance. 80150AC0..801520C0. */
#include "game/rM_8014C9F8/win.h"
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
#if TARGET_PC
extern FE10_PROTO void windowBarGradientDraw(int, int, int, const void*, const void*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_802291A8(a0, a1, a2, a3, a4) windowBarGradientDraw(a0, a1, a2, FE10_ADDR(a3), FE10_ADDR(a4))  /* FE10_PROTO */
#else
extern void windowBarGradientDraw(int, int, int, Color, Color);
#endif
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
extern u8 lbl_804CA7A0, lbl_804CA7A1, lbl_804CA7A2, lbl_804CA7A4, lbl_804CA7A5, lbl_804CA7A6;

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
static inline Color W1(u8 r, u8 g, u8 b, u8 a) { Color c; c.r = r; c.g = g; c.b = b; c.a = a; return c; }
/* ---- from build/tmp/r20small/rM/frag_fn_80150F0C.cpp ---- */
extern "C" {
/* from fn_80150AC0.cpp: 9 words differ, only the stack slots of the first colour pair.
   Needs extern u8 lbl_804CA7A0..A6, a by-value windowBarGradientDraw and W1 from the attempt. */
static const Color kC0={0xe,0x12,0xe,0xff};static const Color kC1={0x1c,0x27,0x1c,0xff};
static inline void Back(Win* w){
if (w->b83 != 0) {
                u8 a = 0xB2;
                if (lbl_804CB878.has(0x1000)) {
                    a = 0xFF;
                }
                windowBarGradientDraw(w->bx, w->by, w->bw, W1(lbl_804CA7A0, lbl_804CA7A1, lbl_804CA7A2, a), W1(lbl_804CA7A4, lbl_804CA7A5, lbl_804CA7A6, a));
            } else {
                windowBarGradientDraw(w->bx, w->by, w->bw, kC0, kC1);
            }
}
void talkWindowDraw(Win* w) {
    int i;
#if TARGET_PC
    fe10_menu_begin(w, w, FE10_DIALOG);
#endif
    if (w->parentNo >= 0) {
        u8* o = (u8*)faceSlotFindById(w->parentNo);
        if (o != NULL) {
            w->bright = o[0x41] + talkBackgroundDimAmount();
        }
#if TARGET_PC
        // At zero the game omits the background but still draws its text.
        // Keep one transparent endpoint for the last fractional interval.
        if (w->alpha != 0 || fe10_dialog_fading(w)) {
#else
        if (w->alpha != 0) {
#endif
            gfxStateBegin();
            transformSetTranslateScale(0.0f, 0.0f, w->bz, 1.0f);
            if (lbl_804CB878.has(0x200000)) {
                drawStateWidescreenSqueeze(1);
            }
            gfxSetAlphaScale(w->alpha);
            gfxSetRgbScale(w->bright / 2);
            gfxStateEnd();
            Back(w);
        }
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 61.0f, 1.0f);
    if (lbl_804CB8A8 != NULL) {
        gfxSetStateCallbackAround(talkWindowCombinerSetup, NULL);
        gfxSetAlphaScale(w->alpha);
    } else {
        gfxStateLoadTexture(NULL, 0x13);
        gfxSetAlphaScale(w->alpha);
        if (w->reveal != 0) {
            gfxSetStateCallback(talkWindowSetScissor, w->scissor);
            Rect4(w->scissor, w->x, w->y, w->x + w->w, w->y + w->h);
        }
    }
    gfxStateEnd();
    for (i = 0; i < w->rows; i++) {
        int x;
        gfxDrawBegin(6);
        switch (w->style) {
        case 3:
            break;
        case 1:
            gfxTextSetOffsetX(1, 2.0f);
            gfxTextSetOffsetY(0, 1.0f);
            break;
        case 2:
            gfxTextSetOffsetX(0, 2.0f);
            gfxTextSetOffsetY(1, 1.0f);
            break;
        case 4:
            gfxTextSetOffsetXColour(1, textColourGet(0x2A), 1.0f);
            gfxTextSetOffsetY(0, 1.0f);
            break;
        }
        x = w->x;
        if (lbl_804CB878.has(0x200000)) {
            x = screenXWidescreenAdjust(x);
        }
        gfxSetQuadPos(x, w->y + i * w->lineH - w->reveal);
        gfxSetColour(w->bright * w->col.r / 0xFF, w->bright * w->col.g / 0xFF, w->bright * w->col.b / 0xFF, w->col.a);
        gfxAppendText(w->lines[(w->head + i) % w->rows]->text);
        gfxDrawEnd();
    }
    gfxResetState();
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
