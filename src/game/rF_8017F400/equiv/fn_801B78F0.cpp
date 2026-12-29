#include "game/names.h"
/* r19: copied from wip/fn_801B78F0_r17.cpp; `sched` level (same instructions per basic block, order differs). */
/* round 17: 5 words. The rect is a local aggregate initialiser {0x28, y, 0x1B8, 0x16} (the sdata2 pieces at lbl_804CF360/4/6 are its template), no kRect stand-in needed. Left: the original loads w, h, then x. */
/* near miss: unitListOpen, 6 words. Only the rect copy: the original loads kRect.w, .h, then .x (after the lha of x6A) and stores w, x, h, y; ours loads x, w, h. Everything else matches. Self-contained. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {

/* unit list window init. Entry: unit, model handle, weapon, cached stats for sorting */
struct R4 { u16 x, y, w, h; };
struct P2 { u16 a, b; };
struct RR { P2 pos; P2 size; };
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
};
#endif
#if TARGET_PC
typedef struct LView {
    u8 pad[0x30];
    FE10_P32(void) x30;
    FE10_P32(FE10_P32(LPage)) pages;  /* 32-bit page slots (allocated 4 per page) */
    FE10_P32(LEnt) ents;
    FE10_P32(void) tex;
    FE10_P32(void) x40; FE10_P32(void) x44; FE10_P32(void) x48; FE10_P32(void) x4C; FE10_P32(void) x50; FE10_P32(void) x54;
    R4 x58;
    u8 x60; u8 n; s8 x62; u8 x63; u8 x64; u8 x65; u8 x66; s8 x67;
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
    void* x40; void* x44; void* x48; void* x4C; void* x50; void* x54;
    R4 x58;
    u8 x60; u8 n; s8 x62; u8 x63; u8 x64; u8 x65; u8 x66; s8 x67;
    s16 x68, x6A;
    u8 x6C, x6D, x6E, x6F;
    u32 x70;
} LView;
#endif

extern u32 lbl_804CB700;
#if TARGET_PC
typedef struct LHead { FE10_P32(u8) head; u32 a, b; } LHead;
#else
typedef struct LHead { u8* head; u32 a, b; } LHead;
#endif
extern LHead* lbl_804CB814;
extern char lbl_8036DEB0[];
extern u8 lbl_803C8E80[];
extern u8 lbl_803CAB38[];
extern u8 lbl_803CA870[];
extern u8 lbl_80389848[], lbl_80389B0C[], lbl_80389AE8[], lbl_80389A44[], lbl_80389A20[], lbl_803899A8[], lbl_80389984[], lbl_80389960[], lbl_8038986C[];
extern char lbl_804CA440[8], lbl_804CA798[8], lbl_804CA380[8];
static const R4 kRect = {0x28, 0, 0x1B8, 0x16};
extern char lbl_8041EC48[];
extern const char* lbl_80389528[];
extern char lbl_804CA8F0[8];
extern void* heapAllocMain(u32);
extern void* fn_80079150(u32);
extern void* fn_8028BE18(void*, void*, void*, int, int);
extern void unitListEntryCtor(u32*);
extern void unitListDrawAll(LView*);
extern u32* gActorCreate(void);
extern void* unitAnimFilePathLookupByName(u8*, const char*);
#if TARGET_PC
extern FE10_PROTO p32ret gAnimClipOpenDefault(void*);
#else
extern u32 gAnimClipOpenDefault(void*);
#endif
extern void gActorBuffersAllocate(u32*);
extern void procScriptGotoState(void*, int);
extern void battleInitFromTableSingle(void*, u8*, int);
extern void talkPartnersCollect(u8*, LStat*, int, int);
extern void** battleUnitSecondSlotPtr(void*);
extern u32 itemMinRangeBase(void*, void*);
extern u32 itemMaxRangeWithSkill(void*, void*);
extern u8* gameDataSettingsPtr(void*);
extern void* heapAllocActive(u32, void*, int);
extern void* scrollArrowsCreate(void*, int);
extern void scrollArrowSetDirection(void*, int);
extern void scrollArrowPositionSet(void*, int, int);
extern void scrollArrowSetDepth(void*, f32);
extern void* scrollbarCtor(void*);
extern void scrollbarSetRect(void*, int, int, int);
extern void scrollbarSetTotalRows(void*, int);
extern void scrollbarSetPageRows(void*, int);
extern void scrollbarSetScrollRow(void*, int);
extern void scrollbarSetDepth(void*, f32);
extern void scrollbarArrowsReplace(void*, int);
extern void* textEffectCtor(void*);
extern void captionPanelSetLabel(void*, const char*);
extern s8 languageSlotFromSystemConfig(void);
extern void fn_80290DDC(char*, const char*, ...);
extern void* sheetLoadWithPalette(const char*, int);
#if TARGET_PC
extern FE10_PROTO void* procAutoSpawn(ptr32<const void>, void*);
#else
extern void* procAutoSpawn(void*, void*);
#endif
extern void actionStateSet(void*, int);

