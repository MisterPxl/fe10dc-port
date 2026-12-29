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

#define SFX(off) soundSfxStart(lbl_8036DEB0 + (off), 0.0f)
static inline void SlideUp(LView* p) {
    p->x64++;
    p->x68 = easeOutCurve(2, (p->x63 + 1) * 0x150, p->x63 * 0x150, 16.0f, p->x64);
    if (p->x64 == 16) {
        p->x64 = 0;
        if (p->x62 < 0) {
            procScriptGotoState(p, 6);
        } else {
            procScriptGotoState(p, 1);
        }
    }
}
static inline void SlideDn(LView* p) {
    p->x64++;
    p->x68 = easeOutCurve(2, (p->x63 - 1) * 0x150, p->x63 * 0x150, 16.0f, p->x64);
    if (p->x64 == 16) {
        p->x64 = 0;
        if (p->x62 < 0) {
            procScriptGotoState(p, 6);
        } else {
            procScriptGotoState(p, 1);
        }
    }
}
static inline BOOL NextPage(LView* p) {
    int cur = p->x63;
    if (cur == p->x6D - 1) {
        if (lbl_804CB5B8->held() & 0x200002) p->x63 = 0;
    } else {
        if (lbl_804CB5B8->rep() & 0x200002) p->x63 = p->x63 + 1;
    }
    if (p->x63 == cur) return 0;
    p->x65 = 0;
    p->x64 = 0;
    scrollArrowStartNudge(p->x44);
    procScriptGotoState(p, 5);
    SFX(0x6F);
    return 1;
}

void unitListInputUpdate(LView* p) {
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the unit row under the mouse (9 rows from y
                   0x68, 32 high, x 0x28 + 0x1B8, frame buffer space; top row x6A / 32 when not sliding) */
    {
        extern int fe10_mouse_rows(int x0, int y0, int w, int rh, int vis, const float* m60);
        int top = p->x6A / 32, vis = p->x6A % 32 ? 0 : 9;
        if (vis > p->n - top) vis = p->n - top;
        int r = fe10_mouse_rows(0x28, 0x68, 0x1B8, 32, vis, 0);
        if (r >= 0 && top + r != p->x62) {
            p->x62 = top + r;
            SFX(0x114);
        }
    }
#endif
    u32 held = lbl_804CB5B8->held();
    u32 rep = lbl_804CB5B8->rep();
    if (lbl_804CB5B8->trig() & 0x1000) {
        p->x6F = 0x10;
        rep = lbl_804CB5B8->rep2();
    } else {
        p->x6F = 8;
    }
    if (held & 0x4000) {
        switch (p->x6C) {
        case 1:
            prepBeginBattleAskOpen(p);
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0x103);
            procScriptGotoState(p, 8);
            break;
        case 2:
            confirmExitReinforce(p);
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0x103);
            procScriptGotoState(p, 8);
            break;
        }
        return;
    }
    if (held & 0x2000) {
        procScriptGotoState(p, 7);
        return;
    }
    if (unitListPageLeft(p)) {
        SlideUp(p);
        return;
    }
    if (NextPage(p)) {
        SlideDn(p);
        return;
    }
    if (rep & 0x800008) {
        if (p->x62 == 0) {
            if (held & 0x800008) {
                procScriptGotoState(p, 6);
                SFX(0x114);
            }
        } else {
            p->x62--;
            SFX(0x114);
            if (p->x62 != 0 && p->x62 - p->x6A / 32 == 0) {
                p->x6A -= p->x6F;
                scrollbarSetScrollRow(p->x4C, p->x6A);
                procScriptGotoState(p, 2);
            }
        }
    } else if (rep & 0x400004) {
        if (p->x62 == p->n - 1) {
            if (held & 0x400004) {
                p->x62 = 0;
                p->x6A = 0;
                scrollbarSetScrollRow(p->x4C, 0);
                SFX(0x114);
            }
        } else {
            p->x62++;
            SFX(0x114);
            if (p->x62 != p->n - 1 && p->x62 - p->x6A / 32 == 8) {
                p->x6A += p->x6F;
                scrollbarSetScrollRow(p->x4C, p->x6A);
                procScriptGotoState(p, 3);
            }
        }
    } else if (held & 0x800) {
        SFX(0x135);
        procScriptGotoState(p, 0);
    } else if (held & 0x400) {
        u8* u = p->ents[p->x62].u;
        if (p->cb != 0) {
            if (p->cb(p, u)) SFX(0x145);
            else SFX(0x155);
        } else {
            SFX(0x145);
            cursorMoveToUnit(u, 1);
            procScriptGotoState(p, 0);
        }
    }
}

