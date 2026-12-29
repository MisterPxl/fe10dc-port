#include "game/names.h"
#include "game/rE_800E5DE4/evproc.h"

/* 0x6E: skill/weapon id looked up by name, or -1 in mode 2. */
static inline void EvProc_SetSkill(EvProc* p, char* name) {
    if (battleEffectAttackerSideSelect(lbl_803C8E80) == 2) {
        p->unk6E = -1;
    } else {
        p->unk6E = animModeIndexByName(name);
    }
}

void battleEffectTaskSetup(EvProc* p, void (*cb)(EvProc*), const char* name) {
    char* tbl;
    BOOL found;
    p->cb = cb;
    p->doneCb = 0;
    p->sub = NULL;
    p->unk30 = battleEventListGet();
    tbl = (char*)lbl_8036707C;
    p->unk70 = 0;
    p->unk6C = 0;
    p->unk6D = 0;
    if (battleEffectAttackerSideSelect(lbl_803C8E80) == 2) {
        p->unk6E = -1;
    } else {
        p->unk6E = animModeIndexByName(tbl);
    }
    battleEventSequenceBuild(p->unk30);
    battleEventNextSection(p->unk30);
    scriptSeqReplay(p->unk30);
    p->h1 = battleEventCurrentFighterThunk(p->unk30);
    p->h2 = battleTargetedFighter(p->unk30);
    p->actor1 = HandleActor(p->h1);
    p->actor2 = HandleActor(p->h2);
    if (name) {
        strcpy(p->name, name);
    } else {
        p->name[0] = 0;
    }
    found = 0;
    if (p->actor1 && unitIsNotHiddenInFog(p->actor1)) {
        found = 1;
    }
    if (p->actor2 && unitIsNotHiddenInFog(p->actor2)) {
        found = 1;
    }
    if (!found) {
        procScriptGotoState(p, 0x63);
    }
}

void sceneFirstUnitAnimPreload(EvProc* p) {
    void* a;
    u8* c;
    if (p->unk6E >= 0) {
        a = HandleActor(p->h1);
#if TARGET_PC
        c = (u8 *)cameraGetActive();
#else
        c = cameraGetActive();
#endif
        *(f32*)(c + 0x68) = lbl_804CD928;
        cursorMoveToUnit(a, 0);
        unitAnimFilesPreload(a, p->unk6E);
    }
}

void useSceneEventInit(EvProc* p) {
    void* a;
    if (p->unk6E >= 0) {
        a = HandleActor(p->h1);
        unitAnimRecordStart(a, p->unk6E, 0x10, 0, 0);
#if TARGET_PC
        unitAnimWaitSpawn(a, (void*)(intptr_t)-1, (void*)0x10, 0);
#else
        unitAnimWaitSpawn(a, -1, 0x10, 0);
#endif
        unitCueReplace(a, p);
        unitModelSetFlag8(a, 1);
    }
}

void useSceneEventUpdate(EvProc* p) {
#if TARGET_PC
    Actor* a = (Actor *)HandleActor(p->h1);
#else
    Actor* a = HandleActor(p->h1);
#endif
    if (p->unk6E < 0) {
        nodeUnblock(p);
        return;
    }
    if (unitModelNodeMatches(a, 0x16) && p->sub) {
        char* s = SubStr40(p->sub);
        if (s) {
            EvCmd* q = effectNodeCreateByName(s, p);
            if (q) {
                Vec pos = a->pos;
                effectSetPosition(q, pos.x, pos.y, pos.z - lbl_804CD92C);
            }
        }
    }
    if (unitModelNodeMatches(a, 2)) {
        nodeUnblock(p);
    } else if (unitAnimIsIdleOrBlocked(a)) {
        nodeUnblock(p);
    }
}

void useSceneFirstUnitModelFlagClear(EvProc* p) {
    unitModelSetFlag8(HandleActor(p->h1), 0);
}

void useSceneEventEnd(EvProc* p) {
    void* a;
    effectsClearUnkept(p);
    if (p->cb && !p->doneCb) {
        p->doneCb = 1;
        p->cb(p);
    }
    if (!fighterHpDepletedCheck(p->h1)) {
        a = HandleActor(p->h1);
        if (a) {
            unitAnimRecordStartOrReset(a, 0x10);
        }
    }
    if (!fighterHpDepletedCheck(p->h2)) {
        a = HandleActor(p->h2);
        if (a) {
            unitAnimRecordStartOrReset(a, 0x10);
        }
    }
}

