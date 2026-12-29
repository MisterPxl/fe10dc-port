#include "game/names.h"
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

void talkWindowSetPos(Win* w, s16 x, s16 y) {
    w->x = x;
    w->y = y;
}
void talkWindowSetLineHeight(Win* w, s8 v) { w->lineH = v; }
void talkWindowSetLineCount(Win* w, s8 v) { w->rows = v; }
void talkWindowSetTextWidth(Win* w, s16 v) { w->w = v; }
void talkWindowSetScrollFrames(Win* w, u8 v) { w->speed = v; }
void talkWindowSetKeyMarker(Win* w, void* o, s16 x, s16 y) {
    w->obj = o;
    w->objx = x;
    w->objy = y;
}
void talkWindowSetKeyMarkerPos(Win* w, int x, int y) {
    if (x >= 0) {
        w->objx = x;
    }
    if (y >= 0) {
        w->objy = y;
    }
}
void talkWindowSetTextEffect(Win* w, u8 v) { w->style = v; }


void talkWindowDefaultsInit(Win* w) {
    w->lineH = 0x1C;
    w->rows = 4;
    w->head = 0;
    w->tail = 0;
    w->reveal = 0;
    w->speed = w->lineH / 4;
    w->style = 1;
    w->b57 = 0;
    w->x = 0x20;
    w->y = 0x20;
    w->w = 400;
    w->h = w->lineH * w->rows;
    w->alpha = 0;
    w->bright = 0xFF;
    Color c = {0xFF, 0xFF, 0xFF, 0xFF};
    w->col = c;
}

Win* talkWindowLinesAlloc(Win* w) {
    int i;
    talkWindowDefaultsInit(w);
    for (i = 0; i < 8; i++) {
        TLine* l = (TLine*)fn_80079150(0x44);
        if (l != NULL) {
            l->clear();
        }
        w->lines[i] = l;
    }
    return w;
}

void talkLinesFree(Win* w) {
    int i;
    for (i = 0; i < 8; i++) {
        fn_80079210(w->lines[i]);
        w->lines[i] = NULL;
    }
}

