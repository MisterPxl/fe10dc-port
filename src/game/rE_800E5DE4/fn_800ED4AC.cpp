#include "game/names.h"
/* battleSeqKindEffectStepWithPlace: exact (round m1). The effect spawn is an inline taking the actor as a parameter. */
/* battleSeqKindEffectStepWithPlace: battle sequence step. If the attacker's action 0x16 is due, spawns the map effect model
   named by itemEffectRecordAt at the attacker's position (one unit lower when the model is not flagged 0x80),
   then runs the hit and heal steps and returns whether the attacker's animation has finished. */
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct BSeq { u8 pad[2]; s16 kind; u8 pad4[5]; u8 b9; } BSeq;
#if TARGET_PC
typedef struct BtlProc {
    u8 pad[0x30];
    FE10_P32(BSeq) seq;    FE10_P32(Handle) h1;   FE10_P32(Handle) h2;   /* 0x38 */
} BtlProc;
#else
typedef struct BtlProc {
    u8 pad[0x30];
    BSeq* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
} BtlProc;
#endif
typedef struct MAct { u8 pad[4]; Vec pos; } MAct;
#if TARGET_PC
typedef struct MDef { u8 pad[8]; FE10_BE16 flags; } MDef;
#else
typedef struct MDef { u8 pad[8]; u16 flags; } MDef;
#endif
#if TARGET_PC
typedef struct Ctl { u8 pad[0xC4]; FE10_P32(MDef) def; } Ctl;
#else
typedef struct Ctl { u8 pad[0xC4]; MDef* def; } Ctl;
#endif
#if TARGET_PC
typedef struct Cmd { u8 pad[0x30]; FE10_P32(Ctl) ctl; } Cmd;
#else
typedef struct Cmd { u8 pad[0x30]; Ctl* ctl; } Cmd;
#endif

extern "C" {
extern BOOL effectActorUnitHasNodeKey(Handle*, int);
extern BOOL effectActorUnitHasNode2(Handle*);
#if TARGET_PC
extern FE10_PROTO p32ret effectTaskFindIdOneThunk(...);
#else
extern BOOL effectTaskFindIdOneThunk(Handle*);
#endif
extern f32 effectActorUnitFacingAngle(Handle*);
extern void* fighterWeaponSlot(Handle*);
extern char* itemEffectRecordAt(void*, int);
extern Cmd* effectNodeCreateByName(char*, void*);
extern Vec unitModelCentrePosition(MAct*);
#if TARGET_PC
extern FE10_PROTO void effectSetPositionFromVec(Cmd*, const void*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800E48C8(a0, a1) effectSetPositionFromVec(a0, FE10_ADDR(a1))  /* FE10_PROTO */
#else
extern void effectSetPositionFromVec(Cmd*, Vec);
#endif
extern void effectSetAngleYOrRandom(Cmd*, f32);
extern void battleSeqWeaponEffectSpawn(BtlProc*);
extern BOOL battleSeqKindEffectStepCond(BtlProc*);
extern int unitModelNodeMatches(MAct*, int);
extern int unitAnimIsIdleOrBlocked(MAct*);

static inline MAct* Act(Handle* h) { return h->obj ? (MAct*)h->obj->actor : 0; }
static inline Vec ActPos(MAct* a) { return a->pos; }
static inline int AnimBusy(BtlProc* p) {
    if (effectTaskFindIdOneThunk(p->h1)) return 0;
    if (p->seq->b9 && unitModelNodeMatches(Act(p->h1), 5)) return 1;
    return unitAnimIsIdleOrBlocked(Act(p->h1));
}
static inline Vec Get7790(MAct* a) { return unitModelCentrePosition(a); }
static inline Vec ActPos2(MAct* a) { return ActPos(a); }
static inline void EffPos(Cmd* c, MAct* a) {
    Vec v;
    if (c->ctl->def->flags & 0x80) {
        Vec t = a->pos;
        v = t;
    } else {
        const Vec& t = unitModelCentrePosition(a);
        v.x = t.x;
        v.y = t.y;
        v.z = t.z - 1.0f;
    }
    effectSetPositionFromVec(c, v);
}
static inline void Spawn(BtlProc* p, MAct* a) {
        char* s = itemEffectRecordAt(fighterWeaponSlot(p->h1), 0);
        if (s) {
            Cmd* c = effectNodeCreateByName(s, p);
            if (c) {
                f32 f = effectActorUnitFacingAngle(p->h1);
                EffPos(c, a);
                effectSetAngleYOrRandom(c, f);
            }
        }
}
BOOL battleSeqKindEffectStepWithPlace(BtlProc* p) {
    if (effectActorUnitHasNodeKey(p->h1, 0x16)) {
        MAct* a = Act(p->h1);
        Spawn(p, a);
    }
    if (effectActorUnitHasNode2(p->h1)) {
        battleSeqWeaponEffectSpawn(p);
    }
    battleSeqKindEffectStepCond(p);
    return AnimBusy(p) == 0;
}
}