void useSceneEventDeadStart(EvProc* p) {
    Handle* h = p->h2;
    void* a = HandleActor(h);
    if (fighterHpDepletedCheck(h)) {
        if (unitFigureIsShown(a)) {
            if (unitCanJoinParty(a)) {
                muRunAwaySpawn(a, p);
            } else {
                procMuDeadSpawn(a, p);
            }
        }
    } else {
        unitAnimRecordStartOrReset(a, 0x10);
    }
}

void useSceneEventAnimInit(EvProc* p) {
    if (p->name[0] == 0) {
        p->sub = battleUnitSecondSlotPtr(p->h1->obj);
        if (p->sub) {
            effectRecordPreload(SubStr40(p->sub));
            effectRecordPreload(SubStr44(p->sub));
            effectRecordPreload(SubStr48(p->sub));
        }
    } else {
        effectRecordPreload(p->name);
    }
}

void useSceneFaceUnitsInit(EvProc* p) {
    void* a = HandleActor(battleFighterSlotAddress(p->unk30, 0));
    void* b = HandleActor(battleFighterSlotAddress(p->unk30, 1));
    if (a) {
        if (b) {
            unitTurnTowardUnit(a, b, 0x10, 0, p);
            unitTurnTowardUnit(b, a, 0x10, 0, p);
        } else {
            unitTurnTowardTile(a, p->unk6C, p->unk6D, 0x10, 0, p);
        }
    }
}

void useSceneFaceFirstUnitInit(EvProc* p) {
    void* a = HandleActor(battleFighterSlotAddress(p->unk30, 0));
    void* b = HandleActor(battleFighterSlotAddress(p->unk30, 1));
    if (a) {
        if (b) {
            unitTurnTowardUnit(a, b, 0x10, 0, p);
        } else {
            unitTurnTowardTile(a, p->unk6C, p->unk6D, 0x10, 0, p);
        }
    }
}

void useSceneNamePlatesShow(EvProc* p) {
    namePlatesSpawn(p->h2, NULL, p, 3);
}

void useSceneCameraZoomPrimary(EvCmd* c) {
    EvProc* p = c->proc;
    u8* t;
    if (gAnimChainFirstEventTime(c->ctl->unk0, 0x12) < 0) {
#if TARGET_PC
        t = (u8 *)cameraGetActive();
#else
        t = cameraGetActive();
#endif
        *(f32*)(t + 0x68) = lbl_804CD928;
        if (battleRoundCountGet(p->unk30) > 1) {
            effectActorCursorToUnit(p->h2);
        }
    }
}

void useSceneTargetHitStep(EvCmd* c) {
    s16 v;
    EvProc* p = c->proc;
    u8* t;
    if (effectNodeChainMatchesId(c, 0)) {
        v = p->h2->unkE;
        onBtVaryNodeSpawn(p->h2, v, p);
        numberPopupSpawnActive(unitModelCentrePosition(HandleActor(p->h2)), v, p);
        unitFlashReplaceSpawn(HandleActor(p->h2), 1, 0x20, p);
        if (p->cb && !p->doneCb) {
            p->doneCb = 1;
            p->cb(p);
        }
    }
    if (effectNodeChainMatchesId(c, 0x12)) {
#if TARGET_PC
        t = (u8 *)cameraGetActive();
#else
        t = cameraGetActive();
#endif
        *(f32*)(t + 0x68) = lbl_804CD928;
        effectEventTimeUpdate(c);
        effectActorCursorToUnit(p->h2);
    }
    if (effectNodeChainMatchesId(c, 5)) {
        unitModelSetFlag8(p->actor1, 0);
    }
    effectCameraFramingUpdate(c);
}

void useSceneCameraZoomSecondary(EvCmd* c) {
    EvProc* p = c->proc;
    u8* t;
    if (gAnimChainFirstEventTime(c->ctl->unk0, 0x12) < 0) {
#if TARGET_PC
        t = (u8 *)cameraGetActive();
#else
        t = cameraGetActive();
#endif
        *(f32*)(t + 0x68) = lbl_804CD928;
        if (battleRoundCountGet(p->unk30) > 1) {
            effectActorCursorToUnit(p->h2);
        }
    }
}