#if TARGET_PC   /* node draw callback: the argument word is a Wii address (renderDrawListFlush) */
void talkWindowSetScissor(void* unused, u32 ra) {
    s16* r = (s16*)fe10_p32(ra);
#else
void talkWindowSetScissor(void* unused, s16* r) {
#endif
    if (lbl_804CB878.has(0x200000)) {
        gfxSetScissorScaled(r[0], r[1], r[2], r[3]);
    } else {
        fn_803080DC(r[0], r[1], r[2], r[3]);
    }
}

void talkWindowPushChar(Win* w, u8 c) {
    if (!(lbl_804CB878.has(0x100000))) {
        TLine* l = w->lines[w->tail % w->rows];
        *l->end++ = c;
        *l->end = 0;
    }
}

void talkWindowCursorLineAdvance(Win* w) {
    w->tail++;
    if (w->tail > 0x60) {
        w->tail -= 0x40;
        w->head -= 0x40;
    }
}

BOOL talkLinesFull(Win* w) {
    return w->tail - w->head >= w->rows;
}

void
#if TARGET_PC
*
#endif
procTalkWindowSpawn(void* p) {
#if TARGET_PC
return procCreate(lbl_80386DF0, p);
#else
procCreate(lbl_80386DF0, p);
#endif
}

void procTalkFaderUpdate(WinFade* f) {
    f->c++;
    f->win->col.a = easeValue(0, f->a, f->b, f->c, f->d);
    if (f->c >= f->d) {
        nodeUnblock(f);
    }
}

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

void procTalkFaderStep(WinFade* f) {
    f->win->col.a = 0xFF;
    WinClear(f->win);
}

void messageCmdClearLines(Win* w, void* parent) {
    lbl_804CB878.w &= ~0x200;
    if (lbl_804CB700.has(3)) {
        WinClear(w);
    } else {
        WinFade* f = (WinFade*)spriteCreateActive(lbl_80386E00, parent);
        f->win = w;
        f->a = 0xFF;
        f->b = 0;
        f->c = 0;
        f->d = 0x10;
    }
}

static inline void WinNext(Win* w) {
    TLine* l = w->lines[w->head % w->rows];
    l->clear();
    w->head++;
    w->reveal = 0;
}

void talkWindowClearOrScroll(WinFade* f) {
    if (f->c != 0) {
        WinClear(f->win);
    } else {
        WinNext(f->win);
    }
}



void talkTextScrollLine(Win* w, void* parent) {
    if (lbl_804CB700.has(3)) {
        WinNext(w);
    } else {
        WinFade* f = (WinFade*)spriteCreateActive(lbl_80386E1C, parent);
        u8 sp = w->speed;
        f->b = sp;
        f->a = w->lineH;
        f->win = w;
        f->sleep = sp;
        f->c = 0;
    }
}

void messageCmdScrollLines(Win* w, void* parent) {
    lbl_804CB878.w &= ~0x200;
    if (lbl_804CB700.has(3)) {
        WinClear(w);
    } else {
        int n = w->tail + 1 - w->head;
        if (n != 0) {
            if (n > 4) {
                n = 4;
            }
            WinFade* f = (WinFade*)spriteCreateActive(lbl_80386E1C, parent);
            int t = n * w->speed;
            f->b = t;
            f->a = w->lineH * n;
            f->win = w;
            f->sleep = t;
            f->c = 1;
        }
    }
}

void procTalkKeyWait2Update(WinFade* f) {
    messageSkipReadyUpdate(&lbl_804CB878);
    if (f->b != 0) {
        f->b--;
    }
    if (talkAdvanceRequested() != 0 || (lbl_804CB878.has(4)) || f->b == 1) {
        if (!(lbl_804CB878.has(0x10000))) {
            soundSfxStart(lbl_8036A080, 0.0f);
        }
        if (f->win != NULL) {
#if TARGET_PC   /* +0x3C is the window proc of messageCmdKeyWaitFade's P (32-bit slot) */
            rectFadeOut(fe10_p32((u32)f->c), 8);
#else
            rectFadeOut((void*)f->c, 8);
#endif
        }
        nodeUnblock(f);
        lbl_804CB878.w = (lbl_804CB878.w & ~0x200) | 0x800;
    } else if (!(lbl_804CB700.has(0x10)) && (lbl_804CB5B8->v48() & 0x10)) {
        messageLogWindowSpawn(f);
    }
}

void messageCmdKeyWaitFade(Win* w, void* parent, int arg) {
    if (lbl_804CB700.has(3)) {
        return;
    }
    if (*(volatile u32*)&lbl_804CB878.w & 0x100000) {
        lbl_804CB878.w &= ~0x100000;
    } else {
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
        struct P : Proc {
            FE10_P32(void) obj;
            s16 x, y;
            int arg;
            FE10_P32(u8) sub;
        };
#else
        struct P : Proc {
            void* obj;
            s16 x, y;
            int arg;
            u8* sub;
        };
#endif
        s16 x;
        s16 y;
        P* p;
        void* o;
        p = (P*)spriteCreateActive(lbl_80386E38, parent);
        o = w->obj;
        y = w->objy;
        x = w->objx;
        p->obj = o;
        p->x = x;
        p->y = y;
#if TARGET_PC   /* mod menu text.auto: the wait times out (procTalkKeyWait2Update advances at 1) */
        p->arg = fe10_text_auto_wait(arg);
#else
        p->arg = arg;
#endif
        if (o != NULL) {
            u8* s = (u8*)menuObjectSpawn(o, p);
            p->sub = s;
            *(f32*)(s + 0x40) = x;
            *(f32*)(s + 0x44) = y;
            rectFadeProcSpawnIn(p->sub, 8);
        }
    }
}

void procTWinFaderUpdate(WinFade* f) {
    messageSkipReadyUpdate(&lbl_804CB878);
    f->a++;
    if (f->a > f->b || (lbl_804CB700.has(3))) {
        nodeUnblock(f);
        if (f->d == 0) {
            WinClear(f->win);
        }
    } else {
        f->win->alpha = easeValue(0, f->c, f->d, f->a, f->b);
    }
}

void talkWindowFadeIn(Win* w, void* parent) {
    if (!(lbl_804CB700.has(3))) {
        WinFade* f = (WinFade*)procChildSpawnByPriority(lbl_80386E50, parent);
        f->win = w;
        f->c = w->alpha;
        f->d = 0xFF;
        f->a = 0;
        f->b = 8;
    }
}

void talkWindowFadeOut(Win* w, void* parent) {
    if (lbl_804CB700.has(3)) {
        w->alpha = 0;
    } else {
        WinFade* f = (WinFade*)procChildSpawnByPriority(lbl_80386E50, parent);
        f->win = w;
        f->c = w->alpha;
        f->d = 0;
        f->a = 0;
        f->b = 8;
    }
}

void talkWaitForAdvance(Proc* p) {
    messageSkipReadyUpdate(&lbl_804CB878);
    talkAdvanceRequested();
    if ((lbl_804CB878.has(0x200)) || (lbl_804CB700.has(3))) {
        nodeUnblock(p);
    }
}

void talkTimedWaitUpdate(Proc* p) {
    messageSkipReadyUpdate(&lbl_804CB878);
    if (lbl_804CB700.has(3)) {
        nodeUnblock(p);
    }
}

void messageCmdTimedWait(void* a, void* parent, s16 t) {
    if (!(lbl_804CB700.has(3))) {
        Proc* p = spriteCreateActive(lbl_80386E80, parent);
        p->sleep = t;
    }
}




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
void screenShuffleRevealStep(Dissolve* d) {
    int i;
    for (i = 0; i < 8; i++) {
        d->tex[d->order[d->pos++]] = 0xFF;
    }
    DCFlushRange(d->tex, 0x200);
    if (--d->left == 0) {
        nodeUnblock(d);
    }
}

#pragma pop

void screenShuffleFree(Dissolve* d) {
    heapFreeMainTwin(d->order);
    heapFreeMainTwin(d->tex);
    lbl_804CB8A8 = NULL;
}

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

void talkWindowCombinerSetup(u32 flag) {
    char mtx[0x30];
    char tex[0x20];
    if (!(flag & 0x1000)) {
        gfxSetCombinerStageCountCached(1);
        gfxSetCombinerSwapModeCached(1, 0, 0);
    } else {
        gfxSetTextureGeneratorCountCached(2);
        fn_80312D2C(-8.0f, 8.0f, -16.0f, 16.0f, 0.5f, 0.5f, 0.5f, 0.5f, mtx);
        fn_80307F10(mtx, 0x21, 1);
        gfxSetTextureCoordGenCached(1, 1, 0, 0x21);
        gfxSetTextureCoordGenCached(0, 1, 4, 0x1E);
        gfxSetBlendModeCached(1, 4, 5, 0);
        gfxSetCombinerStageCountCached(2);
        gfxSetCombinerOrderCached(0, 0, 0, 4);
        gfxSetCombinerColorInputCached(0, 0xF, 0xF, 0xF, 0xA);
        gfxSetCombinerColorOpCached(0, 0, 0, 0, 1, 0);
        gfxSetCombinerAlphaInputCached(0, 7, 4, 5, 7);
        gfxSetCombinerAlphaOpCached(0, 0, 0, 0, 1, 0);
        gfxSetCombinerSwapModeCached(1, 0, 1);
        fn_80306FD8(1, 0, 0, 0, 0);
        gfxSetCombinerOrderCached(1, 1, 1, 0xFF);
        gfxSetCombinerColorInputCached(1, 0xF, 0xF, 0xF, 0);
        gfxSetCombinerColorOpCached(1, 0, 0, 0, 1, 0);
        gfxSetCombinerAlphaInputCached(1, 7, 4, 0, 7);
        gfxSetCombinerAlphaOpCached(1, 0, 0, 0, 1, 0);
        if (lbl_804CB8A8 != NULL) {
#if TARGET_PC   /* 32-bit slot at +0x30 */
            fn_80305A40(tex, fe10_p32(*(u32*)((u8*)lbl_804CB8A8 + 0x30)), 0x20, 0x10, 1, 1, 1, 0);
#else
            fn_80305A40(tex, ((void**)lbl_804CB8A8)[0x30 / 4], 0x20, 0x10, 1, 1, 1, 0);
#endif
            fn_80305C94(tex, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0);
            gfxLoadTextureObjectCached(tex, 1);
        }
    }
}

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
