#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Mdl { u32 flags; u8 pad[0x58]; f32 x5C; u8 pad60[0x18]; f32 x78; } Mdl;
typedef struct MInn { u8 pad[0xA]; s16 xA; u8 padC[0xAC]; u32 xB8; u8 padBC[0]; } MInn;
#if TARGET_PC
typedef struct MObj {
    u8 x0;
    u8 pad1[3];
    s8 x4, x5, x6, x7;
    u8 pad8[4];
    f32 xC;
    FE10_P32(MInn) x10;
    Mdl x14;
} MObj;
#else
typedef struct MObj {
    u8 x0;
    u8 pad1[3];
    s8 x4, x5, x6, x7;
    u8 pad8[4];
    f32 xC;
    MInn* x10;
    Mdl x14;
} MObj;
#endif
typedef struct MCol { u8 pad[0x1C]; u8 r, g, b, a; } MCol;
extern void gAnimSetTime(void*, f32);
extern void gActorPoseUpdate(void*);
extern void* sceneryRootGet(void);
extern void* sceneryRefreshTerrainAfterChange(void*, int);
extern void unitsRefreshMapPositionsActiveArmies(void*);
extern void gAnimClockAdvance(void*);
extern void animEventSoundPlay(void*, f32, f32, f32);
extern void procScriptGotoState(void*, int);
extern void nodeUnblock(void*);
extern BOOL gActorHasEventId(void*, int);
extern f32 lerpFloat(f32, f32, f32, f32);
extern void* nodeTableFirstResultForScript(void*, void*, void*);
extern void* procChildSpawnByPriority(void*, void*);
extern void nodeDestroy(void*);
extern void procBuildNodeMatchTarget(void* p, void* arg);
extern u8 lbl_8038ACF8[];
extern u8 lbl_8038AD38[];
extern f32 easeOutCurve(int, f32, f32, f32, f32);
extern void sceneryEntryMatrixUpdate(void*, f32, f32, f32, f32);
extern void gActorSetRgb(void*, u8, u8, u8);
extern void gActorSetAlpha(void*, u8);

