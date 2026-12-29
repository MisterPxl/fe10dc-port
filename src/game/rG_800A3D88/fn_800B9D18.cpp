#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

// Battle character: react to the animation events of the current frame.
extern "C" {
#if TARGET_PC
struct ChI { u8 p[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x50 - 0x34]; u32 m50; u8 p54[0x58 - 0x54]; s16 m58; u8 p5a[0x5F - 0x5A]; u8 m5f; };
#else
struct ChI { u8 p[0x30]; Mdl* mdl; u8 p34[0x50 - 0x34]; u32 m50; u8 p54[0x58 - 0x54]; s16 m58; u8 p5a[0x5F - 0x5A]; u8 m5f; };
#endif
#if TARGET_PC
struct EffI { u8 p[0x30]; FE10_P32(struct EffD) m30; };
#else
struct EffI { u8 p[0x30]; struct EffD* m30; };
#endif
#if TARGET_PC
struct EffD { u8 p[0xE]; u8 mE; u8 pf[0x98 - 0xF]; FE10_P32(void) m98; FE10_P32(void) m9c; u8 pa0[4]; u32 mA4; };
#else
struct EffD { u8 p[0xE]; u8 mE; u8 pf[0x98 - 0xF]; void* m98; void* m9c; u8 pa0[4]; u32 mA4; };
#endif
struct W3 { u32 a, b, c; };
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
int gActorHasAnyEvent(Mdl*);
int gActorFindBoneByName(Mdl*, const char*);
void fxEntityJointPosition(ChI*, int, W3*, int, int);
void animEventSoundPlayVec(Mdl*, W3*);
void animEventSlotValueCheck(Mdl*);
int gActorHasEventId(Mdl*, int);
u16 gActorEventSlotValue(Mdl*, int);
f32 battleSetupValue(const char*);
void* procBCamActorFind();
void fxSeqJitterStart(void*, int, int, f32);
void fxSeqJitterClear(void*);
EffI* animEventCueEffectSpawn(Mdl*, ChI*);
char* strcpy(char*, const char*);
int fn_80290DDC(char*, const char*, ...);
f32 gActorBoneWorldScale(Mdl*, int);
void effectSetSlotAlt(EffI*, int, ChI*);
void effectSetSlot(EffI*, int, int);
void effectSetUniformSize(EffI*, f32);
void fxEntitySetEffectAtJoint(void*);
f32 fixedS16ToFloat(int);
void effectSetAngleYOrRandom(EffI*, f32);
#if TARGET_PC
FE10_PROTO void effectHandPowderSpawn(ptr32<const void>);
#else
void effectHandPowderSpawn(ChI*);
#endif
void effectHandPowderFadeOut();
void effectSpawnAtModelChild(ChI*);
void animEventPostEffectSpawn(Mdl*, ChI*);
static inline int Ev(ChI* c, int k) {
    if (c->mdl == NULL) return 0;
    return gActorHasEventId(c->mdl, k);
}
static inline int NodeOf(ChI* c, const char* const& n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
static inline int NodeB(ChI* c, const char* n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
static inline s16 EvVal(ChI* c, int k) {
    if (c->mdl == NULL) return -1;
    return gActorEventSlotValue(c->mdl, k);
}
static inline f32 Len(ChI* c, int k) {
    f32 v;
    if (k < 0) v = 1.0f;
    else if (c->mdl == NULL) v = 1.0f;
    else { f32 t = gActorBoneWorldScale(c->mdl, k); v = t; }
    return v;
}
static inline void Shake(ChI* c, int ev, int dir) {
    int t = (int)battleSetupValue(STR(0x293));
    f32 a = battleSetupValue(STR(0x2A2));
    s16 v = gActorEventSlotValue(c->mdl, ev);
    if (v != 0) a = a * (f32)v / 100.0f;
    fxSeqJitterStart(procBCamActorFind(), (s16)t, dir, a);
}
void fxEntityJitterAndEffects(ChI* c) {
    W3 t; W3 r;
    char buf[0x20];
    if (!gActorHasAnyEvent(c->mdl)) return;
    r.a = 0;
    r.b = 0;
    r.c = 0;
    fxEntityJointPosition(c, NodeOf(c, STR(0x26)), &r, -1, 0);
    t = r;
    animEventSoundPlayVec(c->mdl, &t);
    animEventSlotValueCheck(c->mdl);
    if (Ev(c, 0x17)) {
        c->m5f = EvVal(c, 0x17);
    }
    if (Ev(c, 9)) Shake(c, 9, 1);
    if (Ev(c, 10)) {
        Shake(c, 10, -1);
        c->m50 |= 0x4000;
    }
    if (Ev(c, 0xB) && (c->m50 & 0x4000)) {
        fxSeqJitterClear(procBCamActorFind());
        c->m50 &= ~0x4000;
    }
    EffI* e = animEventCueEffectSpawn(c->mdl, c);
    if (e != NULL) {
        u32 id = e->m30->mA4 & 0xFFFF;
        if (id == 0) strcpy(buf, STR(0x2B3));
        else fn_80290DDC(buf, STR(0x2B7), id);
        int k = NodeB(c, buf);
        if (k >= 0) {
            f32 f = Len(c, k);
            effectSetSlotAlt(e, 0, c);
            effectSetSlot(e, 1, k);
            effectSetUniformSize(e, f);
            if (id == 0) e->m30->m98 = (void*)fxEntitySetEffectAtJoint;
            else e->m30->m9c = (void*)fxEntitySetEffectAtJoint;
        }
        effectSetAngleYOrRandom(e, fixedS16ToFloat(c->m58));
        e->m30->mE = 3;
    }
    if (c->m50 & 0x200000) {
        if (Ev(c, 0x37)) {
            c->mdl->flags |= 4;
            c->m50 = (c->m50 | 0x400000) & ~0x200000;
        }
    }
    if (Ev(c, 0x14)) effectHandPowderSpawn(c);
    if (Ev(c, 0x15)) effectHandPowderFadeOut();
    if (Ev(c, 0x16)) effectSpawnAtModelChild(c);
    animEventPostEffectSpawn(c->mdl, c);
}
}
