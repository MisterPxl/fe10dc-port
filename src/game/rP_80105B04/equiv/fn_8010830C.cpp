#include "game/names.h"
/* cc0TextureRecordDrawMaterial: draws an item model tinted with the colour of its slot (or a
   pulsing red when there is no slot). Names guessed. Level: slots.
   The colour lookup is colourRecordDefaultTint inlined six levels deep (each level tests
   the same flag again, as in fn_80108678.cpp); the six default-colour
   temporaries sit in other stack slots than in the original: original level
   0..5 at r1+0x10, 0x18, 0x14, 0x1c, 0x08, 0x0c; here 0x1c, 0x18, 0x14, 0x10,
   0x0c, 0x08. One consistent mapping, same registers. symcheck --anon flags 4
   of 44 blocks (28, 29, 30, 33): each fills one of those temporaries and
   leaves its address in r3, so "stack bytes" and the live-out address differ
   by exactly the slot. Port: C0..C5 are colourRecordDefaultTint (call it instead). */
#include "game/rP_80105B04/rp.h"
struct Color { u8 r, g, b, a; };
#if TARGET_PC   /* Wii layout: 32-bit pointer slots, MWCC bit-field order (tools/port/bitfix.py) */
struct CS { FE10_P32(u8) item; u8 uses; u8 f01 : 1; u8 f02 : 1; u8 f04 : 1; u8 f08 : 1; u8 f10 : 1; u8 f20 : 1; u8 f40 : 1; u8 f80 : 1; char name[0x18]; s8 mt, hit, crt, wt; Color col; };
struct GObj { u8 pad[8]; Color col; u8 padc[0x88 - 0xc]; FE10_P32(CS) slot; };
#else
struct CS { u8* item; u8 uses; u8 f80 : 1; u8 f40 : 1; u8 f20 : 1; u8 f10 : 1; u8 f08 : 1; u8 f04 : 1; u8 f02 : 1; u8 f01 : 1; char name[0x18]; s8 mt, hit, crt, wt; Color col; };
struct GObj { u8 pad[8]; Color col; u8 padc[0x88 - 0xc]; CS* slot; };
#endif
struct Mat { u8 pad[6]; u8 x6; };
extern "C" {
extern Color lbl_804CDC08;
const Color* colourRecordDefaultTint(CS* s);
int gMaterialTevStageAlloc();
void gMaterialTexEntriesEmitAndSetup(GObj*, int, void*, Mat*, void*);
void gfxSetCombinerOrderCached(int, int, int, int);
void gfxSetCombinerOpCached(int, int);
void gMaterialCullModeSet(GObj*, void*);
void drawTevInputsSetup(GObj*, void*, Mat*);
void gMaterialTevSetup(GObj*, int, void*, Mat*);
f32 lerpPingPongFloat(int, int, f32, f32);
s64 OSGetTime(void);
#if TARGET_PC
#define __OSBusClock (*(u32*)FE10_ABS(0x800000F8))
#else
extern u32 __OSBusClock : 0x800000F8;
#endif
#if TARGET_PC
/* host: the original returns the address of a stack copy of the default colour (dangling
   once the inline returns; on the Wii the slot survived by luck). Under clang the slot is
   reused, so the battle sword's blade got a random tint. Return the global itself. */
#define DEFCOL { return &lbl_804CDC08; }
#else
#define DEFCOL { Color t = lbl_804CDC08; return &t; }
#endif
#pragma auto_inline off
#define LVL(name, next) static inline const Color* name(CS* s) { if (s->f20) { if (s->f20) return &s->col; return next(s); } DEFCOL }
LVL(C5, colourRecordDefaultTint)
LVL(C4, C5)
LVL(C3, C4)
LVL(C2, C3)
LVL(C1, C2)
LVL(C0, C1)

void cc0TextureRecordDrawMaterial(GObj* o, void* a, Mat* m, void* d) {
    CS* s = o->slot;
    if (m->x6 != 0) {
        gMaterialTexEntriesEmitAndSetup(o, 0, a, m, d);
    } else {
        int t = gMaterialTevStageAlloc();
        gfxSetCombinerOrderCached(t, 0xff, 0xff, 4);
        gfxSetCombinerOpCached(t, 4);
    }
    Color c = { 0x80, 0x80, 0x80, 0xff };
    if (s != NULL) {
        c = *C0(s);
    } else {
        c.r = (int)lerpPingPongFloat(1000, OSGetTime() / ((__OSBusClock / 4) / 1000), 0.0f, 255.0f);
        c.g = 0x80;
        c.b = 0x80;
    }
    Color save = o->col;
    o->col.r = c.r;
    o->col.g = c.g;
    o->col.b = c.b;
    gMaterialCullModeSet(o, a);
    drawTevInputsSetup(o, a, m);
    gMaterialTevSetup(o, 0, a, m);
    o->col = save;
}
}
