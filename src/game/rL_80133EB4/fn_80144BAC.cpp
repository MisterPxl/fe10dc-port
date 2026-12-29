#include "game/names.h"
/* particleStep (round m29): exact. The original keeps the dead stack store of the raw z velocity (stfs f6,0x10(r1));
 * the x/y raw stores survive because the next asm block is a barrier, the z store only survives as a volatile store. */
/* Weather particle step: add the quantized velocity (s16 with 8 fraction bits, read through GQR5)
 * plus wind to the position and fade the alpha in over the first fifth of the life and out over
 * the rest. Names guessed. */
#include "game/rL_80133EB4/types.h"
struct Part {
    s16 t;      /* 0x00 */
    s16 life;   /* 0x02 */
    u8 alpha;   /* 0x04 */
    u8 pad5;
    s16 vel[3]; /* 0x06 */
    Vec pos;    /* 0x0C */
};
extern "C" {
u8 lerpInt(int, int, int, int);
}
#if TARGET_PC   /* GQR5 emulation: type s16, load scale = bits 24..29 */
static u32 sGQR5;
static inline void SetGQR5(u32 v) { sGQR5 = v; }
static inline f32 LD5(const void* p) { int sc = (sGQR5 >> 24) & 0x3F; return (f32)*(const s16*)p / (f32)(1 << sc); }
#else
static inline void SetGQR5(register u32 v) { asm { mtspr GQR5, v } }
static inline f32 LD5(register const void* p) { register f32 r; asm { psq_l r, 0(p), 1, 5 } return r; }
#endif

extern "C" int particleStep(Part* p, Vec* wind, int a) {
    Vec d;
    int k;
    SetGQR5(0x08070807);
    d.x = LD5(&p->vel[0]);
    d.y = LD5(&p->vel[1]);
    *(volatile f32*)&d.z = LD5(&p->vel[2]);
    d.x += wind->x;
    d.y += wind->y;
    d.z += wind->z;
    p->t++;
    if (p->t >= p->life) {
        return 0;
    }
    k = p->life / 5;
    if (p->t < k) {
        p->alpha = lerpInt(0, a, k, p->t);
    } else {
        p->alpha = lerpInt(a, 0, p->life - k, p->t - k);
    }
    p->pos.x += d.x;
    p->pos.y += d.y;
    p->pos.z += d.z;
    return 1;
}
