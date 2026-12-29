#include "game/names.h"
/* NEAR MISS: 41 words, registers only, same size. n should be r27 with tex r26 in the first three draws (tex r28 later); later branches want x r21, alpha r24, v r21, m r24, a r23. No declaration order reaches it. */
/* Unit record page draw (WRR_* strings) */
#pragma inline_max_size(4000)
#pragma inline_max_total_size(30000)
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

extern u8 lbl_804CAB57;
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
void gfxSetColour(int r, int g, int b, int a);
void gfxSetQuadPos(f32 x, f32 y);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4* c);
#endif
void gfxSetQuadCorner1Y(f32 s);
void gfxTextSetOffsetXColour(f32 s, int a, C4* c);
void gfxAppendText(const char* s);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxClearStateCallback(void);
#if TARGET_PC
FE10_PROTO void procBUnitInfoSpawn(ptr32<const void>, void* o);
#else
void procBUnitInfoSpawn(void* u, void* o);
#endif
void bUnitInfoAlphaSet(int a);
void bUnitInfoDepthSet(int a);
void bUnitInfoRectSet(int x, int y, int w, int h);
void recordRoomUnitScissorSet(void*);
void faceDrawWithMouthAndEyes(int x, int y, int a, void* p);
void* effectNodeCreateByNameOnScreen(const char* s, void* p);
void effectSetPosition(f32 x, f32 y, f32 z, void* p);
const char* personDisplayName(void* p);
const char* jobNameRubyText(void* p);
const char* recordDisplayName(void* p);
C4* textColourGet(int i);
int textWidthEscaped(const char* s, int a, f32 v);
void* chapterDataFind(int a);
const char* nameStringBuildSuffix1(void* p);
const char* nameStringBuildSuffix0(void* p);

#if TARGET_PC
struct Rec {
    u8 pad[0x30];
    u8 m30; u8 pad31; u16 m32;
    u8 pad34[4];
    FE10_P32(void) tex;
    u8 pad3C[8];
    int m44;
    u8 pad48[0xE];
    s16 m56, m58, m5A, m5C, m5E, m60, m62;
    u8 pad64[8];
    FE10_P32(u8*) m6C;
    u8 pad70[8];
    u8 m78, m79;
    u8 pad7A[2];
    FE10_P32(void) m7C[8];
};
#else
struct Rec {
    u8 pad[0x30];
    u8 m30; u8 pad31; u16 m32;
    u8 pad34[4];
    void* tex;
    u8 pad3C[8];
    int m44;
    u8 pad48[0xE];
    s16 m56, m58, m5A, m5C, m5E, m60, m62;
    u8 pad64[8];
    u8** m6C;
    u8 pad70[8];
    u8 m78, m79;
    u8 pad7A[2];
    void* m7C[8];
};
#endif

