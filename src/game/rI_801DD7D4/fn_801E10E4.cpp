#include "game/names.h"
/* uiTextBoxWindowDrawLines: draw of a multi-line text label: clips to the inner rectangle, then for every row that
   fits copies one line of the (localised) text into a std::string, character by character
   (multi-byte aware through characterStepOver), and draws it; '\n' advances y by the row height. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
#if TARGET_PC   /* MSL string header in the Wii layout (fe10/msl_str.h): word 0 big-endian, 32-bit data pointer */
struct Str {
    union {
        be32 w;
        struct { u8 l; char d[11]; } s;
        struct { be32 cap; u32 len; FE10_P32(char) ptr; } h;
    };
};
#else
struct Str {
    union {
        u32 w;
        struct { u8 l; char d[11]; } s;
        struct { u32 cap; u32 len; char* ptr; } h;
    };
};
#endif
struct Tag { Tag() {} char c; };
extern "C" {
void stringReplaceRange(Str*, u32, u32, const char*, const char*, Tag);
void fn_80079210(void*);
const char* characterStepOver(const char*);
const char* messageTextResolve(const char*);
int textLineHeightScaled(f32, int);
void textDrawFormattedSimple(int, int, int, const char*, ...);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
u32* uiNodeMapPoint(void*, s16*, s16*);
void uiWindowApplyScissor(void* p, void* arg);
extern char lbl_8036ED78[];
}
#if TARGET_PC
class TL { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; FE10_P32(const char) text; s16 lineH; u8 p46[2]; s16 r0, r1, r2, r3;
};
#else
class TL { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; const char* text; s16 lineH; u8 p46[2]; s16 r0, r1, r2, r3;
};
#endif
static inline void setR(TL* o, s16 a, s16 b, s16 c, s16 d) { o->r0 = a; o->r1 = b; o->r2 = c; o->r3 = d; }
static inline bool Small(const Str* s) { return !(s->w >> 31); }
static inline u32 Size(const Str* s) { if (Small(s)) return s->s.l & 0x7F; return s->h.len; }
static inline const char* CStr(const Str* s) { if (Small(s)) return s->s.d; return s->h.ptr; }
static inline void PushBack(Str* s, char c) { Tag t; stringReplaceRange(s, Size(s), 0, &c, &c + 1, t); }
struct String : Str {
    String() { h.cap = 0; h.len = 0; h.ptr = 0; }
    ~String() { if (w >> 31) fn_80079210(h.ptr); }
    const char* c_str() const { return !(w >> 31) ? s.d : h.ptr; }
};
static inline const char* textOf(TL* o) { if (o->text != NULL) return messageTextResolve(o->text); return lbl_8036ED78; }
extern "C" void uiTextBoxWindowDrawLines(TL* o) {
    s16 x;
    s16 y;
    s16 lineH;
    const char* p;
    s16 row;
    s16 ty;
    o->v18();
    x = o->tx;
    lineH = o->lineH;
    ty = o->ty;
    y = ty + ((lineH - textLineHeightScaled(1.0f, -1)) >> 1);
    p = textOf(o);
    if (p != NULL) {
        setR(o, 0, 0, o->ix1 - o->ix0, o->iy1 - o->iy0);
        uiNodeMapPoint(o, &o->r0, &o->r0);
        uiNodeMapPoint(o, &o->r2, &o->r2);
        gfxStateBegin();
        gfxSetStateCallback(uiWindowApplyScissor, &o->r0);
        gfxDepthAdd(-1.0f);
        gfxStateLoadTexture(0, (u16)(o->flags | 3));
        gfxStateEnd();
        for (row = 0; row < (s16)(((s16)(o->iy1 - o->iy0) - o->ty * 2) / o->lineH); row++, p++) {
            String line;
            BOOL done = FALSE;
            while (!done) {
                switch (*p) {
                case '\0':
                case '\n':
                    PushBack(&line, '\0');
                    done = TRUE;
                    break;
                default: {
                    const char* e = characterStepOver(p);
                    for (; p != e; p++) PushBack(&line, *p);
                    break;
                }
                }
            }
            textDrawFormattedSimple(x, y, 1, line.c_str());
            if (*p == '\n') {
                y += o->lineH;
                continue;
            }
            if (*p == '\0') break;
        }
        gfxStateBegin();
        gfxClearStateCallback();
        gfxStateEnd();
    }
}