void sceneryEntryDoorOpenInstant(MObj* m, int f) {
    m->x0 |= 8;
    gAnimSetTime(&m->x14, -1.0f);
    gActorPoseUpdate(&m->x14);
    if (f) unitsRefreshMapPositionsActiveArmies(sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1));
}
void sceneryEntryDoorCloseInstant(MObj* m, int f) {
    m->x0 &= ~8;
    gAnimSetTime(&m->x14, 0.0f);
    gActorPoseUpdate(&m->x14);
    if (f) unitsRefreshMapPositionsActiveArmies(sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1));
}
Vec3 sceneryEntryCenter(MObj* m) {
    Vec3 v;
    int a = m->x4 + m->x6 + 1;
    int b = m->x5 + m->x7 + 1;
    v.x = 0.5f * a;
    v.y = 0.5f * b;
    v.z = m->xC;
    return v;
}
#if TARGET_PC
typedef struct PX {
    u8 pad[0x30];
    FE10_P32(MObj) m;
    FE10_P32(Mdl) x34;
    f32 x38, x3C, x40;
    int x44;
    u8 x48;
    u8 pad49[3];
    int x4C;
} PX;
#else
typedef struct PX {
    u8 pad[0x30];
    MObj* m;
    Mdl* x34;
    f32 x38, x3C, x40;
    int x44;
    u8 x48;
    u8 pad49[3];
    int x4C;
} PX;
#endif
void procBuildAnimMoveStep(PX* p) {
    Mdl* a = &p->m->x14;
    gAnimClockAdvance(a);
    gActorPoseUpdate(a);
    animEventSoundPlay(p->x34, p->x38, p->x3C, p->x40);
    if (a->flags & 2) {
        MInn* in = p->m->x10;
        if (p->x44 == 5 && !(in->xB8 & 0x1000000)) {
            procScriptGotoState(p, 10);
        } else {
            nodeUnblock(p);
        }
    } else if (gActorHasEventId(a, 8)) {
        p->x48 = 1;
        nodeUnblock(p);
    }
}
void procBuildAnimScaleStep(PX* p) {
    Mdl* a = &p->m->x14;
    gAnimClockAdvance(a);
    gActorPoseUpdate(a);
    p->x4C++;
    a->x78 = lerpFloat(1.0f, 0.0f, 60.0f, p->x4C);
    if (p->x4C >= 0x3C) {
        nodeUnblock(p);
        return;
    }
    nodeUnblock(p);
}
void sceneryEntryApplyAction(MObj* m, void* parent, int k) {
    if (m->x10->xB8 & 0x200) {
        Mdl* a = &m->x14;
        switch (k) {
        case 3:
            gAnimSetTime(a, 0.0f);
            gActorPoseUpdate(a);
            a->x5C = 1.0f;
            break;
        case 4:
            gAnimSetTime(a, -1.0f);
            gActorPoseUpdate(a);
            a->x5C = 1.0f;
            break;
        default: {
            PX* p = (PX*)nodeTableFirstResultForScript(lbl_8038ACF8, (void*)procBuildNodeMatchTarget, m);
            if (p) {
                if ((u32)k == 5 && p->x44 == 5) break;
                procScriptGotoState(p, 0);
            } else {
                p = (PX*)procChildSpawnByPriority(lbl_8038ACF8, parent);
            }
            p->x34 = a;
            p->m = m;
            p->x44 = k;
            p->x48 = 0;
            p->x4C = 0;
            p->x38 = (f32)(m->x4 + m->x6) / 2.0f;
            p->x3C = (f32)(m->x5 + m->x7) / 2.0f;
            p->x40 = m->xC;
        }
        }
    }
}
#if TARGET_PC
typedef struct PY {
    u8 pad[0x30];
    FE10_P32(MInn) m;
    u8 pad34[4];
    f32 x38;
    int x3C, x40;
    f32 x44, x48;
} PY;
#else
typedef struct PY {
    u8 pad[0x30];
    MInn* m;
    u8 pad34[4];
    f32 x38;
    int x3C, x40;
    f32 x44, x48;
} PY;
#endif
static inline s16 Fx(f32 x) { return 64.0f * x; }
void procBuildRotateDtor(PY* p) {
    p->m->xA = Fx(p->x48);
}
void procBuildRotateUpdate(PY* p) {
    f32 v;
    p->x40++;
    v = easeOutCurve(2, p->x44, p->x48, p->x3C, p->x40);
    p->m->xA = 64.0f * (int)v;
    sceneryEntryMatrixUpdate(p->m, 0.0f, 0.0f, 0.0f, 0.0f);
    if (p->x3C == p->x40) nodeUnblock(p);
}
void procBuildRotateSpawn(void* m, void* parent, int k, f32 v) {
    void* e = nodeTableFirstResultForScript(lbl_8038AD38, (void*)procBuildNodeMatchTarget, m);
    PY* p;
    if (e) nodeDestroy(e);
    p = (PY*)procChildSpawnByPriority(lbl_8038AD38, parent);
    p->x38 = v;
    p->x3C = k;
    p->m = (MInn*)m;
}
typedef struct RGBA { u8 r, g, b, a; } RGBA;
#ifdef __cplusplus
}
struct C4 { u8 r, g, b, a;
  C4() {}
  C4(const C4& o) { r = o.r; g = o.g; b = o.b; a = o.a; }
  C4& operator=(const C4& o) { r = o.r; g = o.g; b = o.b; a = o.a; return *this; }
};
extern "C" {
#endif
#if TARGET_PC
typedef struct PZ { u8 pad[0x30]; FE10_P32(MCol) m; int x34; u8 pad38[4]; C4 x3C; RGBA x40; } PZ;
#else
typedef struct PZ { u8 pad[0x30]; MCol* m; int x34; u8 pad38[4]; C4 x3C; RGBA x40; } PZ;
#endif
void procBuildColorDtor(PZ* p) {
    RGBA c = p->x40;
    Mdl* a = &((MObj*)p->m)->x14;
    gActorSetRgb(a, c.r, c.g, c.b);
    gActorSetAlpha(a, c.a);
}
}
