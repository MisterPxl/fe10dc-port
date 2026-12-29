#include "game/names.h"
// WIP, does not match: 23/521 lines differ: second Hit inlining has c/sl swapped (r27/r28). Same-inline orders do not reach it.
#include "game/rG_800A3D88/chr.h"

// Battle scene controller: one state of the attack sequence.
extern "C" {
struct Sc { u8 m0; u8 m1; s16 m2; u8 p4[4]; u8 m8, m9; u8 pA; u8 mB; u8 mC; u8 pD; u16 mE[1]; };
struct UP { u8 p[6]; s16 m6; u8 p8[2]; s16 mA; };
struct Ch { u8 pad[0x54]; s8 m54; s8 m55; };
/* HP bar with a tween from m50 to m52, timer m54 of m58. */
struct Gg { u8 pad[0x50]; s16 from; s16 to; u32 t; u32 n; };
#if TARGET_PC
struct Bat {
    u8 p[0x44];
    FE10_P32(void) m44;
    u8 p48[0x5C - 0x48];
    FE10_P32(Gg) m5c[2];
    u8 p64[0x69 - 0x64];
    s8 m69;
    u8 m6a, m6b, m6c;
    u8 p6d[3];
    FE10_P32(Ch) m70;
    FE10_P32(Ch) m74;
    s8 m78;
    u8 p79[0x83 - 0x79];
    u8 m83; u8 m84; u8 m85;
    FE10_P32(Sc) m88;
};
#else
struct Bat {
    u8 p[0x44];
    void* m44;
    u8 p48[0x5C - 0x48];
    Gg* m5c[2];
    u8 p64[0x69 - 0x64];
    s8 m69;
    u8 m6a, m6b, m6c;
    u8 p6d[3];
    Ch* m70;
    Ch* m74;
    s8 m78;
    u8 p79[0x83 - 0x79];
    u8 m83; u8 m84; u8 m85;
    Sc* m88;
};
#endif
extern char lbl_80365488[];
#define STR(n) (lbl_80365488 + (n))
void fxEntityWeaponCopiesByEvent(Ch*);
int fxEntityEventValueOut(Ch*, u16*);
int fxEntityAttackMotionStep(Ch*, Sc*, u16);
int fxEntityAttackEffectPick(Ch*, Sc*);
void fxSeqReplaceEntryByKey(void*, int);
f32 battleSetupValue(const char*);
int fxEntityWeaponThrowStep(Ch*);
int fxSeqReplaceEntry(void*, Ch*, int);
void fxSeqSetOwner(void*, Ch*);
void fxSeqUpdateMotion(void*, int);
int battleEventHasCode6dWithoutExtra(Sc*);
void fxEntityLaunchPushStep(Ch*);
int fxEntityEventSlotPoll(Ch*, u16*);
int fxEntityEventSlotPollSecondary(Ch*, u16*);
int battleEventHasCode67WithRecord(Sc*);
int battleEventCurrentRecordCheck(Sc*);
UP* battleFighterSlotAddress(Sc*, int);
f32 easeValue(int, f32, f32, f32, f32);
int fn_8028DB44(int);
u32 fn_8028C1A0(f32);
void fxEntityHitFlashStart(Ch*);
struct W3 { u32 a, b, c; };
#if TARGET_PC   /* fxEntityHitPoint returns its struct by value on the host (arm64: registers / x8, not an out pointer) */
#ifndef FE10_SRET_fn_800B38F0
#define FE10_SRET_fn_800B38F0
struct fe10_ret_fn_800B38F0 { f32 x, y, z; };
extern "C" fe10_ret_fn_800B38F0 fe10_sret_fn_800B38F0(Ch*, int) FE10_ASM_SYM("fn_800B38F0");
#define fn_800B38F0(o, ...) ((void)(*(fe10_ret_fn_800B38F0*)(o) = fe10_sret_fn_800B38F0(__VA_ARGS__)))
#endif
#else
void fxEntityHitPoint(W3*, Ch*, int);
#endif
#if TARGET_PC
Vec fxEntityJointPosFromName(Ch*, int);  /* by value on the host (tools/port/sretfix.py) */
#define fn_800B377C(o, ...) ((void)(*(o) = fxEntityJointPosFromName(__VA_ARGS__)))
#else
void fxEntityJointPosFromName(Vec*, Ch*, int);
#endif
void numberPopupSpawn(W3*, int, Bat*);
#if TARGET_PC   /* the definition takes the Vec by value (arm64: s0-s2) */
void missIconSpawn(fe10_vec3, Bat*);
#define fn_800EE1BC(v, p) missIconSpawn(*(const fe10_vec3*)(v), p)
#else
void missIconSpawn(W3*, Bat*);
#endif
void battleSceneApplyBlowDamage(Bat*, Ch*, Ch*, u16);
void battleSceneBlowFinish(Bat*, Ch*, Ch*);
int battleEventKindIsDamaging(void*);
int fxEntityMotionStart(Ch*, int, int, u16, int);
void fxEntityFollowUpMotionSet(Ch*, const char*);
int battleEventCodeInSetB(Sc*, u16);
void battleSceneNameBannerStart(Bat*, u16);
void soundSfxStartAt(const char*, Vec*, f32);
int battleSceneBlowsDone(Bat*);
int battleEventSeqPeekKind(Sc*);
void procScriptGotoState(void*, int);
static inline BOOL IsLow(Bat* b) {
    switch (b->m78) {
    case 0: case 2: return 1;
    case 1: default: return 0;
    }
}
static inline int GgCur(Gg* g) {
    if (g->t == 0) return g->from;
    if (g->t == g->n) return g->to;
    return (int)easeValue(0, g->from, g->to, g->t, g->n);
}
static inline void Gg_Set(Gg* g, int hp) {
    f32 f = fn_8028DB44(hp - (s16)GgCur(g)) * 0x30;
    g->from = GgCur(g);
    g->to = hp;
    g->t = 0;
    g->n = fn_8028C1A0(f / 16.666666f);
}
static inline void Hit(Bat* p, W3* a, W3* r) {
/*P*/
int hp;
int d;
Gg* g;
int k;
int sl;
Ch* c;
/*E*/
    c = p->m70;
    k = c->m55;
    sl = c->m54;
    battleFighterSlotAddress(p->m88, k);
    hp = battleFighterSlotAddress(p->m88, k)->mA;
    battleFighterSlotAddress(p->m88, k)->m6 = hp;
    if (p->m83 != 0) {
        g = p->m5c[sl];
        d = hp - g->to;
        if (d != 0) {
            Gg_Set(g, hp);
            fxEntityHitFlashStart(c);
            fxEntityHitPoint(r, c, -1);
            *a = *r;
            numberPopupSpawn(a, d, p);
        }
    }
}
/* One aggregate, because the temporaries sit in the reverse of the order this compiler gives them. */
struct FAC664 { u16 out; W3 a0, r0; Vec a1, r1; W3 a2, r2, a3, r3; };
int attackDamageSequenceUpdate(Bat* p) {
/*P*/
u16 id;
Ch* u;
int i;
int o;
/*E*/
    FAC664 f;
    f.out = 0;
    fxEntityWeaponCopiesByEvent(p->m70);
    if (fxEntityEventValueOut(p->m70, &f.out)) {
        if (fxEntityAttackMotionStep(p->m70, p->m88, f.out)) {
            fxSeqReplaceEntryByKey(p->m44, fxEntityAttackEffectPick(p->m70, p->m88));
        }
        if ((s8)p->m88->m1 == 4) {
            p->m6c = (int)battleSetupValue(STR(0xEF));
        }
    }
    if (fxEntityWeaponThrowStep(p->m70)) {
        if (IsLow(p)) {
            p->m6c = 0;
        } else {
            p->m6c = (int)battleSetupValue(STR(0xEF));
        }
    }
    if (p->m6c != 0 && (u8)--p->m6c == 0) {
        if (!fxSeqReplaceEntry(p->m44, p->m74, p->m69)) {
            fxSeqSetOwner(p->m44, p->m74);
            fxSeqUpdateMotion(p->m44, 0);
        }
    }
    switch (p->m88->m2) {
    case 0x6E:
    case 0x6F:
        if (!battleEventHasCode6dWithoutExtra(p->m88)) fxEntityLaunchPushStep(p->m70);
        if (fxEntityEventSlotPoll(p->m70, &f.out)) {
            if (battleEventHasCode67WithRecord(p->m88)) {
                if (p->m6b == p->m6a) {
                    Hit(p, &f.a3, &f.r3);
                } else {
                    battleSceneApplyBlowDamage(p, p->m70, p->m74, f.out);
                }
            } else if (battleEventHasCode6dWithoutExtra(p->m88)) {
                battleSceneBlowFinish(p, p->m70, p->m74);
            } else {
                battleSceneApplyBlowDamage(p, p->m70, p->m74, f.out);
                if (p->m6b == p->m6a && battleEventCurrentRecordCheck(p->m88)) {
                    Hit(p, &f.a2, &f.r2);
                }
            }
        }
        break;
    case 0x70:
        if (p->m84 != 0) {
            if (battleEventKindIsDamaging(p->m88)) {
                if (fxEntityEventSlotPollSecondary(p->m70, &f.out)) battleSceneBlowFinish(p, p->m70, p->m74);
            } else {
                if (fxEntityEventSlotPoll(p->m70, &f.out)) battleSceneBlowFinish(p, p->m70, p->m74);
            }
        } else {
            if (fxEntityEventSlotPollSecondary(p->m70, &f.out)) {
                u = p->m74;
                p->m6b++;
                if (fxEntityMotionStart(u, p->m69, -1, 0xFFFF, -1)) {
                    fxEntityFollowUpMotionSet(u, STR(0x49));
                }
                if (p->m6b == p->m6a) {
                    for (i = 0, o = 0; i < p->m88->mC; o += 2, i++) {
                        id = *(u16*)((u8*)p->m88->mE + o);
                        if (battleEventCodeInSetB(p->m88, id)) battleSceneNameBannerStart(p, id);
                    }
                    if (p->m83 != 0) {
                        fxEntityHitPoint(&f.r0, u, -1);
                        f.a0 = f.r0;
                        missIconSpawn(&f.a0, p);
                    }
                }
                fxEntityJointPosFromName(&f.r1, u, -1);
                f.a1 = f.r1;
                soundSfxStartAt(STR(0xFE), &f.a1, 0.0f);
            }
        }
        break;
    }
    if (battleSceneBlowsDone(p)) {
        switch (battleEventSeqPeekKind(p->m88)) {
        case 0x28:
            procScriptGotoState(p, 9);
            break;
        default:
            return 0;
        }
    }
    return 1;
}
}
