#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
// faceEyeDraw (round m4, m4-b): exact. From wip/fn_800C5A34.cpp: `bx += ...` compound adds keep x/y above bx/by,
// and reading the sheet size through `Dim** t` (one load, two derefs) puts t in r3 and w/h in r4/r5.
#include "game/rG_800A3D88/types.h"

// Face portrait: draw one sprite from the face sheet, flipped if needed.
extern "C" {
struct Dim { u16 m0, m2; };
#if TARGET_PC   /* face data record: big-endian file data */
struct FaceD { u8 p[0x10]; FE10_BES16 m10, m12, m14, m16; FE10_BE16 m18, m1a, m1c, m1e, m20; };
#else
struct FaceD { u8 p[0x10]; s16 m10, m12, m14, m16; u16 m18, m1a, m1c, m1e, m20; };
#endif
#if TARGET_PC
struct Face { u8 p[0x30]; FE10_P32(void) m30; FE10_P32(FaceD) m34; u8 p38[8]; u8 m40, m41; u8 p42[6]; u32 m48; };
#else
struct Face { u8 p[0x30]; void* m30; FaceD* m34; u8 p38[8]; u8 m40, m41; u8 p42[6]; u32 m48; };
#endif
Dim** tplGetEntry(void*, int);
void gfxStateBegin();
void gfxStateEnd();
void transformSetTranslateScale(f32, f32, f32, f32);
void renderTextureLoadFromTable(void*, int, int, int);
void gfxDrawBegin(int);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxSetQuadUv(f32, f32, f32, f32);
void gfxSetColour(u8, u8, u8, u8);
void gfxDrawEnd();

void faceEyeDraw(Face* f, int x, int y, int a, int mode, int kind, int flag, f32 z) {
    FaceD* d = f->m34;
    u8 g = f->m41;
int tw;
int th;
s16 bx;
s16 by;
int n;
int w;
int h;
    if (x < 0 || x > 0x260) return;
    if (f->m30 == NULL) return;
    if (mode == 0 && (u16)d->m10 == (u16)d->m14) return;
    if (mode == 0) {
        bx = d->m10;
        n = 8;
        by = d->m12;
    } else {
        bx = d->m14;
        n = 0xB;
        by = d->m16;
    }
    int big = (f->m48 >> 12) & 1;
    if (big == 0) {
        bx = (s16)(bx - d->m1c);
        by = (s16)(by - d->m1e);
    }
    if (bx == -1) return;
    if (!(d->m20 & 2)) n -= 6;
    switch (kind) {
    case 1:
        n += 1;
        break;
    case 2:
        n += 2;
        break;
    case 0:
        break;
    }
    if (big == 0) {
        w = 0xC0;
        h = 0x80;
    } else {
        Dim** t = tplGetEntry(f->m30, 1);
        w = (*t)->m2;
        h = (*t)->m0;
    }
    if (f->m48 & 1) bx = w - bx;
    bx += x - (w >> 1);
    by += y - h;
    Dim* t2 = *tplGetEntry(f->m30, n);
    tw = t2->m2;
    th = t2->m0;
    if (f->m48 & 1) bx = bx - tw;
#if TARGET_PC
    fe10_portrait_begin(f, f->m30, x, y, a, g);
#endif
    gfxStateBegin();
    if (flag != 0) transformSetTranslateScale(0.0f, 0.0f, 96.0f + z, 1.0f);
    renderTextureLoadFromTable(f->m30, n, f->m40, 0x11);
    gfxStateEnd();
    z = tw;
    gfxDrawBegin(1);
    if (f->m48 & 1) {
        gfxSetQuadRect(FACE_POS(bx), FACE_POS(by), z, th);
        gfxSetQuadUv(tw, 0.0f, 0.0f, th);
    } else {
        gfxSetQuadRect(FACE_POS(bx), FACE_POS(by), z, th);
        gfxSetQuadUv(0.0f, 0.0f, tw, th);
    }
    gfxSetColour(g, g, g, a);
#if TARGET_PC
    fe10_prim_over_hole();
#endif
    gfxDrawEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
