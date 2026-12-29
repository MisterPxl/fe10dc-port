#include "game/names.h"
/* File menu: choice cursor input (three choices). */
#include "game/rF_8017F400/types.h"

extern "C" {

/* simple frame-count wait process (class lbl_803886D8) */
typedef struct WaitProc {
    u8 pad[0x30];
    f32 cur; /* 0x30 */
    f32 end; /* 0x34 */
} WaitProc;

/* menu/help-bar global, pointed to by lbl_804CB934 */
typedef struct HelpBar {
    u32 flags;      /* 0x0 */
    u8 pad4[0x1C - 0x4];
    int mode;       /* 0x1c */
    char text[0x6C]; /* 0x20 */
    u8 x8c;
    u8 x8d;
    u8 x8e;
    u8 pad8f;
    s16 x90;
    u8 pad92[2];
    int x94;
    int x98;
    u8 pad9c[0x488 - 0x9C];
#if TARGET_PC
    struct FMCursor {
        s16 x0;
        s16 x2;   /* 0x48a */
        s16 x4;   /* 0x48c */
        s16 x6;   /* 0x48e */
        s16 x8;   /* 0x490 */
        s16 xa;   /* 0x492 */
        s16 xc;   /* 0x494 */
        s16 xe;   /* 0x496 */
        s16 x10;  /* 0x498 */
        s16 x12;  /* 0x49a */
        s16 x14;  /* 0x49c */
        s16 x16;  /* 0x49e */
        s16 x18;  /* 0x4a0 */
        s16 sel;  /* 0x4a2 */
        f32 alpha; FE10_P32(void) win[2]; /* 0x4a8 */
    } cur; /* 0x488 */
#else
    struct FMCursor {
        s16 x0;
        s16 x2;   /* 0x48a */
        s16 x4;   /* 0x48c */
        s16 x6;   /* 0x48e */
        s16 x8;   /* 0x490 */
        s16 xa;   /* 0x492 */
        s16 xc;   /* 0x494 */
        s16 xe;   /* 0x496 */
        s16 x10;  /* 0x498 */
        s16 x12;  /* 0x49a */
        s16 x14;  /* 0x49c */
        s16 x16;  /* 0x49e */
        s16 x18;  /* 0x4a0 */
        s16 sel;  /* 0x4a2 */
        f32 alpha; /* 0x4a4 */
        void* win[2]; /* 0x4a8 */
    } cur; /* 0x488 */
#endif
} HelpBar;

typedef struct SysInfo {
    u8 pad[0x20];
    u32 flags; /* 0x20 */
} SysInfo;

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 getTrigger() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 getRepeat() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }  void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 getHeld() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }    /* vtable +0x48 */
};
#else
class Pad {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual u32 getTrigger(); /* vtable +0x34 */
    virtual void v38();
    virtual u32 getRepeat();  /* vtable +0x3c */
    virtual void v40();
    virtual void v44();
    virtual u32 getHeld();    /* vtable +0x48 */
};
#endif

/* static save-file buffers built on first use */
#if TARGET_PC
typedef struct DtorChain {
    FE10_P32(void) next;
    FE10_P32(void) dtor;
    FE10_P32(void) obj;
} DtorChain;
#else
typedef struct DtorChain {
    void* next;
    void* dtor;
    void* obj;
} DtorChain;
#endif

