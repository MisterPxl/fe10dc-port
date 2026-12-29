#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* Frame and stat-line drawing used by the help windows. */
extern const char lbl_80361390[0x200];
extern void* lbl_804CB58C;
typedef struct TexObj { u8 data[0x20]; } TexObj;
typedef struct Tex { TexObj tex; u16 w; u16 h; } Tex;
struct GXColor { u8 r, g, b, a; };
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxStateLoadTexture(void* t, int a);
void gfxDrawBegin(int a);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxSetColourPacked(GXColor c);
void gfxDrawEnd(void);
void gfxDepthAddScoped(f32 a);
void gfxStateClearTextureScoped(void);
void infoCardFrameDraw(int x, int y, int w, int h);
void tplGetTextureObject(void* arc, TexObj* tex, u16 id);
u16 fn_80305DF8(TexObj* tex);
u16 fn_80305E0C(TexObj* tex);
const char* messageTextResolve(const char* key);
int textLineHeightScaled(f32 a, int b);
int textWidthEscaped(const char* s, int n, f32 a);
void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, int c, int d, int e, const char* fmt, ...);

/* Five copies of one inline helper: the original has a separate 3-byte
 * initializer template for each use (lbl_804CCD10..lbl_804CCD20); one
 * shared inline function makes a single template. */
static inline void setc1(int a) {
    GXColor c = {0xff, 0xff, 0xff, a};
    gfxSetColourPacked(c);
}
static inline void setc2(int a) {
    GXColor c = {0xff, 0xff, 0xff, a};
    gfxSetColourPacked(c);
}
static inline void setc3(int a) {
    GXColor c = {0xff, 0xff, 0xff, a};
    gfxSetColourPacked(c);
}
static inline void setc4(int a) {
    GXColor c = {0xff, 0xff, 0xff, a};
    gfxSetColourPacked(c);
}
static inline void setc5(int a) {
    GXColor c = {0xff, 0xff, 0xff, a};
    gfxSetColourPacked(c);
}

void unitInfoCardBackdropDraw(int x, int y, int w, int h) {
    int a = 0x33;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y, w, (0.0f));
    setc1(a);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x + w, y, (0.0f), h);
    setc2(a);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y + h, w, (0.0f));
    setc3(a);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y, (0.0f), h);
    setc4(a);
    gfxDrawEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x, y, w - 1, h - 1);
    { int a2 = 0x19; setc5(a2); }
    gfxDrawEnd();
}

void unitInfoCardBiorhythmDraw(int kind, int x, int y, int frame) {
    int id;
    int col;
    const char* s;
    Tex t;
    if (frame) unitInfoCardBackdropDraw(x + 0x16, y - 4, 0xde, 0x20);
    gfxDepthAddScoped((-1.0f));
    infoCardFrameDraw(x + 0x1e, y + 0x12, 0xcc, 0xa0);
    gfxDepthAddScoped((-1.0f));
    switch (kind) {
    case 0: id = 0x30; col = 0xa; s = messageTextResolve(lbl_80361390 + 0x146); break;
    case 1: id = 0x31; col = 0xa; s = messageTextResolve(lbl_80361390 + 0x152); break;
    case 2: id = -1; col = 1; s = messageTextResolve(lbl_80361390 + 0x15e); break;
    case 3: id = 0x32; col = 0xb; s = messageTextResolve(lbl_80361390 + 0x16c); break;
    case 4: id = 0x33; col = 0xb; s = messageTextResolve(lbl_80361390 + 0x177); break;
    }
    if (id >= 0) {
        tplGetTextureObject(lbl_804CB58C, &t.tex, id);
        t.w = fn_80305DF8(&t.tex);
        t.h = fn_80305E0C(&t.tex);
        gfxStateBegin();
        gfxStateLoadTexture(&t.tex, 0x10);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRect(x + 0x30, y + ((0x1c - t.h) >> 1), t.w, t.h);
        gfxDrawEnd();
    }
    gfxStateClearTextureScoped();
    {
    y = (s16)(y + ((0x1c - textLineHeightScaled((1.0f), -1)) >> 1));
    textDrawFormattedSized((1.0f), (0.0f), x + ((0x108 - textWidthEscaped(s, -1, (1.0f))) >> 1), y, col, 1, 0, s);
    }
}
}
