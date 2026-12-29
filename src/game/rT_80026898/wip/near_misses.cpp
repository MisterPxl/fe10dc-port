#include "game/names.h"
/* Attempts that do not match yet. Not compiled by anything: each block needs the externs of the file named in its comment. */
/* battleSequenceRunWithVantageRoll: 57 of 83 words differ (from fn_80026950.cpp) */
void battleSequenceRunWithVantageRoll(Battle* b, int a) {
    battleStatsPrepare(b, &b->a, &b->b, 0);
    battleCommandSequencer(b, a, 1);
    b->f15e4 = 0;
    battleStatsPrepare(b, &b->a, &b->b, 0);
    unitBiorhythmValue(&b->a);
    unitBiorhythmBonus(&b->a);
    unitBiorhythmValue(&b->b);
    unitBiorhythmBonus(&b->b);
    if (skillTableHasName(b->b.u.x12c, lbl_804CA698)) {
        if (battleUnitUsableWeaponSlotOrDefault(&b->b)->data) {
            if (rollP(unitEffectiveSkill(&b->b)) == 0) {
                eventReplaceType(b->log, 0x3e, 0x9b, 0);
                skillTableRemoveByName(b->b.u.x12c, lbl_804CA698);
                skillTableCompact(b->b.u.x12c);
            } else {
                eventReplaceType(b->log, 0x3e, 0x3f, 0);
            }
        }
    }
    eventPushValue(b->log, 0x72, 0);
}

/* battleInitDuelFromTemplates: 19 of 37 words differ (from fn_80026950.cpp) */
void battleInitDuelFromTemplates(Battle* bt, Unit* a, Unit* d) {
    Spec sa = {a, a->x102, a->y103, -1, 0, 0, 1};
    Spec sd = {d, d->x102, d->y103, -1, 0, 0, 1};
    battleInitFromBlocks(bt, &sa, &sd);
}

/* battleInitFromBlocksSingle: 54 of 104 words differ (from fn_80026950.cpp) */
void battleInitFromBlocksSingle(Battle* b, Unit* u, Pos* p) {
    int x, y;
    battleFieldsReset(&b->a);
    battleFieldsReset(&b->b);
    battleFieldsReset(&b->c);
    eventClearBuffer(b->log);
    b->f15e8 = 0;
    b->f15ec = 0;
    b->f15f0 = 0;
    b->f15f4 = 0;
    b->f15f8 = 0;
    b->f15fc = -1;
    b->f1604 = 0;
    battleUnitCopy(b, u);
    unitStandInInit(&b->b);
    b->b.u.u3f0 = 0;
    mapPlaneSelect(lbl_803EC898, 7);
    mapRangeFillThroughObjects(lbl_803EC898, b->a.u.x102, (s8)*(u8*)&b->a.u.y103, 100, 0x28);
    y = p->y;
    x = p->x;
    b->f15e8 = (*(s16**)(lbl_803EC898 + 0x15190))[x + (y << 6)];
    *((u8*)&b->b + 0x119) = p->f5;
    unitSetHp(&b->b, p->f4);
    b->b.u.f8 = 0;
    unitSetTilePosition(&b->b, p->x, (s8)*(u8*)&p->y);
    b->f15ec |= 0x101;
    weaponSlotSetByRange(b, b->f15e8, -1);
    battleTerrainBonusSet(b);
    switch (mapCellTerrainGroup(lbl_803EC898, x, y)) {
    case 0xb6:
        b->f15ec |= 0x80000;
        break;
    case 0xb1:
        b->f15ec |= 0x100000;
        break;
    case 0x71:
        b->f15ec |= 0x180000;
        break;
    }
}

/* tileTriangleContains: 37 of 76 words differ (from fn_80026950.cpp) */
int tileTriangleContains(Unit** t, Unit* p) {
    int c[3];
    s8 x = p->x102;
    s8 y = p->y103;
    Unit** q = t;
    int* o = c;
    int i;
    for (i = 0; i < 3; i++, q++, o++) {
        s8 ay = (*q)->y103;
        s8 ax = (*q)->x102;
        *o = (s8)(y - ay) * (s8)(t[(i + 1) % 3]->x102 - ax) - (s8)(x - ax) * (s8)(t[(i + 1) % 3]->y103 - ay);
    }
    if (c[0] == 0 && c[1] == 0) return 0;
    if (c[0] <= 0 && c[1] <= 0 && c[2] <= 0) return 1;
    if (c[0] < 0 || c[1] < 0 || c[2] < 0) return 0;
    return 1;
}

