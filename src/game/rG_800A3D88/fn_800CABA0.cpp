#include "game/names.h"
#include "game/rG_800A3D88/types.h"
extern "C" {
extern void* lbl_803E7260[6];
void* textSourceSwap(void*);
extern const f32 lbl_804CD630;
extern const f64 lbl_804CD620, lbl_804CD628;
int fontGlyphWidth(void*);
int fontCurrentLineAdvance();
f64 fn_80295AA4(f64, f64);
static inline int SwapMode(int idx) {
    void* old = textSourceSwap(lbl_803E7260[idx]);
    int i;
    for (i = 0; i < 6; i++) {
        if (lbl_803E7260[i] == old) return i;
    }
    return -1;
}
int textCharWidthScaled(f32 f, void* p, int idx) {
    if (idx == -1) idx = 0;
    int prev = SwapMode(idx);
    f32 v = f * (f32)fontGlyphWidth(p);
    f32 d = fn_80295AA4(lbl_804CD620, lbl_804CD628);
    int r = (int)((f32)(int)(d * (v + lbl_804CD630 / d)) / d);
    if (prev == -1) prev = 0;
    SwapMode(prev);
    return r;
}
int textLineHeightScaled(f32 f, int idx) {
    if (idx == -1) idx = 0;
    int prev = SwapMode(idx);
    int r = f * (f32)fontCurrentLineAdvance();
    if (prev == -1) prev = 0;
    SwapMode(prev);
    return r;
}
int fontStringAdvanceGlyph(void*);
int fontCurrentCellWidth();
int textNextCharWidthScaled(f32 f, void* p, int idx) {
    if (idx == -1) idx = 0;
    int prev = SwapMode(idx);
    f32 v = f * (f32)fontStringAdvanceGlyph(p);
    f32 d = fn_80295AA4(lbl_804CD620, lbl_804CD628);
    int r = (int)((f32)(int)(d * (v + lbl_804CD630 / d)) / d);
    if (prev == -1) prev = 0;
    SwapMode(prev);
    return r;
}
int textCellWidthScaled(f32 f, int idx) {
    if (idx == -1) idx = 0;
    int prev = SwapMode(idx);
    f32 v = f * (f32)fontCurrentCellWidth();
    f32 d = fn_80295AA4(lbl_804CD620, lbl_804CD628);
    int r = (int)((f32)(int)(d * (v + lbl_804CD630 / d)) / d);
    if (prev == -1) prev = 0;
    SwapMode(prev);
    return r;
}
#if TARGET_PC
typedef struct va_list_ { char gpr; char fpr; char reserved[2]; FE10_P32(char) input; FE10_P32(char) reg; } va_list_;
#else
typedef struct va_list_ { char gpr; char fpr; char reserved[2]; char* input; char* reg; } va_list_;
#endif
struct GXC { u8 r, g, b, a; };
void fn_80290C84(char*, const char*, va_list_*);
void gfxDrawBegin(int);
void gfxSetQuadPos(f32, f32);
GXC* textColourGet(int);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(GXC*);
#endif
void gfxAppendText(char*);
void gfxDrawEnd();
void gfxSetQuadCorner1Y(f32);
void gfxSetQuadCorner1U(f32);
void gfxTextSetOffsetX(int, f32);
void gfxTextSetOffsetY(int, f32);
extern const f32 lbl_804CD648, lbl_804CD610;
#if TARGET_PC
void textDrawFormattedSimple(s16 x, s16 y, u8 col, const char* fmt, ...) {
#else
void textDrawFormattedSimple(int x, int y, int col, const char* fmt, ...) {
#endif
#if TARGET_PC
    /* Host: a host va_list; fn_80290C84 (vsprintf) gets the host va_list itself (vsprintf) */
    __builtin_va_list ap;
    char buf[0x100];
    __builtin_va_start(ap, fmt);
    fn_80290C84(buf, fmt, (va_list_*)ap);   /* host va_list is a pointer: pass it by value */
    __builtin_va_end(ap);
#else
    va_list_ ap;
    char buf[0x100];
    __builtin_va_info(&ap);
    fn_80290C84(buf, fmt, &ap);
#endif
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    {
        GXC c = *textColourGet(col);
        gfxSetColourPacked(&c);
    }
    gfxAppendText(buf);
    gfxDrawEnd();
}
#if TARGET_PC
void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 col, int k1, int k2, const char* fmt, ...) {
#else
void textDrawFormattedSized(f32 a, f32 b, int x, int y, int col, int k1, int k2, const char* fmt, ...) {
#endif
#if TARGET_PC
    /* Host: a host va_list; fn_80290C84 (vsprintf) gets the host va_list itself (vsprintf) */
    __builtin_va_list ap;
    char buf[0x100];
    __builtin_va_start(ap, fmt);
    fn_80290C84(buf, fmt, (va_list_*)ap);   /* host va_list is a pointer: pass it by value */
    __builtin_va_end(ap);
#else
    va_list_ ap;
    char buf[0x100];
    __builtin_va_info(&ap);
    fn_80290C84(buf, fmt, &ap);
#endif
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    {
        GXC c = *textColourGet(col);
        gfxSetColourPacked(&c);
    }
    gfxSetQuadCorner1Y(a);
    gfxSetQuadCorner1U(b);
    gfxTextSetOffsetX(k1, lbl_804CD648);
    gfxTextSetOffsetY(k2, lbl_804CD610);
    gfxAppendText(buf);
    gfxDrawEnd();
}
#if TARGET_PC
void textDrawFormattedScaledMode(f32 a, f32 b, int mode, s16 x, s16 y, u8 col, int k1, int k2, const char* fmt, ...) {
#else
void textDrawFormattedScaledMode(f32 a, f32 b, int mode, int x, int y, int col, int k1, int k2, const char* fmt, ...) {
#endif
#if TARGET_PC
    /* Host: a host va_list; fn_80290C84 (vsprintf) gets the host va_list itself (vsprintf) */
    __builtin_va_list ap;
    char buf[0x100];
    __builtin_va_start(ap, fmt);
    fn_80290C84(buf, fmt, (va_list_*)ap);   /* host va_list is a pointer: pass it by value */
    __builtin_va_end(ap);
#else
    va_list_ ap;
    char buf[0x100];
    __builtin_va_info(&ap);
    fn_80290C84(buf, fmt, &ap);
#endif
    gfxDrawBegin(mode);
    gfxSetQuadPos(x, y);
    {
        GXC c = *textColourGet(col);
        gfxSetColourPacked(&c);
    }
    gfxSetQuadCorner1Y(a);
    gfxSetQuadCorner1U(b);
    gfxTextSetOffsetX(k1, lbl_804CD648);
    gfxTextSetOffsetY(k2, lbl_804CD610);
    gfxAppendText(buf);
    gfxDrawEnd();
}
}
