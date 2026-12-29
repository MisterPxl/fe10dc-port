#include "game/names.h"
/* Unit record list page */
#pragma inline_max_size(4000)
#pragma inline_max_total_size(30000)
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

extern char lbl_80373C40[];
extern char lbl_80392D1C[];
extern char lbl_80392D28[];
extern char lbl_80392D34[];
extern char lbl_80392D40[];
extern char lbl_804CAB58[8];
extern char lbl_804CAB60[8];
extern char lbl_804CAB68[4];
extern char lbl_804CAB6C[4];
extern char lbl_804CAB70[8];
void unitRankingScissorListArea(void*);
void recordRoomCornerAlphaFill(void*);
void gfxSetColour(int r, int g, int b, int a);
void gfxSetQuadPos(f32 x, f32 y);
void gfxSetQuadRect(f32 a, f32 b, f32 c, f32 d);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4* c);
#endif
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(C4* a, C4* b, C4* c, C4* d);
#endif
#if TARGET_PC
void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSet(void* f, void* a);
#endif
void gfxSetQuadCorner1Y(f32 s);
void gfxTextSetOffsetXColour(f32 s, int a, C4* c);
void gfxAppendText(const char* s);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxDepthAdd(f32 v);
void modelGlowRender(int a);
const char* personDisplayName(void* p);
const char* recordDisplayName(void* p);
C4* textColourGet(int i);
int textWidthEscaped(const char* s, int a, f32 v);
void* chapterDataFind(int a);
const char* nameStringBuildSuffix1(void* p);
const char* nameStringBuildSuffix0(void* p);

#if TARGET_PC
struct Pair { FE10_P32(void) first; FE10_P32(void) second; };
#else
struct Pair { void* first; void* second; };
#endif
void recordRoomUnitModelPlace(Pair* p, f32 a, f32 b);

#if TARGET_PC
struct It { FE10_P32(Pair) p; It& operator--() { --p; return *this; } Pair& operator*() const { return *p; } };
#else
struct It { Pair* p; It& operator--() { --p; return *this; } Pair& operator*() const { return *p; } };
#endif
struct RI {
    It tmp;
    It cur;
    RI() {}
    RI(It x) { cur = x; }
    Pair& operator*() { tmp = cur; tmp.p--; return *tmp.p; }
    Pair* operator->() { return &**this; }
    RI& operator++() { cur.p--; return *this; }
};
struct CRI {
    It tmp;
    It cur;
    CRI(const RI& o) { cur = o.cur; }
    ~CRI() {}
    Pair& operator*() { tmp = cur; --tmp; return *tmp; }
    Pair* operator->() { return &**this; }
    CRI& operator++() { --cur; return *this; }
};
static inline bool operator!=(const CRI& a, const RI& b) { return a.cur.p != b.cur.p; }
#if TARGET_PC
struct Vect {
    FE10_P32(Pair) begin;
    int size;
    RI rbegin() { It x; x.p = begin + size; return RI(x); }
    RI rend() { It x; x.p = begin; return RI(x); }
};
#else
struct Vect {
    Pair* begin;
    int size;
    RI rbegin() { It x; x.p = begin + size; return RI(x); }
    RI rend() { It x; x.p = begin; return RI(x); }
};
#endif

#if TARGET_PC
struct Rec {
    u8 pad[0x38];
    FE10_P32(void) tex;
    u8 pad3C[8];
    u32 m44;
    u8 pad48[8];
    u16 m50, m52;
    u8 pad54[0x18];
    Vect list;
    u8 pad74[4];
    u8 m78;
};
#else
struct Rec {
    u8 pad[0x38];
    void* tex;
    u8 pad3C[8];
    u32 m44;
    u8 pad48[8];
    u16 m50, m52;
    u8 pad54[0x18];
    Vect list;
    u8 pad74[4];
    u8 m78;
};
#endif

static C4 kc = {0x3C, 0x3C, 0x3C, 0x7F};

