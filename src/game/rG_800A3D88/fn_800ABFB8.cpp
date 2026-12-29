#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
struct Sc { u8 m0; u8 m1; s16 m2; u8 p4[4]; u8 m8, m9; u8 pA; u8 mB; u8 mC; u8 pD; u16 mE[1]; };
#if TARGET_PC   /* Unit +0xF4: 32-bit slot */
struct UnF4 { u8 p[8]; u8 m8; };
struct Un { u8 p[0xEC]; int ec; u8 pf0[4]; FE10_P32(UnF4) f4; };
#else
struct Un { u8 p[0xEC]; int ec; u8 pf0[4]; struct { u8 p[8]; u8 m8; }* f4; };
#endif
#if TARGET_PC
struct UP { FE10_P32(Un) u; u8 p4[2]; s16 m6; u8 p8[4]; s16 mC; u8 pe[2]; s16 m10, m12, m14, m16; };
#else
struct UP { Un* u; u8 p4[2]; s16 m6; u8 p8[4]; s16 mC; u8 pe[2]; s16 m10, m12, m14, m16; };
#endif
#if TARGET_PC
struct Ch { u8 pad[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x50-0x34]; u32 m50; u8 p54; s8 m55; u8 m56; s8 m57; u8 p58[0x78-0x58]; FE10_P32(void) data; };
#else
struct Ch { u8 pad[0x30]; Mdl* mdl; u8 p34[0x50-0x34]; u32 m50; u8 p54; s8 m55; u8 m56; s8 m57; u8 p58[0x78-0x58]; void* data; };
#endif
#if TARGET_PC
struct Bat {
    u8 p[0x34];
    FE10_P32(void) m34;
    u8 p38[4];
    FE10_P32(Ch) e[2];
    FE10_P32(void) m44;
    u8 p48[0x54 - 0x48];
    FE10_P32(void) m54[2];
    FE10_P32(void) m5c[2];
    FE10_P32(struct Gg) m64;
    s8 m68, m69;
    u8 m6a, m6b, m6c;
    u8 p6d[3];
    FE10_P32(Ch) m70;
    FE10_P32(Ch) m74;
    s8 m78;
    u8 m79;
    s8 m7a;
    u8 p7b;
    u16 m7c;
    s16 m7e;
    u8 m80; u8 m81; u8 m82; u8 m83; u8 m84; u8 m85;
    FE10_P32(Sc) m88;
    FE10_P32(void) m8c[2];
    int m94;
};
#else
struct Bat {
    u8 p[0x34];
    void* m34;
    u8 p38[4];
    Ch* e[2];
    void* m44;
    u8 p48[0x54 - 0x48];
    void* m54[2];
    void* m5c[2];
    struct Gg* m64;
    s8 m68, m69;
    u8 m6a, m6b, m6c;
    u8 p6d[3];
    Ch* m70;
    Ch* m74;
    s8 m78;
    u8 m79;
    s8 m7a;
    u8 p7b;
    u16 m7c;
    s16 m7e;
    u8 m80; u8 m81; u8 m82; u8 m83; u8 m84; u8 m85;
    Sc* m88;
    void* m8c[2];
    int m94;
};
#endif
#define SceneGlobal SceneGlobalX
#if TARGET_PC
struct SceneGlobal { u8 p[0x15EC]; u32 flags; FE10_P32(void) m15f0[2]; };
#else
struct SceneGlobal { u8 p[0x15EC]; u32 flags; void* m15f0[2]; };
#endif
extern SceneGlobal lbl_803C8E80;
extern char lbl_80365488[];
#if TARGET_PC
FE10_PROTO extern char *lbl_804CA5A0, *lbl_804CA5AC;
#else
extern char lbl_804CA5A0[12], lbl_804CA5AC[12];
#endif
#define STR(n) (lbl_80365488 + (n))
int fxEntityHasModel(Ch*);
UP* battleFighterSlotAddress(Sc*, int);
int battleSlotIndexForSide(Sc*, int);
void* battleUnitRecordForUnit(Un*, int);
void fxEntityLoad(Ch*);
void fxEntityPaletteApplyForUnit(Ch*, Un*);
#if TARGET_PC
FE10_PROTO char ** fighterWeaponSlot(UP*);
FE10_PROTO void fxEntityHandEffectsSet(Ch*, p32arg, int);
#else
int fighterWeaponSlot(UP*);
void fxEntityHandEffectsSet(Ch*, int, int);
#endif
void fxEntityFlagsFromUnit(Ch*, Un*);
void fxEntityChildModelLoad(Ch*, int);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(void*, const char*);
#else
void* fxEntryHasNamedFlag(void*, const char*);
#endif
int skillTableHasName(void*, void*);
void fxEntityEffectReplace(Ch*);
#if TARGET_PC
FE10_PROTO struct Entry24 * battleWeaponByName(const char*);
FE10_PROTO int battleWeaponIndexOf(p32arg);
#else
int battleWeaponByName(const char*);
int battleWeaponIndexOf(int);
#endif
void handEffectsRebuild(Ch*, int, int);
Ch* battleSceneCombatantById(Bat*, int);
int battleSideIndexOrNone(Sc*);
int battleOtherSideIndex(Sc*);
#if TARGET_PC
FE10_PROTO void * fxEntityHasVariantKey(Ch*, const char*);
#else
int fxEntityHasVariantKey(Ch*, const char*);
#endif
static inline Ch* At(Bat* b, int i) { if (i < 0) return NULL; return b->e[i]; }
#if TARGET_PC
static inline Un* UnitOf(UP* p) { return p->u != NULL ? ((Un*)fe10_p32(*(u32*)((u8*)p->u + 0x3F0))) : NULL; }
#else
static inline Un* UnitOf(UP* p) { return p->u != NULL ? *(Un**)((u8*)p->u + 0x3F0) : NULL; }
#endif
static inline int IsR(Bat* b) { if (b->m78 < 4 && b->m78 >= 2) return 1; return 0; }
#pragma use_lmw_stmw on

