#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
#if TARGET_PC
struct Ch { u8 pad[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x78-0x34]; FE10_P32(void) data; };
#else
struct Ch { u8 pad[0x30]; Mdl* mdl; u8 p34[0x78-0x34]; void* data; };
#endif
struct Sc { u8 p[0xB]; s8 mB; };
#if TARGET_PC
struct Bat {
    u8 p[0x3C];
    FE10_P32(Ch) e[2];
    FE10_P32(void) m44;
    u8 p48[7];
    u8 m4f;
    u8 p50[0x68-0x50];
    s8 m68, m69; u8 m6a, m6b;
    u8 p6c[4];
    FE10_P32(Ch) m70;
    FE10_P32(Ch) m74;
    s8 m78;
    u8 m79;
    s8 m7a;
    u8 p7b;
    u16 m7c;
    s16 m7e;
    u8 m80, m81, m82, m83, m84, m85;
    FE10_P32(Sc) m88;
    u8 p8c[8];
    int m94;
};
#else
struct Bat {
    u8 p[0x3C];
    Ch* e[2];
    void* m44;
    u8 p48[7];
    u8 m4f;
    u8 p50[0x68-0x50];
    s8 m68, m69; u8 m6a, m6b;
    u8 p6c[4];
    Ch* m70;
    Ch* m74;
    s8 m78;
    u8 m79;
    s8 m7a;
    u8 p7b;
    u16 m7c;
    s16 m7e;
    u8 m80, m81, m82, m83, m84, m85;
    Sc* m88;
    u8 p8c[8];
    int m94;
};
#endif
extern char lbl_80365488[];
extern char lbl_803653B8[];
#define STR(n) (lbl_80365488 + (n))
long long OSGetTime();
void battleSceneSpawnActors(Bat*);
Sc* battleEventRecordTableGet();
void battleEventSequenceBuild(Sc*);
void battleSceneMapModeChoose(Bat*);
void battleSceneMapLoad(Bat*);
int battleSceneCombatantsInit(Bat*);
void procScriptGotoState(void*, int);
void battleSceneSceneryReset(Bat*);
void battleSceneStageSetup(Bat*);
f32 battleParamValue(void*, const char*);
void fxEntityStartPositionSet(Ch*, int, f32);
void battleSceneNameWindowsStart(Bat*);
void battleSceneCameraSetup(Bat*);
int fxEntityHasModel(Ch*);
void* fxEntitySlotEntry(Ch*);
int fxEntityChildKind(Ch*);
void fxResourcePreloadForEntry(void*, int);
void effectIconFilesPreload();
static inline int IsR(Bat* b) {
    switch (b->m78) {
    case 0: case 2: return 1;
    case 1: default: return 0;
    }
}
static inline Ch* At(Bat* b, int i) { if (i < 0) return NULL; return b->e[i]; }
static inline void Upd(Ch* c) {
    if (fxEntityHasModel(c)) {
        void* s = fxEntitySlotEntry(c);
        if (s != NULL) fxResourcePreloadForEntry(s, fxEntityChildKind(c));
    }
}
static inline void Loop(Bat* b) { for (int i = 0; i < 2; i++) { Ch* c = At(b, i); if (fxEntityHasModel(c)) { void* s = fxEntitySlotEntry(c); if (s != NULL) fxResourcePreloadForEntry(s, fxEntityChildKind(c)); } } }
void battleSeqInit(Bat* b) {
    OSGetTime();
    battleSceneSpawnActors(b);
    b->m81 = 0;
    b->m82 = 0;
    b->m80 = 0;
    b->m83 = 1;
    b->m84 = 0;
    b->m7e = 0;
    b->m6b = 0;
    b->m6a = 0;
    b->m68 = -1;
    b->m69 = -1;
    b->m7a = -1;
    b->m7c = 400;
    b->m79 = 0;
    b->m94 = 0;
    b->m88 = battleEventRecordTableGet();
    battleEventSequenceBuild(b->m88);
    battleSceneMapModeChoose(b);
    battleSceneMapLoad(b);
    if (battleSceneCombatantsInit(b) == 0) {
        procScriptGotoState(b, 0xC);
        return;
    }
    battleSceneSceneryReset(b);
    battleSceneStageSetup(b);
    if (0.0f != battleParamValue(b->m70->data, STR(0x22D)) && IsR(b)) {
        f32 v = battleParamValue(b->m70->data, STR(0x22D));
        fxEntityStartPositionSet(b->m70, b->m78, v);
        fxEntityStartPositionSet(b->m74, b->m78, v);
    }
    battleSceneNameWindowsStart(b);
    battleSceneCameraSetup(b);
    Loop(b);
    effectIconFilesPreload();
    OSGetTime();
}
int battleEventCodeFighterSide(Sc*, int);
Ch* battleSceneCombatantById(Bat*, int);
int battleEventCodeIsSkill(Sc*, int);
int battleEventListFirstSkill(Sc*);
void battleSceneLightFogChange(Bat*, int, int);
void battleSceneBgmVolumeSet(Bat*, int, int);
void* battleSkillByName(const char*);
void* battleSkillBySecondName(const char*);
const char* battleEventSkillRecordForCode(Sc*, int);
#if TARGET_PC
struct Fx { u8 p[8]; FE10_P32(void) m8; };
#else
struct Fx { u8 p[8]; void* m8; };
#endif
void fxActionPreloadEffects(Fx*);
#if TARGET_PC
struct ExI { u8 p[0xC]; u8 mC; u8 p0d[0x98-0xD]; FE10_P32(void) m98; FE10_P32(void) m9c; };
#else
struct ExI { u8 p[0xC]; u8 mC; u8 p0d[0x98-0xD]; void* m98; void* m9c; };
#endif
#if TARGET_PC
struct Ex { u8 p[0x30]; FE10_P32(ExI) m30; };
#else
struct Ex { u8 p[0x30]; ExI* m30; };
#endif
Ex* effectSpawnByName(void*, Bat*);
Ex* effectNodeCreateByName(void*, Bat*);
f32 battleSetupValue(const char*);
void battleEffectOffsetWhenFlag80(Ex*);
void battleEffectOffsetWhenNoFlag80(Ex*);
void effectSetSlotAlt(Ex*, int, Ch*);
int battleMotionIndexByName(const char*);
int battleEventCodeInSetA(Sc*, int);
int fxEntityMotionStart(Ch*, int, int, u16, int);
void fxSeqSetOwner(void*, Ch*);
void fxSeqReplaceEntry(void*, Ch*, int);
#pragma use_lmw_stmw on
static inline Fx* FindFx(Bat* b, int k) {
    if (k == 0x6F) {
        if (battleEventListFirstSkill(b->m88) == 0) return (Fx*)battleSkillByName(STR(0));
    } else {
        return (Fx*)battleSkillBySecondName(battleEventSkillRecordForCode(b->m88, k));
    }
    return NULL;
}
void battleSceneSkillEffectStart(Bat* b, int k) {
    Ch* c = battleSceneCombatantById(b, battleEventCodeFighterSide(b->m88, k));
    if (battleEventCodeIsSkill(b->m88, k) != 0) {
        if (b->m88->mB != 1) return;
    } else if (battleEventListFirstSkill(b->m88) != 0) {
        if (b->m88->mB != 1) return;
    }
    battleSceneLightFogChange(b, -1, -1);
    battleSceneBgmVolumeSet(b, -1, -1);
    Fx* f = FindFx(b, k);
    if (f != NULL) {
        u8 t = 0;
        fxActionPreloadEffects(f);
        void* r = f->m8;
        Ex* e = NULL;
        if (battleEventCodeIsSkill(b->m88, k) != 0) {
            if (r != NULL) e = effectNodeCreateByName(r, b);
            t = battleSetupValue(STR(5));
        } else if (r != NULL) {
            e = effectSpawnByName(r, b);
        }
        if (e != NULL) {
            e->m30->m98 = (void*)battleEffectOffsetWhenFlag80;
            e->m30->m9c = (void*)battleEffectOffsetWhenNoFlag80;
            effectSetSlotAlt(e, 0, c);
            e->m30->mC = t;
        }
        int a = battleMotionIndexByName(STR(0x14));
        if (battleEventCodeInSetA(b->m88, k) != 0) {
            if (c == b->m70) fxEntityMotionStart(c, a, -1, 0xFFFF, -1);
            fxSeqSetOwner(b->m44, c);
            fxSeqReplaceEntry(b->m44, c, a);
        }
    }
}
void lightChangeStart(int, int, int, int, int, Bat*);
void fogChangeStart(int, int, int, Bat*);
void battleSceneLightFogChange(Bat* b, int v, int t) {
    int a = v, c = v, e = v, d = v;
    if (v < 0) {
        a = battleSetupValue(lbl_803653B8 + 0x2C);
        c = battleSetupValue(lbl_803653B8 + 0x39);
        e = battleSetupValue(lbl_803653B8 + 0x44);
        d = battleSetupValue(lbl_803653B8 + 0x53);
    }
    if (t < 0) {
        t = battleSetupValue(lbl_803653B8 + 0x64);
        if (v == 100) t *= 2;
    }
    if (v != b->m4f) {
        lightChangeStart(0, a, a, t, 0, b);
        lightChangeStart(1, a, a, t, 0, b);
        lightChangeStart(3, c, c, t, 0, b);
        lightChangeStart(2, d, 100, t, 0, b);
        fogChangeStart(e, t, 0, b);
        b->m4f = v;
    }
}

