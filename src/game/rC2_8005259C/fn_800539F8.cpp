#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void cursorToUnitPosition(void) {
    Unit2* u = (Unit2*)lbl_803CA870.unit;
    unitAnimRecordStartOrReset(u, -1);
    mapCursorSetTilePos(&lbl_803CAB38, u->x102, u->y103);
}

extern "C" void bgmMuteFlagClearThunk(void) {
    bgmMuteFlagClear();
}

extern "C" void activeUnitRefresh(void) {
    s8 y;
    s8 x;
    Unit* u = unitAtCursor();
#if TARGET_PC
    activeUnitMoveRangeShow(u);
#else
    activeUnitMoveRangeShow();
#endif
    y = u->y103;
    x = u->x102;
    {
        s8 z = unitEffectiveMovement(u);
        cursorPathBegin(x, y, z);
    }
    unitTeamRefreshFromBlock(u);
}

extern "C" int scriptOpJumpIfActionKind(ScriptCtx* c) {
    u32 w = *c->pc;
    if ((w >> 24) == lbl_803CA870.b0c) {
        procScriptGotoState(c, (w >> 16) & 0xff);
    }
    c->pc++;
    return 1;
}

extern "C" int scriptOpJumpIfPickCancelled(ScriptCtx* c) {
    if (lbl_804CB728 == 9) {
        procScriptGotoState(c, (*c->pc >> 16) & 0xff);
    }
    c->pc++;
    return 1;
}

extern "C" int scriptOpSlot08Skip(ScriptCtx* c) {
    c->pc++;
    return 1;
}

extern "C" int scriptOpSlot0CSkip(ScriptCtx* c) {
    c->pc++;
    return 1;
}

typedef void (*ScriptFn)(ScriptCtx*);
extern "C" int scriptOpCallIfPickCancelled(ScriptCtx* c) {
    if (lbl_804CB728 == 9) {
#if TARGET_PC   /* script word = Wii text address -> host function */
        ScriptFn f = (ScriptFn)fe10_p32(c->pc[1]);
#else
        ScriptFn f = (ScriptFn)c->pc[1];
#endif
        c->pc += 2;
        f(c);
        c->pc -= 2;
    }
    c->pc += 2;
    return 1;
}

extern "C" int scriptOpNoticePopupDirect(ScriptCtx* c) {
    noticePopupAdd((const char*)c->pc[1], 0, 0x28, 0);
    c->pc += 2;
    return 1;
}

extern "C" int scriptOpNoticePopupText(ScriptCtx* c) {
    noticePopupAdd(messageTextResolve((const char*)c->pc[1]), 0, 0x28, 0);
    c->pc += 2;
    return 1;
}

extern "C" int scriptOpWaitCameraFocus(ScriptCtx* c) {
    if (cameraFocusIsOffTarget(0)) {
        return 0;
    }
    c->pc++;
    return 1;
}

extern "C" int scriptOpSlot1CSkip(ScriptCtx* c) {
    c->pc++;
    return 1;
}

extern "C" int scriptOpSlot20Skip(ScriptCtx* c) {
    c->pc++;
    return 1;
}

extern "C" int scriptOpSlot24Skip(ScriptCtx* c) {
    c->pc++;
    return 1;
}

extern "C" int scriptOpSetControllerMode(ScriptCtx* c) {
    gameControllerSetWord60((s16)(*c->pc >> 16));
    c->pc++;
    return 1;
}

extern "C" void mapScriptOpTableInstall(void) {
    scriptTableSlotSet(2, lbl_8037DD18);
}

extern "C" int defeatedCarrierDropPartner(int a) {
    Unit2* u = battleDownedCombatant(&lbl_803C8E80);
    Unit2* o;
    s8 x;
    s8 y;
    if (u == 0) {
        return 0;
    }
    if (!(u->flags108 & 2)) {
        return 0;
    }
    o = u->link3f0;
    unitFindDropTile(o, &x, &y);
    muThrowSpawn(o->f8, o->f8->x102, o->f8->y103, x, y, a);
    unitDropCarriedPartner(o, x, y, 1);
    return 1;
}

extern "C" void cursorToTargetUnitPosition(void* p) {
    Word* w = recordListCurrent(&lbl_803E7320);
    if (w == 0) {
        procScriptGotoState(p, 0x63);
    } else {
        Unit2* u = (Unit2*)armyUnitRecordFromIndex(w);
        if (u && !((u32)u->flags108 & 0x10000dc)) {
            mapCursorSetTilePos(&lbl_803CAB38, u->x102, u->y103);
        }
    }
}
