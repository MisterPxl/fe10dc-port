#include "game/names.h"
/* faceCoordAspectAdjust: world map x to widescreen x; worldMapPointEffectCreate: map country label. */
#include "game/rF_8017F400/types.h"
extern "C" {
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct GMap { u8 pad[0x10]; f32 x10, x14, x18, x1c, x20; u8 pad24[0x34-0x24]; struct { u8 a, b; u8 pad[2]; FE10_P32(void) obj; } lab[1]; u8 pad3c[0x248-0x3c]; FE10_P32(void) x248; } GMap;
#else
typedef struct GMap { u8 pad[0x10]; f32 x10, x14, x18, x1c, x20; u8 pad24[0x34-0x24]; struct { u8 a, b; u8 pad[2]; void* obj; } lab[1]; u8 pad3c[0x248-0x3c]; void* x248; } GMap;
#endif
typedef struct Gfx { u8 pad[8]; u16 x8; u8 pada[0x18-0xa]; u32 x18; u8 pad1c[0x64-0x1c]; u8 x64, x65, x66, x67; } Gfx;
#if TARGET_PC
typedef struct Spr { u8 pad[0x30]; FE10_P32(Gfx) g; } Spr;
#else
typedef struct Spr { u8 pad[0x30]; Gfx* g; } Spr;
#endif
extern int widescreenFlagGet(void);
extern Spr* effectNodeCreateByNameOnScreen(const char*, void*);
extern void effectSetPosition(Spr*, f32, f32, f32);
extern void effectSetUniformSize(Spr*, f32);
extern char lbl_8036BA4C[];
static inline f32 Wide(GMap* m, f32 x) {
    f32 lo, w, c, hi, off;
    if (widescreenFlagGet() == 0) return x;
    c = (304.0f - m->x10) / m->x18;
    w = 608.0 / m->x18;
    lo = c - 0.5f * w;
    hi = c + 0.5f * w;
    off = 608.0f * ((0.5f * m->x20 - lo) / (hi - lo));
    return 0.7638191f * (x - off) + off;
}
f32 faceCoordAspectAdjust(GMap* m, f32 x) {
    f32 w, lo, c, hi, off;
    if (widescreenFlagGet() == 0) return x;
    c = (304.0f - m->x10) / m->x18;
    w = 608.0 / m->x18;
    lo = c - 0.5f * w;
    hi = c + 0.5f * w;
    off = 608.0f * ((0.5f * m->x20 - lo) / (hi - lo));
    return 0.7638191f * (x - off) + off;
}
}
