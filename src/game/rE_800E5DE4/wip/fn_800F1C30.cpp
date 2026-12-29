#include "game/names.h"
/* 800F1C30: registers only, m/v/j rotated (m r28, v r27, j r26 in the original), plus 800F1E9C was split out and matched. */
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
int animEventPointLightSpawn(void* m, void* a, void* q) {
/*P*/
    int j;
    s16 v;
    u16 k;
    Obj* o;
/*E*/
    if (m == 0) return 0;
    const u16 t[] = {0x28, 0x29, 0x2A, 0xFFFF};
    k = gActorTagIdsFindInList(m, t);
    if (k == 0xFFFF) return 0;
    v = gActorEventSlotValue(m, k);
    if (v == 0) v = 8;
    j = gActorFindBoneByName(m, (char*)lbl_803674B4 + 0x59E);
    if (j < 0) return 0;
    Vec p = gActorBoneWorldPosition(m, j);
    f32 s = gActorBoneWorldScale(m, j);
    Mm mm;
    gAnimNodePoseSample(m, gActorBoneAt(m, j), &mm, -1.0f);
    GXColor c = {(u8)(int)mm.x, (u8)(int)mm.y, (u8)(int)mm.z, 0xFF};
    o = 0;
    switch (k) {
    case 0x28:
        o = procPointLightSpawn(q);
        if (o) pointLightStartPulse(o, v);
        break;
    case 0x29:
        o = procPointLightSpawn(q);
        if (o) pointLightStartFadeIn(o, v);
        break;
    case 0x2A:
        o = procPointLightFindByOwner(q);
        if (o) pointLightStartFadeOut(o, v);
        break;
    }
    if (o) {
        Set(o, a, p, s, c);
        return 1;
    }
    return 0;
}
}
