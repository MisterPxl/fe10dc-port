#include "game/names.h"
#include "game/rE_800E5DE4/evproc.h"
#if TARGET_PC   /* C++ on the host (host_cxx_c.txt): C called it undeclared */
FE10_PROTO void battleEffectTaskSetup(void*, void (*)(EvProc*), const char*);
#endif

void sceneTurnToTargetListCentre(EvProc* p) {
    f32 sx = 0.0f;
    f32 sy = 0.0f;
    int i;
    if (lbl_803E7320.count > 0) {
        f32 ang;
        for (i = 0; i < lbl_803E7320.count; i++) {
            u8* u = armyUnitRecordFromIndex(recordListAt(&lbl_803E7320, i));
            sx += (s8)u[0x102];
            sy += (s8)u[0x103];
        }
        sx /= lbl_803E7320.count;
        sy /= lbl_803E7320.count;
        ang = unitHeadingToPoint(p->actor1, lbl_804CD934 + sx, lbl_804CD934 + sy);
        unitTurnAnimStart(p->actor1, 0x18, 0, ang, 0);
        effectActorCursorToUnit(p->h1);
    }
    effectRecordPreload(p->name);
}

void useSceneEffectSpawnFromName(EvProc* p) {
    EvCmd* c = effectSpawnByName(p->name, p);
    if (c) {
        effectAimAtUnit(c, HandleActor(p->h1));
    }
}

void procRunCallbackOnce(EvProc* p) {
    if (p->cb && !p->doneCb) {
        p->doneCb = 1;
        p->cb(p);
    }
}

void chantEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_803846C0, parent), cb, (char*)lbl_8036707C + 0x4D);
}

void blissEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_803846C0, parent), cb, (char*)lbl_8036707C + 0x57);
}

void sorrowEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_803846C0, parent), cb, (char*)lbl_8036707C + 0x61);
}

void braveEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_803846C0, parent), cb, (char*)lbl_8036707C + 0x6C);
}

void boonEffect(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = spriteCreateActive(lbl_803846C0, parent);
    battleEffectTaskSetup(p, cb, (char*)lbl_8036707C + 0x7F);
    p->unk6E = -1;
}

void blessingEffect(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = spriteCreateActive(lbl_803846C0, parent);
    battleEffectTaskSetup(p, cb, (char*)lbl_8036707C + 0x88);
    p->unk6E = -1;
}

void sceneUnitEffectCueStep(EvCmd* c) {
    EvProc* p = c->proc;
    void* a = c->ctl->unkA4;
    s32 n = c->ctl->unkA8;
    if (effectNodeChainMatchesId(c, 0)) {
        unitFlashReplaceSpawn(a, 1, 0x20, p);
        if (n == 0) {
            if (p->cb && !p->doneCb) {
                p->doneCb = 1;
                p->cb(p);
            }
        }
    }
    effectCameraFramingUpdate(c);
}

#pragma push

#pragma use_lmw_stmw on

void rosterGiveSceneObjects(EvProc* p) {
    int i;
    for (i = 0; i < lbl_803E7320.count; i++) {
        u8* u = armyUnitRecordFromIndex(recordListAt(&lbl_803E7320, i));
        EvCmd* c = effectSpawnByName(p->name, p);
        if (c) {
            effectAimAtUnit(c, u);
            c->ctl->onEvent = sceneUnitEffectCueStep;
            effectSetSlotAlt(c, 0, u);
            effectSetSlot(c, 1, i);
            c->ctl->flags |= 0x400;
        }
    }
}

#pragma pop

void unitAnimsStopForTargets(EvProc* p) {
    int i;
    for (i = 0; i < lbl_803E7320.count; i++) {
        unitAnimRecordStart(armyUnitRecordFromIndex(recordListAt(&lbl_803E7320, i)), -1, 0x10, 0, 0);
    }
}

void chantHitEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384740, parent), cb, (char*)lbl_8036707C + 0x95);
}

void blissHitEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384740, parent), cb, (char*)lbl_8036707C + 0xA1);
}

void sorrowHitEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384740, parent), cb, (char*)lbl_8036707C + 0xAD);
}

void braveHitEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384740, parent), cb, (char*)lbl_8036707C + 0xBA);
}

void healHitEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384740, parent), cb, (char*)lbl_8036707C + 0xC6);
}

void blessingHealEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384740, parent), cb, (char*)lbl_8036707C + 0xD1);
}

void boonCureEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384740, parent), cb, (char*)lbl_8036707C + 0xE3);
}

void useSceneCallbackOnceStep(EvProc* p) {
    if (p->cb && !p->doneCb) {
        p->doneCb = 1;
        p->cb(p);
    }
    unitFlashReplaceSpawn(HandleActor(p->h2), 1, 0x20, p);
}