static inline void img(void* tex, int i, u8 a, f32 x, f32 y, f32 w, f32 h, int f) {
    gfxStateBegin();
    gfxStateLoadSheetTexture(tex, i, 0x11);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetColour(0xFF, 0xFF, 0xFF, a);
    gfxSetQuadRectOffset(x, y, 0.0f, 0.0f, w, h);
    drawStateQuadFinish(f);
    gfxDrawEnd();
}
static inline void hdr(u8 a, int m, f32 x, f32 y) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxSetAlphaScale(a);
    gfxStateEnd();
    gfxDrawBegin(m);
    gfxSetQuadPos(x, y);
}
static inline void tail(int n, const char* b) {
    gfxSetQuadCorner1Y(1.0f);
    gfxTextSetOffsetXColour(1.0f, 1, textColourGet(n));
    gfxAppendText(b);
    gfxDrawEnd();
}
static inline void setc(C4 c) { gfxSetColourPacked(&c); }
static inline void txtm(int m, u8 a, f32 x, f32 y, u8 r, u8 g, u8 b, int n, const char* s) {
    hdr(a, m, x, y);
    { C4 d; C4 c; c.a = lbl_804CAB57; c.r = r; c.g = g; c.b = b; *(u32*)&d = *(u32*)&c; gfxSetColourPacked(&d); }
    tail(n, s);
}
static inline void txt(u8 a, f32 x, f32 y, u8 r, u8 g, u8 b, int n, const char* s) {
    txtm(5, a, x, y, r, g, b, n, s);
}
static inline void txt9(u8 a, f32 x, f32 y, u8 r, u8 g, u8 b, int n, const char* s) {
    txtm(9, a, x, y, r, g, b, n, s);
}
static inline void txt2m(u8 a, f32 x, f32 y, int cn, int n, const char* s) {
    hdr(a, 5, x, y);
    { C4 c = *textColourGet(cn); gfxSetColourPacked(&c); }
    tail(n, s);
}
static inline void txt2(u8 a, f32 x, f32 y, int cn, int n, const char* s) { txt2m(a, x, y, cn, n, s); }
static inline void pos(f32 y, f32 z) {
    gfxStateBegin();
    transformSetTranslateScale(0.0f, y, z, 1.0f);
    gfxStateEnd();
}
static inline void clip(int y, Rec* o) {
    int r = widescreenFlagGet();
    int x = 0x133;
    int w;
    if (r != 0) x = 0x148;
    r = widescreenFlagGet();
    w = 0xC3;
    if (r != 0) w = 0x94;
    bUnitInfoRectSet(x, y, w, 0x10B);
}

static inline u16 cnt(Rec* o) { return o->m78 - o->m79; }