/* triangleFromCandidates: 47 of 55 words differ (from fn_80026950.cpp) */
int triangleFromCandidates(Unit** t, int n, Unit* p) {
    Unit* q[4];
    int i, j, k;
    if (n == 3) return tileTriangleContains(t, p);
    if (n > 2 && n < 5) {
        k = 0;
        for (i = 1; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (i != j) q[k++] = t[j];
            }
            if (tileTriangleContains(q, p)) {
                t[0] = q[0];
                t[1] = q[1];
                t[2] = q[2];
            }
        }
    }
    return 0;
}

/* tackleAttackStartSpawn: 5 of 40 words differ (from fn_80042914.cpp) */
void tackleAttackStartSpawn(u8* p) {
    s8 y = *(f32*)(p + 0x34);
    unitSetTilePosition(lbl_803CA870.unit2, (s8)*(f32*)(p + 0x30), y);
    muTackleSpawn(lbl_803CA870.unit, lbl_803CA870.unit2, *(f32*)(p + 0x30), *(f32*)(p + 0x34), p);
}

/* supportConvoFilesPreload: 8 of 173 words differ (from fn_80042914.cpp) */
void supportConvoFilesPreload(Yell* p) {
    char buf[0x80];
    int* d;
    p->a = 0;
    p->b = 0;
    d = residentDataFindByName(lbl_803619D0 + 0x97);
    p->base = (u8*)d;
    p->n = *d;
    p->base = (u8*)(d + 1);
    yellPath(p, lbl_803CA870.unit, buf);
    filePreloadByName(buf, 0x80);
    yellPath(p, lbl_803CA870.unit2, buf);
    filePreloadByName(buf, 0x80);
    soundBgmVolumeRamp(6, 0.5f, 500.0f);
}

/* supportConvoFilesWaitAndLoad: 152 of 168 words differ (from fn_80042914.cpp) */
void supportConvoFilesWaitAndLoad(Yell* p) {
    CmdState* s = &lbl_803CA870;
    yellPath(p, s->unit, s->buf30);
    yellPath(p, s->pair.unit2, s->bufB0);
    if (!fileTableIsReady(s->buf30) || !fileTableIsReady(s->bufB0)) return;
    p->a = residentFileLoadLinkedFlags(s->buf30, 0x80);
    p->b = residentFileLoadLinkedFlags(s->bufB0, 0x80);
    nodeUnblock(p);
}

/* unitsRefreshTeamForCurrentArmy: 33 of 36 words differ (from fn_80042914.cpp) */
void unitsRefreshTeamForCurrentArmy(void) {
    u8 m[0x10];
    int i;
    Unit* u;
    armyRelationTableBuild((char*)m, 0);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            FLAGS(u) &= ~0ULL;
            unitTeamRefreshFromBlock(u);
        }
    }
}

/* aiPhaseMainStartForTurn: 40 of 98 words differ (from fn_80042914.cpp) */
void aiPhaseMainStartForTurn(void* a) {
    GameState* t = &lbl_803CAB38;
    u8 o = t->side;
    if (t->sideOn[o]) {
        u8* c = (u8*)gameDataArmyOrders(t);
        switch (*gameDataSettingsPtr(t) & 3) {
        case 0:
        case 1:
            switch (t->side) {
            case 0:
                aiPhaseMainStartMode8(a);
                break;
            case 3:
                if (c) {
                    if (c[4] == 1) aiPhaseMainStartMode1(a);
                    else aiPhaseMainStartMode8(a);
                }
                break;
            case 1:
            case 2:
                if (t->sideOn[t->side] == 2) aiPhaseMainStartMode1(a);
                break;
            }
            break;
        case 2:
            if (((gameDataSettingsPtr(t)[1] >> 28) & 3) == 0) {
                switch (t->sideOn[t->side]) {
                case 0:
                    break;
                case 2:
                    aiPhaseMainStartMode1(a);
                    break;
                case 1:
                    if (c) {
                        if (c[4] == 1) aiPhaseMainStartMode1(a);
                        else aiPhaseMainStartMode8(a);
                    }
                    break;
                }
            } else if (t->sideOn[t->side] == 2) {
                aiPhaseMainStartMode10(a);
            }
            break;
        }
    }
}

/* phaseCheckAnyUnitOnMap: 2 of 36 words differ (from fn_80042914.cpp) */
void phaseCheckAnyUnitOnMap(void* p) {
    Unit* u = ((Group*)lbl_804CB814)[lbl_803CAB38.side].head;
    while (u) {
        s8* xp = &u->x102;
        s8* yp = &u->y103;
        u = u->next;
        if (mapSquareInBounds(lbl_803EC898, *xp, *yp)) return;
    }
    procScriptGotoState(p, 5);
}

