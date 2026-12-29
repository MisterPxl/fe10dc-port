#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
struct TEnt { FE10_P32(u8) x0; };
#else
struct TEnt { u8* x0; };
#endif
#if TARGET_PC
struct TIp { u32 x0; u8 x4; u8 p5[0xC3]; FE10_P32(void) xC8; int xCC; int xD0; int xD4; u8 pD8[4];
    f32 xDC, xE0, xE4, xE8, xEC, xF0, xF4, xF8, xFC, x100, x104, x108, x10C, x110, x114, x118, x11C, x120; };
#else
struct TIp { u32 x0; u8 x4; u8 p5[0xC3]; void* xC8; int xCC; int xD0; int xD4; u8 pD8[4];
    f32 xDC, xE0, xE4, xE8, xEC, xF0, xF4, xF8, xFC, x100, x104, x108, x10C, x110, x114, x118, x11C, x120; };
#endif
extern const char* messageTextResolve(const char*);
extern void helpWindowSplitLines(TIp*, const char*);
extern const char* itemDescriptionText(void*);
struct Sys { u8 pad[0x1BC8]; s8 lang; };
extern Sys* saveSystemBlockAddress(void);
struct U4 { u8 p[4]; u32 x4; };
extern U4* itemSlotAttrsPtr(TEnt*);

void helpWindowShowText(TIp* p, const char* s, f32 x, f32 y) {
    f32 xx, yy, w, h;
    if (p->x0 & 1) return;
    p->xE4 = p->xDC;
    p->xE8 = p->xE0;
    p->xEC = x;
    p->xF0 = y;
    p->xC8 = 0;
    if (s) helpWindowSplitLines(p, messageTextResolve(s));
    else p->x4 = 0;
    w = (f32)(p->xD4 + 0x1E);
    h = 24.0f * (f32)p->xD0 + 38.0f;
    if (w < 112.0f) w = 112.0f;
    if (h < 57.0f) h = 57.0f;
    xx = (16.0f + x) - 0.5f * w;
    yy = 50.0f + y;
    if (xx < 32.0f) xx = 16.0f;
    if (xx + w > 592.0f) xx = 592.0f - w;
    if (yy + h > 450.0f) yy = yy - 40.0f - h;
    p->xFC = p->xF4;
    p->x100 = p->xF8;
    p->x104 = xx;
    p->x108 = yy;
    p->x114 = p->x10C;
    p->x118 = p->x110;
    p->x11C = w;
    p->x120 = h;
    p->xCC = 8;
}
static inline u8 EType(TEnt* e) { if (e->x0) return e->x0[0x12]; return 0x13; }
void helpWindowShowItem(TIp* p, TEnt* e, f32 x, f32 y) {
    f32 lim[2];
    f32 xx, yy, w, h;
    if (p->x0 & 1) return;
    p->xE4 = p->xDC;
    p->xE8 = p->xE0;
    p->xEC = x;
    p->xF0 = y;
    p->xC8 = e;
    helpWindowSplitLines(p, messageTextResolve(itemDescriptionText(e->x0)));
    if (saveSystemBlockAddress()->lang == 0) { lim[0] = 270.0f; lim[1] = 500.0f; }
    else { lim[0] = 313.0f; lim[1] = 520.0f; }
    if (EType(e) == 0xB && (itemSlotAttrsPtr(e)->x4 & 0x10)) {
        if ((f32)p->xD4 < lim[0]) p->xD4 = (int)lim[0];
        p->xD0++;
    } else if (EType(e) != 0xF && EType(e) != 0xE) {
        if ((f32)p->xD4 < lim[1]) p->xD4 = (int)lim[1];
        p->xD0++;
    }
    w = (f32)(p->xD4 + 0x1E);
    if (w < 112.0f) w = 112.0f;
    h = 24.0f * (f32)p->xD0 + 38.0f;
    if (h < 57.0f) h = 57.0f;
    xx = (16.0f + x) - 0.5f * w;
    yy = 50.0f + y;
    if (xx < 32.0f) xx = 32.0f;
    if (xx + w > 592.0f) xx = 592.0f - w;
    if (yy + h > 450.0f) yy = yy - 40.0f - h;
    p->xFC = p->xF4;
    p->x100 = p->xF8;
    p->x104 = xx;
    p->x108 = yy;
    p->x114 = p->x10C;
    p->x118 = p->x110;
    p->x11C = w;
    p->x120 = h;
    p->xCC = 8;
}
}