static inline int LCmp(LView* p, int j) {
    return p->x67 * p->pages[p->x66 / 13]->cmp(&p->ents[j], p->x66 % 13);
}
static inline void LSort(LView* p) {
        int i;
        for (i = 0; i < p->n; i++) {
            int j;
            for (j = 0; j < p->n - 1 - i; j++) {
                int a = LCmp(p, j + 1);
                if (LCmp(p, j) < a) {
                    LEnt t(p->ents[j]);
                    p->ents[j] = p->ents[j + 1];
                    p->ents[j + 1] = t;
                }
            }
        }
}
static inline void HelpMove(LView* p) {
    if (helpWindowIsOpen(lbl_8041EB20)) {
        LPage* g = p->pages[p->x63];
        s16 x = g->x3E[p->x65];
        const char* s = g->help(p->x65);
        helpWindowShowText(lbl_8041EB20, s, x, 64.0f);
    }
}
void unitListSortUpdate(LView* p) {
    u32 held = lbl_804CB5B8->held();
    u32 rep = lbl_804CB5B8->rep();
    if (held & 0x2000) {
        if (helpWindowIsOpen(lbl_8041EB20) == 0) {
            LPage* g = p->pages[p->x63];
            s16 x = g->x3E[p->x65];
            const char* s = g->help(p->x65);
            helpWindowOpenFromList(lbl_8041EB20, p, s, x, 64.0f);
            lbl_8041EB20[0] |= 2;
        } else {
            helpWindowClose(lbl_8041EB20);
        }
    }
    if (held & 0x400004) {
        p->x62 = 0;
        SFX(0x114);
        helpWindowClose(lbl_8041EB20);
        nodeUnblock(p);
    } else if (held & 0x800008) {
        u8 n = p->n;
        p->x62 = n - 1;
        if (n > 9) p->x6A = (n - 9) * 32;
        else p->x6A = 0;
        scrollbarSetScrollRow(p->x4C, p->x6A);
        SFX(0x114);
        helpWindowClose(lbl_8041EB20);
        nodeUnblock(p);
    } else if (rep & 0x100001) {
        if (p->x65 == 0) {
            if (unitListPageLeft(p)) SlideUp(p);
        } else {
            p->x65--;
            SFX(0x163);
        }
        HelpMove(p);
    } else if (rep & 0x200002) {
        if (p->x65 == p->pages[p->x63]->n21 - 1) {
            if (NextPage(p)) SlideDn(p);
        } else {
            p->x65++;
            SFX(0x163);
        }
        HelpMove(p);
    } else if (held & 0x400) {
        int k = p->x65 + p->x63 * 13;
        if (p->x66 == k) {
            u8 t = p->x67;
            p->x67 = t - t * 2;
        } else {
            p->x66 = k;
            p->x67 = 1;
        }
        LSort(p);
        SFX(0x17F);
    } else if (held & 0x800) {
        if (helpWindowIsOpen(lbl_8041EB20)) helpWindowClose(lbl_8041EB20);
        else procScriptGotoState(p, 0);
    }
}

static inline void Set21(u8 v) { gameDataSettingsPtr(lbl_803CAB38)[0x21] = v; }
#if TARGET_PC   /* 32-bit slot */
static inline void Set28(u8* v) { *(u32*)(gameDataSettingsPtr(lbl_803CAB38) + 0x28) = fe10_c32(v); }
#else
static inline void Set28(u8* v) { *(u8**)(gameDataSettingsPtr(lbl_803CAB38) + 0x28) = v; }
#endif
void procUnitListEnd(LView* p) {
    switch (p->x6C) {
    case 1: case 2: case 3:
        lbl_804CB700 |= p->x70;
        break;
    }
    if (p->ents != 0 && p->x6C != 5) {
        if (p->x62 < 0) {
            u8* m = gameDataSettingsPtr(lbl_803CAB38);
            *(u32*)(m + 0x28) = 0;
        } else {
            Set28(p->ents[p->x62].u);
        }
        Set21(p->x63);
        u8 b = p->x66;
        if (p->x67 < 0) b |= 0x80;
        gameDataSettingsPtr(lbl_803CAB38)[0x22] = b;
    }
    if (p->pages != 0) {
        int i;
        for (i = 0; i < p->x6D; i++) {
            if (p->pages[i] != 0) {
                fn_80079210(p->pages[i]);
                p->pages[i] = 0;
            }
        }
        heapFreeMainTwin(p->pages);
    }
    if (p->ents != 0) {
        int i;
        for (i = 0; i < p->n; i++) {
            gActorDestroy(p->ents[i].h);
        }
        if (p->ents != 0) heapFreeMainTwin((u8*)p->ents - 0x10);
    }
    if (p->x50 != 0) {
        textEffectDtor(p->x50, 1);
        p->x50 = 0;
    }
    if (p->x4C != 0) {
        if (p->x4C != 0) ((LWin*)p->x4C)->destroy(1);
        p->x4C = 0;
    }
    if (p->x40 != 0) { scrollArrowsDtor(p->x40, 1); p->x40 = 0; }
    if (p->x44 != 0) { scrollArrowsDtor(p->x44, 1); p->x44 = 0; }
    if (p->x48 != 0) { scrollArrowsDtor(p->x48, 1); p->x48 = 0; }
    nodeDestroy(p->x30);
    sheetHandleRelease(p->tex);
}
}
