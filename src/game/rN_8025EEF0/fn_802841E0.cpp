#include "game/names.h"
/* Unit record screen: frame draw and page switch */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

f32 easeValue(f32 a, f32 b, f32 t, f32 d, int mode);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(C4* a, C4* b, C4* c, C4* d);
#endif
void gfxSetColour(int r, int g, int b, int a);
void gfxClearStateCallback(void);
void recordRoomDrawRecords(void* p);
void recordRoomDrawBattleCounts(void* p);

static C4 kc = {0, 0, 0, 0xFF};

#if TARGET_PC
struct Rec {
    u8 pad[0x30];
    u8 m30;
    u8 pad31;
    u16 m32;
    u8 pad34[4];
    FE10_P32(void) tex;
    u8 pad3C[8];
    int m44;
    u8 pad48[2];
    u8 m4A;
    s8 m4B;
    u8 pad4C[2];
    u8 m4E;
    u8 pad4F;
    u16 m50;
};
#else
struct Rec {
    u8 pad[0x30];
    u8 m30;
    u8 pad31;
    u16 m32;
    u8 pad34[4];
    void* tex;
    u8 pad3C[8];
    int m44;
    u8 pad48[2];
    u8 m4A;
    s8 m4B;
    u8 pad4C[2];
    u8 m4E;
    u8 pad4F;
    u16 m50;
};
#endif

static inline void step(Rec* o) {
    switch (o->m30) {
    case 1:
        if (o->m4A > o->m4E) {
            o->m4E++;
        } else {
            o->m4E = 0;
            o->m44 -= o->m4B;
        }
        break;
    case 3:
        if (o->m32 < 0x28F) {
            o->m44 = (int)easeValue((f32)o->m44, 0.0f, 1.0f, 90.0f, 6);
        } else {
            o->m44 = (int)easeValue((f32)o->m44, -60.0f, 1.0f, 90.0f, 6);
        }
        break;
    }
}

void unitRankingDraw(Rec* o) {
    C4 a1; C4 b1; C4 c1; C4 d1;
    C4 a2; C4 b2; C4 c2; C4 d2;
    C4 c = kc;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxStateLoadTexture(0, 2);
    gfxStateEnd();
    gfxDrawBegin(3);
    gfxSetQuadRect(0.0f, 0.0f, 608.0f, 24.0f);
    *(u32*)&d1 = *(u32*)&c; *(u32*)&c1 = *(u32*)&c; *(u32*)&b1 = *(u32*)&c; *(u32*)&a1 = *(u32*)&c;
    gfxSetVertexColours(&a1, &b1, &c1, &d1);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadRect(0.0f, 424.0f, 608.0f, 24.0f);
    *(u32*)&d2 = *(u32*)&c; *(u32*)&c2 = *(u32*)&c; *(u32*)&b2 = *(u32*)&c; *(u32*)&a2 = *(u32*)&c;
    gfxSetVertexColours(&a2, &b2, &c2, &d2);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 950.0f, 1.0f);
    gfxStateEnd();
    {
        void* tex = o->tex;
        u8 a = o->m50;
        gfxStateBegin();
        gfxStateLoadSheetTexture(tex, 0, 1);
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetColour(a, a, a, 0xFF);
        gfxSetQuadRectOffset(0.0f, 24.0f, 0.0f, 0.0f, 608.0f, 400.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
    switch (o->m30) {
    case 1:
        step(o);
        recordRoomDrawRecords(o);
        break;
    case 0:
    case 2:
        recordRoomDrawRecords(o);
        break;
    case 3:
        step(o);
        recordRoomDrawBattleCounts(o);
        break;
    case 4:
    case 5:
        recordRoomDrawBattleCounts(o);
        break;
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}

}
