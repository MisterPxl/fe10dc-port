#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
#pragma pool_strings on
void* memset(void*, int, u32);
#if TARGET_PC
FE10_PROTO int nameEntryRowCountForKind(ptr32<const void>);
#else
int nameEntryRowCountForKind(void*);
#endif
#if TARGET_PC
FE10_PROTO int nameEntryColumnCount(ptr32<const void>);
#else
int nameEntryColumnCount(void*);
#endif
int escapeCodeLength(const char*);
int textCellWidthScaled(int, f32);
int textCharWidthScaled(const char*, int, f32);
u32 strlen(const char*);
int fn_80290DDC(char*, const char*, ...);
char* fn_80291110(char*, const char*);
void soundSfxStart(const char*, f32);
u32* uiNodeMapPoint(void*, s16*, s16*);
extern s16 lbl_804CAA78[4], lbl_804CAA80, lbl_804CAA82;

#if TARGET_PC
struct VT { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } int v30_() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } };
#else
struct VT { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual int v30_(); virtual int v30(); virtual int v34(); virtual int v38(); };
#endif
#if TARGET_PC
struct TW { u8 p[0xa]; s16 x0a, x0c, x0e, x10, x12, x14, x16, x18, x1a, x1c, x1e, x20; u8 p2[0x1e]; FE10_P32(void) x40; s16 x44, x46, x48; };
#else
struct TW { u8 p[0xa]; s16 x0a, x0c, x0e, x10, x12, x14, x16, x18, x1a, x1c, x1e, x20; u8 p2[0x1e]; void* x40; s16 x44, x46, x48; };
#endif
static inline const s16& mn(const s16& a, const s16& b) { return b < a ? b : a; }
struct W4 { int v; };
typedef struct C4 { u8 r, g, b, a; } C4;
#if TARGET_PC
FE10_PROTO void panelBorderCornersDraw(s16, s16, s16, s16, ptr32<const void>, const C4*);
#else
void panelBorderCornersDraw(s16, s16, s16, s16, void*, const C4*);
#endif
int fn_8028DB44(int);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void unitInfoCardFrameDraw(int, int, ptr32<const void>);
#else
void unitInfoCardFrameDraw(int, int, void*);
#endif
int textLineHeightScaled(int, f32);
void gfxDrawBegin(int);
void gfxSetQuadPos(f32, f32);
const C4* textColourGet(int);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4*);
#endif
void gfxTextSetOffsetX(int, f32);
void gfxAppendText(const char*);
void gfxDrawEnd(void);
int timeCycleMs(int, int);
double fn_80295940(double);
void nodeUnblock(void*);
struct D44 { u8 p[0x44]; };
#if TARGET_PC
struct FontV : D44 { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(int a0, int a1, void* a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } int v4c() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } };
#else
struct FontV : D44 { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(int, int, void*); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual int v4c(); virtual int v50(); };
#endif
extern u8 lbl_803E7290[];
#define FONT ((FontV*)lbl_803E7290)
#if TARGET_PC
struct VI { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3c() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
struct VI { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3c(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern VI* lbl_804CB5B8;
#if TARGET_PC
struct VD0 { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } };
#else
struct VD0 { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); };
#endif
#if TARGET_PC
struct VD { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14_() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } };
#else
struct VD { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14_(); virtual void v18(void*); };
#endif
typedef struct Ch { char c[4]; } Ch;
typedef struct TE { u8 p[0x40]; Ch ch[13]; s16 cur, x76, x78; } TE;
static inline int isSJ(const char* const& s) {
    const u8* p = (const u8*)s;
    if ((*p >= 0x81 && *p <= 0x9f) || (*p >= 0xe0 && *p <= 0xfc)) {
        u8 d = p[1];
        if ((d >= 0x40 && d <= 0x7e) || (d >= 0x80 && d <= 0xfc)) return 1;
    }
    return 0;
}
void nameEntryBufferSet(TE* o, const char* s) {
    const char* p = s;
    Ch* q = o->ch;
    u32 i;
    memset(q, 0, 0x34);
    for (i = 0; *p != 0 && i < 0xc; i++) {

        p += escapeCodeLength(p);
        if (!*(char*)p) break;

        if (isSJ(p)) {
            q->c[0] = p[0]; q->c[1] = p[1];
            p += 2;
            q++;
        } else {
            q->c[0] = *p;
            p++;
            q++;
        }
    }
    o->cur = 0;
    o->x76 = -0x8000;
    o->x78 = -0x8000;
}
void nameEntryBufferWidthTrim(TE* o, char* buf) {
    Ch* q = o->ch;
    s16 n = 0;
    s16 w = textCellWidthScaled(-1, 1.0f) * 7;
    for (; *(int*)q != 0; q++) {
        n += textCharWidthScaled(q->c, -1, 1.0f);
    }
    buf[0] = 0;
    if (w < n) {
        fn_80290DDC(buf, "#X%02X", (u8)((f32)w / (f32)n * 64.0f));
    }
    for (q = o->ch; *(int*)q != 0; q++) {
        strlen(q->c);
        fn_80291110(buf, q->c);
    }
    if (w < n) {
        fn_80291110(buf, "#x");
    }
}
static inline s16 teLen(TE* o) {
    Ch* q = o->ch;
    int n = 0;
    while (*(int*)q != 0) { n++; q++; }
    return n;
}

int nameCursorLeft(TE* o, int wrap) {
    s16 n = teLen(o);
    const s16& m = mn(n, lbl_804CAA80);
    s16 mx; int prev = o->cur;
    mx = m;
    o->cur = prev - 1;
    if ((s16)(prev - 1) < 0) {
        o->cur = wrap != 0 ? mx : 0;
    }
    if (prev != o->cur) {
        soundSfxStart("SFX_SYS_NAME_WINDOW_MOVE2", 0.0f);
    }
    return o->cur;
}
int nameCursorRight(TE* o, int wrap) {
    s16 n = teLen(o);
    const s16& m = mn(n, lbl_804CAA82);
    s16 mx; int prev = o->cur;
    mx = m;
    o->cur = prev + 1;
    if ((u32)(s16)(prev + 1) > (u32)mx) {
        o->cur = wrap != 0 ? 0 : mx;
    }
    if (prev != o->cur) {
        soundSfxStart("SFX_SYS_NAME_WINDOW_MOVE2", 0.0f);
    }
    return o->cur;
}
Ch* nameEntryCharDelete(TE* o) {
    u32 n = teLen(o);
    if (n == o->cur) return &o->ch[o->cur];
    W4* q = (W4*)&o->ch[o->cur];
    for (int i = o->cur; i < n; i++, q++) { *q = q[1]; }
    return &o->ch[o->cur];
}
Ch* nameEntryCharPut(TE* o, const char* s) {
    Ch* q = &o->ch[o->cur];
    *(int*)q = 0;
    if (isSJ(s)) {
        q->c[0] = s[0];
        q->c[1] = s[1];
    } else {
        q->c[0] = s[0];
    }
    return &o->ch[o->cur];
}
u32 nameEntryCommandListCursorPoint(const TW* o) {
    s16 k = *(s16*)((u8*)o + 0x54);
    s16 q[2]; s16 p[2];
    int i = ((VT*)o)->v34();
    s16 x = o->x1e - 0x5f;
    s16 y = o->x20 + 3;
    switch ((s16)i) {
    case 0: y += i * k; break;
    case 1: y = 0x78; break;
    case 2: y = 0x99; break;
    case 3: y = 0xba; break;
    }
    p[0] = x; p[1] = y;
    return *uiNodeMapPoint((void*)o, q, p);
}

}
