#include "game/names.h"
/* r20: `sched` (check_regs.py). Staff roll draw. Changes against the wip draft:
   - in the banner branch `xa = 0` comes first and ONE zero colour word `W z` (declared right after it) is shared by
     both gradient calls; the compiler then keeps a single zero register for xa and the colour words, as the original
     does (the draft had two block-scoped zeros and one `li` too many);
   - the second line of a two-line left column is `(s16)(y + 0x14)`, the centred one `(s16)y + 0x14` (the draft had
     the two casts the other way round).
   k0/k1/k2 hold the bytes of lbl_804D0B20+0/+4/+8 (000000FF, 000000FF, FFFFFFFF).
   Moved instruction (dd.py -u): one `extsh r5,r0` of the y argument against one `lfs f2` before textDrawFormattedScaledMode. */
/* Staff roll: draw */
#pragma inline_max_size(4000)
#pragma inline_max_total_size(30000)
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

extern char lbl_80373ECC[];
extern char lbl_80392EBC[];
extern char lbl_80392EA4[];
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
void gfxSetQuadCorner1Y(f32 s);
void gfxAppendText(const char* s);
C4* textColourGet(int i);
int textWidthEscaped(const char* s, int a, f32 v);
int textHeightMeasureEscaped(const char* s, int a, f32 v);
void textDrawFormattedScaledMode(int a, int x, int y, int b, int c, int d, f32 s, f32 t, const char* f, ...);
void* memcpy(void* a, const void* b, u32 n);

#if TARGET_PC
struct Roll {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    f32 m34;
    u8 pad38[0x1C];
    FE10_P32(void) tex;
    s16 m58;
    u8 m5A;
    u8 pad5B;
    f32 m5C;
    u8 pad60[4];
    f32 m64;
    u8 pad68[0x14];
    s16 m7C, m7E, m80, m82;
    u8 pad84[0x14];
    u16 m98;
    u8 pad9A[2];
    FE10_P32(be32) m9C;   /* StaffRollData.bin entries: big-endian words */
};
#else
struct Roll {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    f32 m34;
    u8 pad38[0x1C];
    void* tex;
    s16 m58;
    u8 m5A;
    u8 pad5B;
    f32 m5C;
    u8 pad60[4];
    f32 m64;
    u8 pad68[0x14];
    s16 m7C, m7E, m80, m82;
    u8 pad84[0x14];
    u16 m98;
    u8 pad9A[2];
    u32* m9C;
};
#endif

static C4 k0 = {0, 0, 0, 0xFF};
static C4 k1 = {0, 0, 0, 0xFF};
static C4 k2 = {0xFF, 0xFF, 0xFF, 0xFF};

static inline void grad(C4 a, C4 b, C4 c, C4 d) { gfxSetVertexColours(&a, &b, &c, &d); }
static inline C4 mk0() { C4 r = k0; return r; }
static inline C4 mk1() { C4 r = k1; return r; }
static inline C4 mk2() { C4 r = k2; return r; }
struct W { u32 v; };
static inline void gradA(W a, W b, C4 c, C4 d) { gfxSetVertexColours((C4*)&a, (C4*)&b, &c, &d); }
static inline void gradB(C4 a, C4 b, W c, W d) { gfxSetVertexColours(&a, &b, (C4*)&c, (C4*)&d); }
static inline void setc(C4 c) { gfxSetColourPacked(&c); }
#define CENTER(str, sc, d) { \
    const char* s = messageTextResolve(str); \
    s16 w = textWidthEscaped(s, 4, sc); \
    s16 h = textHeightMeasureEscaped(s, 4, sc); \
    int x = 0x130 - (w >> 1); \
    int y0 = 0xE0 - (h >> 1); \
    int y = y0 d; \
    f32 fx = x; \
    f32 fy = y; \
    gfxDrawBegin(8); \
    gfxSetQuadPos(fx, fy); \
    setc(*textColourGet(1)); \
    gfxSetQuadCorner1Y(sc); \
    gfxAppendText(s); \
    gfxDrawEnd(); }
static inline BOOL hasNL(const char* s) {
    int k;
    for (k = 0; s[k] != 0; k++) {
        if (s[k] == '\n') return 1;
    }
    return 0;
}
static inline int findNL(const char* s) {
    int r = -1;
    int i = 0;
    for (; *s != 0; s++) {
        if (*s == '\n') {
            r = i;
            break;
        }
        i++;
    }
    return r;
}
#define TXT8(x, y, sc, s) { \
    gfxDrawBegin(8); \
    gfxSetQuadPos(x, y); \
    setc(*textColourGet(1)); \
    gfxSetQuadCorner1Y(sc); \
    gfxAppendText(s); \
    gfxDrawEnd(); }
static inline BOOL vis(s16 y) {
    BOOL b = 0;
    if ((f32)y < 448.0f && (f32)y + 50.0f > 0.0f) b = 1;
    return b;
}

