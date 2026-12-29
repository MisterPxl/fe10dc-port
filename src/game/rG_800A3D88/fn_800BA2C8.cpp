#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Battle character: footstep and attack-hit event handling from the animation's event track.
extern "C" {
struct Vec { f32 x, y, z; };
struct W3 { u32 a, b, c; };
struct Mo { u8 p[0x14]; int m14; };
struct Mdl {
    u8 p[0x58];
    f32 m58, m5c;
    u8 p60[0x8C - 0x60];
    u16 m8c; s16 m8e; u16 m90; s16 m92; u16 m94; s16 m96; u16 m98; s16 m9a;
};
struct Dat { u8 p[0x14C]; u8 m14c; };
#if TARGET_PC
struct ChrU { u8 p[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x50 - 0x34]; u32 m50; u8 p54[4]; s16 m58, m5a; u8 p5c[0x78 - 0x5C]; FE10_P32(Dat) data; };
#else
struct ChrU { u8 p[0x30]; Mdl* mdl; u8 p34[0x50 - 0x34]; u32 m50; u8 p54[4]; s16 m58, m5a; u8 p5c[0x78 - 0x5C]; Dat* data; };
#endif
#if TARGET_PC
struct Ct { u8 p[0xE]; u8 me; u8 pf[0x9C - 0xF]; FE10_P32(void) m9c; };
#else
struct Ct { u8 p[0xE]; u8 me; u8 pf[0x9C - 0xF]; void* m9c; };
#endif
#if TARGET_PC
struct Eo { u8 p[0x30]; FE10_P32(Ct) m30; };
#else
struct Eo { u8 p[0x30]; Ct* m30; };
#endif
#if TARGET_PC
struct Sfx { u8 p[4]; FE10_P32(void) m4; FE10_P32(void) m8; FE10_P32(void) mc; FE10_P32(void) m10; };
#else
struct Sfx { u8 p[4]; void* m4; void* m8; void* mc; void* m10; };
#endif
#if TARGET_PC
class Snd {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v0(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
    int v1(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0); }
    int v2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    int v3(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14, a0); }
    int v4(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); }
    int v5(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C, a0); }
    int v6(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20, a0); }
    int v7(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24, a0); }
    int v8(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28, a0); }
    int v9(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C, a0); }
    int v10(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); }
    int v11(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); }
    int v12(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); }
    int v13(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C, a0); }
    int v14(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40, a0); }
    int v15(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44, a0); }
    int v16(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48, a0); }
    int v17(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C, a0); }
    int v18(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); }
    int v19(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54, a0); }
    int v20(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58, a0); }
    int v21(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C, a0); }
    int v22(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60, a0); }
};
#else
class Snd {
public:
    virtual int v0(int);
    virtual int v1(int);
    virtual int v2();
    virtual int v3(int);
    virtual int v4(int);
    virtual int v5(int);
    virtual int v6(int);
    virtual int v7(int);
    virtual int v8(int);
    virtual int v9(int);
    virtual int v10(int);
    virtual int v11(int);
    virtual int v12(int);
    virtual int v13(int);
    virtual int v14(int);
    virtual int v15(int);
    virtual int v16(int);
    virtual int v17(int);
    virtual int v18(int);
    virtual int v19(int);
    virtual int v20(int);
    virtual int v21(int);
    virtual int v22(int);
};
#endif
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
void fxEntityJointEffectPosition(void*);
void* procBMapActorFind();
void* battleMapActorGetTableEntry(void*);
f32 fixedS16ToFloat(int);
int battleMapActorHasFootprints(void*);
f32 battleMapActorGroundHeight(void*);
f32 battleSetupValue(const char*);
Mo* gActorOwnerClip(Mdl*);
f32 lerpFloat(f32, f32, f32, f32);
void gAnimEventsCollectInBand(Mo*, void*, f32, f32);
int gActorHasAnyEvent(Mdl*);
int gActorTagIdsFindInList(Mdl*, const u16*);
void* fxEntryPtrAt(void*, int);
int gActorEventSlotValue(Mdl*, int);
Eo* effectNodeCreateByName(void*, ChrU*);
int gActorFindBoneByName(Mdl*, const char*);
int fxEntityJointPosition(ChrU*, int, Vec*, int, int);
void effectSetPositionFromVec(Eo*, Vec*);
void effectSetAngleYOrRandom(Eo*, f32);
void effectSetUniformSize(Eo*, f32);
void effectSetSlotAlt(Eo*, int, ChrU*);
int battleMapActorGetEntryByteD(void*);
Sfx* battleSfxDataAt(int, int);
s8 soundSfxStartAt(void*, Vec*, f32);
Snd* soundSfxSlotGet(int);
static inline int Node(ChrU* c, const char* const& n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
static inline s16 Val(ChrU* c, int k) {
    if (c->mdl == NULL) return -1;
    return gActorEventSlotValue(c->mdl, k);
}
#define ZERO(v) *(u32*)&v.x = 0; *(u32*)&v.y = 0; *(u32*)&v.z = 0
static inline void PosY(ChrU* c, Vec* out) {
    Vec v, t;
    ZERO(t);
    fxEntityJointPosition(c, Node(c, STR(0x26)), &t, -1, 0);
    *(W3*)&v = *(W3*)&t;
    v.y = fixedS16ToFloat(c->m5a);
    *(W3*)out = *(W3*)&v;
}
static inline void PosN(ChrU* c, Vec* out) {
    Vec t;
    ZERO(t);
    fxEntityJointPosition(c, Node(c, STR(0x26)), &t, -1, 0);
    *(W3*)out = *(W3*)&t;
}
static inline void Place(Eo* o, ChrU* c, f32 y) {
    Vec tmp, d;
    PosY(c, &d);
    d.y = y;
    *(W3*)&tmp = *(W3*)&d;
    effectSetPositionFromVec(o, &tmp);
}
static inline s8 Play1(void* e, ChrU* c) {
    Vec a, b;
    PosY(c, &a);
    b = a;
    return soundSfxStartAt(e, &b, 0.0f);
}
static inline void Play(void* e, ChrU* c) {
    Vec a, b;
    PosN(c, &a);
    b = a;
    soundSfxStartAt(e, &b, 0.0f);
}
static inline int Look3(ChrU* c) {
    u16 k[4] = {0x32, 0x4A, 0x4B, 0xFFFF};
    return gActorTagIdsFindInList(c->mdl, k);
}
static inline int Look2(ChrU* c) { return Look3(c); }
void fxEntityEffectsUpdate(ChrU* c) {
    u16 a0; s16 a1; u16 a2; s16 a3; u16 a4; s16 a5; u16 a6; s16 a7;
    void* sc;
    void* bd;
    int blend;
    Mo* q;
    if (c->mdl == NULL) return;
    sc = procBMapActorFind();
    if (sc == NULL) return;
    bd = battleMapActorGetTableEntry(sc);
    if (bd == NULL) return;
    f32 yy; f32 f0; f32 pct;
    yy = fixedS16ToFloat(c->m5a);
    blend = 0;
    if (battleMapActorHasFootprints(sc)) {
        yy = battleMapActorGroundHeight(sc);
        blend = (int)battleSetupValue(STR(0x2BD));
    }
    if (blend > 0) {
        a0 = c->mdl->m8c;
        a1 = c->mdl->m8e;
        a2 = c->mdl->m90;
        a3 = c->mdl->m92;
        a4 = c->mdl->m94;
        a5 = c->mdl->m96;
        a6 = c->mdl->m98;
        a7 = c->mdl->m9a;
        q = gActorOwnerClip(c->mdl);
        if (q != NULL) {
            f0 = c->mdl->m58 - (f32)q->m14 - c->mdl->m5c;
            pct = c->mdl->m58 - (f32)q->m14;
            if (f0 < (f32)blend) {
                f0 = (f32)blend * lerpFloat(0.0f, 1.0f, (f32)blend, f0) + f0;
                pct = (f32)blend * lerpFloat(0.0f, 1.0f, (f32)blend, pct) + pct;
            } else {
                f0 += (f32)blend;
                pct += (f32)blend;
            }
            f0 += (f32)q->m14;
            pct += (f32)q->m14;
            gAnimEventsCollectInBand(q, &c->mdl->m8c, f0, pct);
        }
    }
    if (gActorHasAnyEvent(c->mdl)) {
    u16 ids[5] = {0x2B, 0x2C, 0x2D, 0x2E, 0xFFFF};
    if (!(c->m50 & 0x8000)) {
        void* e = NULL;
        void* cb = NULL;
        switch ((u16)gActorTagIdsFindInList(c->mdl, ids)) {
        case 0x2B:
            e = fxEntryPtrAt(bd, 0);
            bd = (void*)(u16)Val(c, 0x2B);
            break;
        case 0x2C:
            e = fxEntryPtrAt(bd, 1);
            bd = (void*)(u16)Val(c, 0x2C);
            break;
        case 0x2D:
            e = fxEntryPtrAt(bd, 2);
            bd = (void*)(u16)Val(c, 0x2D);
            break;
        case 0x2E:
            e = fxEntryPtrAt(bd, 3);
            bd = (void*)(u16)Val(c, 0x2E);
            cb = (void*)fxEntityJointEffectPosition;
            break;
        }
        if (e != NULL) {
            Eo* o = effectNodeCreateByName(e, c);
            if (o != NULL) {
                if (bd == NULL) pct = 1.0f;
                else pct = (f32)(u32)bd / 100.0f;
                Place(o, c, yy);
                effectSetAngleYOrRandom(o, fixedS16ToFloat(c->m58));
                o->m30->me = 3;
                effectSetUniformSize(o, pct);
                effectSetSlotAlt(o, 0, c);
                o->m30->m9c = cb;
            }
        }
    }
    }
    if (blend > 0) {
        Mdl* m = c->mdl;
        m->m8c = a0;
        m->m8e = a1;
        m = c->mdl;
        m->m90 = a2;
        m->m92 = a3;
        m = c->mdl;
        m->m94 = a4;
        m->m96 = a5;
        m = c->mdl;
        m->m98 = a6;
        m->m9a = a7;
    }
    if (gActorHasAnyEvent(c->mdl)) {
        int id = Look2(c);
        if ((u16)id == 0xFFFF) return;
        int dd = c->data->m14c;
        Sfx* s = battleSfxDataAt(dd, battleMapActorGetEntryByteD(sc));
        if (s == NULL) return;
        switch ((u16)id) {
        case 0x32: {
            void* e = s->m4;
            if (e != NULL) {
                s8 k = Play1(e, c);
                if (k >= 0) {
                    Snd* n = soundSfxSlotGet(k);
                    if (n != NULL && n->v2()) n->v22(0);
                }
            }
            void* e8 = s->m8;
            if (e8 != NULL) Play(e8, c);
            break;
        }
        case 0x4A:
            if (s->mc != NULL) Play(s->mc, c);
            break;
        case 0x4B:
            if (s->m10 != NULL) Play(s->m10, c);
            break;
        }
    }
}
}