static inline void img(void* tex, int i, u8 b, u8 a, f32 x, f32 y, f32 w, f32 h) {
    gfxStateBegin();
    gfxStateLoadSheetTexture(tex, i, 0x11);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetColour(b, b, b, a);
    gfxSetQuadRectOffset(x, y, 0.0f, 0.0f, w, h);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}
static inline void pdraw(Pair p, f32 a, f32 b) { recordRoomUnitModelPlace(&p, a, b); }
static inline C4 mk5() { C4 r = kc; return r; }
static inline void hdr(f32 x, f32 y) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
}
static inline void txt(f32 x, f32 y, int cn, int n, const char* s) {
    hdr(x, y);
    { C4 c = *textColourGet(cn); gfxSetColourPacked(&c); }
    gfxSetQuadCorner1Y(1.0f);
    gfxTextSetOffsetXColour(1.0f, 1, textColourGet(n));
    gfxAppendText(s);
    gfxDrawEnd();
}
static inline void grad(C4 d, C4 c, C4 b, C4 a) { gfxSetVertexColours(&d, &c, &b, &a); }
static inline BOOL vis(u16 y) {
    if (y + 0x50 < 0x50 || y > 0x1EF) return 0;
    return 1;
}
static inline u16 rowY(Rec* o, int i) { return o->m44 + (u16)i * 0x50 + 0x50; }

