#include "game/names.h"
/*
 * scriptGMapPointOn: 3 of 74 words differ: the int-to-float conversion registers (want f2 const, f1
 * value; ours f1 const, f0 value). Needs GXColor, Color2 and callColor below, plus IsValidPtr,
 * worldMapFindByName and lbl_803E5028 from ../fn_80092D04.cpp. worldMapPointEffectCreate takes GXColor by value.
 */
struct GXColor {
    u8 r, g, b, a;
};

struct Color2 {
    GXColor c;
    Color2(u32 color)
    {
        GXColor t = { (u8)(color >> 16), (u8)(color >> 8), (u8)color, 0xff };
        c = t;
    }
};

static inline void callColor(void* q, int a, int b, int c, GXColor col, f32 v)
{
    worldMapPointEffectCreate(q, a, b, c, col, v);
}

int scriptGMapPointOn(int a, int b, int c, int d, u32 color)
{
    void* q;
    if (!IsValidPtr(lbl_803E5028)) {
        return 0;
    }
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    q = worldMapFindByName(lbl_803E5028);
    if (q == NULL) {
        return 0;
    }
    {
        Color2 col(color);
        callColor(q, a, b, c, col.c, 0.01f * d);
    }
    return 1;
}

