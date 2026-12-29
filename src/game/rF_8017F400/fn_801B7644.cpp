#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {

/* unit list window: input handling. Same layout as unitListOpen. */
struct W2 { u32 a, b; };
struct LStat { W2 a; u16 hit; s8 atk; s8 avo; s8 crit; s8 cavo; u8 rmax; u8 rmin; };
#if TARGET_PC   /* 0x1C-byte Wii records (allocated as 0xFE x 0x1C) */
struct LEnt { FE10_P32(u8) u; FE10_P32(u32) h; FE10_P32(void) w; LStat s;
#else
struct LEnt { u8* u; u32* h; void* w; LStat s;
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
void textDrawFormatted(int x, int y, u32 col, const char* fmt, ...) {
#if TARGET_PC
    /* Host: a host va_list; fn_80290C84 (vsprintf) gets the host va_list itself (vsprintf) */
    __builtin_va_list ap;
    char buf[0x100];
    __builtin_va_start(ap, fmt);
    fn_80290C84(buf, fmt, (void*)ap);   /* host va_list is a pointer: pass it by value */
    __builtin_va_end(ap);
#else
    va_list_ ap;
    char buf[0x100];
    __builtin_va_info((void*)&ap);
    fn_80290C84(buf, fmt, &ap);
#endif
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    gfxSetColourPacked(*(C4*)textColourGet((u8)col));
    gfxTextSetOffsetXColour(1, textColourGet(0x2B), 1.0f);
    gfxAppendText(buf);
    gfxDrawEnd();
}

void helpListCellDrawClassAnim(LPage* g, void* a, void* e, int k, f32 x, f32 y) {
    s16 v = g->x24[k];
    const char* s = Help0(g, a, k);
    unitListTextDrawShaded(2, (int)e, s, x + (f32)v, y);
}
void helpListTalkCellDraw(LPage* g, void* a, void* e, int k, f32 x, f32 y) {
    s16 v = g->x24[k];
    const char* s = Help0(g, a, k);
    unitListTextDrawShaded(2, (int)e, s, x + (f32)v, y);
}

static inline BOOL Vis(LView* p, int i) {
    int f = p->x6A / 32;
    int l = f + 8;
    if (p->x6A % 32 != 0) l++;
    if (i >= f && i <= l) return 1;
    return 0;
}
void unitListPageContentDraw(LPage* g, LView* p, int page) {
    f32 ox = (f32)(page * 0x150 - p->x68);
    g->v14x(p->tex, 224.0f + ox, 66.0f);
    {
    int y;
    int off;
    int i;
    u8** q;
    q = (u8**)p->ents;
    i = 0;
    y = 0x68;
    off = 0;
    for (; i < p->n; y += 0x20, off += 0x1C, i++, q += 7) {
        f32 fy = (f32)(y - p->x6A);
        if (Vis(p, i)) {
            int k;
            for (k = 1; k < g->n20; k++) {
                int a = 1;
#if TARGET_PC   /* rows are 0x1C bytes with a 32-bit unit slot first */
                u8* u = (u8*)fe10_p32(*(u32*)((u8*)p->ents + off));
                (void)q;
#else
                u8* u = *q;
#endif
                switch (p->x6C) {
                case 1: case 2:
                    if (*(u32*)(u + 0x10C) & 0x10) a = 0;
                    break;
                }
                g->cell((u8*)p->ents + off, a, k, ox, fy);
            }
        }
    }
    }
}
}
