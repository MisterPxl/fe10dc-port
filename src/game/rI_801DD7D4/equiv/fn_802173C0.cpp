#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
void textDrawFormattedSized(f32, f32, int, int, int, int, int, const char*, ...);
void scrollListRowFrameDraw(int, int, int, int);
extern u8 lbl_803E7290[];
extern char lbl_80371974[];
typedef void (RObj::*MF)(void*);
#if TARGET_PC
struct FnT { MF f; FE10_P32(void) arg; };
#else
struct FnT { MF f; void* arg; };
#endif
extern MF lbl_8038F770;
#if TARGET_PC
extern const u32 lbl_803718F0[]; /* icon numbers, 32 bits each */
#else
extern const char* lbl_803718F0[];
#endif
static inline FnT forEach(LNode* n, LNode* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
    return f;
}
#if TARGET_PC
class FB { public: int x[0x11]; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(int a0, int a1, const char* a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } int v4c() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } };
#else
class FB { public: int x[0x11]; virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(int, int, const char*); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual int v4c(); virtual int v50(); };
#endif
#define FONT ((FB*)lbl_803E7290)
#if TARGET_PC
struct Ent { FE10_P32(const char) s; u8 p[0x74]; };
#else
struct Ent { const char* s; u8 p[0x74]; };
#endif
#if TARGET_PC
struct K {
    u8 p0[0x12]; s16 a12; u8 p14[2]; s16 a16; u8 p18[6]; s16 a1e, a20; u8 p22[0x16]; u32 a38; u8 p3c[8]; LNode a44; u8 p50[4]; s16 a54; u8 p56[0x16]; FE10_P32(u8) a6c; int a70;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
};
#else
struct K {
    u8 p0[0x12]; s16 a12; u8 p14[2]; s16 a16; u8 p18[6]; s16 a1e, a20; u8 p22[0x16]; u32 a38; u8 p3c[8]; LNode a44; u8 p50[4]; s16 a54; u8 p56[0x16]; u8* a6c; int a70;
    virtual void v08();
};
#endif
#if TARGET_PC
class KV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5c(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C, a0); } int v60(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60, a0); } };
#else
class KV { public: virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(void*); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(void*); virtual int v60(int); };
#endif
static inline int cen(int h, int v) { return (h - v) >> 1; }
static inline int cen2(K* o, int v) { return (o->a54 - v) >> 1; }
static inline int cen3(K* o) { int h = o->a54; return (h - FONT->v50()) >> 1; }
static inline int cen4(K* o) { int h = o->a54; return (h - textLineHeightScaled(1.0f, -1)) >> 1; }
void shopRowsDraw(K* o, void* a) {
    /*P*/
    int ty2;
    int en;
    int ty;
    int ofs;
#if TARGET_PC
    const u32* sp;
#else
    const char** sp;
#endif
    int x;
    int y;
    u8* tbl;
    int h2;
    int h1;
    int w;
    u16 en2;
    int i;
    const char* s;
/*E*/
    ((KV*)o)->v5c(a);
    ((KV*)o)->v18(a);
    x = o->a1e;
    y = o->a20;
    w = (s16)((s16)(o->a16 - o->a12) - x * 2);
    h1 = o->a54;
    ty2 = (h1 - FONT->v50()) >> 1;
    h2 = o->a54;
    ty = (h2 - textLineHeightScaled(1.0f, -1)) >> 1;
    textWidthEscaped(1.0f, messageTextResolve(lbl_80371974 + 0x81), -1);
    i = 0;
    sp = lbl_803718F0;
    ofs = 0;
    for (; i < 6; i++) {
        tbl = o->a6c;
        gfxStateBegin();
        gfxStateLoadTexture(0, (u16)(o->a38 | 3));
        gfxStateEnd();
        en = 0;
        if (o->a70 == 1 || ((KV*)o)->v60(i) != 0) en = 1;
        en2 = en ? 1 : 0;
#if TARGET_PC
        {   /* forge name table: file data (big-endian pointers) or the DOL default lbl_803715F0
               (wii_data.txt: native 32-bit pointers); the slot address tells them apart */
            s = messageTextResolve((const char*)fe10_p32(fe10_ld32_fd(tbl + ofs)));
        }
#else
        s = messageTextResolve(*(const char**)(tbl + ofs));
#endif
        textDrawFormattedSized(1.0f, 0.0f, (s16)(x + FONT->v4c() + 4), (s16)(y + ty), en2, 1, 0, s);
        gfxStateBegin();
        gfxDepthAdd(0.2f);
        gfxStateEnd();
        scrollListRowFrameDraw(x, (s16)(y + o->a54 - 0xc), w, 0x10);
        gfxStateBegin();
        gfxDepthAdd(-0.1f);
        gfxStateEnd();
#if TARGET_PC
        FONT->v18(x, (s16)y + ty2, (const char*)(uintptr_t)*sp);
#else
        FONT->v18(x, (s16)y + ty2, *sp);
#endif
        sp++;
        y += o->a54;
        ofs += 0x78;
    }
    {
        FnT f;
        f.f = lbl_8038F770;
        f.arg = a;
        forEach(o->a44.next, &o->a44, f);
    }
}
}