void useSceneBattleSpawnProc(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384778, parent), cb, NULL);
}

void useSceneEffectSpawnLightRestore(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onEvent = useSceneCallbackOnceAtMarkerStep;
    }
    onBtLightFadeMapTo(0x32, 0x1E, 0);
}

void useSceneLightRestoreDefault(EvProc* p) {
    onBtLightFadeMapTo(0x64, 0x3C, 0);
}

void useSceneStaffSpawnProc(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_803847D0, parent), cb, NULL);
}

void evilEyeEffectHitStep(EvCmd* c) {
    EvProc* p = c->proc;
    EvCmd* e;
    if (effectNodeChainMatchesId(c, 0)) {
        if (*(s16*)((u8*)p->unk30 + 2) == 0x70) {
            missIconSpawnActive(effectActorUnitCentrePos(p->h2), p);
            PlayAt(p->h2);
        } else {
            unitFlashReplaceSpawn(HandleActor(p->h2), 1, 0x20, p);
            e = effectSpawnByName((char*)lbl_8036707C + 0xF1, p);
            if (e) {
                effectAimAtUnit(e, HandleActor(p->h2));
            }
        }
        if (p->cb && !p->doneCb) {
            p->doneCb = 1;
            p->cb(p);
        }
    }
    effectCameraFramingUpdate(c);
}

void evilEyeEffectSpawnHandler(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onEvent = evilEyeEffectHitStep;
        if (*(s16*)((u8*)p->unk30 + 2) != 0x70) {
            effectRecordPreload((char*)lbl_8036707C + 0xF1);
        }
    }
}

void evilEyeEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384854, parent), cb, (char*)lbl_8036707C + 0x103);
}

void unitWarpEffectStart(EvProc* p) {
    void* a = HandleActor(battleTargetedFighter(p->unk30));
    u16 flags = 0x10;
    if (p->u78.b) {
        flags |= 0x20;
    }
#if TARGET_PC
    mapUnitWarpStart(a, flags, (void*)(uintptr_t)p->unk6C, (void*)(uintptr_t)p->unk6D, p);
#else
    mapUnitWarpStart(a, flags, p->unk6C, p->unk6D, p);
#endif
}

void warpEffectProcSpawn(s8 a, s8 b, void* parent) {
    EvProc* p = spriteCreateActive(lbl_80384898, parent);
    battleEffectTaskSetup(p, NULL, NULL);
    p->unk6C = a;
    p->unk6D = b;
    p->u78.b = 0;
}

void warpEffectProcSpawnAlt(s8 a, s8 b, void* parent) {
    EvProc* p = spriteCreateActive(lbl_80384898, parent);
    battleEffectTaskSetup(p, NULL, NULL);
    p->unk6C = a;
    p->unk6D = b;
    p->u78.b = 1;
}

void recoveryEffectSceneryStep(EvCmd* c) {
    EvProc* p = c->proc;
    void* m;
    if (effectNodeChainMatchesId(c, 0)) {
        m = sceneryFindEntryByFlags(sceneryRootGet(), p->unk6C, p->unk6D, 0x80000, 0x10);
        if (m) {
            GXColor col = lbl_804CD940;
            procBuildFlashSpawn(m, p, &col, 0x20);
        }
    }
    if (effectNodeChainMatchesId(c, 5)) {
        unitModelSetFlag8(p->actor1, 0);
    }
    effectCameraFramingUpdate(c);
}

void recoveryEffectSpawnHandler(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onEvent = recoveryEffectSceneryStep;
        effectSetPositionOnGround(a, p->unk6C, p->unk6D);
    }
}

void recoveryEffect(s8 a, s8 b, void* parent) {
    EvProc* p = spriteCreateActive(lbl_80384900, parent);
    battleEffectTaskSetup(p, NULL, NULL);
    p->unk6C = a;
    p->unk6D = b;
}

void attackEffectSpawnHandler(EvProc* p) {
    UnitObj* u;
    EvCmd* c = effectSpawnByName(p->name, p);
    if (c) {
        u = p->h2->obj;
        effectSetSlotAlt(c, 0, NULL);
        effectSetSlotAlt(c, 1, u);
        effectAimAtUnitRecord(c, u);
        effectSetAngleYOrRandom(c, p->unk70);
        c->ctl->onEvent = attackEffectUpdate;
    }
}

void roundHpEffectProcSpawn(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = spriteCreateActive(lbl_80384980, parent);
    battleEffectTaskSetup(p, cb, (char*)lbl_8036707C + 0x14E);
    p->u78.b = 3;
    EvProc_ShowState(p);
}

void roundHpEffectProcSpawnAlt(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = spriteCreateActive(lbl_80384980, parent);
    battleEffectTaskSetup(p, cb, (char*)lbl_8036707C + 0x157);
    p->u78.b = 1;
    EvProc_ShowState(p);
}

