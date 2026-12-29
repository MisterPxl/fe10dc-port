#include "game/names.h"
/* stoneMeasureAndStart: 6 of 139 words. The zero used for the Vec words and h88 is r30, r29 in the original (which then reuses r29 for stoneTrailColourSet). */
#include "game/rE_800E5DE4/types.h"
#include "game/rE_800E5DE4/evproc.h"
#pragma auto_inline off

typedef struct EvX {
    EvProc b;
    f32 f84;   /* 0x84 */
    s16 h88;   /* 0x88 */
    s16 h8A;   /* 0x8A */
    f32 f8C;   /* 0x8C */
} EvX;

extern u8 lbl_8036707C[];
extern u8 lbl_803CAB38[];
extern f32 fn_80313508(Vec*);
extern f32 angleBetween(f32, f32, f32, f32);
extern void effectSetUniformSize(EvCmd*, f32);
extern void effectSetAngleYOrRandom(EvCmd*, f32);
extern void stoneTrailColourSet(EvCmd*);
extern void stoneFly(EvCmd*);

static inline void Init(EvX* p) {
    Vec v;
    u32 z = 0;
    *(u32*)&v.x = z;
    *(u32*)&v.y = z;
    *(u32*)&v.z = z;
    v.x = (f32)(p->b.unk7E - p->b.unk7C);
    v.y = (f32)(p->b.unk7F - p->b.unk7D);
    p->f8C = fn_80313508(&v);
    p->h88 = z;
    p->h8A = 8.0f * p->f8C;
    if (p->h8A <= 0) p->h8A = 1;
}
void stoneMeasureAndStart(EvX* p) {
    void (*u2)(EvCmd*);
    void (*u1)(EvCmd*);
    EvCmd* c;
    f32 a;
    Init(p);
    a = angleBetween((f32)p->b.unk7C, (f32)p->b.unk7D, (f32)p->b.unk7E, (f32)p->b.unk7F);
    u1 = stoneTrailColourSet;
    u2 = stoneFly;
    c = effectNodeCreateByName((char*)lbl_8036707C + 0x1EF, p);
    if (c) {
        effectSetSlotAlt(c, 0, p);
        effectSetSlot(c, 1, 0);
        c->ctl->onUpdate = u1;
        c->ctl->onEvent = u2;
        c->ctl->flags |= 0x901;
        effectSetUniformSize(c, 1.5f);
        effectSetAngleYOrRandom(c, a);
    }
    mapCursorSetTilePos(lbl_803CAB38, (f32)p->b.unk7E, (f32)p->b.unk7F);
}
