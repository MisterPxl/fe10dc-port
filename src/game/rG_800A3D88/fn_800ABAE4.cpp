#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
struct Sc { u8 m0; u8 m1; s16 m2; u8 p4[4]; u8 m8, m9; };
#if TARGET_PC
struct Ch { u8 pad[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x50-0x34]; u32 m50; u8 p54; s8 m55; u8 m56; };
#else
struct Ch { u8 pad[0x30]; Mdl* mdl; u8 p34[0x50-0x34]; u32 m50; u8 p54; s8 m55; u8 m56; };
#endif
#if TARGET_PC
struct Bat {
    u8 p[0x34];
    FE10_P32(void) m34;
    u8 p38[4];
    FE10_P32(Ch) e[2];
    FE10_P32(void) m44;
    u8 p48[0x70 - 0x48];
    FE10_P32(Ch) m70;
    FE10_P32(Ch) m74;
    u8 p78[4];
    u16 m7c;
    s16 m7e;
    u8 m80; u8 m81; u8 p82[3]; u8 m85;
    FE10_P32(Sc) m88;
};
#else
struct Bat {
    u8 p[0x34];
    void* m34;
    u8 p38[4];
    Ch* e[2];
    void* m44;
    u8 p48[0x70 - 0x48];
    Ch* m70;
    Ch* m74;
    u8 p78[4];
    u16 m7c;
    s16 m7e;
    u8 m80; u8 m81; u8 p82[3]; u8 m85;
    Sc* m88;
};
#endif
#define SceneGlobal SceneGlobalX
struct SceneGlobal { u8 p[0x15EC]; u32 flags; };
extern SceneGlobal lbl_803C8E80;
extern char lbl_80365488[];
#define STR(n) (lbl_80365488 + (n))
int fxEntityHasModel(Ch*);
void* battleFighterSlotAddress(Sc*, int);
int fighterHpBelowTwentyPercentOrStatus(void*);
int fxEntityMotionStartByKey(Ch*, const char*, int, u16);
void fxEntityFollowUpMotionSet(Ch*, const char*);
#if TARGET_PC
FE10_PROTO void * fxEntityHasVariantKey(Ch*, const char*);
#else
int fxEntityHasVariantKey(Ch*, const char*);
#endif
void* bcamFocusMoveEntry(void*);
int bcamSetMove(void*, void*, int);
f32 battleSetupValue(const char*);
static inline Ch* At(Bat* b, int i) { if (i < 0) return NULL; return b->e[i]; }
#pragma use_lmw_stmw on
void battleSceneFightersIdlePoseStart(Bat* b) {
    for (int i = 0; i < 2; i++) {
        Ch* c = At(b, i);
        if (fxEntityHasModel(c)) {
            if (fighterHpBelowTwentyPercentOrStatus(battleFighterSlotAddress(b->m88, c->m55))) {
                if (fxEntityHasVariantKey(c, STR(0x40))) fxEntityMotionStartByKey(c, STR(0x40), -1, 0xFFFF);
                else fxEntityMotionStartByKey(c, STR(0x49), -1, 0xFFFF);
            } else {
                if (fxEntityMotionStartByKey(c, STR(0x4E), 0, 0xFFFF)) fxEntityFollowUpMotionSet(c, STR(0x49));
                else fxEntityMotionStartByKey(c, STR(0x49), -1, 0xFFFF);
            }
        }
    }
    bcamSetMove(b->m44, bcamFocusMoveEntry(b->m44), -1);
    b->m7e = battleSetupValue(STR(0x57));
}
int battleEventSeqScanA(Sc*);
int battleEventSeqScanB(Sc*);
int battleSideIndexOrNone(Sc*);
int battleOtherSideIndex(Sc*);
void battleEventCursorReset(Sc*);
int battleEventNextSection(Sc*);
Ch* battleSceneCombatantById(Bat*, int);
void procScriptGotoState(void*, int);
void* fxEntityWeaponSkyKey(Ch*);
void battleSkyPreloadByKey(void*, void*);
void battleSceneCombatantsApply(Bat*, Ch*);
void battleSceneSequenceBegin(Bat* b) {
    battleEventCursorReset(b->m88);
    if (battleEventNextSection(b->m88)) {
        b->m70 = battleSceneCombatantById(b, battleSideIndexOrNone(b->m88));
        b->m74 = battleSceneCombatantById(b, battleOtherSideIndex(b->m88));
        switch (b->m88->m1) {
        case 2: case 3:
            { void* a = b->m34; battleSkyPreloadByKey(a, fxEntityWeaponSkyKey(b->m70)); }
            break;
        }
        battleSceneCombatantsApply(b, b->m70);
    } else {
        b->m70 = battleSceneCombatantById(b, battleEventSeqScanA(b->m88));
        b->m74 = battleSceneCombatantById(b, battleEventSeqScanB(b->m88));
        procScriptGotoState(b, 7);
    }
    for (int i = 0; i < 2; i++) {
        Ch* c = At(b, i);
        if (fxEntityHasModel(c)) c->m50 &= ~0x800;
    }
}
void battleSceneLightFogChange(Bat*, int, int);
void battleSceneBgmVolumeSet(Bat*, int, int);
void battleScenePostEffectStart(Bat*, int);
int fxEntityHasFlag40AndNamedFlag(Ch*);
void battleSceneStateAdvance(Bat* b) {
    Sc* s = b->m88;
    if (s->m9 != 0) {
        battleEventNextSection(s);
        procScriptGotoState(b, 5);
        return;
    }
    if (s->m2 == 0x70) b->m7e = battleSetupValue(STR(0x66));
    else b->m7e = battleSetupValue(STR(0x75));
    battleSceneLightFogChange(b, 100, -1);
    battleSceneBgmVolumeSet(b, 100, -1);
    battleScenePostEffectStart(b, 0);
    if (b->m88->m8 != 0) {
        if (lbl_803C8E80.flags & 0x200000) {
            b->m7c = 3000;
            procScriptGotoState(b, 0xC);
            return;
        }
        if (fxEntityHasFlag40AndNamedFlag(b->m70)) goto L;
    }
    fxEntityMotionStartByKey(b->m70, STR(0x49), -1, 0xFFFF);
    b->m70->m56 = 0;
L:
    procScriptGotoState(b, 4);
}
int battleMotionIndexByName(const char*);
int fxEntityMotionStart(Ch*, int, int, u16, int);
Vec fxEntityBackOffset(Ch*);
void fxEntitySetOffset(Ch*, f32, f32, f32);
void fxSeqSetOwner(void*, Ch*);
void fxSeqReplaceEntry(void*, Ch*, int);
static inline void SetPos(Ch* c, Vec v) { fxEntitySetOffset(c, v.x, v.y, v.z); }
void battleSceneOpeningMotionStart(Bat* b) {
    for (int i = 0; i < 2; i++) {
        Ch* c = At(b, i);
        if (fxEntityHasModel(c)) {
            if (fighterHpBelowTwentyPercentOrStatus(battleFighterSlotAddress(b->m88, c->m55)) != 0 && fxEntityHasVariantKey(c, STR(0x40)) != 0) fxEntityMotionStartByKey(c, STR(0x40), -1, 0xFFFF);
            else fxEntityMotionStartByKey(c, STR(0x49), -1, 0xFFFF);
        }
    }
    int k = battleMotionIndexByName(STR(0x3B));
    if (fxEntityMotionStart(b->m70, k, 0, 0xFFFF, -1)) {
        Vec p = fxEntityBackOffset(b->m70);
        SetPos(b->m70, p);
        b->m70->m50 |= 0x80000;
        fxSeqSetOwner(b->m44, b->m70);
        fxSeqReplaceEntry(b->m44, b->m70, k);
        battleSceneCombatantsApply(b, b->m70);
    }
}
}