#define SG SceneGlobalY
#if TARGET_PC
struct SG { u8 p[0x3F0]; FE10_P32(void) m3f0; u8 p3f4[0x890-0x3F4]; FE10_P32(void) m890; u8 p894[0x15EC-0x894]; u32 flags; };
#else
struct SG { u8 p[0x3F0]; void* m3f0; u8 p3f4[0x890-0x3F4]; void* m890; u8 p894[0x15EC-0x894]; u32 flags; };
#endif
extern SG lbl_803C8E80;
void battleResultsWriteBack(SG*);
u8* battleDownedCombatant(SG*);
int unitCanJoinParty(u16*);
#if TARGET_PC
FE10_PROTO void unitTurnTowardUnit(void*, void*, int, int, p32arg);
#else
void unitTurnTowardUnit(void*, void*, int, int, int);
#endif
u8* battleUnitForFlaggedSide(SG*);
void* mapViewSettingsLoadFromBuffer();
void procCcActorSpawn(void*, void*);
void nodeDestroy(void*);
#pragma use_lmw_stmw off
void mapBattleExitApplyResult(void* p) {
    battleResultsWriteBack(&lbl_803C8E80);
    void* x; void* y; u16* q;
    u8* a = battleDownedCombatant(&lbl_803C8E80);
    if (a != NULL) {
#if TARGET_PC
        q = ((u16*)fe10_p32(*(u32*)(a + 0x3F0)));
#else
        q = *(u16**)(a + 0x3F0);
#endif
        if (q != NULL && unitCanJoinParty(q) == 0) *q |= 0x10;
    }
    x = lbl_803C8E80.m3f0;
    y = lbl_803C8E80.m890;
    if (x != NULL && y != NULL) {
        unitTurnTowardUnit(x, y, 0, 0, 0);
        unitTurnTowardUnit(y, x, 0, 0, 0);
    }
    u8* c = battleUnitForFlaggedSide(&lbl_803C8E80);
    if (c != NULL) {
#if TARGET_PC
        void* z = ((void*)fe10_p32(*(u32*)(c + 0x3F0)));
#else
        void* z = *(void**)(c + 0x3F0);
#endif
        if (z != NULL) {
            mapViewSettingsLoadFromBuffer();
            procCcActorSpawn(z, p);
        }
    }
    if (lbl_803C8E80.flags & 0x200000) nodeDestroy(p);
}
#if TARGET_PC
struct Pc { u8 p[0x3C]; FE10_P32(u8) m3c; };
#else
struct Pc { u8 p[0x3C]; u8* m3c; };
#endif
extern char lbl_803656F8[];
extern const f32 lbl_804CD3A0, lbl_804CD3A4, lbl_804CD3A8;
int gActorFindBoneByName(u8*, const char*);
void* gLightGetArray();
f32* gLightFindByKind(void*, int);
void fn_80312344(void*, void*);
void fn_80312318(void*);
Vec gActorBoneWorldPosition(u8*, int);
void fn_803134C4(Vec*, Vec*);
void fn_8031356C(Vec*, Vec*, Vec*);
f32 fn_8031354C(Vec*, Vec*);
f64 fn_80295A90(f64);
void fn_80312830(void*, Vec*, f32);
u8* gActorInheritedPoseMatrices(u8*);
void gActorOwnerSkeleton(u8*);
void matrixTranslationOnly(void*, void*);
void matrixCopyWithoutTranslation(void*, void*);
void fn_80312378(void*, void*, void*);
void battleSkySunFaceLight(Pc* p) {
    u8* t; int n = gActorFindBoneByName(p->m3c, lbl_803656F8 + 0x31);
    if (n < 0) return;
    f32* cam = gLightFindByKind(gLightGetArray(), 1);
    if (cam == NULL) return;
    u8 m0[0x30]; u8 m1[0x30]; u8 m2[0x30]; u8 m3[0x30];
    fn_80312344(p->m3c + 0x10, m0);
    fn_80312318(p->m3c + 0x10);
    Vec e;
    e = gActorBoneWorldPosition(p->m3c, n);
    fn_803134C4(&e, &e);
    Vec f;
    f.x = -cam[2];
    f.y = -cam[3];
    f.z = -cam[4];
    fn_803134C4(&f, &f);
    Vec ax;
    fn_8031356C(&e, &f, &ax);
    f32 d = fn_8031354C(&e, &f);
    if (d >= lbl_804CD3A0) {
        fn_80312318(m1);
    } else if (d <= lbl_804CD3A4) {
        fn_80312830(m1, &ax, lbl_804CD3A8);
    } else {
        fn_80312830(m1, &ax, fn_80295A90(d));
    }
    t = gActorInheritedPoseMatrices(p->m3c);
    gActorOwnerSkeleton(p->m3c);
    t = t + n * 0x30;
    fn_80312344(t, m3);
    matrixTranslationOnly(m3, m2);
    matrixCopyWithoutTranslation(m3, m3);
    fn_80312378(m1, m2, m2);
    matrixTranslationOnly(m2, m2);
    fn_80312378(m2, m3, t);
    fn_80312344(m0, p->m3c + 0x10);
}
}