extern HelpBar* lbl_804CB934;
extern const char lbl_8036C5E8[0x3D0];
extern u8 lbl_803886D8[0x14];
extern s8 lbl_804CB938;
extern s8 lbl_804CB939;
extern u8 lbl_8041CA08[0x1070];
extern u8 lbl_8041DA88[0x1098];
extern DtorChain lbl_8041C9F8;
extern DtorChain lbl_8041DA78;
extern int lbl_804CBFCC;
extern void saveBufferFreeIfPositive(void* p, int del);
extern void saveSlotHeaderInit(void* p);
extern void* __register_global_object(void* obj, void* dtor, void* chain);
#if TARGET_PC
extern FE10_PROTO void saveStartReadSlotHeaderA(int slot, ptr32<const void>, p32arg);
extern FE10_PROTO void saveStartReadSuspendHeader(int slot, ptr32<const void>, p32arg);
#else
extern void saveStartReadSlotHeaderA(int slot, void* buf, int x);
extern void saveStartReadSuspendHeader(int slot, void* buf, int x);
#endif
extern void saveWaitUntilReady(void);
extern void* spriteCreateActive(void* cls, void* parent);
extern void nodeUnblock(void* proc);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 w);
extern char* controlGlyphA(void);
extern char* controlGlyphB(void);
extern char* controlGlyphBar(void);
extern char* controlGlyphMinus(void);
extern char* messageTextResolve(const char* id);
extern int fn_80290DDC(char* buf, const char* fmt, ...);
extern SysInfo* saveSystemBlockAddress(void);
extern Pad* lbl_804CB5B8;
extern s16 lbl_804CB93A;
extern void soundSfxStart(f32 vol, const char* name); /* play SFX */
extern void scrollArrowsDtor(void* w, int x);
extern void* memset(void* p, int c, u32 n);
extern char lbl_804CA440[8];
extern void* heapAllocActive(u32 size, const char* tag, int arg); /* alloc */
extern void* scrollArrowsCreate(void* w, int type);
extern void scrollArrowPositionSet(void* w, int x, int y);
extern void scrollArrowSetDepth(void* w, f32 v);
extern void scrollArrowSetAlpha(void* w, int a);
extern void scrollArrowSetDirection(void* w, int n);
extern f32 easeValue(int mode, f32 from, f32 to, f32 t, f32 d); /* interpolate */
extern int saveSystemHeaderIsValid(SysInfo* s);


static inline void FM_MoveRect(HelpBar::FMCursor* c, s16 x, s16 y, s16 w, s16 h)
{
    c->xe = c->xa;
    c->x10 = c->xc;
    c->x12 = x;
    c->x14 = y;
    c->x18 = h;
    c->x16 = w;
}
static inline void FM_SetBarColor(u8 c, int t)
{
    HelpBar* g = lbl_804CB934;
    g->x8d = g->x8c;
    g->x8e = c;
    g->x98 = t;
    g->x94 = t;
}
static inline void FM_Hide(void)
{
    HelpBar::FMCursor* c = &lbl_804CB934->cur;
    c->x2 = 4;
    c->x4 = 5;
    c->xa = -1000;
    c->xc = -1000;
}
#define CUR (&lbl_804CB934->cur)
/* Hard (choice 2) is refused until a game was cleared on Normal (system flags bit 2); the mod
   menu's "Unlock Hard" (rules.unlock_hard, port/rvl-extra/gameplay.cpp) lifts the lock. */
#if TARGET_PC
extern int fe10_unlock_hard(void);
#define HARD_LOCKED(s) (!((s)->flags & 4) && !fe10_unlock_hard())
#else
#define HARD_LOCKED(s) (!((s)->flags & 4))
#endif
#if TARGET_PC
/* mouse pointing (port/rvl-extra/mouse.cpp, docs/port/INPUT.md): this window has no gauntlet,
   so the generic chase cannot see its choices. Hover moves the frame to the choice under the
   mouse; a click selects that choice first and then confirms it (a click beside the choices is
   dropped). Choice k is centred at (cur.x6 + 0x55 + k * 0x73, cur.x8 + 0x5C), as the d-pad
   code below places the frame. */
