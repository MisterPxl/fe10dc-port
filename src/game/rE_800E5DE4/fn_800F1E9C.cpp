#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
typedef struct Mm { u8 pad[0xC]; f32 x; f32 y; f32 z; u8 rest[0x94]; } Mm;
#if TARGET_PC
typedef struct Obj { u8 pad[0x30]; f32 x; f32 y; f32 z; f32 s; u8 pad40[0x10]; FE10_P32(void) v50; u8 pad54; u8 c[4]; } Obj;
#else
typedef struct Obj { u8 pad[0x30]; f32 x; f32 y; f32 z; f32 s; u8 pad40[0x10]; void* v50; u8 pad54; u8 c[4]; } Obj;
#endif
extern "C" {
extern u8 lbl_803674B4[];
extern u16 gActorTagIdsFindInList(void*, const u16*);
extern u32 gActorEventSlotValue(void*, u16);
extern int gActorHasEventId(void*, int);
extern int gActorFindBoneByName(void*, const char*);
extern Vec gActorBoneWorldPosition(void*, int);
extern f32 gActorBoneWorldScale(void*, int);
extern void* gActorBoneAt(void*, int);
extern void gAnimNodePoseSample(void*, void*, Mm*, f32);
extern Obj* procPointLightSpawn(void*);
extern Obj* procPointLightFindByOwner(void*);
extern void pointLightStartPulse(Obj*, int);
extern void pointLightStartFadeIn(Obj*, int);
extern void pointLightStartFadeOut(Obj*, int);
extern void lightChangeStart(int, int, int, int, int, void*);
static inline void Set(Obj* o, void* a, Vec p, f32 s, GXColor c) {
    o->x = p.x;
    o->y = p.y;
    o->z = p.z;
    o->s = s;
    o->c[0] = c.r;
    o->c[1] = c.g;
    o->c[2] = c.b;
    o->c[3] = c.a;
    o->v50 = a;
}
int animEventLightChange(void* m, void* q) {
    if (m == 0) return 0;
    if (gActorHasEventId(m, 0x49)) {
        u32 v = gActorEventSlotValue(m, 0x49);
        u16 a = v & 0x3FF;
        int b = (v >> 10) & 0x3F;
        lightChangeStart(0, a, a, b, 0, q);
        lightChangeStart(1, a, a, b, 0, q);
        lightChangeStart(2, a, a, b, 0, q);
        lightChangeStart(3, a, a, b, 0, q);
        return 1;
    }
    return 0;
}
}