void attackEffectProcSpawnForUnit(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = spriteCreateActive(lbl_80384980, parent);
    battleEffectTaskSetup(p, cb, (char*)lbl_8036707C + 0x164);
    p->u78.b = 0;
    EvProc_ShowState(p);
}

void attackEffectProcSpawnForStep(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = spriteCreateActive(lbl_80384980, parent);
    battleEffectTaskSetup(p, cb, (char*)lbl_8036707C + 0x164);
    p->u78.b = 4;
    EvProc_ShowState(p);
}

void lavaEffectProcSpawn(void* parent, int x, int y, int dmg, int type, void (*cb)(EvProc*)) {
#if TARGET_PC
    u8* t = (u8 *)cameraGetActive();
#else
    u8* t = cameraGetActive();
#endif
    if (t) {
        cameraSetZoomTier(t, 2);
        if (*(f32*)(t + 8) < 40.0f) {
            *(f32*)(t + 8) = 40.0f;
        }
    }
    if (type == 0) {
        SpawnDamageFx((char*)lbl_8036707C + 0x16E, parent, x, y, dmg);
    } else if (*(s32*)(lbl_803C8E80 + 0x3F0)) {
        EvProc* p = spriteCreateActive(lbl_80384980, parent);
        battleEffectTaskSetup(p, cb, (char*)lbl_8036707C + 0x179);
        p->u78.b = 2;
        EvProc_ShowState(p);
        p->unk70 = dmg;
    } else {
        SpawnDamageFx((char*)lbl_8036707C + 0x179, parent, x, y, dmg);
    }
}

void stateRecoverEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384300, parent), cb, (char*)lbl_8036707C + 0x184);
}

void badStatusCancelEffect(void* parent, void (*cb)(EvProc*)) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384300, parent), cb, (char*)lbl_8036707C + 0x184);
}

/* Shooter (ballista/onager) event: 0x78 = map object, 0x7C/0x7D = its
 * position, 0x7E/0x7F = target position. */
void ballistaSceneStart(EvProc* p) {
    ShooterCfg* cfg = &lbl_803CA870;
    s16 kind;
    char* s;
    p->unk6C = cfg->x;
    p->unk6D = cfg->y;
    kind = *(s16*)((u8*)p->unk30 + 2);
    p->u78.p = sceneryFindAtFlagged(sceneryRootGet(), p->unk6C, p->unk6D, 0x8000, 0);
    if (!p->u78.p) {
        procScriptGotoState(p, 0x63);
        return;
    }
    p->unk7C = p->u78.p[1];
    p->unk7D = p->u78.p[2];
    p->unk7E = cfg->tx;
    p->unk7F = cfg->ty;
    effectRecordPreload((char*)lbl_8036707C + 0x196);
    s = battleEventEffectRecordFor(p->unk30);
    if (s) {
        effectRecordPreload(s);
    }
    unitAnimFilesPreloadByName(HandleActor(p->h2), (char*)lbl_8036707C + 0x1A2);
    switch (kind) {
    case 0x6E:
    case 0x6F:
        unitAnimFilesPreloadByName(HandleActor(p->h2), (char*)lbl_8036707C + 0x11);
        break;
    case 0x70:
        unitAnimFilesPreloadByName(HandleActor(p->h2), (char*)lbl_8036707C + 0x1A7);
        break;
    }
}

void ballistaHeadingAndTurnUnits(EvProc* p) {
    p->unk70 = angleBetween(p->unk7C, p->unk7D, p->unk7E, p->unk7F);
    procBuildRotateSpawn(p->u78.p, p, 0x14, p->unk70);
    unitAnimRecordStartByName(HandleActor(p->h2), (char*)lbl_8036707C + 0x1A2, 0x10, 0, 0);
    unitTurnTowardTile(HandleActor(p->h2), p->unk7C, p->unk7D, 0x18, 0, 0);
    unitTurnTowardTile(HandleActor(p->h1), p->unk7C, p->unk7D, 0x18, 0, 0);
}

void ballistaHideAndRestoreCursor(EvProc* p) {
    sceneryEntryAnimClampZero(p->u78.p);
    sceneryEntryApplyAction(p->u78.p, 0, 0);
    mapCursorSetTilePos(lbl_803CAB38, p->unk7E, p->unk7F);
}

void ballistaScriptUpdate(EvProc* p) {
    u32* f = (u32*)(p->u78.p + 0x14);
    if (gActorHasEventId(f, 0x12)) {
        nodeUnblock(p);
    } else if (*f & 2) {
        nodeUnblock(p);
    }
}

void ballistaArrowTrailColourSet(EvCmd* c) {
    GXColor col = {0x80, 0x80, 0x80, 0x40}; /* lbl_804CD94C */
    gActorTrailSetColour(c->ctl->unk0, &col);
}

