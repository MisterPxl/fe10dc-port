#include "game/names.h"
/* War record row text */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

extern char lbl_8037387C[];
void gfxSetQuadPos(f32 x, f32 y);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4* c);
#endif
void gfxTextSetOffsetXColour(f32 s, int a, C4* c);
void gfxAppendText(const char* s);
void* chapterDataFind(int a);
const char* nameStringBuildSuffix0(void* p);
const char* nameStringBuildSuffix1(void* p);
const char* nameStringBuildSuffix2(void* p);
C4* textColourGet(int i);
int textWidthEscaped(const char* s, int a, f32 v);

static const C4 k0 = {0, 0, 0, 0xFF};
static const C4 k1 = {0, 0, 0, 0xFF};
static const C4 k2 = {0, 0, 0, 0xFF};
static const C4 k3 = {0, 0, 0, 0xFF};
static const C4 k4 = {0, 0, 0, 0xFF};
static const C4 k5 = {0xD8, 0xB8, 0x80, 0xFF};
static const C4 k6 = {0xA9, 0xEB, 0xDB, 0xFF};

struct WarRow { u8 id; u8 pad; u16 m2; u32 m4; };

static inline void sh(C4 c) { gfxTextSetOffsetXColour(1.0f, 1, &c); }
static inline void col0(const C4& p) { C4 c = p; gfxSetColourPacked(&c); }
static inline void col(const C4& p) { col0(p); }

static inline s16 xpos(void) {
    if ((s8)saveSystemBlockAddress()[0x1BC8] == 0) {
        return 0xC1;
    } else {
        int r = widescreenFlagGet();
        int x = 0xEC;
        if (r != 0) x = 0xD7;
        return x;
    }
}
static inline void colp0(const C4* p) { C4 c = *p; gfxSetColourPacked(&c); }
static inline void colp(const C4* p) { colp0(p); }

void entryTextRowDraw(WarRow* e) {
    char buf[0x40];
/*P*/
    u16 n;
    const char* s;
    const char* s1;
    const char* s3;
    void* v;
    u32 t;
    int x;
/*E*/
    v = chapterDataFind(e->id);
    n = e->m2;
    t = e->m4;
    s1 = nameStringBuildSuffix0(v);
    gfxDrawBegin(5);
    gfxSetQuadPos(52.0f, 7.0f);
    col(k5);
    sh(k0);
    gfxAppendText(s1);
    gfxDrawEnd();
    s = nameStringBuildSuffix1(v);
    textWidthEscaped(s, -1, 1.0f);
    gfxDrawBegin(5);
    if ((s8)saveSystemBlockAddress()[0x1BC8] == 0) {
        x = (s16)(0x84 + (s16)(0x32 - textWidthEscaped(s, -1, 1.0f)));
    } else {
        x = 0x8C;
    }
    gfxSetQuadPos(x, 7.0f);
    colp(textColourGet(1));
    sh(k1);
    gfxAppendText(s);
    gfxDrawEnd();
    s3 = nameStringBuildSuffix2(v);
    gfxDrawBegin(5);
    gfxSetQuadPos(xpos(), 7.0f);
    sh(k2);
    gfxAppendText(s3);
    gfxDrawEnd();
    if (n > 9999) {
        fn_80290DDC(buf, lbl_8037387C);
    } else {
        fn_80290DDC(buf, lbl_8037387C + 5, n);
    }
    if (n > 999) {
        x = -4;
    } else {
        x = 0x21 - textWidthEscaped(buf, -1, 1.0f);
    }
    gfxDrawBegin(5);
    gfxSetQuadPos(x + 0x15A, 31.0f);
    sh(k3);
    gfxAppendText(buf);
    gfxDrawEnd();
    if (t > 360000) {
        fn_80290DDC(buf, lbl_8037387C + 8);
    } else {
        fn_80290DDC(buf, lbl_8037387C + 0x11, t / 3600, t % 3600 / 60, t % 60);
    }
    gfxDrawBegin(5);
    gfxSetQuadPos(458.0f, 31.0f);
    col(k6);
    sh(k4);
    gfxAppendText(buf);
    gfxDrawEnd();
}

}