extern int fe10_mouse_point(float* x, float* y, const float* m60);
extern void fe10_mouse_confirm(void);
extern void fe10_mouse_log(const char* what, int a, int b, int c, int d);
static void FM_Mouse(void) {
    float mx, my;
    int mr = fe10_mouse_point(&mx, &my, 0);
    if (!mr) return;
    HelpBar::FMCursor* c = &lbl_804CB934->cur;
    int hit = -1;
    for (int k = 0; k < 3; k++) {
        int cx = c->x6 + 0x55 + k * 0x73, cy = c->x8 + 0x5C;
        if (mx >= cx - 0x73 / 2 && mx < cx + 0x73 / 2 && my >= cy - 24 && my < cy + 24) hit = k;
    }
    fe10_mouse_log("difficulty x,y,choice,sel", (int)mx, (int)my, hit, c->sel);
    if (hit < 0) return;
    if (hit != c->sel) {
        c->sel = hit;
        FM_MoveRect(c, c->x6 + 0x55 + hit * 0x73, c->x8 + 0x5C, 4, 4);
        soundSfxStart(0.0f, lbl_8036C5E8 + 0x91);
    }
    if (mr == 2) fe10_mouse_confirm();
}
#endif
void procRankSeleWinUpdate(void* proc) {
#if TARGET_PC
    FM_Mouse();
#endif
    u32 trig = lbl_804CB5B8->getHeld();
    u32 rep = lbl_804CB5B8->getRepeat();
    SysInfo* sys = saveSystemBlockAddress();
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): three boxes 110 x 28, 0x73 apart */
    {
        extern int fe10_mouse_point(float* x, float* y, const float* m60);
        extern void fe10_mouse_confirm(void);
        float mx, my;
        int mr = fe10_mouse_point(&mx, &my, 0);
        if (mr) {
            HelpBar::FMCursor* mc = CUR;
            float dx = mx - (mc->x6 + 0x55 - 0x39), dy = my - (mc->x8 + 0x5C - 18);
            if (dx >= 0 && dx < 3 * 0x73 && dy >= 0 && dy < 36) {
                int n = (int)dx / 0x73;
                if (n != mc->sel) {
                    mc->sel = n;
                    FM_MoveRect(mc, mc->x6 + 0x55 + n * 0x73, mc->x8 + 0x5C, 4, 4);
                    soundSfxStart(0.0f, lbl_8036C5E8 + 0x91);
                }
                if (mr == 2) fe10_mouse_confirm();
            }
        }
    }
#endif
    if (trig & 0x400) {
        if (lbl_804CB934->cur.sel == 2 && HARD_LOCKED(sys)) {
            soundSfxStart(0.0f, lbl_8036C5E8 + 0x63);
        } else {
            soundSfxStart(0.0f, lbl_8036C5E8 + 0x71);
            FM_SetBarColor(0, 15);
            FM_Hide();
            lbl_804CB93A = lbl_804CB934->cur.sel;
            nodeUnblock(proc);
        }
    } else if (trig & 0x800) {
        soundSfxStart(0.0f, lbl_8036C5E8 + 0x81);
        FM_SetBarColor(0, 15);
        FM_Hide();
        lbl_804CB93A = 3;
        nodeUnblock(proc);
    } else {
        HelpBar* g = lbl_804CB934;
        s16 old = g->cur.sel;
        if ((rep & 0x200002) || (trig & 0x200002)) {
            g->cur.sel++;
            FM_MoveRect(&g->cur, (g->cur.x6 + 0x55) + g->cur.sel * 0x73, g->cur.x8 + 0x5C, 4, 4);
            {
                HelpBar::FMCursor* hc = &lbl_804CB934->cur;
                if (hc->sel > 2) {
                    if (trig & 0x200002) { hc->sel = 0; FM_MoveRect(hc, hc->x6 + 0x55, hc->x8 + 0x5C, 4, 4); }
                    else { hc->sel = 2; FM_MoveRect(hc, hc->x6 + 0x13b, hc->x8 + 0x5C, 4, 4); }
                }
            }
        }
        if ((rep & 0x100001) || (trig & 0x100001)) {
            HelpBar* g = lbl_804CB934;
            g->cur.sel--;
            FM_MoveRect(&g->cur, (g->cur.x6 + 0x55) + g->cur.sel * 0x73, g->cur.x8 + 0x5C, 4, 4);
            {
                HelpBar::FMCursor* hc = &lbl_804CB934->cur;
                if (hc->sel < 0) {
                    if (trig & 0x100001) { hc->sel = 2; FM_MoveRect(hc, hc->x6 + 0x13b, hc->x8 + 0x5C, 4, 4); }
                    else { hc->sel = 0; FM_MoveRect(hc, hc->x6 + 0x55, hc->x8 + 0x5C, 4, 4); }
                }
            }
        }
        if (old != lbl_804CB934->cur.sel) soundSfxStart(0.0f, lbl_8036C5E8 + 0x91);
    }
}
}
