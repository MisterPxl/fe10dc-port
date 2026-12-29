#include "game/names.h"
/* r19: `sched` level. The eight gradient colours stand for lbl_804D0830 (sdata2, 8 x 4 bytes); their values were
   all 0xFFFFFFFF in the wip and are now the original bytes (k00 = +0xC ... k03 = +0x0, k10 = +0x1C ... k13 = +0x10).
   The checker cannot verify those references (file statics). */
/* NEAR MISS: all structure right; o should be r23 and end r17 (end ranks above the parameter). */
/* Save record list screen */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

extern u8 lbl_804D0813;
static const C4 k00 = {0xFF, 0xFF, 0xFF, 0x00};
static const C4 k01 = {0xFF, 0xFF, 0xFF, 0x00};
static const C4 k02 = {0xFF, 0xFF, 0xFF, 0xFF};
static const C4 k03 = {0xFF, 0xFF, 0xFF, 0xFF};
static const C4 k10 = {0xFF, 0xFF, 0xFF, 0xFF};
static const C4 k11 = {0xFF, 0xFF, 0xFF, 0xFF};
static const C4 k12 = {0xFF, 0xFF, 0xFF, 0x00};
static const C4 k13 = {0xFF, 0xFF, 0xFF, 0x00};
extern char lbl_80392BD8[], lbl_80392BBC[], lbl_80392BAC[], lbl_80392BC8[], lbl_80392B98[], lbl_80392B80[], lbl_80392B8C[];
extern char lbl_804CAB48[4], lbl_804CAB40[8], lbl_804CAB38[8], lbl_804CAB30[4], lbl_804CAB2C[4], lbl_804CAB34[4], lbl_804CAB28[4], lbl_804CAB20[4], lbl_804CAB24[4];
void clearRecordScissorListArea(void*);
void gfxSetQuadPos(f32 x, f32 y);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4* c);
#endif
void gfxSetQuadCorner1Y(f32 s);
void gfxTextSetOffsetX(f32 s, int a);
void gfxAppendText(const char* s);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxClearStateCallback(void);
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(C4* a, C4* b, C4* c, C4* d);
#endif
C4* textColourGet(int i);
int textWidthEscaped(const char* s, int a, f32 v);
void clearRecordFrameDraw(f32 a, f32 b, f32 c, f32 d);
void* personRecordById(int a);
void messageArgSetInt(int a, int b);
const char* personDisplayName(void* p);
void scrollbarSetScrollRow(void* a, u8 b);
void scrollGaugeDraw(void* a);
void textDrawWithShadowThunk(const char* s, int a, int b, int c);

struct Rec {
    u8 pad0[8];
    u8 kind;
    u8 lv;
    s16 id;
    u32 pts;
#if TARGET_PC
    u32 time; u32 pad14; /* low word of the native u64 */
#else
    u32 pad10;
    u32 time;
#endif
};
#if TARGET_PC
struct RecScr {
    u8 pad[0x30];
    FE10_P32(void) tex;
    u8 pad34[8];
    f32 m3C;
    u8 pad40[0xC];
    u8 m4C;
    u8 m4D;
    u8 pad4E[2];
    FE10_P32(void) m50;
    FE10_P32(Rec) list;
    int count;
};
#else
struct RecScr {
    u8 pad[0x30];
    void* tex;
    u8 pad34[8];
    f32 m3C;
    u8 pad40[0xC];
    u8 m4C;
    u8 m4D;
    u8 pad4E[2];
    void* m50;
    Rec* list;
    int count;
};
#endif