#define ADD(fl) do { \
    e->u = u; \
    { u32* h = gActorCreate(); e->h = h; h[1] = (u32)(u + 0x28); \
    h[0x11] = gAnimClipOpenDefault(unitAnimFilePathLookupByName(u, lbl_8036DEB0 + 0x9E)); \
    h[0] |= fl; \
    gActorBuffersAllocate(h); } \
    e++; p->n++; } while (0)

static inline LPage* PInit(LPage* g, void* vt) {
#if TARGET_PC
    *(u32*)((u8*)g + 0x58) = fe10_c32((const void*)(vt));
#else
    *(void**)((u8*)g + 0x58) = vt;
#endif
    return g;
}
static inline void PCopy(LPage* g) {
    s16* q = (s16*)g;
    int i;
    for (i = 0; i < g->n21; i++) { *(s16*)((u8*)q + 0x3E) = *(s16*)((u8*)q + 0x24); q++; }
}
static inline const char* LangName(void) {
    s8 m = languageSlotFromSystemConfig();
    if (m >= 0) return lbl_80389528[m];
    return lbl_804CA8F0;
}
static inline void SetTitle(LView* p) {
    if (p->x62 < 0) {
        switch (p->x6C) {
        case 1: case 2: captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xA3); break;
        case 5: captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xB4); break;
        default: captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xC4); break;
        }
    } else {
        switch (p->x6C) {
        case 1: case 2: captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xD3); break;
        case 5: captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xE4); break;
        default: captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xF4); break;
        }
    }
}
static inline void Swp(LEnt* e, int j) { LEnt t(e[j]); e[j] = e[j+1]; e[j+1] = t; }
static inline int LCmp(LView* p, int j) {
    return p->x67 * p->pages[p->x66 / 13]->cmp(&p->ents[j], p->x66 % 13);
}
static inline int LFind(LView* p, u8* m) {
#if TARGET_PC
    u8* t = ((u8*)fe10_p32(*(u32*)(m + 0x28)));
#else
    u8* t = *(u8**)(m + 0x28);
#endif
    int i;
    int n;
    if (t == 0) return -1;
    n = p->n;
    for (i = 0; i < n; i++) {
        if (p->ents[i].u == t) return i;
    }
    return -1;
}
static inline void* NewWin(int t) {
    void* m = heapAllocActive(100, lbl_804CA440, 0);
    if (m) m = scrollArrowsCreate(m, t);
    return m;
}