void useSceneTargetHitStepNoNumber(EvCmd* c) {
    EvProc* p = c->proc;
    u8* t;
    if (effectNodeChainMatchesId(c, 0)) {
        if (*(s16*)((u8*)p->unk30 + 2) == 0x70) {
            missIconSpawnActive(effectActorUnitCentrePos(p->h2), p);
            PlayAt(p->h2);
        } else {
            unitFlashReplaceSpawn(HandleActor(p->h2), 1, 0x20, p);
        }
        if (p->cb && !p->doneCb) {
            p->doneCb = 1;
            p->cb(p);
        }
    }
    if (effectNodeChainMatchesId(c, 0x12)) {
#if TARGET_PC
        t = (u8 *)cameraGetActive();
#else
        t = cameraGetActive();
#endif
        *(f32*)(t + 0x68) = lbl_804CD928;
        effectEventTimeUpdate(c);
        effectActorCursorToUnit(p->h2);
    }
    if (effectNodeChainMatchesId(c, 5)) {
        unitModelSetFlag8(p->actor1, 0);
    }
    effectCameraFramingUpdate(c);
}

void useSceneSightRefreshStep(EvCmd* c) {
    EvProc* p = c->proc;
    void* a;
    if (effectNodeChainMatchesId(c, 0)) {
        a = p->actor1;
        if (a) {
            unitLightStatusSet((u8*)a + 0x110, a, 4);
            mapUnitsAndFogRefresh(lbl_803EC898);
            procMapSightChangedSpawn(p);
        }
        if (p->cb && !p->doneCb) {
            p->doneCb = 1;
            p->cb(p);
        }
    }
    if (effectNodeChainMatchesId(c, 5)) {
        unitModelSetFlag8(p->actor1, 0);
    }
    effectCameraFramingUpdate(c);
}

void useSceneCallbackOnceAtMarkerStep(EvCmd* c) {
    EvProc* p = c->proc;
    if (effectNodeChainMatchesId(c, 0)) {
        if (p->cb && !p->doneCb) {
            p->doneCb = 1;
            p->cb(p);
        }
    }
    if (effectNodeChainMatchesId(c, 5)) {
        unitModelSetFlag8(p->actor1, 0);
    }
}

void sceneUnitAnimPreloadByName(EvCmd* c) {
    unitAnimFilesPreloadByName(HandleActor(c->proc->h1), (char*)lbl_8036707C + 0x11);
}

void useSceneBothNumbersStep(EvCmd* c) {
    s16 v;
    EvProc* p = c->proc;
    if (effectNodeChainMatchesId(c, 0)) {
        v = p->h2->unkE;
        if (v != 0) {
            onBtVaryNodeSpawn(p->h2, v, p);
            numberPopupSpawnActive(unitModelCentrePosition(HandleActor(p->h2)), v, p);
            unitFlashReplaceSpawn(HandleActor(p->h2), 1, 0x20, p);
        }
        v = p->h1->unkE;
        if (v != 0) {
            onBtVaryNodeSpawn(p->h1, v, p);
            numberPopupSpawnActive(unitModelCentrePosition(HandleActor(p->h1)), v, p);
            unitFlashReplaceSpawn(HandleActor(p->h1), 1, 0x20, p);
            unitAnimRecordStartByName(HandleActor(p->h1), (char*)lbl_8036707C + 0x11, 0x10, 0, 0);
#if TARGET_PC
            unitAnimWaitSpawn(HandleActor(p->h1), (void*)(intptr_t)-1, (void*)0x10, 0);
#else
            unitAnimWaitSpawn(HandleActor(p->h1), -1, 0x10, 0);
#endif
        }
        if (p->cb && !p->doneCb) {
            p->doneCb = 1;
            p->cb(p);
        }
    }
    if (effectNodeChainMatchesId(c, 5)) {
        unitModelSetFlag8(p->actor1, 0);
    }
    effectCameraFramingUpdate(c);
}

void useSceneEffectSpawnZoomSecondary(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onUpdate = useSceneCameraZoomSecondary;
        a->ctl->onEvent = useSceneTargetHitStepNoNumber;
    }
}

void useSceneEffectSpawnZoomPrimary(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onUpdate = useSceneCameraZoomPrimary;
        a->ctl->onEvent = useSceneTargetHitStep;
    }
}

void useSceneOlivi(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384300, parent), cb, NULL);
}

void useSceneDetoxDrug(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384300, parent), cb, NULL);
}

