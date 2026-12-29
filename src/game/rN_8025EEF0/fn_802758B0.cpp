#include "game/names.h"
/* Conversation room: header bar */
#include "game/rN_8025EEF0/room.h"
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };

extern "C" {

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
void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(GXC* a, GXC* b, GXC* c, GXC* d);
#endif
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);

/* lbl_804D05DC and +4 */
static const GXC sc0 = {0,0,0,0xFF};
static const GXC sc1 = {0,0,0,0xFF};

static inline void grad(GXC a, GXC b, GXC c, GXC d) { gfxSetVertexColours(&a, &b, &c, &d); }
static inline GXC Zero() { GXC z; *(u32*)&z = 0; return z; }

static inline void part0(int i, f32 x, f32 y) {
    GXC t;
    GXC c;

    
    u16* d;
    f32 w;
    f32 h;
    f32 h2;
    f32 w2;
    u8* p;

    d = *tplGetEntry(roomTex(), (u16)i);
    w = d[1];
    h = d[0];
    p = textColourGet(1);
    c.r = p[0];
    c.g = p[1];
    c.b = p[2];
    c.a = 0xFF;
    d = *tplGetEntry(roomTex(), (u16)i);
    w2 = d[1];
    h2 = d[0];
    {
        void* tx = roomTex();
        *(u32*)&t = *(u32*)&c;
        tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, w2, h2, tx, (u16)i, &t, 0x11, 0);
    }
}

static inline void part(int i, f32 x, f32 y) { part0(i, x, y); }

void conversationRoomNamePlateDraw(int frame, const char* msg, int val) {
    
    const char* s;
    char buf[0x18];

    part(0, 0.0f, 0.0f);
    gfxDepthAddInState(-1.0f);
    part(frame, 17.0f, 14.0f);
    part(3, 0.0f, 62.0f);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(3);
    gfxSetQuadRect(480.0f, 32.0f, 128.0f, 24.0f);
    grad(Zero(), sc0, Zero(), sc1);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDepthAddInState(-1.0f);
    s = messageTextResolve(msg);
    gfxSelectScreenMatrix();
    textDrawFormattedSized((s16)(0x130 - textWidthEscaped(s, -1, 0.8f) / 2), 0x43, 0x3E, 0, 0, 0.8f, 0.0f, s);
    fn_80290DDC(buf, lbl_8037359C + 0x3F, val);
    textDrawFormattedSized(0x208, 0x21, 0x3E, 0, 0, 1.0f, 0.0f, buf);
    gfxDepthAddInState(2.0f);
}

}