void recordRoomDrawRecords(Rec* o) {
    char buf[0x50];
/*P*/
    Pair* end;
    u16 y;
    Pair* e;
    int j;
    int i;
    const char* n;
    void* t0;
    u8 b;
    void* t;
    u8 b2;
    u8 a;
    u8 a2;
    const char* m;
    s8 lang;
    void* v;
    void* v2;
    u8* u;
    u16 w2;
    u16 w3;
    u16 w;
    u16 yy;
/*E*/
    lang = saveSystemBlockAddress()[0x1BC8];
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxStateEnd();
    a = o->m52; b = o->m50; t0 = o->tex;
    img(t0, 1, b, a, 0.0f, 24.0f, 608.0f, 80.0f);
    a2 = o->m52; b2 = o->m50; t = o->tex;
    img(t, 2, b2, a2, 0.0f, 400.0f, 608.0f, 24.0f);
    gfxStateBegin();
    gfxSetStateCallback(unitRankingScissorListArea, 0);
    gfxStateEnd();
    e = o->list.begin;
    end = e + o->list.size;
    for (i = 0; e != end; e++, i++) {
        if (i >= o->m78 - 5) break;
        C4 c = mk5();
        y = o->m44 + 0x50 + (u16)i * 0x50;
        if (vis(y)) {
            gfxStateBegin();
            transformSetTranslateScale(0.0f, y, 800.0f, 1.0f);
            gfxStateEnd();
            t = o->tex;
            img(t, 3, 0xFF, 0xFF, 96.0f, 8.0f, 160.0f, 22.0f);
            t = o->tex;
            img(t, 4, 0xFF, 0xFF, 456.0f, 8.0f, 120.0f, 22.0f);
            gfxStateBegin();
            gfxStateLoadTexture(0, 0x12);
            gfxStateEnd();
            gfxDrawBegin(3);
            gfxSetQuadRect(256.0f, 18.0f, 200.0f, 2.0f);
            grad(c, c, c, c);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxStateBegin();
            transformSetTranslateScale(0.0f, y, 300.0f, 1.0f);
            gfxStateEnd();
#if TARGET_PC
            fn_80290DDC(buf, lbl_80373C40 + 0x19, personDisplayName(((void*)fe10_p32(*(u32*)((u8*)e->first + 0xEC)))));
#else
            fn_80290DDC(buf, lbl_80373C40 + 0x19, personDisplayName(*(void**)((u8*)e->first + 0xEC)));
#endif
            txt(115.0f, 7.0f, 1, 2, buf);
            if (lang == 0) {
                fn_80290DDC(buf, lbl_80373C40 + 0x1C, *(u16*)((u8*)e->first + 900));
                w = textWidthEscaped(buf, -1, 1.0f);
                txt((s16)(0x208 - w), 7.0f, 1, 2, buf);
                fn_80290DDC(buf, lbl_80373C40 + 0x19, messageTextResolve(lbl_80373C40 + 0x1F));
                txt(528.0f, 7.0f, 1, 2, buf);
            } else {
                fn_80290DDC(buf, lbl_80373C40 + 0x27, messageTextResolve(lbl_80373C40 + 0x1F), *(u16*)((u8*)e->first + 900));
                w2 = textWidthEscaped(buf, -1, 1.0f);
                txt((s16)(0x21C - w2), 7.0f, 1, 2, buf);
            }
            {
                u = (u8*)e->first;
#if TARGET_PC
                if ((((u8*)fe10_p32(*(u32*)(u + 0xF4))))[8] != 6)
#else
                if ((*(u8**)(u + 0xF4))[8] != 6)
#endif
                {
#if TARGET_PC
                        fn_80290DDC(buf, lbl_80373C40 + 0x19, recordDisplayName(((void*)fe10_p32(*(u32*)(u + 0xF0)))));
#else
                        fn_80290DDC(buf, lbl_80373C40 + 0x19, recordDisplayName(*(void**)(u + 0xF0)));
#endif
                    txt(260.0f, 22.0f, 8, 0x2A, buf);
                    fn_80290DDC(buf, lbl_80373C40 + 0x2D);
                    txt(400.0f, 22.0f, 8, 0x2A, buf);
                    fn_80290DDC(buf, lbl_80373C40 + 0x1C, *(s8*)((u8*)e->first + 0xFE));
                    w3 = textWidthEscaped(buf, -1, 1.0f);
                    txt((s16)(0x1BC - ((u32)w3 >> 1)), 22.0f, 8, 0x2A, buf);
                } else if (lang == 0) {
                    v = chapterDataFind(u[0x38E]);
                    if (*(u32*)(u + 0x10C) & 0x20) {
                        m = messageTextResolve(lbl_80392D28);
                        n = nameStringBuildSuffix1(v);
                        fn_80290DDC(buf, lbl_804CAB60, nameStringBuildSuffix0(v), n, m);
                    } else {
                        m = messageTextResolve(lbl_80392D1C);
                        n = nameStringBuildSuffix1(v);
                        fn_80290DDC(buf, lbl_804CAB58, nameStringBuildSuffix0(v), n, m);
                    }
                    txt(260.0f, 22.0f, 2, 0x2A, buf);
                } else {
                    if (*(u32*)(u + 0x10C) & 0x20) {
                        fn_80290DDC(buf, lbl_804CAB6C, messageTextResolve(lbl_80392D40));
                    } else {
                        fn_80290DDC(buf, lbl_804CAB68, messageTextResolve(lbl_80392D34));
                    }
                    txt(260.0f, 22.0f, 2, 0x2A, buf);
                    {
                        v2 = chapterDataFind(((u8*)e->first)[0x38E]);
                        fn_80290DDC(buf, lbl_804CAB70, nameStringBuildSuffix0(v2), nameStringBuildSuffix1(v2));
                    }
                    txt(260.0f, 43.0f, 2, 0x2A, buf);
                }
            }
        }
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 200.0f, 1.0f);
    gfxStateLoadTexture(0, 0x410);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(0xB);
    drawStateCallbackSet(recordRoomCornerAlphaFill, 0);
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateEnd();
    {
        j = o->m78 - 1;
        CRI it = o->list.rbegin();
        for (; it != o->list.rend(); ++it, j--) {
            yy = o->m44 + 0x50 + (u16)j * 0x50;
            if (j < o->m78 - 5 && vis(yy) && it->second != 0) {
                pdraw(*it, 64.0f, yy + 0x32);
            }
        }
    }
    modelGlowRender(0xC7);
}

}
