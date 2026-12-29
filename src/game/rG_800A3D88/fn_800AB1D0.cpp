#include "game/names.h"
#include "game/rG_800A3D88/battle.h"

#pragma auto_inline off

extern "C" {

extern const f32 lbl_804CD354;
extern char lbl_80365488[];
extern u8 lbl_80382220[];

int battleRoundCountAtMostOne(Scr*);
#if TARGET_PC
FE10_PROTO struct Entry18 * battleMapModelForKind(const char*, int);
#else
int battleMapModelForKind(const char*, int);
#endif
#if TARGET_PC
struct UnitH { u8 pad[0x3F0]; FE10_P32(void) m3f0; };
#else
struct UnitH { u8 pad[0x3F0]; void* m3f0; };
#endif
#if TARGET_PC   /* returns the entry: its first word is a 32-bit unit slot */
ptr32<UnitH>* battleFighterSlotAddress(Scr*, int);
#else
UnitH** battleFighterSlotAddress(Scr*, int);
#endif
void* battleUnitRecordForUnit(void*, int);
int battleMapActorLoadModel(Ev*, const char*, int);
void battleMapActorSetWeather(Ev*, int);
void battleSkyLoadByIndex(void*, int);
void battleMapActorActivateByPercent(Ev*, int);
void fxSeqRetargetCamera(Body*, int, int);
void battleMapActorToggleFlip(Ev*);
void battleMapActorSpinStep(Ev*);
void fxSeqSetOwner(Body*, void*);
void scriptSeqReplay(Scr*);
void battleSceneLightFogChange(Battle*, int, int);
void* fxEntityWeaponSkyKey(Chan*);
#if TARGET_PC
FE10_PROTO void battleScenePostEffectStart(Battle*, ptr32<const void>);
#else
void battleScenePostEffectStart(Battle*, void*);
#endif
void battleSceneBgmVolumeSet(Battle*, int, int);
#if TARGET_PC
struct Chr38 { u8 pad[0x38]; FE10_P32(void) m38; };
#else
struct Chr38 { u8 pad[0x38]; void* m38; };
#endif
Chr38* modelChildSlotGet(Chan*, int);
void fxActionPreloadForMode(void*, int);
void* effectNamePick(Chan*, Scr*);
void effectRecordPreload(void*);
int fxEntityHasModel(Chan*);
int fxEntityIsSlotValid(Chan*);
int fxEntityAnimDone(Chan*);
int fxActorAnimNearEnd(Chan*);
int battleEventSeqPeekKind(Scr*);
#if TARGET_PC
int fighterHpEqualsField0A(ptr32<UnitH>*);
#else
int fighterHpEqualsField0A(UnitH**);
#endif
int fxEffectTaskFindFirst(Chan*);
int fxEntityNodeMatchesId(Chan*, int);
void battleSeqInit(void*);
void procScriptGotoState(void*, int);
void battleSceneCleanup(void*);
int fxEntityHasActiveFlag(Chan*);
int fxEntityIsInRange(Chan*);
int fxEntityMotionStart(Chan*, int, int, u16, int);
void fxSeqReplaceEntry(Body*, Chan*, int);
void battleEventNextSection(Scr*);
void effectStartForEntry(void*, Scr*);
f32 battleSetupValue(const char*);
int battleEventHasCode6dWithoutExtra(Scr*);
void battleSceneBlowFinish(Battle*, Chan*, Chan*);
void battleSceneApplyBlowDamage(Battle*, Chan*, Chan*, int);
void fxSeqUpdateMotion(Body*, int);
void fxEntityMotionStartByKey(Chan*, const char*, int, u16);
int battleEventCodeInSetB(Scr*, int);
void battleSceneSkillEffectStart(Battle*, int);
void battleSceneNameBannerStart(Battle*, int);
void* procPostEffectFindByOwner(void*);
void postEffectFadeToOff(void*, int);
void nodeTableDestroyByScript(void*);
int battleEventSeqScanA(Scr*);
int battleMotionIndexByName(const char*);
void postEffectCreate(int, void*);
void procFrameTimerSpawn(int, void*);
void fxEntitySetFlag8(Chan*, int);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(void*, const char*);
#else
void* fxEntryHasNamedFlag(void*, const char*);
#endif
void fxEntityFollowUpMotionSet(Chan*, const char*);

static inline void* UnitRes(Scr* s, int i) {
    UnitH* u = *battleFighterSlotAddress(s, i);
    if (u != NULL) {
        return u->m3f0;
    }
    return NULL;
}

void battleSceneMapModeChoose(Battle* p) {
    const char* x = lbl_803C8E80.x1624;
    p->m78 = 0;
    if (battleRoundCountAtMostOne(p->m88) == 0) {
        p->m78 = 1;
    }
    if (lbl_803C8E80.flags & 0x04000000) {
        if (battleMapModelForKind(x, 4) != 0) {
            p->m78 = 4;
        }
    }
    if (lbl_803C8E80.flags & 0x02000000) {
        if (battleUnitRecordForUnit(UnitRes(p->m88, 0), 1) != NULL
            && battleUnitRecordForUnit(UnitRes(p->m88, 1), 1) != NULL
            && battleMapModelForKind(x, 2) != 0) {
            if (battleRoundCountAtMostOne(p->m88) != 0) {
                p->m78 = 2;
            } else {
                p->m78 = 3;
            }
        }
    }
}

static inline BOOL CanShow(Battle* p) {
    switch (p->m78) {
    case 0:
    case 2:
        return 1;
    case 1:
    default:
        return 0;
    }
}

void battleSceneMapLoad(Battle* p) {
    int fc = lbl_803C8E80.fc;
    u8 fd = lbl_803C8E80.fd;
    if (battleMapActorLoadModel(p->m30, lbl_803C8E80.x1624, p->m78) != 0) {
        if (!(p->m30->m54->m8 & 2)) {
            battleMapActorSetWeather(p->m30, fc);
            battleSkyLoadByIndex(p->m34, fc);
        }
        battleMapActorActivateByPercent(p->m30, fd);
    }
    p->m81 = 1;
    Res54* r = p->m30->m54;
    if (r != NULL && !(r->m8 & 0x10)) {
        p->m81 = 0;
    }
    if (!CanShow(p)) {
        p->m81 = 0;
    }
}

void battleSceneCameraSetup(Battle* p) {
    p->m44->m76 = p->m78;
    p->m44->m75 = 0;
    if (lbl_803C8E80.flags & 0x00C00000) {
        p->m44->m75 = 1;
    }
    if (lbl_803C8E80.flags & 0x10000000) {
        p->m44->m75 = 1;
    }
    if (lbl_803C8E80.flags & 0x08000000) {
        p->m44->m75 = 2;
        fxSeqRetargetCamera(p->m44, 1, 0);
    }
    if (p->m81 != 0 && p->m70->m54 == 0) {
        Res54* r = p->m30->m54;
        if (r != NULL) {
            if (r->m8 & 0x20) {
                battleMapActorToggleFlip(p->m30);
            }
            if (r->m8 & 0x40) {
                battleMapActorSpinStep(p->m30);
            }
        }
    }
    void* a = p->m70;
    if (lbl_803C8E80.flags & 0x00400000) {
        a = p->ch[1];
        p->m44->m6d = 1;
    }
    if (lbl_803C8E80.flags & 0x00800000) {
        a = p->ch[1];
        p->m44->m6e = 1;
    }
    fxSeqSetOwner(p->m44, a);
}

void battleSceneStateDispatch(Battle* p) {
    scriptSeqReplay(p->m88);
    switch (p->m88->m1) {
    case 2:
    case 3:
        battleSceneLightFogChange(p, -1, -1);
        if (fxEntityWeaponSkyKey(p->m70) != NULL) {
            battleScenePostEffectStart(p, fxEntityWeaponSkyKey(p->m70));
            battleSceneBgmVolumeSet(p, -1, -1);
        }
        break;
    }
    for (int i = 0; i < 2; i++) {
        Chr38* c = modelChildSlotGet(p->m70, i);
        if (c != NULL) {
            fxActionPreloadForMode(c->m38, p->m78);
        }
    }
    void* x = effectNamePick(p->m70, p->m88);
    if (x != NULL) {
        effectRecordPreload(x);
    }
}

static inline Chan* ChGet(Battle* p, int i) {
    if (i < 0) {
        return NULL;
    }
    return p->ch[i];
}

BOOL battleSceneAnyCombatantBusy(Battle* p) {
    for (int i = 0; i < 2; i++) {
        Chan* c = ChGet(p, i);
        if (fxEntityHasModel(c) != 0 && !(c->flags & 0x400000)) {
            if (c->flags & 0x100) {
                return 1;
            }
            if (fxEntityIsSlotValid(c) != 0) {
                return 1;
            }
            if (fxEntityAnimDone(c) == 0 && fxActorAnimNearEnd(c) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

BOOL battleSceneBlowsDone(Battle* p) {
    if (p->m6b < p->m6a) {
        return 0;
    }
    if (p->m88->m8 != 0 && (lbl_803C8E80.flags & 0x00200000)) {
        return 1;
    }
    if (battleEventSeqPeekKind(p->m88) == 0x28
        && fighterHpEqualsField0A(battleFighterSlotAddress(p->m88, p->m70->m55)) != 0
        && fighterHpEqualsField0A(battleFighterSlotAddress(p->m88, p->m74->m55)) != 0) {
        return 1;
    }
    if (fxEffectTaskFindFirst(p->m70) != 0) {
        return 0;
    }
    if (p->m88->m9 != 0 && fxEntityNodeMatchesId(p->m70, 5) != 0) {
        p->m80 = 1;
        return 1;
    }
    if (fxEntityAnimDone(p->m70) != 0) {
        return 1;
    }
    return 0;
}

void battleSeqInitThunk(void* p) {
    battleSeqInit(p);
}

void battleSeqSignalEndCodes(Battle* p) {
    procScriptGotoState(p, 1);
    if (p->m81 != 0) {
        procScriptGotoState(p, 0);
    }
    if (p->m82 != 0) {
        procScriptGotoState(p, 2);
    }
}

void battleSeqDrawTimeout(Battle* p) {
    if (++p->m94 > 0x2A30) {
        procScriptGotoState(p, 0xC);
    }
}

void battleSeqEndThunk(void* p) {
    battleSceneCleanup(p);
}

BOOL battleSeqWaitCounterTick(Battle* p) {
    BOOL r;
    if (p->m7e > 0) {
        p->m7e--;
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

BOOL battleSeqRunArrivedCheck(Battle* p) {
    if (fxEntityHasActiveFlag(p->m70) != 0 && fxEntityIsInRange(p->m70) == 0) {
        return 0;
    }
    p->m70->flags &= ~0x00080000;
    return 1;
}

void battleSeqMotionStartForSlot(Battle* p) {
    int v = 0xFFFF;
    int id = p->m68;
    if (p->m80) {
        v = 6;
    }
    if (fxEntityMotionStart(p->m70, id, -1, v, -1) != 0) {
        fxSeqSetOwner(p->m44, p->m70);
        fxSeqReplaceEntry(p->m44, p->m70, id);
    } else {
        procScriptGotoState(p, 4);
    }
}

void battleSeqEntryEffectStart(Battle* p) {
    battleEventNextSection(p->m88);
    scriptSeqReplay(p->m88);
    effectStartForEntry(p->m74, p->m88);
    p->m6b = 0;
    p->m6a = 1;
    p->m7e = battleSetupValue(lbl_80365488 + 0x10C);
}

BOOL battleSeqBlowUpdate(Battle* p) {
    if (p->m6b < p->m6a) {
        if (battleEventHasCode6dWithoutExtra(p->m88) != 0) {
            battleSceneBlowFinish(p, p->m74, p->m70);
        } else {
            battleSceneApplyBlowDamage(p, p->m74, p->m70, -1);
        }
        fxSeqSetOwner(p->m44, p->m74);
        fxSeqUpdateMotion(p->m44, 0);
    }
    return battleSceneBlowsDone(p) == 0;
}

void battleSeqEventListBegin(Battle* p) {
    p->m79 = 0;
    int n = p->m88->mC;
    if (n > 0) {
        int v = 0xFFFF;
        fxEntityMotionStartByKey(p->m70, lbl_80365488 + 0x49, -1, v);
    }
}

BOOL battleSeqEventListStep(Battle* p) {
    Scr* s = p->m88;
    int i = p->m79;
    if (i >= s->mC) {
        return 1;
    }
    p->m79 = i + 1;
    int id = s->mE[i];
    if (battleEventCodeInSetB(s, id) == 0) {
        battleSceneSkillEffectStart(p, id);
        battleSceneNameBannerStart(p, id);
    }
    p->m80 = 1;
    return 0;
}

void battleSeqPostEffectReset(Battle* p) {
    void* o = procPostEffectFindByOwner(p);
    if (o != NULL) {
        postEffectFadeToOff(o, -1);
    }
    nodeTableDestroyByScript(lbl_80382220);
    p->m94 = 0;
    if (battleEventSeqScanA(p->m88) >= 0) {
        procScriptGotoState(p, 8);
    }
}

void battleSeqDefeatMotionStart(Battle* p) {
    if (!(p->m74->flags & 0x400000)) {
        int id = battleMotionIndexByName(lbl_80365488 + 0x11B);
        int v = 0xFFFF;
        fxEntityMotionStart(p->m74, id, -1, v, -1);
        fxSeqSetOwner(p->m44, p->m70);
        fxSeqReplaceEntry(p->m44, p->m74, id);
    }
}

void battleSeqDeathFadeStart(Battle* p) {
#if TARGET_PC
    struct Sub { u8 pad[0xF4]; FE10_P32(Res54) f4; };
#else
    struct Sub { u8 pad[0xF4]; Res54* f4; };
#endif
    UnitH* u = *battleFighterSlotAddress(p->m88, battleEventSeqScanA(p->m88));
    Sub* r = (Sub*)(u != NULL ? u->m3f0 : NULL);
    int w = (int)battleSetupValue(lbl_80365488 + 0x120);
    int t = (int)((f32)w * lbl_804CD354);
    switch (r->f4->m8) {
    case 0:
        postEffectCreate(2, p);
        procFrameTimerSpawn(0, p);
        procScriptGotoState(p, 0xA);
        break;
    default:
        p->m7c = t;
        procScriptGotoState(p, 0xC);
        break;
    }
}

void battleSeqVictoryMotionStart(Battle* p) {
    int id = battleMotionIndexByName(lbl_80365488 + 0x131);
    int v = 0xFFFF;
    if (fxEntityMotionStart(p->m70, id, -1, v, -1) != 0) {
        p->m4c = 0;
        fxEntitySetFlag8(p->m70, 1);
        p->m70->flags |= 0x01000000;
        p->m70->flags |= 0x02000000;
        if (fxEntryHasNamedFlag(p->m70->m78, lbl_80365488 + 0x136) != NULL) {
            fxEntityFollowUpMotionSet(p->m70, lbl_80365488 + 0x49);
        }
        fxSeqSetOwner(p->m44, p->m70);
        fxSeqReplaceEntry(p->m44, p->m70, id);
        int w = (int)battleSetupValue(lbl_80365488 + 0x13F);
        p->m7c = (f32)w * lbl_804CD354;
    }
}

} // extern "C"
