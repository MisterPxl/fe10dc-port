#include "game/names.h"
/* The five staff/command action starters (chantTargetStep, blissSongPrepare, sorrowSongPrepare, valiantSongPrepare,
   fullRecoverSongPrepare): one body with different action codes, prepare call and callback. Each body is a
   static inline taking the action proc; the cell copy is the cp() inline. */
#include "game/rT_80026898/types.h"
/* Staff action starters: one body, five action codes. */
#pragma use_lmw_stmw on
extern "C" {
void pairListInit(void*);
void recordListAppendInit(void*, int, int, int, u32);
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
/* Copy of a cell's position, flags and data (orig: reads a, d, c, b; stores a, b, c, d). */
static inline void cp(Cell* e, Cell* o) {
    s8 oa;
    s8 ob;
    u8 oc;
    u32 od;

    oa = o->a;
    od = o->d;
    oc = o->c;
    ob = o->b;

    e->a = oa;
    e->b = ob;
    e->c = oc;
    e->d = od;
}
static inline void run0(Act* q) {
    Cell* e;
    Cell* e2;
    s8 y;
    Cell buf[3];
    Cell* c;
    s8 x;
    s8 cy;
    s8 cx;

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
        cp(&buf[0], c);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            cp(e, c);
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
}
void chantTargetStep(Act* q, void* proc) {
    run0(q);
    battleActionPrepare(lbl_803C8E80);
    chantEffect(proc, chantBattleSetupAndEffect);
}
static inline void run1(Act* q) {
    Cell* e;
    Cell* e2;
    s8 y;
    Cell buf[3];
    Cell* c;
    s8 x;
    s8 cy;
    s8 cx;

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
        cp(&buf[0], c);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            cp(e, c);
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
}
void blissSongPrepare(Act* q, void* proc) {
    run1(q);
    battleActionPrepare(lbl_803C8E80);
    blissEffect(proc, blissSongApply);
}
static inline void run2(Act* q) {
    Cell* e;
    Cell* e2;
    s8 y;
    Cell buf[3];
    Cell* c;
    s8 x;
    s8 cy;
    s8 cx;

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
        cp(&buf[0], c);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            cp(e, c);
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
}
void sorrowSongPrepare(Act* q, void* proc) {
    run2(q);
    battleActionPrepare(lbl_803C8E80);
    sorrowEffect(proc, sorrowSongApply);
}
static inline void run3(Act* q) {
    Cell* e;
    Cell* e2;
    s8 y;
    Cell buf[3];
    Cell* c;
    s8 x;
    s8 cy;
    s8 cx;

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
        cp(&buf[0], c);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            cp(e, c);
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
}
void valiantSongPrepare(Act* q, void* proc) {
    run3(q);
    battleActionPrepare(lbl_803C8E80);
    braveEffect(proc, valiantSongApply);
}
static inline void run4(Act* q) {
    Cell* e;
    Cell* e2;
    s8 y;
    Cell buf[3];
    Cell* c;
    s8 x;
    s8 cy;
    s8 cx;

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
        cp(&buf[0], c);
e = buf; e++; c = recordListFindByPair(lbl_803E7320, (s8)(cx * 2 - x), (s8)(cy * 2 - y));
        if (c) {
            cp(e, c);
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
}
void fullRecoverSongPrepare(Act* q, void* proc) {
    run4(q);
    battleActionPrepare(lbl_803C8E80);
    useSceneHealStaffCallback(proc, fullRecoverSongApply);
}
}
