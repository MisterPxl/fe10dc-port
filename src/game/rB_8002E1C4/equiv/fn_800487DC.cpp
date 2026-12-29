#include "game/names.h"
/* EQUIVALENT (register-only, round 19): the five staff/command action starters, one body with
   different action codes, prepare call and callback. From wip/fn_800487DC.cpp with `e = buf; e++;`
   (the original computes &buf[1] late, as an increment). */
#include "game/rT_80026898/types.h"
/* Staff action starters: one body, five action codes. */
#pragma use_lmw_stmw on
extern "C" {
void pairListInit(void*);
#if TARGET_PC
FE10_PROTO void recordListAppendInit(void*, int, int, int, p32arg);
#else
void recordListAppendInit(void*, int, int, int, u32);
#endif
Cell* recordListFindByPair(void*, int, int);
void adjacentDispatchOwnTeamFlagged(Unit*);
void adjacentDispatchFriendly(Unit*);
void adjacentScanHostileNonBossAlt(Unit*);
void valiantTargetsScan(Unit*);
void adjacentScanFriendlyHurtOrStatus(Unit*);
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
static inline void set(Cell* e, s8 a, s8 b, u8 c, u32 d) { e->a = a; e->b = b; e->c = c; e->d = d; }
void chantTargetStep(Act* q, void* proc) {
    Cell buf[3];
/*P*/
    s8 y;
    s8 cy;
    s8 x;
    s8 cx;
    Cell* c;
    Cell* e;
    Cell* e2;
/*E*/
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
        set(&buf[0], c->a, c->b, c->c, c->d);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            set(e, c->a, c->b, c->c, c->d);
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
void blissSongPrepare(Act* q, void* proc) {
    Cell buf[3];
/*P*/
    s8 y;
    s8 cy;
    s8 x;
    s8 cx;
    Cell* c;
    Cell* e;
    Cell* e2;
/*E*/
    cx = q->cx;
    cy = q->cy;
    x = q->x;
    y = q->y;
    switch (lbl_803CA870.action) {
    case 0x42:
        pairListInit(lbl_803E7320);
        recordListAppendInit(lbl_803E7320, x, y, q->u2->fc, 0);
        battleInitDuelFromTemplates(lbl_803C8E80, q->u1, q->u2);
        break;
    case 0x43:
        adjacentDispatchFriendly(q->u1);
        c = recordListFindByPair(lbl_803E7320, x, y);
        set(&buf[0], c->a, c->b, c->c, c->d);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            set(e, c->a, c->b, c->c, c->d);
            e++;
        }
        e->a = -1;
        pairListInit(lbl_803E7320);
        for (e2 = buf; e2->a >= 0; e2++) {
            recordListAppendInit(lbl_803E7320, e2->a, (s8)*(u8*)&e2->b, e2->c, e2->d);
        }
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    case 0x44:
        adjacentDispatchFriendly(q->u1);
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    }
    battleActionPrepare(lbl_803C8E80);
    blissEffect(proc, blissSongApply);
}
void sorrowSongPrepare(Act* q, void* proc) {
    Cell buf[3];
/*P*/
    s8 y;
    s8 cy;
    s8 x;
    s8 cx;
    Cell* c;
    Cell* e;
    Cell* e2;
/*E*/
    cx = q->cx;
    cy = q->cy;
    x = q->x;
    y = q->y;
    switch (lbl_803CA870.action) {
    case 0x45:
        pairListInit(lbl_803E7320);
        recordListAppendInit(lbl_803E7320, x, y, q->u2->fc, 0);
        battleInitDuelFromTemplates(lbl_803C8E80, q->u1, q->u2);
        break;
    case 0x46:
        adjacentScanHostileNonBossAlt(q->u1);
        c = recordListFindByPair(lbl_803E7320, x, y);
        set(&buf[0], c->a, c->b, c->c, c->d);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            set(e, c->a, c->b, c->c, c->d);
            e++;
        }
        e->a = -1;
        pairListInit(lbl_803E7320);
        for (e2 = buf; e2->a >= 0; e2++) {
            recordListAppendInit(lbl_803E7320, e2->a, (s8)*(u8*)&e2->b, e2->c, e2->d);
        }
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    case 0x47:
        adjacentScanHostileNonBossAlt(q->u1);
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    }
    battleActionPrepare(lbl_803C8E80);
    sorrowEffect(proc, sorrowSongApply);
}
void valiantSongPrepare(Act* q, void* proc) {
    Cell buf[3];
/*P*/
    s8 y;
    s8 cy;
    s8 x;
    s8 cx;
    Cell* c;
    Cell* e;
    Cell* e2;
/*E*/
    cx = q->cx;
    cy = q->cy;
    x = q->x;
    y = q->y;
    switch (lbl_803CA870.action) {
    case 0x48:
        pairListInit(lbl_803E7320);
        recordListAppendInit(lbl_803E7320, x, y, q->u2->fc, 0);
        battleInitDuelFromTemplates(lbl_803C8E80, q->u1, q->u2);
        break;
    case 0x49:
        valiantTargetsScan(q->u1);
        c = recordListFindByPair(lbl_803E7320, x, y);
        set(&buf[0], c->a, c->b, c->c, c->d);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            set(e, c->a, c->b, c->c, c->d);
            e++;
        }
        e->a = -1;
        pairListInit(lbl_803E7320);
        for (e2 = buf; e2->a >= 0; e2++) {
            recordListAppendInit(lbl_803E7320, e2->a, (s8)*(u8*)&e2->b, e2->c, e2->d);
        }
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    case 0x4a:
        valiantTargetsScan(q->u1);
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    }
    battleActionPrepare(lbl_803C8E80);
    braveEffect(proc, valiantSongApply);
}
void fullRecoverSongPrepare(Act* q, void* proc) {
    Cell buf[3];
/*P*/
    s8 y;
    s8 cy;
    s8 x;
    s8 cx;
    Cell* c;
    Cell* e;
    Cell* e2;
/*E*/
    cx = q->cx;
    cy = q->cy;
    x = q->x;
    y = q->y;
    switch (lbl_803CA870.action) {
    case 0x4b:
        pairListInit(lbl_803E7320);
        recordListAppendInit(lbl_803E7320, x, y, q->u2->fc, 0);
        battleInitDuelFromTemplates(lbl_803C8E80, q->u1, q->u2);
        break;
    case 0x4c:
        adjacentScanFriendlyHurtOrStatus(q->u1);
        c = recordListFindByPair(lbl_803E7320, x, y);
        set(&buf[0], c->a, c->b, c->c, c->d);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            set(e, c->a, c->b, c->c, c->d);
            e++;
        }
        e->a = -1;
        pairListInit(lbl_803E7320);
        for (e2 = buf; e2->a >= 0; e2++) {
            recordListAppendInit(lbl_803E7320, e2->a, (s8)*(u8*)&e2->b, e2->c, e2->d);
        }
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    case 0x4d:
        adjacentScanFriendlyHurtOrStatus(q->u1);
        battleInitFromTableWithUnit(lbl_803C8E80, q->u1, -1);
        break;
    }
    battleActionPrepare(lbl_803C8E80);
    useSceneHealStaffCallback(proc, fullRecoverSongApply);
}
}