static inline void SetR(LView* p, R4 r) {
    R4 q = { 0x28, (u16)(p->x62 * 32 + 0x68 - p->x6A), 0x1B8, 0x16 };
    p->x58 = q;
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
void unitListOpen(LView* p) {
    int all;
    LEnt* e;
    p->x64 = 0;
    p->x62 = 0;
    p->x63 = 0;
    p->x68 = 0;
    p->x6A = 0;
    p->x6E = 0;
    p->x6F = 8;
    p->x70 = 0;
    p->x66 = 0;
    p->x65 = 0;
    p->x67 = 1;
    p->pages = 0;
    p->ents = 0;
    p->x50 = 0;
    p->x4C = 0;
    p->x40 = 0;
    p->x44 = 0;
    p->x48 = 0;
    p->x30 = 0;
    p->tex = 0;
    switch (p->x6C) {
    case 1: case 2: case 3:
        p->x70 = lbl_804CB700 & 0xF0000;
        lbl_804CB700 &= ~0xF0000;
        break;
    }
    p->n = 0;
    e = (LEnt*)fn_8028BE18(heapAllocMain(0x1BD8), (void*)unitListEntryCtor, 0, 0x1C, 0xFE);
    p->ents = e;
    switch (p->x6C) {
    case 1: {
        u32 m = 0x10000DC;
        {
        u8* nx; u8* u;
        for (u = lbl_804CB814[0].head; u != 0; u = nx) {
#if TARGET_PC
            nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
            nx = *(u8**)(u + 0xE8);
#endif
            if (*(u32*)(u + 0x10C) & m) continue;
            ADD(0xE021A000);
        }
        }
        {
        u8* nx; u8* u;
        for (u = lbl_804CB814[0].head; u != 0; u = nx) {
#if TARGET_PC
            nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
            nx = *(u8**)(u + 0xE8);
#endif
            if ((*(u32*)(u + 0x10C) & m) == 0) continue;
            ADD(0xE021A000);
        }
        }
        all = 0;
        break;
    }
    case 2: {
        {
        u8* nx; u8* u;
        for (u = lbl_804CB814[5].head; u != 0; u = nx) {
#if TARGET_PC
            nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
            nx = *(u8**)(u + 0xE8);
#endif
            if ((*(u32*)(u + 0x10C) & 0x400000) == 0) continue;
            ADD(0xE021A000);
        }
        }
        {
        u8* nx; u8* u;
        for (u = lbl_804CB814[5].head; u != 0; u = nx) {
#if TARGET_PC
            nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
            nx = *(u8**)(u + 0xE8);
#endif
            if (*(u32*)(u + 0x10C) & 0x400000) continue;
            ADD(0xE021A000);
        }
        }
        all = 0;
        break;
    }
    case 3: {
        {
        u8* nx; u8* u;
        for (u = lbl_804CB814[0].head; u != 0; u = nx) {
#if TARGET_PC
            nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
            nx = *(u8**)(u + 0xE8);
#endif
            ADD(0xE001A000);
        }
        }
        {
        u8* nx; u8* u;
        for (u = lbl_804CB814[5].head; u != 0; u = nx) {
#if TARGET_PC
            nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
            nx = *(u8**)(u + 0xE8);
#endif
            ADD(0xE001A000);
        }
        }
        all = 0;
        break;
    }
    case 4: {
        {
        u8* nx; u8* u;
        for (u = lbl_804CB814[p->x60].head; u != 0; u = nx) {
#if TARGET_PC
            nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
            nx = *(u8**)(u + 0xE8);
#endif
            ADD(0xE001A000);
        }
        }
        all = 0;
        break;
    }
    default: {
        {
        u8* nx; u8* u;
        for (u = lbl_804CB814[p->x60].head; u != 0; u = nx) {
            u32 f = *(u32*)(u + 0x10C);
#if TARGET_PC
            nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
            nx = *(u8**)(u + 0xE8);
#endif
            if ((f & 8) || (f & 0x10)) continue;
            ADD(0xE001A000);
        }
        }
        all = 1;
        break;
    }
    }
    if (p->n == 0) {
        procScriptGotoState(p, 0);
        return;
    }
    {
    e = p->ents;
    int i;
    for (i = 0; i < p->n; i++, e++) {
#if TARGET_PC   /* item slot: 32-bit data pointer */
        ptr32<void>* ls;
#else
        void** ls;
#endif
        battleInitFromTableSingle(lbl_803C8E80, e->u, -1);
        talkPartnersCollect(e->u, &e->s, 2, all);
#if TARGET_PC
        ls = (ptr32<void>*)battleUnitSecondSlotPtr(lbl_803C8E80);
#else
        ls = battleUnitSecondSlotPtr(lbl_803C8E80);
#endif
        { u8* bs = lbl_803C8E80;
        if (ls != 0 && *ls != 0) {
            e->w = *ls;
            e->s.rmax = *ls ? (u8)itemMinRangeBase(*ls, bs) : 0;
            e->s.rmin = *ls ? (u8)itemMaxRangeWithSkill(*ls, bs) : 0;
            e->s.atk = *(s16*)(bs + 0x448);
            e->s.hit = *(u16*)(bs + 0x44E);
            e->s.avo = *(s16*)(bs + 0x450);
            e->s.crit = *(s16*)(bs + 0x454);
            e->s.cavo = *(s16*)(bs + 0x456);
        } else {
            e->w = 0;
            e->s.rmax = 0;
            e->s.rmin = 0;
            e->s.atk = 0;
            e->s.hit = 0;
            e->s.avo = *(s16*)(bs + 0x450);
            e->s.crit = 0;
            e->s.cavo = *(s16*)(bs + 0x456);
        }
        }
    }
    }
    if (p->x6C == 5) {
        LPage* g;
        p->x6D = 1;
#if TARGET_PC
        p->pages = (ptr32<LPage>*)heapAllocMain(4);
#else
        p->pages = (LPage**)heapAllocMain(4);
#endif
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_80389848);
            g->a22 = 8; g->b23 = 7; g->n20 = 3;
            g->x24[0] = 0x70; g->x24[1] = 0xEA; g->x24[2] = 0x18F;
            g->n21 = 3;
            PCopy(g);
        }
        p->pages[0] = g;
        p->x66 = 0;
        p->x63 = 0;
    } else {
        LPage* g;
        p->x6D = 8;
#if TARGET_PC
        p->pages = (ptr32<LPage>*)heapAllocMain(0x20);
#else
        p->pages = (LPage**)heapAllocMain(0x20);
#endif
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_80389B0C);
            g->a22 = 0; g->b23 = 0; g->n20 = 6;
            g->x24[0] = 0x70; g->x24[1] = 0xEA; g->x24[2] = 0x18F; g->x24[3] = 0x1B7; g->x24[4] = 0x1E4; g->x24[5] = 0x202;
            g->n21 = 6;
            PCopy(g);
        }
        p->pages[0] = g;
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_80389AE8);
            g->a22 = 1; g->b23 = 1; g->n20 = 8;
            g->x24[0] = 0x70; g->x24[1] = 0xEA; g->x24[2] = 0x119; g->x24[3] = 0x148; g->x24[4] = 0x177; g->x24[5] = 0x1A6; g->x24[6] = 0x1D5; g->x24[7] = 0x204;
            g->n21 = 8;
            PCopy(g);
        }
        p->pages[1] = g;
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_80389A44);
            g->a22 = 2; g->b23 = 2; g->n20 = 5;
            g->x24[0] = 0x70; g->x24[1] = 0xEA; g->x24[2] = 0x199; g->x24[3] = 0x1C9; g->x24[4] = 0x1F9;
            g->n21 = 5;
            PCopy(g);
        }
        p->pages[2] = g;
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_80389A20);
            g->a22 = 3; g->b23 = 3; g->n20 = 7;
            g->x24[0] = 0x70; g->x24[1] = 0xEA; g->x24[2] = 0x123; g->x24[3] = 0x15C; g->x24[4] = 0x195; g->x24[5] = 0x1CE; g->x24[6] = 0x207;
            g->n21 = 7;
            PCopy(g);
        }
        p->pages[3] = g;
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_803899A8);
            g->a22 = 4; g->b23 = 4; g->n20 = 3;
            g->x24[0] = 0x70; g->x24[1] = 0xEA; g->x24[2] = 0x18A;
            g->n21 = 3;
            PCopy(g);
        }
        p->pages[4] = g;
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_80389984);
            g->a22 = 5; g->b23 = 5; g->n20 = 4;
            g->x24[0] = 0x70; g->x24[1] = 0xEA; g->x24[2] = 0x174; g->x24[3] = 0x1A6;
            g->n21 = 4;
            PCopy(g);
            g->x3E[3] += 0x1E;
        }
        p->pages[5] = g;
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_80389960);
            g->a22 = 6; g->b23 = 0; g->n20 = 0xD;
            g->x24[0] = 0x70; g->x24[1] = 0xE4; g->x24[2] = 0xFF; g->x24[3] = 0x11A; g->x24[4] = 0x135; g->x24[5] = 0x150; g->x24[6] = 0x16B; g->x24[7] = 0x186; g->x24[8] = 0x1A1; g->x24[9] = 0x1BC; g->x24[10] = 0x1D7; g->x24[11] = 0x1F2; g->x24[12] = 0x20D;
            g->n21 = 0xD;
            PCopy(g);
        }
        p->pages[6] = g;
        g = (LPage*)fn_80079150(0x5C);
        if (g != 0) {
            PInit(g, lbl_8038986C);
            g->a22 = 7; g->b23 = 6; g->n20 = 3;
            g->x24[0] = 0x70; g->x24[1] = 0xEA; g->x24[2] = 0x180;
            g->n21 = 3;
            PCopy(g);
            g->n21 = 2;
        }
        p->pages[7] = g;
        {
        u8 b = gameDataSettingsPtr(lbl_803CAB38)[0x22];
        p->x66 = b & 0x7F;
        if (b & 0x80) p->x67 = -1;
        }
        p->x63 = gameDataSettingsPtr(lbl_803CAB38)[0x21];
    }
    p->x68 = p->x63 * 0x150;
    switch (p->x6C) {
    case 1: case 2: break;
    default: LSort(p);
    }
    {
    int k = LFind(p, gameDataSettingsPtr(lbl_803CAB38));
    if (k >= 0) {
        p->x62 = k;
        if (k - p->x6A / 32 >= 8) {
            if (k == p->n - 1) p->x6A = (k - 8) * 32;
            else p->x6A = (k - 7) * 32;
        }
    }
    }
    {
    SetR(p, kRect);
    }
    p->x40 = NewWin(0);
    scrollArrowSetDirection(p->x40, 1);
    scrollArrowPositionSet(p->x40, 0x20, 0x4C);
    scrollArrowSetDepth(p->x40, 50.0f);
    p->x44 = NewWin(0);
    scrollArrowSetDirection(p->x44, 2);
    scrollArrowPositionSet(p->x44, 0x240, 0x4C);
    scrollArrowSetDepth(p->x44, 50.0f);
    {
    void* m = heapAllocActive(0x2C, lbl_804CA798, 0);
    if (m) m = scrollbarCtor(m);
    p->x4C = m;
    }
    scrollbarSetRect(p->x4C, 0x242, 0x6C, 0x118);
    scrollbarSetTotalRows(p->x4C, p->n << 5);
    scrollbarSetPageRows(p->x4C, 0x120);
    scrollbarSetScrollRow(p->x4C, p->x6A);
    scrollbarSetDepth(p->x4C, 300.0f);
    scrollbarArrowsReplace(p->x4C, 1);
    {
    void* m = heapAllocActive(0x30, lbl_804CA380, 0);
    if (m) m = textEffectCtor(m);
    p->x50 = m;
    }
    SetTitle(p);
    p->x48 = NewWin(2);
    scrollArrowSetDirection(p->x48, 8);
    scrollArrowPositionSet(p->x48, 0x1B8, 0x2C);
    scrollArrowSetDepth(p->x48, 50.0f);
    fn_80290DDC(lbl_8041EC48, lbl_8036DEB0 + 0x8B, LangName());
    p->tex = sheetLoadWithPalette(lbl_8041EC48, 0x2080);
    p->x30 = procAutoSpawn((void*)unitListDrawAll, p);
    actionStateSet(lbl_803CA870, 0x80);
}
}