void useSceneDetoxDrugSpawnProc(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384300, parent), cb, NULL);
}

void useSceneHolyWater(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384300, parent), cb, NULL);
}

void useSceneHerbSpawnProc(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384330, parent), cb, NULL);
}

void useSceneVulnerary(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384330, parent), cb, NULL);
}

void useSceneConcoctionSpawnProc(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384330, parent), cb, NULL);
}

void useSceneElixir(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384330, parent), cb, NULL);
}

void useSceneHealCallbackStep(EvProc* p) {
    s16 v = p->h2->unkE;
    onBtVaryNodeSpawn(p->h2, v, p);
    numberPopupSpawnActive(unitModelCentrePosition(HandleActor(p->h2)), v, p);
    unitFlashReplaceSpawn(HandleActor(p->h2), 1, 0x20, p);
    if (p->cb && !p->doneCb) {
        p->doneCb = 1;
        p->cb(p);
    }
}

void useSceneHealStaffCallback(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384398, parent), cb, NULL);
}

void useSceneEffectSpawnSight(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onEvent = useSceneSightRefreshStep;
    }
}

void useSceneJackLight(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_803843F8, parent), cb, NULL);
}

void useSceneTorch(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384428, parent), cb, NULL);
}

void useSceneEffectSpawnZoomPrimaryAlt(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onUpdate = useSceneCameraZoomPrimary;
        a->ctl->onEvent = useSceneTargetHitStep;
    }
}

void useSceneEffectSpawnZoomSecondaryAlt(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onUpdate = useSceneCameraZoomSecondary;
        a->ctl->onEvent = useSceneTargetHitStepNoNumber;
    }
}

void useSceneLive(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384488, parent), cb, NULL);
}

void useSceneRelive(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384488, parent), cb, NULL);
}

void useSceneRecover(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384488, parent), cb, NULL);
}

void useSceneReblow(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384488, parent), cb, NULL);
}

void useSceneEffectSpawnBetween(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onEvent = useSceneCallbackOnceAtMarkerStep;
    }
}

void useSceneReserve(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_803845B0, parent), cb, NULL);
}

void useSceneRest(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384530, parent), cb, NULL);
}

void useSceneSilence(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384530, parent), cb, NULL);
}

void useSceneElSilence(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384530, parent), cb, NULL);
}

void useSceneSleep(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384530, parent), cb, NULL);
}

void useSceneElSleep(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384530, parent), cb, NULL);
}

void useSceneHammerne(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384530, parent), cb, NULL);
}

void useSceneMShield(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384530, parent), cb, NULL);
}

void useSceneNamePlatesShowIfEither(EvProc* p) {
    if (p->h1->unkE != 0 || p->h2->unkE != 0) {
        namePlatesSpawn(p->h1, p->h2, p, 0);
    }
    effectRecordPreload((char*)lbl_8036707C + 0x1A);
}

void useSceneBoneOffsetUpdate(EvCmd* c) {
    u8* mdl = c->ctl->unkA4 + 0x28;
    int idx = gActorFindBoneByName(mdl, (char*)lbl_8036707C + 0x2A);
    if (idx >= 0) {
        Vec pos = gActorBoneWorldPosition(mdl, idx);
#if TARGET_PC
        effectSetPositionFromVec(c, &pos);
#else
        effectSetPositionFromVec(c, pos);
#endif
    }
}

void useSceneEventUpdateWithBone(EvProc* p) {
#if TARGET_PC
    Actor* a = (Actor *)HandleActor(p->h1);
#else
    Actor* a = HandleActor(p->h1);
#endif
    EvCmd* c;
    if (p->unk6E < 0) {
        nodeUnblock(p);
        return;
    }
    if (unitModelNodeMatches(a, 0x16)) {
        c = effectNodeCreateByName((char*)lbl_8036707C + 0x1A, p);
        if (c) {
            effectSetSlotAlt(c, 0, a);
            c->ctl->onEvent = useSceneBoneOffsetUpdate;
        }
    }
    if (unitModelNodeMatches(a, 2)) {
        nodeUnblock(p);
    } else if (unitAnimIsIdleOrBlocked(a)) {
        nodeUnblock(p);
    }
}

void useSceneEffectSpawnBothNumbers(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onUpdate = sceneUnitAnimPreloadByName;
        a->ctl->onEvent = useSceneBothNumbersStep;
    }
}
