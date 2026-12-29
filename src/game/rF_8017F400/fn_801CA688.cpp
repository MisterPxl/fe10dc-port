#include "game/names.h"
/* procBuildAnimStep: map object animation state set (0 closed, 1 open, 5 play to the last key and re-anchor). */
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
#if TARGET_PC
extern FE10_PROTO void sceneryRefreshTerrainAfterChange(void*, int);
#else
extern void* sceneryRefreshTerrainAfterChange(void*, int);
#endif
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

#if TARGET_PC
typedef struct PX {
    u8 pad[0x30];
    FE10_P32(MObj) m;
    FE10_P32(Mdl) x34;
    f32 x38, x3C, x40;
    int x44;
} PX;
#else
typedef struct PX {
    u8 pad[0x30];
    MObj* m;
    Mdl* x34;
    f32 x38, x3C, x40;
    int x44;
} PX;
#endif
extern void* gActorOwnerClip(void*);
extern int gAnimEventEntriesWithId(void*, int, u16**);
extern int gActorFindBoneByName(void*, const char*);
extern void gActorBoneSocketWorldPlace(void*, int, void*);
extern void fn_80312494(void*, void*);
extern void fn_80312378(void*, void*, void*);
extern char lbl_8036E9AC[];
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
typedef struct MdlM { u32 flags; u8 pad[0xc]; Mtx34 mtx; } MdlM;
void procBuildAnimStep(PX* p) {
    /*P*/
    MInn* in;
    Mdl* a;
    MObj* m;
/*E*/
    m = p->m;
    in = m->x10;
    a = &m->x14;
    switch (p->x44) {
    case 0:
        gAnimSetTime(a, 0.0f);
        gActorPoseUpdate(a);
        a->x5C = 1.0f;
        break;
    case 1:
        gAnimSetTime(a, -1.0f);
        gActorPoseUpdate(a);
        a->x5C = -1.0f;
        break;
    case 5: {
        Mtx34 m1;
        Mtx34 m2;
        u16* list[64];
        int n, v, j;
        a->x5C = 1.0f;
        n = gAnimEventEntriesWithId(gActorOwnerClip(a), 0x37, list);
        v = n > 0 ? *list[n - 1] : -1;
        if (v > 0) {
            gAnimSetTime(a, v);
            gActorPoseUpdate(a);
        }
        if (in->xB8 & 0x01000000) a->flags |= 0x20;
        else a->flags |= 0x10;
        j = gActorFindBoneByName(a, lbl_8036E9AC + 0x18);
        if (j >= 0) {
            gActorPoseUpdate(a);
            gActorBoneSocketWorldPlace(a, j, &m1);
            gActorPoseUpdate(a);
            gActorBoneSocketWorldPlace(a, j, &m2);
            fn_80312494(&m2, &m2);
            fn_80312378(&m2, &((MdlM*)a)->mtx, &m2);
            fn_80312378(&m1, &m2, (u8*)a + 0x10);
        }
        break;
    }
    case 2:
        break;
    }
    m->x0 |= 0x10;
}
}
