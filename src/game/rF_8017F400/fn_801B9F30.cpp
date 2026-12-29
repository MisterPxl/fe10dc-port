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
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    int cmp(LEnt* e, int col) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, e, col); }
    const char* help(int k) { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x10, k); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
};
#else
class LPage {
public:
    u8 pad[0x20];
    u8 n20; u8 n21; u8 a22; u8 b23;
    s16 x24[13];
    s16 x3E[13];
    virtual void v08();
    virtual int cmp(LEnt* e, int col);
    virtual const char* help(int k);
    virtual void v14();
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


extern u32* saveSystemBlockAddress(void);
extern const u8* textColourGet(int);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxDrawEnd(void);
typedef struct C4 { u8 r, g, b, a; } C4;
extern void gfxSetColourPacked(C4);
extern void gfxTextSetOffsetXColour(int, const u8*, f32);
extern void gfxAppendText(const char*);
#if TARGET_PC
extern FE10_PROTO void unitListTextDrawShaded(int, int, p32arg, float, float);
#else
extern void unitListTextDrawShaded(f32, f32, int, void*, const char*);
#endif

void listSelectRowByKey(u8* u, LView* p) {
    {
    LEnt* e = p->ents;
    int k;
    for (k = 0; k < p->n; k++, e++) {
        if (e->u == u) { p->x62 = k; break; }
    }
    }
    {
    int q;
    int d;
    int n;
    d = (q = p->x62) - p->x6A / 32;
    if (d < 1 || d >= 8) {
        if (q == 0) p->x6A = 0;
        else if (n = p->n, q == n - 1) p->x6A = (n - 9) * 32;
        else if (d <= 0) p->x6A = (q - 1) * 32;
        else p->x6A = (q - 7) * 32;
    }
    }
    scrollbarSetScrollRow(p->x4C, p->x6A);
    if (p->x62 < 0) {
        p->x58 = p->pages[p->x63]->x3E[p->x65];
        p->x5A = 0x42;
        p->x5C = 0;
        p->x5E = 0;
    } else {
        p->x58 = 0x28;
        p->x5A = (p->x62 << 5) + 0x68 - p->x6A;
        p->x5C = 0x1B8;
        p->x5E = 0x16;
    }
}

int unitAnimSettingCycle(void* a, u8* u) {
#if TARGET_PC
    fe10_wii_u64* pf = (fe10_wii_u64*)(u + 0x108);
#else
    u64* pf = (u64*)(u + 0x108);
#endif
    u64 st;
    st = *pf & 0xC0000000ULL;
    *pf &= ~0xC0000000ULL;
    {
    u32 v;
    u32 f = saveSystemBlockAddress()[8];
    v = f & 1;
    if (v == 0) v = (f >> 1) & 1;
    if (v == 0) v = (f >> 2) & 1;
    if (v == 0) v = (f >> 3) & 1;
    if (v == 0) {
        switch (st) {
        case 0x40000000: break;
        case 0: *pf |= 0x40000000ULL; break;
        }
    } else {
        switch (st) {
        case 0x80000000: break;
        case 0: *pf |= 0x40000000ULL; break;
        case 0x40000000: *pf |= 0x80000000ULL; break;
        }
    }
    }
    return 1;
}
}