/* cursorMoveToLordAtPhaseStart: 3 of 55 words differ (from fn_80042914.cpp) */
void cursorMoveToLordAtPhaseStart(void) {
    if (lbl_803CAB38.side == 0 && !((*gameDataSettingsPtr(&lbl_803CAB38) >> 14) & 1) && lbl_803CAB38.sideOn[lbl_803CAB38.side]) {
        Unit* u = armyFindHeroUnit();
        if (u == 0) u = armyGetFirstUnit(lbl_803CAB38.side);
        if (u && (u->f10c & 0x10000DC) == 0) {
            mapCursorSetTilePos(u->x102, u->y103, &lbl_803CAB38);
        }
    }
}

/* unitsRestoreAllForRestart: 34 of 100 words differ (from fn_80042914.cpp) */
void unitsRestoreAllForRestart(void) {
    u8 m[0x10];
    int i;
    Unit* u;
    u8 t[7] = {0, 5, 7, 8, 9, 0xa, 0xff};
    memset(m, (u8)lbl_804CA0A0, 0xb);
    markAll(m, t);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            if ((u->f10c & 2) && !(u->f10c & 0x100000)) {
                unitDropCarriedPartner(u, u->x102, u->y103, 0);
            }
            FLAGS(u) &= 0xFFFFFF92E688C53EULL;
            unitStatusTimersClearAll(u->x110);
            unitSetHp(u, unitEffectiveMaxHp(u));
            unitTransformUpdate(u, 0);
            unitInitTransformGauge(u);
        }
    }
    warRecordAppend(lbl_803CAB38.x554, lbl_803CAB38.f9c);
    lbl_803CAB38.f12 = 1;
    lbl_803CAB38.side = 0;
}

/* soundFadeOutUnlessFlagSet: 18 of 91 words differ (from fn_80044284.cpp) */
void soundFadeOutUnlessFlagSet(void) {
    const char* n = lbl_80361684 + 0x4d;
    if (!flagGet(&lbl_803CAB38, n)) {
        soundFinishAllVoices(500.0f);
        soundBgmVolumeRamp(0, 1.0f, 500.0f);
        soundEnvVolumeRamp(0, 1.0f, 500.0f);
        soundPlayerRampSet0(0.0f, 500.0f);
        soundPlayerRampSet1(0.0f, 500.0f);
        soundBgmVolumeRamp(6, 1.0f, 250.0f);
        soundEnvVolumeRamp(6, 1.0f, 250.0f);
    }
}

/* mapMainSpawn: 1 of 22 words differ (from fn_80044284.cpp) */
void mapMainSpawn(void* a) {
    Scripts* b = (Scripts*)lbl_80379F58;
    void* p = spriteCreateActive(b->c, a);
    spriteCreateActive(b->b, procCreate(&b->a[0], p));
    gameControllerSetWord60(0x13);
}

/* mapMainResumeFromSuspend: 10 of 51 words differ (from fn_80044284.cpp) */
void mapMainResumeFromSuspend(void* a) {
    void* p = spriteCreateActive(lbl_80379FA8, a);
    procScriptGotoState(p, 4);
    procCreate(lbl_80379F58, p);
    gameControllerSetWord60(0x13);
    mapLoadChapterData(&lbl_803CAB38, (u8*)&lbl_803CAB38 + 0x914);
    saveLoadGameStateFromGlobalStream();
    scale(&lbl_803CAB38);
    cameraSnapFocusAndEye();
    hudPresetPlain(&lbl_803CAB38);
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
    cameraSnapFocusAndEye();
}

/* actionShoveLandingApply: 66 of 84 words differ (from fn_80047164.cpp) */
void actionShoveLandingApply(Act* q, void* proc) {
    u8 b, c;
    int n;
    n = q->f18;
    unitTilePastTarget(q->u1, q->u2, n, &b, &c);
    unitSetTilePosition(q->u2, (s8)b, (s8)c);
    unitMapPositionRefresh(q->u2);
    if (n > 0 && unitN(q->u2)) {
        int i;
        for (i = 0; i < n && unitN(q->u2); i++) {
            Hp* h = &q->u2->h;
            unitStatusSetSlotByIndex(h, 2, hpN(h) - 1);
        }
        if (unitStatusCountActiveSlots(q->u2->x110) == 0 && (q->u2->f10c & 0x10000DC) == 0) {
            battleInitFromTableWithUnit(lbl_803C8E80, q->u2, -1);
            badStatusCancelEffect(proc, 0);
        }
    }
    switch (q->action) {
    case 0x13:
        supportPointsAwardPairAlt(q->u1, q->u2, 4);
        break;
    case 0x14:
        supportPointsAwardPairAlt(q->u1, q->u2, 5);
        break;
    }
}

