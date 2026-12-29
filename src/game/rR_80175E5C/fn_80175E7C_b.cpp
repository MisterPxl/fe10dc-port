#include "game/names.h"
/* colourRgbaLerp: exact (round 18). File name has _b because fn_80175E7C.cpp is the older multi-function file. */
/* colourRgbaLerp: linear blend of two RGBA colours by k clamped to 0..1; the result is returned as one word. */
#include "game/rR_80175E5C/types.h"
struct C4 { u8 r, g, b, a; };
extern "C" {
f32 lerpFloat(f32, f32, f32, f32);
u32 colourRgbaLerp(
#if TARGET_PC
fe10_rgba fromv, fe10_rgba tov, f32 k
#else
C4* from, C4* to, f32 k
#endif
) {
#if TARGET_PC
    C4* from = (C4*)&fromv;
    C4* to = (C4*)&tov;
#endif
    C4 c;
    if (k < 0.0f) {
        k = 0.0f;
    }
    if (k > 1.0f) {
        k = 1.0f;
    }
    c.r = (int)lerpFloat(from->r, to->r, 1.0f, k);
    c.g = (int)lerpFloat(from->g, to->g, 1.0f, k);
    c.b = (int)lerpFloat(from->b, to->b, 1.0f, k);
    c.a = (int)lerpFloat(from->a, to->a, 1.0f, k);
#if TARGET_PC
    /* host: the callers unpack the word as the Wii register held it, r in the top byte
       (c.r = v >> 24, ...); a native load of c would reverse the channels (the battle
       weapons' tint came out magenta/green) */
    return (u32)c.r << 24 | (u32)c.g << 16 | (u32)c.b << 8 | c.a;
#else
    return *(u32*)&c;
#endif
}
}
