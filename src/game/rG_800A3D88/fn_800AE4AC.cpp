#include "game/names.h"
#include "game/rG_800A3D88/battle.h"

#pragma auto_inline off

extern "C" {

extern const f32 lbl_804CD380;
extern const f32 lbl_804CD384;
extern const f32 lbl_804CD3AC;
extern const f32 lbl_804CD3B0;
extern const f32 lbl_804CD3B8;
extern char lbl_80365488[];
extern char lbl_803656F8[];
extern u8 lbl_8038224C[];
extern u8 lbl_80382440[];
extern u8 lbl_803824E0[];
extern u8 lbl_803CAB38[];

#if TARGET_PC
struct UnitH { u8 pad[0x3F0]; FE10_P32(struct UnitD) m3f0; };
#else
struct UnitH { u8 pad[0x3F0]; struct UnitD* m3f0; };
#endif
struct UnitD { u16 flags; };

UnitH* battleUnitForFlaggedSide(SceneGlobal*);
void classChangeFinishEffectStart(UnitD*, void*);
BOOL battleSceneAnyCombatantBusy(void*);
int fxEntityHasModel(Chan*);
u8 soundBgmFindByName(const char*);
void soundBgmSlotUnmute(int, f32);
int soundBgmStartInSlot(int, const char*, f32);
void soundBgmSlotMute(int, f32);
void fadeOverlayStartMapped(int, u16);
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void* procFindByScript(void*);
void mapViewSettingsSaveToBuffer();
void sceneryRootReleaseOrSpawn(void*, void*);
void unitsStopModelsAllArmies();
void mapLoadChapterData(void*, void*);
void mapViewSettingsLoadFromBuffer();
void hudPresetPlain(void*);
void eventCameraSeekToEnd();
void unitsStartModelsActiveArmies();
void unitsRefreshMapPositionsActiveArmies();
void scenerySoundsStopAllIfLoaded(int);
void bgmSlot0MuteFrames(int);
void bgmSlot0UnmuteFrames(int);
void battleResultsWriteBack(SceneGlobal*);
UnitH* battleDownedCombatant(SceneGlobal*);
int unitCanJoinParty(UnitD*);
#if TARGET_PC
FE10_PROTO void unitTurnTowardUnit(void*, void*, int, int, p32arg);
#else
void unitTurnTowardUnit(void*, void*, int, int, int);
#endif
void procCcActorSpawn(UnitD*, void*);
void nodeDestroy(void*);
void eventStartFromResident(const char*, void*);
int battleSkyIndexByName(const char*);
int battleSkyLoadByIndex(void*, int);
void gActorDestroy(void*);
void fileTableReleaseByHandle(void*);
void gSceneDeferredCallAdd(void (*)(void*), void*);

BOOL battleSeqBusyCheckThunk(void* p) {
    return battleSceneAnyCombatantBusy(p);
}

void battleSeqClassChangeFinishEffectStart(void* p) {
    UnitH* u = battleUnitForFlaggedSide(&lbl_803C8E80);
    if (u != NULL) {
        UnitD* d = u->m3f0;
        if (d != NULL) {
            classChangeFinishEffectStart(d, p);
        }
    }
}

static inline Chan* ChGet(Battle* p, int i) {
    if (i < 0) {
        return NULL;
    }
    return p->ch[i];
}


void battleSeqBgmStart(Battle* p) {
    const char* s = lbl_803C8E80.m1600;
    if (s != NULL && *s != 0) {
        p->m7a = soundBgmFindByName(s);
        if ((s8)p->m7a == 3) {
            soundBgmSlotUnmute(3, lbl_804CD380);
        } else {
            p->m7a = soundBgmStartInSlot(3, s, lbl_804CD380);
        }
    }
}

void battleSeqBgmMute(Battle* p) {
    int v = (s8)p->m7a;
    if (v >= 0) {
        soundBgmSlotMute(v, lbl_804CD384);
    }
}

void battleSeqFadeOverlayStart(Battle* p) {
    fadeOverlayStartMapped(3, p->m7c);
}

void* procBMainSeq2Spawn(void* parent) {
    return spriteCreateActive(lbl_8038224C, parent);
}

BOOL battleSeqProcExists() {
    return procFindByScript(lbl_8038224C) != NULL;
}

void mapBattleExitStep(void* p) {
    mapViewSettingsSaveToBuffer();
    sceneryRootReleaseOrSpawn(lbl_803CAB38, p);
    unitsStopModelsAllArmies();
}

void mapBattleExitRestore() {
    mapLoadChapterData(lbl_803CAB38, lbl_803CAB38 + 0x914);
    mapViewSettingsLoadFromBuffer();
    hudPresetPlain(lbl_803CAB38);
    eventCameraSeekToEnd();
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
}

void mapBattleScenerySoundsStopBgmMute() {
    scenerySoundsStopAllIfLoaded(1000);
    if (lbl_803C8E80.m1600 != NULL) {
        bgmSlot0MuteFrames(1000);
    }
}

void mapBattleExitBgmVolumeFade() {
    if (lbl_803C8E80.m1600 != NULL) {
        bgmSlot0UnmuteFrames(1000);
    }
}


void battleLastBattlePreMovieEventRun(void* p) {
    if (lbl_803C8E80.flags & 0x00200000) {
        eventStartFromResident(lbl_80365488 + 0x236, p);
    }
}

void battleLastBattlePostMovieEventRun(void* p) {
    if (lbl_803C8E80.flags & 0x00200000) {
        eventStartFromResident(lbl_80365488 + 0x249, p);
    }
}

void* procBMapBattleSpawn(void* parent) {
    return spriteCreateActive(lbl_80382440, parent);
}

int battleSkyLoadByKey(void* p, const char* name) {
    if (name == NULL) {
        return 0;
    }
    return battleSkyLoadByIndex(p, battleSkyIndexByName(name));
}

struct Vec {
    f32 x, y, z;
};

struct Sub40 {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    Vec m34;
};

#if TARGET_PC
struct PicP {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    f32 m34;
    FE10_P32(void) m38;
    FE10_P32(void) m3c;
    FE10_P32(Sub40) m40;
    FE10_P32(void) m44;
};
#else
struct PicP {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    f32 m34;
    void* m38;
    void* m3c;
    Sub40* m40;
    void* m44;
};
#endif

void battleSkyRelease(PicP* p) {
    if (p->m3c != NULL) {
        gSceneDeferredCallAdd(gActorDestroy, p->m3c);
        if (p->m38 != NULL) {
            gSceneDeferredCallAdd(fileTableReleaseByHandle, p->m38);
        }
        p->m3c = NULL;
        p->m38 = NULL;
        if (p->m40 != NULL) {
            nodeDestroy(p->m40);
            p->m40 = NULL;
        }
    }
}

void battleSkyShow(PicP* p) {
    Sub40* s = p->m40;
    p->m30 = 1;
    if (s != NULL) {
        s->m30 = 1;
    }
}

void battleSkyHide(PicP* p) {
    Sub40* s = p->m40;
    p->m30 = 0;
    if (s != NULL) {
        s->m30 = 0;
    }
}

void procBSkyActorInit(PicP* p) {
    p->m30 = 1;
    p->m38 = NULL;
    p->m3c = NULL;
    p->m40 = NULL;
    p->m34 = lbl_804CD3AC;
}

void battleSkyUpdate(PicP* p);

void procBSkyActorUpdate(PicP* p) {
    battleSkyUpdate(p);
}

void procBSkyActorEnd(PicP* p) {
    p->m30 = 0;
    if (p->m3c != NULL) {
        gSceneDeferredCallAdd(gActorDestroy, p->m3c);
        if (p->m38 != NULL) {
            gSceneDeferredCallAdd(fileTableReleaseByHandle, p->m38);
        }
        p->m3c = NULL;
        p->m38 = NULL;
        if (p->m40 != NULL) {
            nodeDestroy(p->m40);
            p->m40 = NULL;
        }
    }
}

void* procBSkyActorSpawn(void* parent) {
    return procCreate(lbl_803824E0, parent);
}

void* procBSkyActorFind() {
    return procFindByScript(lbl_803824E0);
}

void procBFadeActorInit(PicP* p) {
    p->m44 = NULL;
}

} // extern "C"
