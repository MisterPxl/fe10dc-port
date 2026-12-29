#include "game/names.h"
/* near miss (round 17): effectNameBannerUpdate, 21 lines: stack slots (want v 0x8, t1 0x14, t2 0x20, arg copy 0x2c) and the lim/v-load registers. */
/* effectNameBannerUpdate: name label update: pick the anchor offset by screen half, then clamp the label y to the row. */
#include "game/rF_8017F400/types.h"
extern "C" {
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct LObj { u8 pad[0x1c]; Vec3 v; u8 pad28[0x4c - 0x28]; Vec3 off; } LObj;
#if TARGET_PC
typedef struct LLab { u8 pad[0x30]; FE10_P32(LObj) o; u8 pad34[2]; s16 row; u8 pad38[2]; s16 x3a; s16 x3c; u8 pad3e[2]; s8 x40; } LLab;
#else
typedef struct LLab { u8 pad[0x30]; LObj* o; u8 pad34[2]; s16 row; u8 pad38[2]; s16 x3a; s16 x3c; u8 pad3e[2]; s8 x40; } LLab;
#endif
extern Vec3 lbl_8036E9E8;
extern Vec3 lbl_8036E9F4;
extern void gCameraRenderCommandAppend(int, void*, void*);
extern void effectNameBannerTextureRender(void*);
#if TARGET_PC
extern FE10_PROTO void effectSetPositionFromVec(void*, const void*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800E48C8(a0, a1) effectSetPositionFromVec(a0, FE10_ADDR(a1))  /* FE10_PROTO */
#else
extern void effectSetPositionFromVec(void*, Vec3);
#endif
static inline void SetOff(LLab* p, const Vec3& k) { Vec3 t = k; p->o->off = t; }
static inline void Clamp(LLab* p) {
    Vec3 v = p->o->v;
    int lim = p->x3c + p->row * 0x24;
    if (v.y < lim) v.y += 6.0f;
    if (v.y > lim) v.y -= 6.0f;
    effectSetPositionFromVec(p, v);
}
void effectNameBannerUpdate(LLab* p) {
    if (p->x3a > 0x130) { Vec3 t = lbl_8036E9E8; p->o->off = t; } else { Vec3 t = lbl_8036E9F4; p->o->off = t; }
    if (p->x40) gCameraRenderCommandAppend(0, (void*)effectNameBannerTextureRender, p);
    Clamp(p);
}
}
