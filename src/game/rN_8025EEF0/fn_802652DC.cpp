#include "game/names.h"
/* Dictionary relation chart: unit node */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };

extern "C" {

void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
void* residentSymbolFind(const char* s);
void* unitFindByPersonId(void* u);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);
#if TARGET_PC
FE10_PROTO void * faceIdDummy(void* p);
#else
int faceIdDummy(void* p);
#endif
void faceMiniIconDrawByName(void* a, void* b, int x, int y, int al, int f);
const char* personDisplayName(void* u);
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);

#if TARGET_PC
struct RelNode { FE10_BP32(const char) name; u8 pad4[8]; FE10_BES16 x; FE10_BES16 y; FE10_BES32 m10; };   /* dictionary.bin: big-endian */
#else
struct RelNode { const char* name; u8 pad4[8]; s16 x; s16 y; int m10; };
#endif

static inline GXC mk(const u8* p) { GXC c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; return c; }

static inline void Icon(RelNode* e, u8* v, u8* unit, const int& y, const int& x) {
    int m = 0;
    if (e->m10 != 0) {
        m = 2;
    } else if (v != 0) {
        u32 f = *(u32*)(v + 0x10C);
        if (!(f & 0x20) && !(f & 0x10) && (f & 8)) {
            m = 1;
        }
    }
#if TARGET_PC
    faceMiniIconDrawByName(((void*)fe10_p32(*(u32*)(lbl_804CC008->m24))), ((void*)fe10_p32(*(u32*)(unit + 0x10))), x, y, 0xFF, m);
#else
    faceMiniIconDrawByName(*(void**)lbl_804CC008->m24, *(void**)(unit + 0x10), x, y, 0xFF, m);
#endif
}

void relationChartPersonBoxDraw(RelNode* e, int flag) {
    u8* v;
    void* tex;
    u16 h;
    u16 w;
    s16 x;
    s16 y;
    u8* unit;
    char buf[0x40];
    x = e->x;
    y = e->y;
    unit = (u8*)residentSymbolFind(e->name);
    v = (u8*)unitFindByPersonId(unit);
    if (x < 0) return;
    gfxDepthAddInState(-2.0f);
#if TARGET_PC   /* resource slot: 32-bit (tplLoadAndBindFlags) */
    tex = ((void*)fe10_p32(*(u32*)(lbl_804CC008->m20)));
#else
    tex = *(void**)lbl_804CC008->m20;
#endif
    {
        u16* d = *tplGetEntry(tex, 6);
        w = d[1];
        h = d[0];
    }
    {
        tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, w, h, tex, 6, mk(textColourGet(1)), 0x11, 0);
    }
    if (unit == 0) {
        gfxDepthAddInState(2.0f);
        return;
    }
    gfxDepthAddInState(-1.0f);
    if (flag != 0) {
#if TARGET_PC
        if (faceIdDummy(((void*)fe10_p32(*(u32*)(unit + 0x10)))) != 0)
#else
        if (faceIdDummy(*(void**)(unit + 0x10)) != 0)
#endif
        {
            Icon(e, v, unit, y + 5, x + 3);
        }
        gfxSelectScreenMatrix();
        if (textWidthEscaped(personDisplayName(unit), -1, 0.75f) >= 0x44) {
            fn_80290DDC(buf, lbl_80372C90 + 0x222, personDisplayName(unit));
        } else {
            fn_80290DDC(buf, lbl_80372C90 + 0x22B, personDisplayName(unit));
        }
        textDrawFormattedSized((s16)(x + 0x22 - textWidthEscaped(buf, -1, 0.75f) / 2), (s16)(y + 0x43), 8, 0, 0, 0.75f, 0.0f, buf);
    }
    gfxDepthAddInState(3.0f);
}

}
