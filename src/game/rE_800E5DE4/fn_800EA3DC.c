#include "game/names.h"
#include "game/rE_800E5DE4/evproc.h"
#if TARGET_PC   /* C++ on the host (host_cxx_c.txt): C called it undeclared */
FE10_PROTO void battleEffectTaskSetup(void*, void (*)(EvProc*), const char*);
#endif

void ballistaArrowNearEndCheck(EvProc* p) {
    if (p->unk80 >= p->unk82 - 4) {
        nodeUnblock(p);
    }
}

void ballistaStep2(EvProc* p) {
    sceneryEntryApplyAction(p->u78.p, 0, 2);
}

void* ballistaSceneOpen(void* parent) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384A04, parent), NULL, NULL);
#if TARGET_PC
    return NULL;   /* C++ on the host: clang puts a trap at the end of a function without it */
#endif
}

void stoneTrailColourSet(EvCmd* c) {
    GXColor col = {0x80, 0x80, 0x80, 0x40}; /* lbl_804CD970 */
    gActorTrailSetColour(c->ctl->unk0, &col);
}

void stoneStep(EvProc* p) {
    sceneryEntryAnimClampZero(p->u78.p);
    sceneryEntryApplyAction(p->u78.p, 0, 0);
}

void stoneSceneUpdate(EvProc* p) {
    u32* f = (u32*)(p->u78.p + 0x14);
    if (gActorHasEventId(f, 0x12)) {
        nodeUnblock(p);
    } else if (*f & 2) {
        nodeUnblock(p);
    }
}

void stoneSceneEntryApply(EvProc* p) {
    sceneryEntryApplyAction(p->u78.p, 0, 2);
}

void stoneSceneProcSpawn(void* parent) {
    battleEffectTaskSetup(spriteCreateActive(lbl_80384AB8, parent), NULL, NULL);
}

void battleSeqNamePlatesShow(BtlProc* b) {
    Handle* x;
    Handle* y;
    if (b->unk40 != 2) {
        x = battleFighterSlotAddress(b->unk30, 0);
        y = battleFighterSlotAddress(b->unk30, 1);
        switch (b->unk40) {
        case 1:
            namePlatesSpawn(y, NULL, b, 0);
            break;
        default:
            namePlatesSpawn(x, y, b, 0);
            break;
        }
    }
}

void battleSeqNamePlatesFadeOutUnlessMode2(BtlProc* b) {
    if (b->unk40 != 2) {
        namePlatesFadeOut();
    }
}

void battleSeqRunStateStep(BtlProc* b) {
    battleEventCursorReset(b->unk30);
    b->unk46 = 0;
    if (battleEventNextSection(b->unk30)) {
        b->h1 = battleEventCurrentFighterThunk(b->unk30);
        b->h2 = battleTargetedFighter(b->unk30);
        battleEventPreloadAllEffects(b->unk30);
    } else {
        procScriptGotoState(b, 9);
    }
}

void battleSeqReplayStep(BtlProc* b) {
    scriptSeqReplay(b->unk30);
    b->unk45 = 0;
}

void battleSeqStateDispatchStep(BtlProc* b) {
    if (b->unk42) {
        procScriptGotoState(b, 8);
        return;
    }
    switch (b->unk30[1]) {
    case 1:
    case 5:
        procScriptGotoState(b, 4);
        break;
    case 2:
        procScriptGotoState(b, 2);
        break;
    case 6:
        procScriptGotoState(b, 3);
        break;
    case 3:
        procScriptGotoState(b, 5);
        break;
    case 4:
        procScriptGotoState(b, 6);
        break;
    case 7:
        procScriptGotoState(b, 7);
        break;
    case 0:
        break;
    }
}

void battleSeqLevelCheckStep(BtlProc* b) {
    u8* d = b->unk30;
    if ((int)d[0xA] > 0x40) {
        procScriptGotoState(b, 9);
    } else if (d[9]) {
        battleEventNextSection(d);
        procScriptGotoState(b, 1);
    } else {
#if TARGET_PC
        unitAnimRecordStartByName(fe10_p32((u32)battleActingFighterModel(d)), (char*)lbl_803672A0 + 0xCA, 8, 0x20, 0);   /* Wii address of the actor */
#else
        unitAnimRecordStartByName(battleActingFighterModel(d), (char*)lbl_803672A0 + 0xCA, 8, 0x20, 0);
#endif
        procScriptGotoState(b, 0);
    }
}

void battleSeqClearCounter44(BtlProc* b) {
    b->unk44 = 0;
}

void battleSeqSkillEffectEnd(EvCmd* c) {
    EvAnimCtl* ctl = c->ctl;
    u16 kind = *(u16*)((u8*)ctl + 4);
#if TARGET_PC   /* 32-bit slot */
    void* a = fe10_p32(*(u32*)&ctl->unkA8);
#else
    void* a = *(void**)&ctl->unkA8;
#endif
    if (kind != 2) {
        unitModelSetFlag8(a, 0);
    }
}

void battleSeqEffectChooseBegin(BtlProc* b) {
    b->unk48 = -1;
    if (battleEventHasCode6dWithoutExtra(b->unk30)) {
        battleSeqNoDamageEffectSpawn(b);
    } else {
        battleSeqStrikeEffectSpawn(b);
    }
}

void battleSeqSwitchStateThunk(BtlProc* b) {
    battleEventPreloadWeaponEffects(b->unk30);
}

void battleSeqUnitFlag8Set(BtlProc* b) {
    unitModelSetFlag8(HandleActor(b->h1), 1);
}

void battleSeqUnitFlag8Clear(BtlProc* b) {
    unitModelSetFlag8(HandleActor(b->h1), 0);
}

void battleSeqAnimRecordForAll(BtlProc* b) {
    Handle* h;
    int i;
    for (i = 0; i < 3; i++) {
        void* a;
        h = battleFighterSlotAddress(b->unk30, i);
        effectActorRestoreUnitWeaponAnim(h);
        if (!fighterHpDepletedCheck(h)) {
            a = HandleActor(h);
            if (a) {
                unitAnimRecordStart(a, -1, 0x18, 0, 0);
            }
        }
    }
}

void battleSeqLightRestoreFast(void) {
    onBtLightFadeMapTo(0x32, 0x1E, 0);
}

void battleSeqLightRestoreSlow(void) {
    onBtLightFadeMapTo(0x64, 0x1E, 0x10);
}

void battleSeqCameraSpawnUnlessMode2(BtlProc* b) {
    if (b->unk40 != 2) {
        procOnBtCameraSpawn(b);
    }
}

void battleSeqCameraKillUnlessMode2(BtlProc* b) {
    if (b->unk40 != 2) {
        procOnBtCameraKill(b);
    }
}

void battleSeqSetFlag41(BtlProc* b) {
    b->unk41 = 1;
}

static inline void BtlProc_UpdUnit(Handle* h) {
    void* a;
    effectActorRestoreUnitWeaponAnim(h);
    a = HandleActor(h);
    if (a) {
        if (fighterHpDepletedCheck(h)) {
            unitDeathPoseOrHide(a);
        } else {
            unitAnimModeApply(a, -1);
        }
    }
}

void battleSeqEventEnd(BtlProc* b) {
    int i;
    effectsClearUnkept(b);
    if (!b->unk41) {
        for (i = 0; i < 3; i++) {
            BtlProc_UpdUnit(battleFighterSlotAddress(b->unk30, i));
        }
    }
}

