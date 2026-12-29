#include "game/names.h"
#include "game/rT_80026898/types.h"
/* Staff action starters: one body, five action codes. */
#pragma use_lmw_stmw on
extern "C" {
void pairListInit(void*);
void recordListAppendInit(void*, int, int, int, u32);
Cell* recordListFindByPair(void*, int, int);
void adjacentDispatchOwnTeamFlagged(Unit*);
void battleInitDuelFromTemplates(void*, Unit*, Unit*);
void battleInitFromTableWithUnit(void*, Unit*, int);
void battleActionPrepare(void*);
void chantBattleSetupAndEffect(void*);
void chantEffect(void*, void (*)(void*));
void blissSongApply(void*);
void blissEffect(void*, void (*)(void*));
void sorrowSongApply(void*);
void sorrowEffect(void*, void (*)(void*));
void valiantSongApply(void*);
void braveEffect(void*, void (*)(void*));
void fullRecoverSongApply(void*);
void useSceneHealStaffCallback(void*, void (*)(void*));
void chantTargetStep(Act* q, void* proc) {
    Cell buf[3];
    s8 cx;
    s8 cy;
    s8 x;
    s8 y;
    Cell* c;
    Cell* e;
    Cell* e2;
    cx = q->cx;
    cy = q->cy;
    x = q->x;
    y = q->y;
    switch (lbl_803CA870.action) {
    case 0x12:
        pairListInit(lbl_803E7320);
        recordListAppendInit(lbl_803E7320, x, y, q->u2->fc, 0);
        battleInitDuelFromTemplates(lbl_803C8E80, q->u1, q->u2);
        break;
    case 0x40:
        adjacentDispatchOwnTeamFlagged(q->u1);
        c = recordListFindByPair(lbl_803E7320, x, y);
{ u32 od; u8 oc; s8 ob; s8 oa; od = c->d; oc = c->c; ob = c->b; oa = c->a; buf[0].b = ob; buf[0].a = oa; buf[0].c = oc; buf[0].d = od; }
        e = &buf[1];
        c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
{ u32 od; u8 oc; s8 ob; s8 oa; od = c->d; oc = c->c; ob = c->b; oa = c->a; (*e).b = ob; (*e).a = oa; (*e).c = oc; (*e).d = od; }
            e++;
        }
        e->a = -1;
        pairListInit(lbl_803E7320);
        for (e2 = buf; e2->a >= 0; e2++) {
            recordListAppendInit(lbl_803E7320, e2->a, (s8)*(u8*)&e2->b, e2->c, e2->d);
        }
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    case 0x2c:
        adjacentDispatchOwnTeamFlagged(q->u1);
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    }
    battleActionPrepare(lbl_803C8E80);
    chantEffect(proc, chantBattleSetupAndEffect);
}
}
