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
extern char* lbl_804CA5A0;
extern char* lbl_804CA5AC;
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
FE10_PROTO p32ret battleWeaponByName(const char*);
#else
int battleWeaponByName(const char*);
#endif
#if TARGET_PC
FE10_PROTO int battleWeaponIndexOf(p32arg);
#else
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
static inline int IsR(Bat* b) { switch (b->m78) { case 2: case 3: return 1; default: return 0; } }
#pragma use_lmw_stmw on

static inline int MC(Sc* s) { return s->mC; }
struct UnX { u8 p[300]; u8 a[4]; };
int battleSceneCombatantsInit(Bat* b) {
Ch* c2;
UnX* u;
UP* p;
int i;
Ch* c;
Bat* qj;
int j;
Bat* q2;
Bat* q;
int i2;
    for (q = b, i = 0; i < 2; i++, q = (Bat*)((u8*)q + 4)) {
        if (i < 0) c = NULL; else c = q->e[0];
        int k = battleSlotIndexForSide(b->m88, i);
        c->m55 = k;
        p = battleFighterSlotAddress(b->m88, k);
        if (p != NULL && UnitOf(p) != NULL) {
            void* d;
            if (IsR(b)) d = battleUnitRecordForUnit(UnitOf(p), 1);
            else d = battleUnitRecordForUnit(UnitOf(p), 0);
            if (d == NULL) return 0;
            c->data = d;
            fxEntityLoad(c);
            fxEntityPaletteApplyForUnit(c, p->u);
            fxEntityHandEffectsSet(c, fighterWeaponSlot(p), 0);
            for (qj = b, j = 0; j < 2; j++, qj = (Bat*)((u8*)qj + 4)) {
                if (lbl_803C8E80.m15f0[j != 0] != NULL) {
                    qj->m8c[0] = battleUnitRecordForUnit((Un*)lbl_803C8E80.m15f0[j != 0], 0);
                }
            }
        }
    }
    for (q2 = b, i2 = 0; i2 < 2; i2++, q2 = (Bat*)((u8*)q2 + 4)) {
        if (i2 < 0) c2 = NULL; else c2 = q2->e[0];
        if (fxEntityHasModel(c2)) {
            u = (UnX*)battleFighterSlotAddress(b->m88, c2->m55)->u;
            fxEntityFlagsFromUnit(c2, (Un*)u);
            c2->m57 = b->m78;
            fxEntityChildModelLoad(c2, -1);
            if (fxEntryHasNamedFlag(c2->data, STR(0x1D)) != NULL) {
                b->m82 = 1;
                b->m85 = 0;
            }
            if (skillTableHasName(u->a, lbl_804CA5A0)) fxEntityEffectReplace(c2);
            if (skillTableHasName(u->a, lbl_804CA5AC)) {
                fxEntityEffectReplace(c2);
                int h = battleWeaponByName(STR(0x2A));
                if (h) handEffectsRebuild(c2, battleWeaponIndexOf(h), 0);
            }
        }
    }
    b->m70 = battleSceneCombatantById(b, battleSideIndexOrNone(b->m88));
    b->m74 = battleSceneCombatantById(b, battleOtherSideIndex(b->m88));
    if (b->m81 != 0) {
        if (fxEntityHasVariantKey(b->m70, STR(0x3B)) == 0) b->m81 = 0;
        if (b->m82 != 0) b->m81 = 0;
        if (MC(b->m88) > 0) b->m81 = 0;
    }
    return 1;
}
}
