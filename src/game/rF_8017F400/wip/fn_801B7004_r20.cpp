#include "game/names.h"
/* r20 wip, self-contained (wip/fn_801B7004.cpp + declarations of fn_801B7644.cpp via mkself.py), still `other`:
   seven instructions short (156 of 163); the switch needs cases 1, 2 and a range, and the mode 2 test wants the `srawi r0,r25,31; or.` shape (see wip/fn_801B6B18.cpp). */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {

/* unit list window: input handling. Same layout as unitListOpen. */
struct W2 { u32 a, b; };
struct LStat { W2 a; u16 hit; s8 atk; s8 avo; s8 crit; s8 cavo; u8 rmax; u8 rmin; };
struct LEnt {
#if TARGET_PC   /* 0x1C-byte Wii records (allocated as 0xFE x 0x1C), as unitListInputUpdate */
 FE10_P32(u8) u; FE10_P32(u32) h; FE10_P32(void) w; LStat s;
#else
 u8* u; u32* h; void* w; LStat s;
#endif
 LEnt() {}
 LEnt(const LEnt& o) { u = o.u; h = o.h; w = o.w; s = o.s; }
 LEnt& operator=(const LEnt& o) { u = o.u; h = o.h; w = o.w; s = o.s; return *this; }
};
#if TARGET_PC
class LPage {
public:
    u8 pad[0x20];
    u8 n20; u8 n21; u8 a22; u8 b23;
    s16 x24[13];
    s16 x3E[13];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    const char* name(void* a, int k) { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x08, a, k); }
    int cmp(LEnt* e, int col) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, e, col); }
    const char* help(int k) { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x10, k); }
    void v14x(void* tex, f32 x, f32 y) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, tex, x, y); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void cell(void* e, int a, int k, f32 x, f32 y) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, e, a, k, x, y); }
};
#else
class LPage {
public:
    u8 pad[0x20];
    u8 n20; u8 n21; u8 a22; u8 b23;
    s16 x24[13];
    s16 x3E[13];
    virtual const char* name(void* a, int k);
    virtual int cmp(LEnt* e, int col);
    virtual const char* help(int k);
    virtual void v14x(void* tex, f32 x, f32 y);
    virtual void v18();
    virtual void cell(void* e, int a, int k, f32 x, f32 y);
};
#endif
struct LView;
typedef int (*LCb)(LView*, u8*);
#if TARGET_PC
typedef struct LView {
    u8 pad[0x30];
    FE10_P32(void) x30;
    FE10_P32(FE10_P32(LPage)) pages;  /* 32-bit page slots (allocated 4 per page) */
    FE10_P32(LEnt) ents;
    FE10_P32(void) tex;
    FE10_P32(void) x40; FE10_P32(void) x44; FE10_P32(void) x48; FE10_P32(void) x4C; FE10_P32(void) x50; FE10_P32(int(LView*, u8*)) cb;  /* 0x54 */
    s16 x58, x5A, x5C, x5E;
    u8 x60; u8 n; s8 x62; u8 x63; u8 x64; s8 x65; u8 x66; s8 x67;
    s16 x68, x6A;
    u8 x6C, x6D, x6E, x6F;
    u32 x70;
} LView;
#else
typedef struct LView {
    u8 pad[0x30];
    void* x30;
    LPage** pages;
    LEnt* ents;
    void* tex;
    void* x40; void* x44; void* x48; void* x4C; void* x50; LCb cb;
    s16 x58, x5A, x5C, x5E;
    u8 x60; u8 n; s8 x62; u8 x63; u8 x64; s8 x65; u8 x66; s8 x67;
    s16 x68, x6A;
    u8 x6C, x6D, x6E, x6F;
    u32 x70;
} LView;
#endif
#if TARGET_PC
class LWin { public: u8 pad[0x28]; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, a0); } };
#else
class LWin { public: u8 pad[0x28]; virtual void v08(); virtual void v0C(); virtual void v10(); virtual void destroy(int); };
#endif
#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 trig() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 rep() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }  void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    u32 rep2() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x44); } u32 held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } /* +0x48 */
};
#else
class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30();
    virtual u32 trig(); /* +0x34 */
    virtual void v38();
    virtual u32 rep();  /* +0x3C */
    virtual void v40();
    virtual u32 rep2(); /* +0x44 */
    virtual u32 held(); /* +0x48 */
};
#endif
extern Pad* lbl_804CB5B8;
extern u32 lbl_804CB700;
extern char lbl_8036DEB0[];
extern u8 lbl_803CAB38[];
extern u32 lbl_8041EB20[];
extern void soundSfxStart(const char* s, f32 v);
extern void procScriptGotoState(void* p, int r);
extern void nodeUnblock(void* p);
extern void nodeDestroy(void* p);
extern void captionPanelSetLabel(void* p, const char* s);
extern void scrollbarSetScrollRow(void* p, int a);
extern f32 easeOutCurve(int m, f32 a, f32 b, f32 c, f32 d);
extern int unitListPageLeft(LView* p);
extern void scrollArrowStartNudge(void* p);
extern void prepBeginBattleAskOpen(LView* p);
extern void confirmExitReinforce(LView* p);
extern void cursorMoveToUnit(u8* u, int a);
extern int helpWindowIsOpen(void* h);
extern void helpWindowClose(void* h);
extern void helpWindowOpenFromList(void* h, void* p, const char* s, f32 x, f32 y);
extern void helpWindowShowText(void* h, const char* s, f32 x, f32 y);
extern u8* gameDataSettingsPtr(void* p);
extern void fn_80079210(void* p);
extern void heapFreeMainTwin(void* p);
extern void gActorDestroy(void* p);
extern void textEffectDtor(void* p, int a);
extern void scrollArrowsDtor(void* p, int a);
extern void sheetHandleRelease(void* p);