int battleEventListFirstSkill(Sc*);
int fxEntityAttackAnimPick(Ch*, Sc*);
int fxEntityKeyHasChildAnim(Ch*, const char*);
u32 randStir();
int battleEventHasCode6dWithoutExtra(Sc*);
int fxEntityAnimKeyEventCount(Ch*, int, int);
void fxEntityMotionLoadForKey(Ch*, int);
void battleSceneAttackAnimSelect(Bat* b) {
    b->m68 = -1;
    b->m69 = -1;
    b->m84 = 0;
    if (battleEventListFirstSkill(b->m88)) {
        switch (b->m88->mB) {
        case 1: b->m68 = fxEntityKeyHasChildAnim(b->m70, STR(0x84)); break;
        case 2: b->m68 = fxEntityKeyHasChildAnim(b->m70, STR(0x8B)); break;
        case 3: b->m68 = fxEntityKeyHasChildAnim(b->m70, STR(0x92)); break;
        case 4: b->m68 = fxEntityKeyHasChildAnim(b->m70, STR(0x99)); break;
        case 5: b->m68 = fxEntityKeyHasChildAnim(b->m70, STR(0xA0)); break;
        }
    } else {
        b->m68 = fxEntityAttackAnimPick(b->m70, b->m88);
    }
    if ((lbl_803C8E80.flags & 0x200000) && b->m88->m8 != 0) {
        b->m68 = fxEntityKeyHasChildAnim(b->m70, STR(0));
    }
    switch (b->m88->m2) {
    case 0x6E: case 0x6F:
        if (battleEventHasCode6dWithoutExtra(b->m88)) {
            b->m69 = fxEntityKeyHasChildAnim(b->m74, STR(0xA7));
            b->m84 = 1;
        } else {
            b->m69 = fxEntityKeyHasChildAnim(b->m74, STR(0xAE));
        }
        break;
    case 0x70:
        if (randStir() & 1) b->m69 = fxEntityKeyHasChildAnim(b->m74, STR(0xB7));
        if (b->m69 < 0) b->m69 = fxEntityKeyHasChildAnim(b->m74, STR(0xBE));
        if (fxEntryHasNamedFlag(b->m74->data, STR(0xC5))) b->m84 = 1;
        break;
    }
    b->m80 = 0;
    b->m6b = 0;
    b->m6c = 0;
    b->m6a = 0;
    b->m6a += fxEntityAnimKeyEventCount(b->m70, b->m68, 0);
    if (b->m6a == 0) {
        b->m6a += fxEntityAnimKeyEventCount(b->m70, b->m68, 2);
        b->m6a += fxEntityAnimKeyEventCount(b->m70, b->m68, 0x12);
    }
    fxEntityMotionLoadForKey(b->m70, b->m68);
    fxEntityMotionLoadForKey(b->m74, b->m69);
}
void fxEntityEffectSpawnForEntry(Ch*, Sc*);
void fxEntityChildReset(Ch*);
void bcamHitShake(void*, int);
int fxEntityDeflectAnimKey(Ch*);
int fxEntityMotionStart(Ch*, int, int, u16, int);
void fxEntityFollowUpMotionSet(Ch*, const char*);
int battleEventCodeInSetB(Sc*, u16);
void battleSceneNameBannerStart(Bat*, u16);
#if TARGET_PC
Vec fxEntityHitPoint(Ch*, int);  /* by value on the host (tools/port/sretfix.py) */
#define fn_800B38F0(o, ...) ((void)(*(o) = fxEntityHitPoint(__VA_ARGS__)))
#else
void fxEntityHitPoint(Vec*, Ch*, int);
#endif
#if TARGET_PC
Vec fxEntityJointPosFromName(Ch*, int);  /* by value on the host (tools/port/sretfix.py) */
#define fn_800B377C(o, ...) ((void)(*(o) = fxEntityJointPosFromName(__VA_ARGS__)))
#else
void fxEntityJointPosFromName(Vec*, Ch*, int);
#endif
#if TARGET_PC   /* the definition takes the Vec by value (arm64: s0-s2) */
void missIconSpawn(fe10_vec3, Bat*);
#define fn_800EE1BC(v, p) missIconSpawn(*(const fe10_vec3*)(v), p)
#else
void missIconSpawn(Vec*, Bat*);
#endif
void noDamageIconSpawn(Vec*, Bat*);
void fxEntityHitFlashStart(Ch*);
void soundSfxStartAt(const char*, Vec*, f32);
extern const f32 lbl_804CD358;
struct W3 { u32 a, b, c; };
void battleSceneBlowFinish(Bat* b, Ch* a, Ch* d) {
    Vec v1; Vec t1; Vec v2; Vec t2; Vec v3; Vec t3;
    b->m6b++;
    fxEntityEffectSpawnForEntry(a, b->m88);
    fxEntityChildReset(a);
    bcamHitShake(b->m44, 0x6D);
    if (fxEntityMotionStart(a, fxEntityDeflectAnimKey(a), -1, 0xFFFF, -1)) {
        fxEntityFollowUpMotionSet(a, STR(0x49));
        b->m6b = b->m6a;
    }
    if (fxEntityMotionStart(d, b->m69, -1, 0xFFFF, -1)) fxEntityFollowUpMotionSet(d, STR(0x49));
    if (b->m6b == b->m6a) {
        int i; u16 k; int off;
        for (i = 0, off = 0; i < b->m88->mC; off += 2, i++) {
            k = *(u16*)((u8*)b->m88 + off + 0xE);
            if (battleEventCodeInSetB(b->m88, k)) battleSceneNameBannerStart(b, k);
        }
        if (b->m83 != 0) {
            if (b->m88->m2 == 0x70) {
                fxEntityHitPoint(&t1, d, -1);
                *(W3*)&v1 = *(W3*)&t1;
                missIconSpawn(&v1, b);
            } else {
                fxEntityHitPoint(&t2, d, -1);
                *(W3*)&v2 = *(W3*)&t2;
                noDamageIconSpawn(&v2, b);
            }
        }
    }
    fxEntityHitFlashStart(d);
    fxEntityJointPosFromName(&t3, d, -1);
    v3 = t3;
    soundSfxStartAt(STR(0x21A), &v3, lbl_804CD358);
}
}
