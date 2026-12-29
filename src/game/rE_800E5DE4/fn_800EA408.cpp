#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
typedef struct BSeq { u8 b0; u8 b1; s16 kind; } BSeq;
#if TARGET_PC
typedef struct EP { u8 pad[0x30]; FE10_P32(BSeq) seq; FE10_P32(Handle) h1; FE10_P32(Handle) h2; FE10_P32(void) a1; FE10_P32(void) a2; u8 doneCb; u8 pad45[0x2F]; FE10_P32(void(struct EP*)) cb; u8 b78; } EP;
#else
typedef struct EP { u8 pad[0x30]; BSeq* seq; Handle* h1; Handle* h2; void* a1; void* a2; u8 doneCb; u8 pad45[0x2F]; void (*cb)(struct EP*); u8 b78; } EP;
#endif
#if TARGET_PC
typedef struct Cmd { u8 pad[0x18]; FE10_P32(EP) proc; } Cmd;
#else
typedef struct Cmd { u8 pad[0x18]; EP* proc; } Cmd;
#endif
#if TARGET_PC
class Snd { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); } void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); } void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); } void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); } void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); } void v98() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); } void v9C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); } void vA0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); } void vA4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); } void shake(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8, a0); }
};
#else
class Snd { public:
    virtual void v8(); virtual void vC(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4(); virtual void shake(int);
};
#endif
extern "C" {
extern Snd* lbl_804CB5B8;
extern int effectNodeChainMatchesId(Cmd*, int);
extern Vec effectActorUnitPosition(Handle*);
extern Vec effectActorUnitCentrePos(Handle*);
extern void procMapQuakeSpawn(int, int, EP*, f32);
extern void missIconSpawn(Vec, EP*);
#if TARGET_PC
extern FE10_PROTO void noDamageIconSpawn(const void*, EP*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800EDE14(a0, a1) noDamageIconSpawn(FE10_ADDR(a0), a1)  /* FE10_PROTO */
#else
extern void noDamageIconSpawn(Vec, EP*);
#endif
extern void missIconSpawnActive(Vec, EP*);
extern void effectIconSpawnActive(Vec, EP*);
#if TARGET_PC
extern FE10_PROTO void numberPopupSpawn(const void*, int, EP*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800EE61C(a0, a1, a2) numberPopupSpawn(FE10_ADDR(a0), a1, a2)  /* FE10_PROTO */
#else
extern void numberPopupSpawn(Vec, int, EP*);
#endif
extern void numberPopupSpawnActive(Vec, int, EP*);
extern void soundSfxStartAt(const char*, const Vec&, f32);
extern int fighterHpDepletedCheck(Handle*);
extern void onBtVaryNodeSpawn(Handle*, int, EP*);
extern void unitFlashReplaceSpawn(void*, int, int, EP*);
extern void unitAnimRecordStartByName(void*, const char*, int, int, int);
#if TARGET_PC
extern FE10_PROTO void unitAnimWaitSpawn(void*, p32arg, p32arg, p32arg);
extern FE10_PROTO void unitAnimWaitSpawnByName(void*, const char*, p32arg, p32arg);
#else
extern void unitAnimWaitSpawn(void*, int, int, int);
extern void unitAnimWaitSpawnByName(void*, const char*, int, int);
#endif
extern void nodeReleaseParent(Cmd*);
extern void effectCameraFramingUpdate(Cmd*);
extern Handle* battleTargetedFighter(BSeq*);
extern void namePlatesShakeForUnit(Handle*);
extern void namePlatesShakeNumbersForUnit(Handle*);
extern void* battleEventEffectRecordFor(BSeq*);
extern void* effectNodeCreateByName(void*, EP*);
extern void effectSetPosition(void*, f32, f32, f32);
#pragma pool_strings on
void pool_707c() {
    const char* volatile s;
    s = "\x8f""\xf1"""; /* 0x0 */
    s = "SFX_BMP_MISS1"; /* 0x3 */
    s = "\x83""_\x83""\x81""\x81""[\x83""W"; /* 0x11 */
    s = "EID_HEALINGHAND"; /* 0x1a */
    s = "r_hand"; /* 0x2a */
    s = "EID_HEALINGHAND_HEAL"; /* 0x31 */
    s = "\x89""\x9c""\x8b""`\x82""T"; /* 0x46 */
    s = "EID_CHANT"; /* 0x4d */
    s = "EID_BLISS"; /* 0x57 */
    s = "EID_SORROW"; /* 0x61 */
    s = "EID_BRAVE"; /* 0x6c */
    s = "EID_HEAL"; /* 0x76 */
    s = "EID_BOON"; /* 0x7f */
    s = "EID_BLESSING"; /* 0x88 */
    s = "EID_CHANT_H"; /* 0x95 */
    s = "EID_BLISS_H"; /* 0xa1 */
    s = "EID_SORROW_H"; /* 0xad */
    s = "EID_BRAVE_H"; /* 0xba */
    s = "EID_HEAL_H"; /* 0xc6 */
    s = "EID_BLESSING_HEAL"; /* 0xd1 */
    s = "EID_BOON_CURE"; /* 0xe3 */
    s = "EID_EVILEYE_STONE"; /* 0xf1 */
    s = "EID_EVILEYE"; /* 0x103 */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0x10f */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x122 */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x139 */
    s = "EID_CURE"; /* 0x14e */
    s = "EID_POISON_H"; /* 0x157 */
    s = "EID_ATTK1"; /* 0x164 */
    s = "EID_LAVA01"; /* 0x16e */
    s = "EID_LAVA02"; /* 0x179 */
    s = "EID_STATE_RECOVER"; /* 0x184 */
    s = "EID_SHOOTER"; /* 0x196 */
    s = "\x8d""\\\x82""\xa6"""; /* 0x1a2 */
    s = "\x89""\xf1""\x94""\xf0"""; /* 0x1a7 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x1ac */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x1c3 */
    s = "SFX_BMP_ROCK_BREAK2"; /* 0x1db */
    s = "EID_ONAGER"; /* 0x1ef */
    s = "EID_ONAGERSTONES"; /* 0x1fa */
    s = ""; /* 0x20b */
}

struct V : Vec { V(const Vec& o) { x = o.x; y = o.y; z = o.z; } };
#define Snd(s, e) soundSfxStartAt(s, V(e), 0.0f);
static inline void* Act(Handle* h) { return h->obj ? h->obj->actor : 0; }
static inline int Neg(EP* p) {
    if (p->h2->unkE < 0) {
        switch (p->b78) {
        case 0: case 1: case 2:
            return 1;
        }
    }
    return 0;
}
void ballistaHitReact(EP* p) {
/*P*/
    Handle* h;
    EP* q;
    s16 kind;
    s16 dmg;
/*E*/
    q = p;
    h = battleTargetedFighter(q->seq);
    kind = q->seq->kind;
    if (kind == 0x70) {
        unitAnimRecordStartByName(Act(h), "\x89""\xf1""\x94""\xf0", 2, 0, 0);
        unitAnimWaitSpawnByName(Act(h), "\x8d""\\\x82""\xa6", 0x18, 0);
        missIconSpawnActive(effectActorUnitCentrePos(h), p);
        Snd("SFX_BMP_MISS1", effectActorUnitPosition(h))
    } else {
        dmg = h->unkE;
        if (dmg == 0) {
            effectIconSpawnActive(effectActorUnitCentrePos(h), p);
            Snd("SFX_BMP_NO_DAMAGE1", effectActorUnitPosition(h))
            lbl_804CB5B8->shake(4);
        } else {
            if (fighterHpDepletedCheck(h)) {
                Snd("SFX_BMP_DAMAGE_FINISH1", effectActorUnitPosition(h))
            } else {
                Snd("SFX_BMP_DAMAGE_THRUST1", effectActorUnitPosition(h))
            }
            unitAnimRecordStartByName(Act(h), "\x83""_\x83""\x81""\x81""[\x83""W", 2, 0, 0);
            unitAnimWaitSpawnByName(Act(h), "\x8d""\\\x82""\xa6", 0x18, 0);
            if (kind == 0x6F) {
                procMapQuakeSpawn(6, 2, p, 60.0f);
                lbl_804CB5B8->shake(0x10);
                namePlatesShakeForUnit(h);
                Snd("SFX_BMP_DAMAGE_SPECIAL1", effectActorUnitPosition(h))
            } else {
                procMapQuakeSpawn(6, 2, p, 15.0f);
                lbl_804CB5B8->shake(8);
                namePlatesShakeNumbersForUnit(h);
            }
            onBtVaryNodeSpawn(h, dmg, p);
            numberPopupSpawnActive(effectActorUnitCentrePos(h), dmg, p);
        }
        unitFlashReplaceSpawn(Act(h), 1, 4, p);
        void* n = battleEventEffectRecordFor(p->seq);
        if (n) {
            Vec v = effectActorUnitPosition(h);
            void* e = effectNodeCreateByName(n, p);
            if (e) effectSetPosition(e, v.x, v.y, v.z);
        }
    }
}
}