extern const u8* textColourGet(int);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxDrawEnd(void);
typedef struct C4 { u8 r, g, b, a; } C4;
extern void gfxSetColourPacked(C4);
extern void gfxTextSetOffsetXColour(int, const u8*, f32);
extern void gfxAppendText(const char*);
extern int fn_80290C84(char*, const char*, void*);
extern void unitListTextDrawShaded(int, int, const char*, f32, f32);
extern void textDrawFormatted(int, int, u32, const char*, ...);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxClearStateCallback(void);
extern void gfxSetAlphaScale(int);
extern void gfxDepthAdd(f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern const char* messageTextResolve(const char*);
extern void textDrawFormattedSimple(int, int, int, const char*, ...);
extern void messageArgSetInt(int, int);
extern const char* personDisplayName(void*);
extern void scrollArrowSetDirection(void*, int);
#if TARGET_PC
typedef struct LHead { FE10_P32(u8) head; u32 a, b; } LHead;
#else
typedef struct LHead { u8* head; u32 a, b; } LHead;
#endif
extern LHead* lbl_804CB814;
extern s32 lbl_803E7320[0x10];

static inline const char* Help0(LPage* g, void* a, int k) { return g->name(a, k); }
#define STR(o) (lbl_8036DEB0 + (o))
#if TARGET_PC
typedef struct va_list_ { char gpr; char fpr; char reserved[2]; FE10_P32(char) input_arg_area; FE10_P32(char) reg_save_area; } va_list_;
#else
typedef struct va_list_ { char gpr; char fpr; char reserved[2]; char* input_arg_area; char* reg_save_area; } va_list_;
#endif
void textDrawFormatted(int x, int y, u32 col, const char* fmt, ...);

void helpListCellDrawClassAnim(LPage* g, void* a, void* e, int k, f32 x, f32 y);

void helpListTalkCellDraw(LPage* g, void* a, void* e, int k, f32 x, f32 y);


static inline BOOL Vis(LView* p, int i) {
    int f = p->x6A / 32;
    int l = f + 8;
    if (p->x6A % 32 != 0) l++;
    if (i >= f && i <= l) return 1;
    return 0;
}
void unitListPageContentDraw(LPage* g, LView* p, int page);

}

/* ---- from rF_8017F400/wip/fn_801B7004.cpp ---- */
extern "C" {
/* near miss (not tuned): unitListRowsDraw, 12 words short; switch needs cases 1, 2 and a range; the mode 2 test has the same `srawi r0,r25,31; or.` shape as wip/fn_801B6B18.cpp. Declarations in ../fn_801B7644.cpp */
void unitListRowsDraw(LView* p) {
/*P*/
    int y;
    LEnt* e;
    int i;
    f32 x0;
/*E*/
    e = p->ents;
    x0 = 72.0f;
    y = 0x68;
    for (i = 0; i < p->n; i++, y += 0x20, e++) {
        u8* u = e->u;
        f32 fy = (f32)(y - p->x6A);
        if (Vis(p, i)) {
            int col = 1;
            switch (p->x6C) {
            case 1: {
                u32 f = *(u32*)(u + 0x10C);
                if (f & 0x200000) col = 3;
                else if (f & 0x10) col = 0;
                else if (f & 0x10000) col = 0x3F;
                break;
            }
            case 2:
                if (*(u32*)(u + 0x10C) & 0x200000) col = 3;
                else if ((*(u32*)(u + 0x10C) & 0x400000) == 0) col = 0;
                break;
#if TARGET_PC
            case 4: /* 801B70E4: modes 0, 3 and 5+ keep colour 1 */
#else
            default:
#endif
                if (*(u32*)(u + 0x10C) & 0x200000) col = 3;
                else if (*(u32*)(u + 0x10C) & 0x10000) col = 0x3F;
                break;
            }
#if TARGET_PC
            unitListTextDrawShaded(1, col, personDisplayName(((void*)fe10_p32(*(u32*)(u + 0xEC)))), x0, fy);
#else
            unitListTextDrawShaded(1, col, personDisplayName(*(void**)(u + 0xEC)), x0, fy);
#endif
        }
    }
    gfxStateBegin();
    transformSetTranslateScale(526.0f, 32.0f, 300.0f, 1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxClearStateCallback();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    textDrawFormatted(0, 0, 2, lbl_8036DEB0 + 0x6A, p->x63 + 1);
    textDrawFormatted(0xC, 0, 2, lbl_8036DEB0 + 0x6D);
    textDrawFormatted(0x18, 0, 2, lbl_8036DEB0 + 0x6A, p->x6D);
    if (p->x67 < 0) scrollArrowSetDirection(p->x48, 4);
    else scrollArrowSetDirection(p->x48, 8);
}
}
