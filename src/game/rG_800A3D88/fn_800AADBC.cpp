#include "game/names.h"
#if TARGET_PC
#include "fe10/actor_replay.h"
#endif
#include "game/rG_800A3D88/chr.h"
extern "C" {
#if TARGET_PC
struct SA { u8 pad[0x88]; FE10_P32(void) m88; };
#else
struct SA { u8 pad[0x88]; void* m88; };
#endif
struct R54 { u8 pad[0x54]; s8 m54; };
struct R88 { u8 pad[0xB]; s8 mB; };
void* battleEventCodeFighterSide(void*, int);
#if TARGET_PC
FE10_PROTO R54* battleSceneCombatantById(SA*, ptr32<const void>);
#else
R54* battleSceneCombatantById(SA*, void*);
#endif
int battleEventCodeIsSkill(void*, int);
int battleEventCodeHasName(void*, int);
void* battleEventNameHandleForId(void*, int);
void effectNameBannerSpawn(void*, int, SA*);
#define SceneGlobal SceneGlobalX
struct SceneGlobal { u8 p[0x15EC]; u32 flags; };
extern SceneGlobal lbl_803C8E80;
void battleSceneNameBannerStart(SA* p, int k) {
    int c = battleSceneCombatantById(p, battleEventCodeFighterSide(p->m88, k))->m54;
    if ((battleEventCodeIsSkill(p->m88, k) == 0 || ((R88*)p->m88)->mB == 1) && battleEventCodeHasName(p->m88, k) != 0) {
        void* q = battleEventNameHandleForId(p->m88, k);
        int v = 0;
        if (c == 0) v = 5;
        if (c == 1) {
            v = 6;
            if (lbl_803C8E80.flags & 0xC00000) v = 10;
        }
        effectNameBannerSpawn(q, v, p);
    }
}
#if TARGET_PC
struct Hh { u16 pad0[4]; FE10_BE16 m8; };
#else
struct Hh { u16 pad0[4]; u16 m8; };
#endif
#if TARGET_PC
struct In { u8 pad[0x18]; u32 m18; f32 m1c, m20, m24; u8 p28[0x9C-0x28]; u32 m9c; u8 pa0[4]; FE10_P32(Chr) a4; u8 pa8[8]; FE10_P32(void) mb0; u8 pb4[0xC4-0xB4]; FE10_P32(Hh) c4; };
#else
struct In { u8 pad[0x18]; u32 m18; f32 m1c, m20, m24; u8 p28[0x9C-0x28]; u32 m9c; u8 pa0[4]; Chr* a4; u8 pa8[8]; void* mb0; u8 pb4[0xC4-0xB4]; Hh* c4; };
#endif
#if TARGET_PC
struct PA { u8 pad[0x30]; FE10_P32(In) m30; };
#else
struct PA { u8 pad[0x30]; In* m30; };
#endif
Vec fxEntityJointPosWithY(Chr*, int);
Vec fxEntityJointPosFromName(Chr*, int);
void effectSetPositionFromVec(PA*, Vec*);
f32 fixedS16ToFloat(s16);
void effectSetAngleYOrRandom(PA*, f32);
void battleEffectOffsetWhenFlag80(PA* p) {
    Chr* c = p->m30->a4;
    if (p->m30->c4->m8 & 0x80) {
        Vec w = fxEntityJointPosWithY(c, -1);
        effectSetPositionFromVec(p, &w);
        effectSetAngleYOrRandom(p, fixedS16ToFloat(c->m58));
    }
}
void battleEffectOffsetWhenNoFlag80(PA* p) {
    Chr* c = p->m30->a4;
    if (!(p->m30->c4->m8 & 0x80)) {
        Vec w = fxEntityJointPosFromName(c, -1);
        effectSetPositionFromVec(p, &w);
        effectSetAngleYOrRandom(p, fixedS16ToFloat(c->m58));
    }
}
void effectSetSlotAlt(PA*, int, AnimState*);
int gActorFindBoneByName(Mdl*, const char*);
int fxEntityJointPosition(Chr*, int, Vec*, int, int);
void effectSetPosition(PA*, f32, f32, f32);
extern char lbl_803657E8[];
static inline int NodeIdx(Chr* c, const char* nm) { if (c->mdl == NULL) return -1; return gActorFindBoneByName(c->mdl, nm); }
static inline Vec GetNode(Chr* c, const char* nm) {
    Vec b;
    *(u32*)&b.x = 0; *(u32*)&b.y = 0; *(u32*)&b.z = 0;
    int k; if (c->mdl == NULL) k = -1; else { int t = gActorFindBoneByName(c->mdl, nm); k = t; } fxEntityJointPosition(c, k, &b, -1, 0);
    return b;
}
void fxEntityJointEffectPosition(PA* p) {
    In* n = p->m30;
    Chr* c = n->a4;
    if (c == NULL) return;
    AnimState* st = c->m7c;
    if (n->m18 & 0x80000000) {
        effectSetSlotAlt(p, 3, st);
    } else if (st != n->mb0) {
        n->m9c = 0;
        return;
    }
    Vec a = *(Vec*)&p->m30->m1c;
    const char* nm = lbl_803657E8 + 0x26;
    Vec d = GetNode(c, nm);
    effectSetPosition(p, d.x, a.y, d.z);
}
struct FE { u8 p[0x3C]; int m3c, m40, m44; };
int gActorSkinVerticesCompute(Mdl*);
void gModelFlatGreyOverlayQueue(Mdl*);
FE* gActorOwnerMeshData(Mdl*);
void gActorSetDrawPriority(Mdl*, int);
void gModelQueueLayers(Mdl*);
#pragma use_lmw_stmw on
void fxEntityDrawLayers(Chr* c) {
    if (c->mdl == NULL) return;
    if (c->flags & 1) return;
    FE* f = gActorOwnerMeshData(c->mdl);
    u8 v = ((u8*)c->mdl)[0x82];
#if TARGET_PC
    fe10_battle_actor(c->mdl);
#endif
    gActorSkinVerticesCompute(c->mdl);
    gModelFlatGreyOverlayQueue(c->mdl);
    int a = f->m3c;
    int b = f->m40;
    int d = f->m44;
    gActorSetDrawPriority(c->mdl, 0x87);
    f->m3c = a;
    f->m40 = b;
    f->m44 = 0;
    gModelQueueLayers(c->mdl);
    if (d != 0) {
        gActorSetDrawPriority(c->mdl, 0x8D);
        f->m3c = 0;
        f->m40 = 0;
        f->m44 = d;
        gModelQueueLayers(c->mdl);
    }
    f->m3c = a;
    f->m40 = b;
    f->m44 = d;
    gActorSetDrawPriority(c->mdl, v);
}
#pragma use_lmw_stmw off
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct FW_m34 { u8 p[0x20]; u16 m20; };
struct FW { u8 p[0x34]; FE10_P32(FW_m34) m34; u8 p38[0x48-0x38]; u32 m48; };
#else
struct FW { u8 p[0x34]; struct { u8 p[0x20]; u16 m20; }* m34; u8 p38[0x48-0x38]; u32 m48; };
#endif
extern const f32 lbl_804CD560;
void faceImageDraw(f32, FW*, int, int, int, int);
void faceMouthDraw(f32, FW*, int, int, int, int, int);
void faceEyeDraw(f32, FW*, int, int, int, int, int, int);

#if TARGET_PC
struct BB { u8 p[0x6C]; u8 m6c; u8 p6d[0xB]; FE10_P32(Mdl) m78; u8 p7c[8]; s16 m84; s16 m86; };
#else
struct BB { u8 p[0x6C]; u8 m6c; u8 p6d[0xB]; Mdl* m78; u8 p7c[8]; s16 m84; s16 m86; };
#endif
void gAnimClockAdvance(Mdl*);
void animEventPostEffectSpawn(Mdl*, BB*);
f32 easeOutCurve(f32, f32, f32, f32, int);
void gActorBlendDelete(Mdl*);
void bcamTransformUpdate(BB*);
void gActorPoseUpdate(Mdl*);
#if TARGET_PC
FE10_PROTO int gCameraAnimEvaluate(Mdl*, p32arg);
#else
int gCameraAnimEvaluate(Mdl*, int);
#endif
void fxSeqCameraApply(BB*);
extern const f32 lbl_804CD298, lbl_804CD29C;
void procBCamActorUpdate(BB* p) {
    if (p->m6c == 0) return;
    if (p->m78 == NULL) return;
    gAnimClockAdvance(p->m78);
    animEventPostEffectSpawn(p->m78, p);
    if (p->m84 > 0) {
        p->m86++;
        *(f32*)((u8*)p->m78 + 0x78) = easeOutCurve(lbl_804CD298, lbl_804CD29C, p->m84, p->m86, 2);
        if (p->m86 >= p->m84) {
            gActorBlendDelete(p->m78);
            p->m84 = 0;
        }
    }
    bcamTransformUpdate(p);
    gActorPoseUpdate(p->m78);
    if (gCameraAnimEvaluate(p->m78, 0)) fxSeqCameraApply(p);
}
struct Tri { int a, b; f32 c; };
#if TARGET_PC
struct LS { u8 p[0x40]; FE10_P32(Mdl) m40; int m44; FE10_P32(Tri) m48; };
#else
struct LS { u8 p[0x40]; Mdl* m40; int m44; Tri* m48; };
#endif
void fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
FE10_PROTO p32ret gAnimAncestorFindEntry(Mdl*, const char*);
#else
int gAnimAncestorFindEntry(Mdl*, const char*);
#endif
void* heapAllocMain(int);
u8* gActorBoneAt(Mdl*, int);
extern char lbl_80365364[];
void lensFlareBonesBind(LS* p, Mdl* m) {
    char buf[0x18];
    p->m40 = m;
    p->m44 = 0;
    for (;;) {
        fn_80290DDC(buf, lbl_80365364, p->m44 + 1);
        int a = gActorFindBoneByName(p->m40, buf);
        int b = gAnimAncestorFindEntry(p->m40, buf);
        if (a < 0 || b == 0) break;
        p->m44++;
    }
    if (p->m44 > 0) {
        p->m48 = (Tri*)heapAllocMain(p->m44 * 0xC);
        for (int i = 0; i < p->m44; i++) {
            fn_80290DDC(buf, lbl_80365364, i + 1);
            p->m48[i].a = gActorFindBoneByName(p->m40, buf);
            p->m48[i].b = gAnimAncestorFindEntry(p->m40, buf);
            p->m48[i].c = *(f32*)(gActorBoneAt(p->m40, p->m48[i].a) + 0x40);
        }
    }
}
}