static inline void pos(f32 z) {
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, z, 1.0f);
    gfxStateEnd();
}
static inline void tex(void* t, int i) {
    gfxStateBegin();
    gfxStateLoadSheetTexture(t, i, 0x11);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(1);
}
static inline void pos2(u16 y, f32 z) { transformSetTranslateScale(56.0f, y, z, 1.0f); }
static inline void colr(C4 c) { gfxSetColourPacked(&c); }
static inline void cola(u8 r, u8 g, u8 b) {
    C4 a;
    C4 c = {r, g, b, 0xFF};
    *(u32*)&a = *(u32*)&c;
    gfxSetColourPacked(&a);
}
static inline void grad(C4 d, C4 c, C4 b, C4 a) { gfxSetVertexColours(&d, &c, &b, &a); }
static inline void tbegin(f32 x, f32 y) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
}
static inline void tend(const C4* p, f32 s, const char* b) {
    C4 c = *p;
    gfxSetColourPacked(&c);
    gfxSetQuadCorner1Y(s);
    gfxTextSetOffsetX(2.0f, 1);
    gfxAppendText(b);
    gfxDrawEnd();
}

void clearRecordDraw(RecScr* o) {
    char buf[0x50];
/*P*/
    s8 kind;
    u32 pts;
    int off;
    Rec* e;
    int y;
    int mode;
    u8 lv2;
    void* v;
    int bx;
    u32 tm;
    Rec* end;
    u8 lv;
    void* t;
    u16 w;
/*E*/
    pos(500.0f);
    t = o->tex;
    tex(t, 0);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 608.0f, 448.0f);
    cola(0xFF, 0xFF, 0xFF);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 250.0f, 1.0f);
    gfxStateLoadSheetTexture(o->tex, 0, 0x11);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(3);
    gfxSetQuadRectOffset(0.0f, 106.0f, 0.0f, 106.0f, 608.0f, 4.0f);
    drawStateQuadFinish(0);
    grad(k03, k02, k01, k00);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadRectOffset(0.0f, 386.0f, 0.0f, 386.0f, 608.0f, 4.0f);
    drawStateQuadFinish(0);
    grad(k13, k12, k11, k10);
    gfxDrawEnd();
    pos(475.0f);
    t = o->tex;
    tex(t, 1);
    gfxSetQuadRectOffset(17.0f, 14.0f, 0.0f, 0.0f, 310.0f, 42.0f);
    cola(0xFF, 0xFF, 0xFF);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    t = o->tex;
    tex(t, 9);
    gfxSetQuadRectOffset(0.0f, 62.0f, 0.0f, 0.0f, 608.0f, 608.0f);
    cola(0xFF, 0xFF, 0xFF);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    pos(450.0f);
    fn_80290DDC(buf, messageTextResolve(lbl_80392BD8));
    w = textWidthEscaped(buf, -1, 0.8f);
    tbegin((s16)(0x130 - ((u32)w >> 1)), 67.0f);
    tend(textColourGet(0x3E), 0.8f, buf);
    gfxStateBegin();
    gfxSetStateCallback(clearRecordScissorListArea, 0);
    gfxStateEnd();
    off = 0;
    e = o->list;
    end = e + o->count;
    for (; e != end; e++, off += 0x46) {
        y = (int)(109.0f + o->m3C + (f32)off);
        if ((u16)y + 0x46 >= 0x6D && (u16)y <= 0x182) {
            kind = (s8)e->kind;
            lv = e->lv;
            v = personRecordById(e->id);
            {
                u32 p0 = e->pts;
                u32 t0 = e->time;
                lv2 = lv > 99 ? 99 : lv;
                pts = 999999; if (p0 <= 999999) pts = p0;
                tm = t0 > 3599999 ? 3599999 : t0;
            }
            gfxStateBegin();
            pos2((u16)y, 300.0f);
            gfxStateEnd();
            clearRecordFrameDraw(0.0f, 0.0f, 496.0f, 67.0f);
            if (kind != -1) {
                bx = (s8)saveSystemBlockAddress()[0x1BC8] == 0 ? 0x1E : 0x1A;
                t = o->tex;
                tex(t, 7);
                gfxSetQuadRectOffset(bx, 38.0f, 0.0f, 0.0f, 40.0f, 16.0f);
                cola(0xFF, 0xFF, 0xFF);
                drawStateQuadFinish(2);
                gfxDrawEnd();
                t = o->tex;
                tex(t, 8);
                gfxSetQuadRectOffset(304.0f, 38.0f, 0.0f, 0.0f, 48.0f, 16.0f);
                cola(0xFF, 0xFF, 0xFF);
                drawStateQuadFinish(1);
                gfxDrawEnd();
                gfxStateBegin();
                pos2((u16)y, 300.0f);
                gfxStateEnd();
                messageArgSetInt(0, lv2);
                fn_80290DDC(buf, lbl_804CAB48, messageTextResolve(lbl_804CAB40));
                tbegin(bx, 5.0f);
                tend(textColourGet(1), 0.8f, buf);
                fn_80290DDC(buf, lbl_804CAB38, personDisplayName(v));
                tbegin(145.0f, 5.0f);
                tend(textColourGet(0x3E), 0.8f, buf);
                switch (kind) {
                case 2:
                    fn_80290DDC(buf, lbl_804CAB34, messageTextResolve(lbl_80392BC8));
                    mode = 0xE;
                    break;
                case 1:
                    fn_80290DDC(buf, lbl_804CAB30, messageTextResolve(lbl_80392BBC));
                    mode = 0xD;
                    break;
                case 0:
                    fn_80290DDC(buf, lbl_804CAB2C, messageTextResolve(lbl_80392BAC));
                    mode = 0xC;
                    break;
                }
                tbegin(372.0f, 5.0f);
                tend(textColourGet(1), 0.8f, buf);
                fn_80290DDC(buf, lbl_80392B98, tm / 3600, (tm % 3600) / 60, tm % 60);
                tbegin(104.0f, 32.0f);
                tend(textColourGet(1), 1.0f, buf);
                fn_80290DDC(buf, lbl_804CAB28, pts);
                if (pts > 9999) {
                    tbegin(381.0f, 32.0f);
                    tend(textColourGet(1), 1.0f, buf);
                } else {
                    u16 pw = textWidthEscaped(buf, -1, 1.0f);
                    tbegin((s16)(0x1AD - pw), 32.0f);
                    tend(textColourGet(1), 1.0f, buf);
                }
                gfxStateBegin();
                pos2((u16)y, 400.0f);
                gfxStateEnd();
                t = o->tex;
                tex(t, 10);
                gfxSetQuadRectOffset(0.0f, 6.0f, 0.0f, 0.0f, 496.0f, 18.0f);
                cola(0xAC, 0xAC, 0xAC);
                drawStateQuadFinish(0);
                gfxDrawEnd();
                t = o->tex;
                tex(t, mode);
                gfxSetQuadRectOffset(0.0f, 21.0f, 0.0f, 0.0f, 495.0f, 45.0f);
                cola(0xAC, 0xAC, 0xAC);
                drawStateQuadFinish(0);
                gfxDrawEnd();
            } else {
                t = o->tex;
                tex(t, 0xB);
                gfxSetQuadRectOffset(0.0f, 6.0f, 0.0f, 0.0f, 496.0f, 18.0f);
                cola(0x80, 0x80, 0x80);
                drawStateQuadFinish(0);
                gfxDrawEnd();
                t = o->tex;
                tex(t, 0xF);
                gfxSetQuadRectOffset(0.0f, 21.0f, 0.0f, 0.0f, 495.0f, 45.0f);
                cola(0x80, 0x80, 0x80);
                drawStateQuadFinish(0);
                gfxDrawEnd();
            }
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    scrollbarSetScrollRow(o->m50, o->m4C);
    scrollGaugeDraw(o->m50);
    pos(400.0f);
    if (o->m4D > 4) {
        fn_80290DDC(buf, lbl_804CAB24, messageTextResolve(lbl_80392B8C));
    } else {
        fn_80290DDC(buf, lbl_804CAB20, messageTextResolve(lbl_80392B80));
    }
    textDrawWithShadowThunk(buf, 0xFF, 0xFF, 0);
}

}