void recordRoomDrawBattleCounts(Rec* o) {
    char buf[0x50];
/*P*/
    u16 n;
    const char* S;
    s8 lang;
    s16 sy;
    u8* u;
    u16 w;
/*E*/
    sy = o->m44;
#if TARGET_PC
    u = ((u8*)fe10_p32(*(u32*)((u8*)o->m6C + o->m79 * 8)));
#else
    u = *(u8**)((u8*)o->m6C + o->m79 * 8);
#endif
    n = cnt(o);
    lang = saveSystemBlockAddress()[0x1BC8];
    pos(sy, 695.0f);
    img(o->tex, 5, o->m56, 47.0f, 31.0f, 514.0f, 386.0f, 0);
    pos(sy, 300.0f);
    img(o->tex, 0xC, o->m56, 315.0f, 112.0f, 180.0f, 8.0f, 1);
    img(o->tex, 0xD, o->m56, 315.0f, 371.0f, 180.0f, 8.0f, 1);
    {
        s16 a; s16 b;
        if (widescreenFlagGet() != 0) { a = 0x15; b = 0x18; } else { a = 0; b = 0; }
        img(o->tex, 0xE, o->m56, (s16)(a + 0x133), 112.0f, 8.0f, 267.0f, 0);
        img(o->tex, 0xF, o->m56, (s16)(0x1EE - b), 112.0f, 8.0f, 267.0f, 0);
    }
    if (o->m32 == 0 && o->m30 == 3) {
        procBUnitInfoSpawn(u, o);
        bUnitInfoAlphaSet(0);
        bUnitInfoDepthSet(600);
        clip(0x70, o);
    } else if (o->m32 >= 0xAA) {
        bUnitInfoAlphaSet((u8)o->m62);
        clip(sy + 0x70, o);
    }
    gfxStateBegin();
    transformSetTranslateScale(93.0f, sy + 0x74, 694.0f, 1.0f);
    gfxSetStateCallback(recordRoomUnitScissorSet, 0);
    gfxStateEnd();
    faceDrawWithMouthAndEyes(0x5D, 0x74, o->m62, o->m7C[n - 1]);
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    {
        int i;
        switch (n) {
        case 1: i = 7; break;
        case 2: i = 8; break;
        case 3: i = 9; break;
        case 4: i = 10; break;
        case 5: i = 0xB; break;
        }
        pos(sy, 299.0f);
        img(o->tex, i, o->m62, 140.0f, 41.0f, 100.0f, 56.0f, 1);
    }
    if (o->m32 == 100 && o->m30 == 3) {
        void* e;
        S = lbl_80373C40;
        fn_80290DDC(buf, S + 0x30, n);
        e = effectNodeCreateByNameOnScreen(buf, o);
        {
            int r = widescreenFlagGet();
            int x = 0x130;
            if (r != 0) x = 0x114;
            effectSetPosition(x, 224.0f, 0.0f, e);
        }
#if TARGET_PC
        *(s16*)(((u8*)fe10_p32(*(u32*)((u8*)e + 0x30))) + 8) = 0x121;
#else
        *(s16*)(*(u8**)((u8*)e + 0x30) + 8) = 0x121;
#endif
    }
    img(o->tex, 6, o->m56, 58.0f, 224.0f, 265.0f, 62.0f, 0);
    pos(sy, 298.0f);
    {
#if TARGET_PC
        const char* m = personDisplayName(((void*)fe10_p32(*(u32*)(u + 0xEC))));
#else
        const char* m = personDisplayName(*(void**)(u + 0xEC));
#endif
        S = lbl_80373C40;
        fn_80290DDC(buf, S + 0x19, m);
    }
    {
        w = textWidthEscaped(buf, -1, 1.0f);
        txt(o->m62, (s16)(0xC1 - ((u32)w >> 1)), 233.0f, 0x2B, 0x1B, 6, 0x2A, buf);
    }
    fn_80290DDC(buf, S + 0x19, messageTextResolve(S + 0x3D));
    txt(o->m58, 112.0f, 290.0f, 0x6F, 0xA7, 0x50, 2, buf);
    fn_80290DDC(buf, S + 0x19, messageTextResolve(S + 0x4C));
    txt(o->m5A, 112.0f, 318.0f, 0x6F, 0xA7, 0x50, 2, buf);
    fn_80290DDC(buf, S + 0x19, messageTextResolve(S + 0x5C));
    txt(o->m5C, 112.0f, 346.0f, 0x6F, 0xA7, 0x50, 2, buf);
    if (lang == 0) {
        fn_80290DDC(buf, S + 0x1C, u[0x38F]);
        w = textWidthEscaped(buf, -1, 1.0f);
        txt(o->m58, (s16)(0xF8 - w), 290.0f, 0xFC, 0xED, 200, 2, buf);
        fn_80290DDC(buf, S + 0x19, messageTextResolve(S + 0x69));
        txt(o->m58, 256.0f, 290.0f, 0xC4, 0xA2, 0x58, 2, buf);
        fn_80290DDC(buf, S + 0x1C, *(u16*)(u + 0x382));
        w = textWidthEscaped(buf, -1, 1.0f);
        txt(o->m5A, (s16)(0xF8 - w), 318.0f, 0xFC, 0xED, 200, 2, buf);
        fn_80290DDC(buf, S + 0x19, messageTextResolve(S + 0x73));
        txt(o->m5A, 256.0f, 318.0f, 0xC4, 0xA2, 0x58, 2, buf);
        fn_80290DDC(buf, S + 0x1C, *(u16*)(u + 900));
        w = textWidthEscaped(buf, -1, 1.0f);
        txt(o->m5C, (s16)(0xF8 - w), 346.0f, 0xFC, 0xED, 200, 2, buf);
        fn_80290DDC(buf, S + 0x19, messageTextResolve(S + 0x1F));
        txt(o->m5C, 256.0f, 346.0f, 0xC4, 0xA2, 0x58, 2, buf);
    } else {
        fn_80290DDC(buf, S + 0x7E, messageTextResolve(S + 0x69), u[0x38F]);
        w = textWidthEscaped(buf, -1, 1.0f);
        txt2(o->m58, (s16)(0x114 - w), 290.0f, 0, 2, buf);
        fn_80290DDC(buf, S + 0x7E, messageTextResolve(S + 0x73), *(u16*)(u + 0x382));
        w = textWidthEscaped(buf, -1, 1.0f);
        txt2(o->m5A, (s16)(0x114 - w), 318.0f, 0, 2, buf);
        fn_80290DDC(buf, S + 0x7E, messageTextResolve(S + 0x1F), *(u16*)(u + 900));
        w = textWidthEscaped(buf, -1, 1.0f);
        txt2(o->m5C, (s16)(0x114 - w), 346.0f, 0, 2, buf);
    }
#if TARGET_PC
    if ((((u8*)fe10_p32(*(u32*)(u + 0xF4))))[8] != 6)
#else
    if ((*(u8**)(u + 0xF4))[8] != 6)
#endif
    {
        int x;
        if (lang == 0) {
#if TARGET_PC
            fn_80290DDC(buf, lbl_80373C40 + 0x19, jobNameRubyText(((void*)fe10_p32(*(u32*)(u + 0xF0)))));
#else
            fn_80290DDC(buf, lbl_80373C40 + 0x19, jobNameRubyText(*(void**)(u + 0xF0)));
#endif
            txt9(o->m5E, 318.0f, 52.0f, 0x2B, 0x1B, 6, 0x2A, buf);
        }
#if TARGET_PC
        fn_80290DDC(buf, lbl_80373C40 + 0x19, recordDisplayName(((void*)fe10_p32(*(u32*)(u + 0xF0)))));
#else
        fn_80290DDC(buf, lbl_80373C40 + 0x19, recordDisplayName(*(void**)(u + 0xF0)));
#endif
        if ((s8)saveSystemBlockAddress()[0x1BC8] != 0 && widescreenFlagGet() == 0) {
            x = 0x13C;
        } else {
            x = 0x13E;
        }
        txt(o->m5E, x, 76.0f, 0x2B, 0x1B, 6, 0x2A, buf);
        fn_80290DDC(buf, lbl_80373C40 + 0x9C);
        if ((s8)saveSystemBlockAddress()[0x1BC8] != 0 && widescreenFlagGet() == 0) {
            x = 0x1C5;
        } else {
            x = 0x1CA;
        }
        txt(o->m60, x, 76.0f, 0xF9, 0xD4, 0x79, 2, buf);
        fn_80290DDC(buf, lbl_80373C40 + 0x1C, *(s8*)(u + 0xFE));
        w = textWidthEscaped(buf, -1, 1.0f);
        txt(o->m60, (s16)(0x1F0 - w), 76.0f, 0xFC, 0xED, 200, 2, buf);
    } else {
        if (lang == 0) {
            void* v = chapterDataFind(u[0x38E]);
            if (*(u32*)(u + 0x10C) & 0x20) {
                const char* m = messageTextResolve(lbl_80392D28);
                const char* a = nameStringBuildSuffix1(v);
                fn_80290DDC(buf, lbl_804CAB60, nameStringBuildSuffix0(v), a, m);
            } else {
                const char* m = messageTextResolve(lbl_80392D1C);
                const char* a = nameStringBuildSuffix1(v);
                fn_80290DDC(buf, lbl_804CAB58, nameStringBuildSuffix0(v), a, m);
            }
            txt2(o->m5E, 318.0f, 76.0f, 2, 0x2A, buf);
        } else {
            if (*(u32*)(u + 0x10C) & 0x20) {
                fn_80290DDC(buf, lbl_804CAB6C, messageTextResolve(lbl_80392D40));
            } else {
                fn_80290DDC(buf, lbl_804CAB68, messageTextResolve(lbl_80392D34));
            }
            txt2(o->m5E, 318.0f, 52.0f, 2, 0x2A, buf);
            {
                void* v = chapterDataFind(u[0x38E]);
                const char* a = nameStringBuildSuffix1(v);
                fn_80290DDC(buf, lbl_804CAB70, nameStringBuildSuffix0(v), a);
            }
            txt2(o->m5E, 318.0f, 76.0f, 2, 0x2A, buf);
        }
    }
}

}
