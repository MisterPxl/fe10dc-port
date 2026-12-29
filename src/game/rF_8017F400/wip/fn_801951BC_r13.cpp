#include "game/names.h"
/* near miss (round 13): procRankSeleWinDtor, 17 of 232 words; g wants r6 with lis 0x4330 in r7, and the move-rect block wants lha r0 sel first. */
/* wip: procRankSeleWinDtor (202/232) and fileMenuRankBoxStep (198/217), file-menu cursor tick. Remaining diffs are
 * register colouring: the strength-reduced win[] pointer gets r28 instead of r29, and the
 * sel*0x73 / x6 operands swap. Other functions here are matched in ../fn_801945C0.cpp. */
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
extern void saveStartReadSlotHeaderA(int slot, void* buf, int x);
extern void saveStartReadSuspendHeader(int slot, void* buf, int x);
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

void procRankSeleWinDtor(void) {
    HelpBar::FMCursor* c;

    /*P*/
    int i;
    HelpBar::FMCursor* q2;
    HelpBar::FMCursor* q;
    int i2;
    int z;
    void* p;
/*E*/
    {
    HelpBar* g = lbl_804CB934;
    g->x8d = g->x8c;
    g->x8e = 0;
    g->x98 = 0;
    g->x94 = 0;
    g->x8c = 0;
    }
    c = &lbl_804CB934->cur;
    c->x2 = 5;
    c->x16 = 0;
    c->xa = -1000;
    c->xc = -1000;
    if (c->x16 > 0) {
        c->x16--;
        c->xa = easeValue(4, c->xe, c->x12, c->x18 - c->x16, c->x18);
        c->xc = easeValue(4, c->x10, c->x14, c->x18 - c->x16, c->x18);
    }
    z = 0;
    switch (c->x2) {
    case 1:
        c->x2 = 2;
        c->x0 = 1;
        c->x4 = 5;
        c->x6 = 0x60;
        c->x8 = 0x34;
        c->xa = -1000;
        c->xc = -1000;
        c->alpha = 0.0f;
        q = c;
        for (i = 0; i < 2; q = (HelpBar::FMCursor*)((u8*)q + 4), i++) {
            p = heapAllocActive(0x64, lbl_804CA440, 0);
            if (p != NULL) {
                p = scrollArrowsCreate(p, 2);
            }
            q->win[0] = p;
            scrollArrowPositionSet(p, c->xa, c->xc);
            scrollArrowSetDepth(q->win[0], 107.0f);
            scrollArrowSetAlpha(q->win[0], 0xFF);
        }
        scrollArrowSetDirection(c->win[0], 1);
        scrollArrowSetDirection(c->win[1], 2);
    case 2:
        if (--c->x4 <= 0) {
            c->x4 = 0;
            c->x2 = 3;
            FM_MoveRect(c, (c->x6 + 0x55) + c->sel * 0x73, c->x8 + 0x5C, 0, 0);
            c->xa = c->x12;
            c->xc = c->x14;
        }
        c->alpha = easeValue(0, 0.0f, 1.0f, 5 - c->x4, 5.0f);
        break;
    case 4:
        if (--c->x4 <= 0) {
            c->x4 = 0;
            c->x2 = 5;
        }
        c->alpha = easeValue(0, 1.0f, 0.0f, 5 - c->x4, 5.0f);
        break;
    case 5:
        q2 = c;
        for (i2 = 0; i2 < 2; q2 = (HelpBar::FMCursor*)((u8*)q2 + 4), i2++) {
            if (q2->win[0] != NULL) {
                scrollArrowsDtor(q2->win[0], 1);
                q2->win[0] = (void*)z;
            }
        }
        memset(c, 0, 0x28);
        break;
    }
}
}