/* activePlayerBrokenItemShow: 5 of 93 words differ (from fn_80047164.cpp) */
int activePlayerBrokenItemShow(void* proc) {
    char buf[0x80];
    Unit* s0 = (Unit*)lbl_803C8E80;
    Unit* s1 = (Unit*)(lbl_803C8E80 + 0x4a0);
    Unit* s = 0;
    Slot* it;
    u8* d;
    int v, w;
    u16 m;
    if (s0->f4[8] == 0) s = s0;
    if ((*(u32*)(lbl_803C8E80 + 0x15ec) & 5) == 0 && s1->f4[8] == 0) s = s1;
    if (s == 0 || s->s114 == 0 || ((u8*)s)[0x47b] == 0) return 0;
    it = battleUnitSecondSlotPtr(s);
    if (it == 0 || (d = it->data) == 0) return 0;
    if ((u8)(d ? d[0x12] : 0x13) == 0x10) return 0;
    m = d ? *(u16*)(d + 0x16) : 0;
    v = itemSlotNameText(it);
    w = itemSlotNameArticle(it, 1);
    fn_80290D04(buf, 0x80, lbl_803619D0 + 0x6f, w, v, (u8)m + 0x80);
    messageArgSetString(0, buf);
    procReportSpawn(messageTextResolveFormatted(lbl_803619D0 + 0x7a, skillTableHasName(s->x12c, lbl_804CA4DC)), lbl_803619D0 + 0x85, proc, 1);
    return 1;
}

/* battleDownedDropCarried: 4 of 48 words differ (from fn_80047164.cpp) */
int battleDownedDropCarried(void* a) {
    Unit* u = battleDownedCombatant(lbl_803C8E80);
    Unit* v;
    u8 b, c;
    if (u == 0) return 0;
    if (!(u->f10c & 2)) return 0;
    v = u->u3f0;
    unitFindDropTile(v, &b, &c);
    muThrowSpawn(v->f8, v->f8->x102, v->f8->y103, (s8)b, (s8)c, a);
    unitDropCarriedPartner(v, (s8)b, (s8)c, 1);
    return 1;
}

/* tradeNoticeShowSelectedItem: 6 of 34 words differ (from fn_80047164.cpp) */
void tradeNoticeShowSelectedItem(void* a) {
    if (modeIs(lbl_804CB830)) {
        if ((lbl_803EC898 + ((s8)lbl_803CA870.cx + ((s8)lbl_803CA870.cy << 6)))[0x200d] == 0) return;
    }
    tradeItemNotice(cmdItem(), a);
}

/* supportConvoTalkOpen: 14 of 63 words differ (from fn_80047164.cpp) */
void supportConvoTalkOpen(SeqTbl* p) {
    const char* t[4] = {lbl_804CCE88, lbl_804CCE8C, lbl_804CCE90, lbl_804CCE94};
    char buf[0x40];
    int k = unitSupportRankAt(lbl_803CA870.unit, (s8)unitSupportIndexOfUnit(lbl_803CA870.unit, lbl_803CA870.unit2));
    Unit* b = lbl_803CA870.unit2;
    Unit* a = lbl_803CA870.unit;
    s8 x = unitSupportIndexOfUnit(a, b);
    s8 y = unitSupportIndexOfUnit(b, a);
    strcpy(buf, *(char**)((u8*)&((Seq*)(p->base + y * 0xc * (p->n + 1)))[x] + 0x10));
    fn_80291110(buf, t[k]);
    messageArgSetString(0, personDisplayName(lbl_803CA870.unit2->ec));
    talkOpenById(buf, p);
}

/* supportConvoSecondTalkShow: 16 of 62 words differ (from fn_80047164.cpp) */
void supportConvoSecondTalkShow(SeqTbl* p) {
    const char* t[4] = {lbl_804CCE88, lbl_804CCE8C, lbl_804CCE90, lbl_804CCE94};
    char buf[0x40];
    int k = unitSupportRankAt(lbl_803CA870.unit2, (s8)unitSupportIndexOfUnit(lbl_803CA870.unit2, lbl_803CA870.unit));
    Unit* b = lbl_803CA870.unit2;
    Unit* a = lbl_803CA870.unit;
    s8 x = unitSupportIndexOfUnit(a, b);
    s8 y = unitSupportIndexOfUnit(b, a);
    strcpy(buf, *(char**)((u8*)&((Seq*)(p->base + x * 0xc * (p->n + 1)))[y] + 0x14));
    fn_80291110(buf, t[k]);
    messageArgSetString(0, personDisplayName(lbl_803CA870.unit->ec));
    talkWindowResetForMessage(buf);
}