void staffRollDraw(Roll* o) {
    char buf[0x100];
/*P*/
    int xb;
    int i;
    const char* a;
    const char* b;
    const char* c;
    int n;
    int xa;
    int y;
    const char* S;
    int six;
/*E*/
    o->m34 += 16.666666f;
    if (o->m5A != 0) o->m5C -= o->m64;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 300.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(3);
    {
        C4 k = mk0();
        gfxSetQuadRect(0.0f, 0.0f, 608.0f, 448.0f);
        grad(k, k, k, k);
    }
    drawStateQuadFinish(0);
    gfxDrawEnd();
    if (o->m7C != 0) {
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 200.0f, 1.0f);
        gfxSetAlphaScale((u8)o->m7C);
        gfxStateLoadTexture(0, 0x13);
        gfxStateEnd();
        CENTER(lbl_80373ECC + 0x1BF, 1.5f, )
    }
    if (o->m7E != 0 && o->m30 == 1 && *o->m9C != 999) {
        if ((s8)saveSystemBlockAddress()[0x1BC8] == 0) {
            xa = 0x21A;
            xb = 0;
        } else {
            C4 k = mk1();
            xa = 0; W z; z.v = 0;
            xb = 400;
            gfxStateBegin();
            transformSetTranslateScale(0.0f, 400.0f, 150.0f, 1.0f);
            gfxSetAlphaScale((u8)o->m7E);
            gfxStateLoadTexture(0, 0x12);
            gfxStateEnd();
            gfxDrawBegin(3);
            six = 6;
            gfxSetQuadRect(0.0f, 0.0f, 608.0f, six);
            gradA(z, z, k, k);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxDrawBegin(3);
            { int h = 0x14; gfxSetQuadRect(0.0f, six, 608.0f, h); }
            grad(k, k, k, k);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxDrawBegin(3);
            { int y2 = 0x1A; gfxSetQuadRect(0.0f, y2, 608.0f, six); }
            gradB(k, k, z, z);
            drawStateQuadFinish(0);
            gfxDrawEnd();
        }
        gfxStateBegin();
        transformSetTranslateScale(xa, xb, 100.0f, 1.0f);
        gfxStateLoadSheetTexture(o->tex, *o->m9C, 0x21);
        gfxSetAlphaScale((u8)o->m7E);
        gfxStateEnd();
        gfxDrawBegin(3);
        {
            C4 k = mk2();
            gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 608.0f, 448.0f);
            grad(k, k, k, k);
        }
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
    gfxStateBegin();
    transformSetTranslateScale(o->m58, 0.0f, 200.0f, 1.0f);
    gfxSetAlphaScale((u8)o->m80);
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    i = 0;
    y = (int)o->m5C;
    if ((int)o->m98 > 0) {
        S = lbl_80373ECC;
        for (; i < o->m98; i++) {
            if (i != 0) {
                fn_80290DDC(lbl_80392EBC, lbl_80392EA4, i - 1);
                if (hasNL(messageTextResolve(lbl_80392EBC))) {
                    y = (s16)(y + 0x2A);
                } else {
                    y = (s16)(y + 0x20);
                }
            }
            if (vis((s16)y)) {
                char* q = (char*)S + 0x1D3;
                fn_80290DDC(q, S + 0x1E8, i);
                a = messageTextResolve(q);
                fn_80290DDC(q, S + 0x1FE, i);
                b = messageTextResolve(q);
                fn_80290DDC(q, S + 0x214, i);
                c = messageTextResolve(q);
                if (a != 0) {
                    memcpy(buf, a, 0x100);
                    n = findNL(buf);
                    if (n == -1) {
                        s16 w = textWidthEscaped(a, 4, 1.0f);
                        textDrawFormattedScaledMode(8, (s16)(int)(f32)(0x120 - w), (s16)y, 1, 0, 0, 1.0f, 0.0f, a);
                    } else {
                        const char* a2 = a + n + 1;
                        s16 w = textWidthEscaped(a2, 4, 1.0f);
                        textDrawFormattedScaledMode(8, (s16)(int)(f32)(0x120 - w), (s16)(y + 0x14), 1, 0, 0, 1.0f, 0.0f, a2);
                        buf[n] = 0;
                        w = textWidthEscaped(buf, 4, 1.0f);
                        textDrawFormattedScaledMode(8, (s16)(int)(f32)(0x120 - w), (s16)y, 1, 0, 0, 1.0f, 0.0f, buf);
                    }
                }
                if (b != 0) {
                    s16 w = textWidthEscaped(b, 4, 1.0f);
                    textDrawFormattedScaledMode(8, (s16)(int)(f32)(0x130 - (w >> 1)), (s16)y, 1, 0, 0, 1.0f, 0.0f, b);
                }
                if (c != 0) {
                    memcpy(buf, c, 0x100);
                    n = findNL(buf);
                    if (n == -1) {
                        if (*c == '[') {
                            TXT8(320.0f, (s16)y, 0.8f, c)
                        } else {
                            textDrawFormattedScaledMode(8, 0x140, (s16)y, 1, 0, 0, 1.0f, 0.0f, c);
                        }
                    } else {
                        TXT8(320.0f, (s16)y + 0x14, 0.8f, c + n + 1)
                        buf[n] = 0;
                        textDrawFormattedScaledMode(8, 0x140, (s16)y, 1, 0, 0, 1.0f, 0.0f, buf);
                    }
                }
            }
        }
    }
    if (o->m82 != 0) {
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 200.0f, 1.0f);
        gfxSetAlphaScale((u8)o->m82);
        gfxStateLoadTexture(0, 0x13);
        gfxStateEnd();
        CENTER(lbl_80373ECC + 0x22A, 1.0f, - 0x48)
        CENTER(lbl_80373ECC + 0x23E, 1.0f, - 0x24)
        CENTER(lbl_80373ECC + 0x252, 1.0f, )
        CENTER(lbl_80373ECC + 0x266, 1.0f, + 0x24)
        CENTER(lbl_80373ECC + 0x27A, 1.0f, + 0x48)
    }
}

}
