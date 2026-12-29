#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
extern char lbl_803657E8[];
int gActorFindBoneByName(Mdl*, const char*);
int fxEntityJointPosition(Chr*, int, Vec*, int, int);
void fxEntityPoseRefresh(Chr*, int);
extern const f32 lbl_804CD3B8;
#if TARGET_PC
struct Cx { u8 p[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x10]; f32 m44; u8 p48[8]; u32 m50; };
#else
struct Cx { u8 p[0x30]; Mdl* mdl; u8 p34[0x10]; f32 m44; u8 p48[8]; u32 m50; };
#endif
static inline int NodeIdx(Chr* c, const char* nm) { if (c->mdl == NULL) return -1; return gActorFindBoneByName(c->mdl, nm); }
static inline Vec GetNode(Chr* c, const char* nm) {
    Vec b;
    *(u32*)&b.x = 0; *(u32*)&b.y = 0; *(u32*)&b.z = 0;
    int k; if (c->mdl == NULL) k = -1; else { int t = gActorFindBoneByName(c->mdl, nm); k = t; } fxEntityJointPosition(c, k, &b, -1, 0);
    return b;
}
int fxEntityClampXToRange(Chr* c, f32* lo, f32* hi) {
    if (!(((Cx*)c)->m50 & 4)) return 0;
    f32 d = lbl_804CD3B8;
    const char* nm = lbl_803657E8 + 0x26;
    Vec v = GetNode(c, nm);
    if (v.x < *lo) d = *lo - v.x;
    if (v.x > *hi) d = *hi - v.x;
    if (lbl_804CD3B8 != d) {
        ((Cx*)c)->m44 += d;
        fxEntityPoseRefresh(c, 0);
        return 1;
    }
    return 0;
}
int gActorHasEventId(Mdl*, int);
s16 gActorEventSlotValue(Mdl*, int);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(ChrData*, const char*);
#else
void* fxEntryHasNamedFlag(ChrData*, const char*);
#endif
f32 battleSetupValue(const char*);
extern const f32 lbl_804CD43C;
#if TARGET_PC
struct Pt { u8 p[0x50]; u32 m50; u8 p54[0x78-0x54]; FE10_P32(ChrData) m78; u8 p7c[8]; f32 m84, m88; };
#else
struct Pt { u8 p[0x50]; u32 m50; u8 p54[0x78-0x54]; ChrData* m78; u8 p7c[8]; f32 m84, m88; };
#endif
#if TARGET_PC
struct C7 { u8 p[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x80-0x34]; FE10_P32(Pt) m80; };
#else
struct C7 { u8 p[0x30]; Mdl* mdl; u8 p34[0x80-0x34]; Pt* m80; };
#endif
static inline int Mov(C7* c, int k) { if (c->mdl == NULL) return 0; return gActorHasEventId(c->mdl, k); }
static inline s16 Frm(C7* c, int k) { if (c->mdl == NULL) return -1; return gActorEventSlotValue(c->mdl, k); }
int fxEntityLaunchPushStep(C7* c) {
    int f1;
    int f2;
    Pt* p2;
    Pt* p1;
    int r;
    char* sb;

    if (c->m80 == NULL) return 0;
    r = 0;
    if (Mov(c, 0x3F)) {
        if (c->mdl == NULL) f1 = -1; else { int t = gActorEventSlotValue(c->mdl, 0x3F); f1 = t; }
        p1 = c->m80;
        if (p1->m78 != NULL) {
            sb = lbl_803657E8;
            if (fxEntryHasNamedFlag(p1->m78, sb + 0xFF) == NULL) {
                p1->m84 = (f32)f1 * battleSetupValue(sb + 0x251) / lbl_804CD43C;
                p1->m50 |= 0x200;
            }
        }
        r = 1;
    }
    if (Mov(c, 0x40)) {
        if (c->mdl == NULL) f2 = -1; else { int t = gActorEventSlotValue(c->mdl, 0x40); f2 = t; }
        p2 = c->m80;
        if (p2->m78 != NULL && fxEntryHasNamedFlag(p2->m78, lbl_803657E8 + 0x25E) == NULL) {
            p2->m88 = (f32)f2 * battleSetupValue(lbl_803657E8 + 0x267) / lbl_804CD43C;
            p2->m50 |= 0x400;
        }
        r = 1;
    }
    return r;
}
struct M2 { u8 p[0x58]; f32 frame; };
#if TARGET_PC
struct Ch3 { u8 p[0x30]; FE10_P32(M2) m30; u8 p34[0x1C]; u32 m50; };
#else
struct Ch3 { u8 p[0x30]; M2* m30; u8 p34[0x1C]; u32 m50; };
#endif
#if TARGET_PC
struct E3 { u8 p[0x3C]; FE10_P32(Ch3) m3c; u8 p40[4]; s16 m44; u16 m46; };
#else
struct E3 { u8 p[0x3C]; Ch3* m3c; u8 p40[4]; s16 m44; u16 m46; };
#endif
#if TARGET_PC
struct T3 { u8 p[0x18]; FE10_P32(E3) m18; };
#else
struct T3 { u8 p[0x18]; E3* m18; };
#endif
void trailSegmentsSpread(T3*);
void* gActorBoneAt(M2*, int);
void gActorBonesSetFlags(M2*, u32);
void gAnimNodeAncestorsClearFlags(void*, u32);
f32 animTimeScaleGet();
void gActorPoseUpdateNoSkin(M2*);
void fxWeaponPoseUpdate(E3*);
void trailRingAppendSegment(T3*);
void gActorBonesClearFlagsFromChain(M2*, u32);
void trailRebuild(T3*);
void trailDrawRegister(T3*);
extern const f32 lbl_804CD460;
#pragma use_lmw_stmw off
void fxWeaponTrailUpdate(T3* t) {
    Ch3* c;
    int n;
    int i;
    void* h;
    f32 sv;
    E3* e;
    M2* m;

    e = t->m18;
    c = e->m3c;
    n = e->m44;
    m = c->m30;
    trailSegmentsSpread(t);
    if (!(c->m50 & 0x100) && !(e->m46 & 2)) {
        h = gActorBoneAt(m, n);
        gActorBonesSetFlags(m, 0x10000000);
        gAnimNodeAncestorsClearFlags(h, 0x10000000);
        sv = m->frame;
        m->frame = sv - lbl_804CD460;
        int d = 4;
        f32 step = animTimeScaleGet() / (f32)d;
        for (i = 0; i < 3; i++) {
            m->frame += step;
            gActorPoseUpdateNoSkin(m);
            fxWeaponPoseUpdate(e);
            trailRingAppendSegment(t);
        }
        m->frame = sv;
        gActorPoseUpdateNoSkin(m);
        fxWeaponPoseUpdate(e);
        gActorBonesClearFlagsFromChain(m, 0x10000000);
    }
    trailRingAppendSegment(t);
    trailRebuild(t);
    trailDrawRegister(t);
}
}
