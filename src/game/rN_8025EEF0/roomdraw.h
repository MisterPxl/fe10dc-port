#include "game/names.h"
#ifndef RN_ROOMDRAW_H
#define RN_ROOMDRAW_H
/* Shared by the conversation-room draw functions. */
#include "game/rN_8025EEF0/room.h"
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };
struct RC { s16 x, y, w, h; };

extern "C" {
void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
#if TARGET_PC   /* the definition (rF fn_801BC88C.cpp) takes the colour by value; EABI passed it by address */
#ifndef FE10_BC88C_BYVAL
#define FE10_BC88C_BYVAL
FE10_PROTO void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);
#define fn_801BC88C(x, y, x2, y2, a, b, w, h, tex, i, c, d, e) tplEntryQuadDraw(x, y, x2, y2, a, b, w, h, tex, i, *(const GXC*)(c), d, e)  /* FE10_PROTO */
#endif
#else
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC* c, int d, int e);
#endif
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawFormattedSized(s16 x, s16 y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
f32 easeValue(f32 a, f32 b, f32 c, f32 d, int e);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxSetColour(int r, int g, int b, int a);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void (*f)(void*, void*), void* p);
#endif
void gfxClearStateCallback(void);
void conversationRoomScissorSetRect(void* p, void* arg);
void infoCardFrameDraw(int x, int y, int w, int h);
void* chapterRecordByName(const char* s);
void* personRecordByName(const char* s);
const char* nameStringBuildSuffix0(void* e);
const char* nameStringBuildSuffix3(void* e);
const char* personDisplayName(void* u);
void captionLabelDraw(int x, int y, int a, int b, int c, int d, int e);
void cursorArrowBounceDraw(int x, int y, int a);
void scrollbarSetRect(void* p, int x, int y, int h);
void scrollbarSetScrollRow(void* p, int v);
void scrollbarSetTotalRows(void* p, int v);
void scrollbarSetPageRows(void* p, int v);
void scrollbarSetAlpha(void* p, int v);
void scrollbarSetDepth(void* p, f32 v);
void scrollGaugeDraw(void* p);
void windowFrameDrawFull(f32 x, f32 y, f32 w, f32 h);
#if TARGET_PC
FE10_PROTO int conversationFlagTest(void* p, p32arg);
#else
int conversationFlagTest(void* p, int k);
#endif

}
static inline GXC mk(const u8* p) { GXC c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; return c; }

static inline void texSize(int i, f32& w, f32& h) {
    u16* p = *tplGetEntry(roomTex(), i);
    w = p[1];
    h = p[0];
}
/* The stack slots are spelled out: the original passes GXC by value, and the slot order depends on inlining this file does not reproduce. */
static inline void dS(int x, int y, f32 w, f32 h, int i, GXC& c, GXC& t) {
    f32 h2;
    f32 w2;
    { const u8* p = textColourGet(1); c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; }
    texSize(i, w2, h2);
    { void* tx = roomTex();
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, w2, h2, tx, i, &t, 0x11, 0); }
}
static inline void drawAt(int x, int y, int i, GXC& c, GXC& t) {
    f32 ww;
    f32 hh;
    texSize(i, ww, hh);
    dS(x, y, ww, hh, i, c, t);
}
#define drawSized dS
#endif
