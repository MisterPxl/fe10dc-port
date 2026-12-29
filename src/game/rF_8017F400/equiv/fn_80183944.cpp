#include "game/names.h"
/* r19: copied from wip/fn_80183944.cpp; `sched` level (same instructions per basic block, order differs). */
/* near miss: worldMapPointEffectCreate, 3 of 115 words, the store order of the halved colour bytes (registers r5, r3, r0 want c.b stored last). */
/* faceCoordAspectAdjust: world map x to widescreen x; worldMapPointEffectCreate: map country label. */
#include "game/rF_8017F400/types.h"
extern "C" {
typedef struct GMap { u8 pad[0x10]; f32 x10, x14, x18, x1c, x20; u8 pad24[0x34-0x24]; struct { u8 a, b; u8 pad[2]; void* obj; } lab[1]; u8 pad3c[0x248-0x3c]; void* x248; } GMap;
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
typedef struct LCol { u8 r, g, b, a; } LCol;
static inline void SetC(Gfx* g, LCol c) { g->x64 = c.r; g->x65 = c.g; g->x66 = c.b; g->x67 = c.a; }
static inline void Half(Spr* s, u8* col) {
    int r, gg, b;
    LCol c = { 0, 0, 0, 0 };
    r = col[0] >> 1; gg = col[1] >> 1; b = col[2] >> 1;
    c.b = b; c.r = r; c.g = gg;
    SetC(s->g, c);
}
void worldMapPointEffectCreate(
#if TARGET_PC
GMap* m, int idx, int x, int y, fe10_rgba colv, f32 sc
#else
GMap* m, int idx, int x, int y, u8* col, f32 sc
#endif
) {
#if TARGET_PC
    u8* col = (u8*)&colv;
#endif
    /*P*/
    Spr* s;
    GMap* e;
/*E*/
    e = (GMap*)((u8*)m + idx * 8);
    e->lab[0].a = 1;
    e->lab[0].b = 0;
    e->lab[0].obj = effectNodeCreateByNameOnScreen(lbl_8036BA4C + 0x8d, m->x248);
    s = (Spr*)e->lab[0].obj;
    effectSetPosition(s, Wide(m, x), y, 0.0f);
    s->g->x8 = 0x3a7;
    effectSetUniformSize(s, 0.2f * sc);
    Half(s, col);
    s->g->x18 |= 0x08001004;
}
}