/* unitItemAddWithFlags: 12 of 110 words differ (from fn_8004A70C.cpp) */
void unitItemAddWithFlags(Unit* u, Slot* s, void* proc) {
    Slot* p;
    s->f80 = 0;
    s->f40 = 0;
    s->f08 = 0;
    s->f04 = 0;
    if (u->f4[8] == 1) {
        p = (Slot*)u;
        if (LOCKED((Slot*)((u8*)p + 0x1bc))) goto skip;
        p = (Slot*)((u8*)p + 0x1e4);
        if (LOCKED(p)) goto skip;
        if (LOCKED(p + 1)) goto skip;
        if (LOCKED(p + 2)) goto skip;
        if (LOCKED(p + 3)) goto skip;
        if (LOCKED(p + 4)) goto skip;
        if (LOCKED(p + 5)) goto skip;
        s->f40 = 1;
    }
skip:
    if (unitAddItemAndEquip(u, s)) {
        if (u->f4[8] != 1) {
            getItemPlayerNotice(s, proc, u);
        } else {
            getItemEnemyNotice(s, proc, u);
        }
    } else {
        switch (u->f4[8]) {
        case 0:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
            lbl_804CB3D8 = u;
            itemSlotAssign(&lbl_803CAAE0, s);
            spriteCreateActive(lbl_8037B428, proc);
            break;
        }
    }
}

/* skillEditRemoveSkill: 5 of 41 words differ (from fn_8004A70C.cpp) */
void skillEditRemoveSkill(void* proc) {
    Item a;
    Item b;
    Unit* u = lbl_804CB3E0;
    void* d;
    skillTableRemoveKey(u->x12c, lbl_804CB3E8);
    d = skillGetItem(lbl_804CB3E8);
    if (d) {
        itemSlotClearReturnSelf(&a);
        itemSlotInit(&a, d);
        itemSlotCopyFull(&b, &a);
        unitItemAddWithFlags(u, (Slot*)&b, proc);
        itemSlotDtor(&b, -1);
        itemSlotDtor(&a, -1);
    }
}

/* skillTableLearnWithPopup: 26 of 98 words differ (from fn_8004A70C.cpp) */
void skillTableLearnWithPopup(Unit* u, void* proc) {
    int i;
    int f;
    if (u == 0) return;
    if (skillTableCountRestricted(u->x12c) <= 6 && unitSkillCapacityMax(u) - skillTableCapacityUsed(u->x12c) >= 0) {
        skillTableCompact(u->x12c);
        return;
    }
    f = 0;
    for (i = 0; i < 18; i++) {
        SkillEnt* e = (SkillEnt*)((u8*)u + i * 8 + 0x12c);
        if (e && e->d && e->d[0x1f] && !(e->b5 & 1)) {
            f = 1;
            break;
        }
    }
    if (f) {
        lbl_804CB3E8 = 0;
        lbl_804CB3E0 = u;
        procScriptGotoState(spriteCreateActive(lbl_8037B490, proc), 10);
    } else {
        skillTableCompact(u->x12c);
    }
}

/* chantTargetStep: best 29 of 118 words with hill-climbed declarations, all register choices. Same body as blissSongPrepare, sorrowSongPrepare, valiantSongPrepare, fullRecoverSongPrepare. */
void chantTargetStep(Act* q, void* proc) {
    s8 cx = q->cx;
    s8 cy = q->cy;
    s8 x = q->x;
    s8 y = q->y;
    switch (lbl_803CA870.action) {
    case 0x12:
        pairListInit(lbl_803E7320);
        recordListAppendInit(lbl_803E7320, x, y, q->u2->fc, 0);
        battleInitDuelFromTemplates(lbl_803C8E80, q->u1, q->u2);
        break;
    case 0x40: {
        Cell buf[3];
        Cell* c;
        Cell* e;
        adjacentDispatchOwnTeamFlagged(q->u1);
        c = recordListFindByPair(lbl_803E7320, x, y);
        buf[0] = *c;
        e = &buf[1];
        c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            *e = *c;
            e++;
        }
        e->a = -1;
        pairListInit(lbl_803E7320);
        for (e = buf; e->a >= 0; e++) {
            recordListAppendInit(lbl_803E7320, e->a, e->b, e->c, e->d);
        }
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    }
    case 0x2c:
        adjacentDispatchOwnTeamFlagged(q->u1);
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    }
    battleActionPrepare(lbl_803C8E80);
    chantEffect(proc, chantBattleSetupAndEffect);
}
