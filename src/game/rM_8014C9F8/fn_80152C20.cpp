#include "game/names.h"
/* AI: pick the best attack over items and targets; 80152C20, 80153070, 801534C0. */
#include "game/rM_8014C9F8/ai.h"

extern "C" {

extern int armyRelation(void*, void*);
extern int aiPickActionTile(Unit*, AiBest*, void*);

#pragma use_lmw_stmw on
u8 aiSearchAttack(Filter* f, void* arg, int act) {
    Inv* p;
    Unit* u = lbl_803CA870.unit;
    AiBest best;
    AiBest cur;
    int k;
    u8 tbl[0xC];
    int r;
    int d;
    Map* m = &lbl_803EC898;
    actionStateSet(&lbl_803CA870, act);
    memset(&best, 0, 0x10);
    best.score = 0x80000000;
    best.t = NULL;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + (u->y << 6)] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    memset(&cur, 0, 0x10);
    p = u->inv;
    for (k = 0; k < 7; k++, p++) {
        if (p == NULL || p->item == NULL) {
            break;
        }
        if (unitCanUseWeaponItem(u, p->item)) {
            int i;
            cur.item = k;
            armyRelationTableBuild(tbl, 1);
            for (i = 1; i <= 0xFE; i++) {
                Unit* v = UnitGet(i);
                if (v->person && tbl[v->team[8]] && f->check(v)) {
                    d = fn_8028DB44(u->x - v->x) + fn_8028DB44(u->y - v->y);
                    if (p->item != NULL) {
                        r = (u8)itemMaxRangeWithSkill(p->item, u);
                    } else {
                        r = 0;
                    }
                    int rg = (s8)unitEffectiveMovement(u);
                    if (d <= rg + r && !(v->flags10C & 0x10000DC) && !MapOutU(&lbl_803EC898, v) && unitPairNotInRelationList(u, v)) {
                        int b;
                        if (p->item != NULL) {
                            r = (u8)itemMaxRangeWithSkill(p->item, u);
                        } else {
                            r = 0;
                        }
                        if (p->item != NULL) {
                            b = (u8)itemMinRangeBase(p->item, u);
                        } else {
                            b = 0;
                        }
                        aiMarkAttackDiamond(v->x, v->y, b, r, 7);
                        cur.t = v;
                        if (aiPickActionTile(u, &cur, arg)) {
                            if (aiModeFlag1Set()) {
#if TARGET_PC
                                if (fe10_ld32(aiActiveSeqRecordGet() + 0x14) & 0x100) {
#else
                                if (*(u32*)(aiActiveSeqRecordGet() + 0x14) & 0x100) {
#endif
                                    if (!(cur.fl & 8)) goto P;
                                    continue;
                                }
                            } else if (aiVersusModeActive() && (cur.fl & 8)) {
                                continue;
                            }
                            P:
                            if (cur.score > best.score) {
                                best = cur;
                            }
                        }
                    }
                }
            }
        }
    }
    if (best.t != NULL) {
        if (best.item < 7) {
            unitEquipItem(u, best.item);
            best.item = 0;
        }
        aiStartMove(lbl_803CA870.action, (s8)best.x, (s8)best.y, best.t, (s8)*(u8*)&best.t->x, best.t->y, (s8)best.item, 0, 0);
        u->b3BC |= best.fl;
        u->h3BE = best.score;
    }
    return lbl_804183F0.done;
}
extern int aiPickActionTileNear(Unit*, AiBest*, void*);

#pragma use_lmw_stmw on
u8 aiSearchAttackNear(Filter* f, void* arg, int act) {
    Inv* p;
    Unit* u = lbl_803CA870.unit;
    AiBest best;
    AiBest cur;
    int k;
    u8 tbl[0xC];
    int r;
    int d;
    Map* m = &lbl_803EC898;
    actionStateSet(&lbl_803CA870, act);
    memset(&best, 0, 0x10);
    best.score = 0x80000000;
    best.t = NULL;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + (u->y << 6)] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    memset(&cur, 0, 0x10);
    p = u->inv;
    for (k = 0; k < 7; k++, p++) {
        if (p == NULL || p->item == NULL) {
            break;
        }
        if (unitCanUseWeaponItem(u, p->item)) {
            int i;
            cur.item = k;
            armyRelationTableBuild(tbl, 1);
            for (i = 1; i <= 0xFE; i++) {
                Unit* v = UnitGet(i);
                if (v->person && tbl[v->team[8]] && f->check(v)) {
                    d = fn_8028DB44(u->x - v->x) + fn_8028DB44(u->y - v->y);
                    if (p->item != NULL) {
                        r = (u8)itemMaxRangeWithSkill(p->item, u);
                    } else {
                        r = 0;
                    }
                    int rg = (s8)unitEffectiveMovement(u);
                    if (d <= rg + r && !(v->flags10C & 0x10000DC) && !MapOutU(&lbl_803EC898, v) && unitPairNotInRelationList(u, v)) {
                        int b;
                        if (p->item != NULL) {
                            r = (u8)itemMaxRangeWithSkill(p->item, u);
                        } else {
                            r = 0;
                        }
                        if (p->item != NULL) {
                            b = (u8)itemMinRangeBase(p->item, u);
                        } else {
                            b = 0;
                        }
                        aiMarkAttackDiamond(v->x, v->y, b, r, 7);
                        cur.t = v;
                        if (aiPickActionTileNear(u, &cur, arg)) {
                            if (aiModeFlag1Set()) {
#if TARGET_PC
                                if (fe10_ld32(aiActiveSeqRecordGet() + 0x14) & 0x100) {
#else
                                if (*(u32*)(aiActiveSeqRecordGet() + 0x14) & 0x100) {
#endif
                                    if (!(cur.fl & 8)) goto P;
                                    continue;
                                }
                            } else if (aiVersusModeActive() && (cur.fl & 8)) {
                                continue;
                            }
                            P:
                            if (cur.score > best.score) {
                                best = cur;
                            }
                        }
                    }
                }
            }
        }
    }
    if (best.t != NULL) {
        if (best.item < 7) {
            unitEquipItem(u, best.item);
            best.item = 0;
        }
        aiStartMove(lbl_803CA870.action, (s8)best.x, (s8)best.y, best.t, (s8)*(u8*)&best.t->x, best.t->y, (s8)best.item, 0, 0);
        u->b3BC |= best.fl;
        u->h3BE = best.score;
    }
    return lbl_804183F0.done;
}
extern int aiPickActionTileFar(Unit*, AiBest*, void*);

#pragma use_lmw_stmw on
u8 aiSearchAttackFar(Filter* f, void* arg, int act) {
    Inv* p;
    Unit* u = lbl_803CA870.unit;
    AiBest best;
    AiBest cur;
    int k;
    u8 tbl[0xC];
    int r;
    int d;
    Map* m = &lbl_803EC898;
    actionStateSet(&lbl_803CA870, act);
    memset(&best, 0, 0x10);
    best.score = 0x80000000;
    best.t = NULL;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + (u->y << 6)] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    memset(&cur, 0, 0x10);
    p = u->inv;
    for (k = 0; k < 7; k++, p++) {
        if (p == NULL || p->item != NULL) {
            break;
        }
        if (unitCanUseWeaponItem(u, p->item)) {
            int i;
            cur.item = k;
            armyRelationTableBuild(tbl, 1);
            for (i = 1; i <= 0xFE; i++) {
                Unit* v = UnitGet(i);
                if (v->person && tbl[v->team[8]] && f->check(v)) {
                    d = fn_8028DB44(u->x - v->x) + fn_8028DB44(u->y - v->y);
                    if (p->item != NULL) {
                        r = (u8)itemMaxRangeWithSkill(p->item, u);
                    } else {
                        r = 0;
                    }
                    int rg = (s8)unitEffectiveMovement(u);
                    if (d <= rg + r && !(v->flags10C & 0x10000DC) && !MapOutU(&lbl_803EC898, v) && unitPairNotInRelationList(u, v)) {
                        int b;
                        if (p->item != NULL) {
                            r = (u8)itemMaxRangeWithSkill(p->item, u);
                        } else {
                            r = 0;
                        }
                        if (p->item != NULL) {
                            b = (u8)itemMinRangeBase(p->item, u);
                        } else {
                            b = 0;
                        }
                        aiMarkAttackDiamond(v->x, v->y, b, r, 7);
                        cur.t = v;
                        if (aiPickActionTileFar(u, &cur, arg)) {
                            if (aiModeFlag1Set()) {
#if TARGET_PC
                                if (fe10_ld32(aiActiveSeqRecordGet() + 0x14) & 0x100) {
#else
                                if (*(u32*)(aiActiveSeqRecordGet() + 0x14) & 0x100) {
#endif
                                    if (!(cur.fl & 8)) goto P;
                                    continue;
                                }
                            } else if (aiVersusModeActive() && (cur.fl & 8)) {
                                continue;
                            }
                            P:
                            if (cur.score > best.score) {
                                best = cur;
                            }
                        }
                    }
                }
            }
        }
    }
    if (best.t != NULL) {
        if (best.item < 7) {
            unitEquipItem(u, best.item);
            best.item = 0;
        }
        aiStartMove(lbl_803CA870.action, (s8)best.x, (s8)best.y, best.t, (s8)*(u8*)&best.t->x, best.t->y, (s8)best.item, 0, 0);
        u->b3BC |= best.fl;
        u->h3BE = best.score;
    }
    return lbl_804183F0.done;
}

static inline void Fn2Init(Fn2* f, Unit* u) {
    f->vt = lbl_80387338;
    f->u = u;
}

static inline BOOL SameSide(Unit* a, Unit* b) {
    return (u8)armyRelation(a->team, b->team) == 1;
}

#if TARGET_PC   /* host layout like its only writer, aiSearchBestShootTileByReach's Sc {vt, t1, u, cur}: the
                   RangeFunctor visitors (rB fn_800392FC.cpp) are clang classes with an 8-byte vptr */
struct Reach {
    void* vt;
    AiBest* a;
    Unit* u;
    AiBest* b;
};
#else
struct Reach {
    u8 pad0[4];
    AiBest* a;   /* 0x4 */
    Unit* u;     /* 0x8 */
    AiBest* b;   /* 0xC */
};
#endif

#pragma use_lmw_stmw off
BOOL aiTargetInReach(Unit* u, Unit* v, u8** item) {
    int d = fn_8028DB44(u->x - v->x) + fn_8028DB44(u->y - v->y);
    int r;
#if TARGET_PC   /* item slot: 32-bit data pointer */
    u8* it = (u8*)fe10_p32(*(u32*)item);
    r = it != NULL ? (u8)itemMaxRangeWithSkill(it, u) : 0;
#else
    if (*item != NULL) {
        r = (u8)itemMaxRangeWithSkill(*item, u);
    } else {
        r = 0;
    }
#endif
    int rg = (s8)unitEffectiveMovement(u);
    return d <= rg + r;
}

#pragma use_lmw_stmw off
void aiMarkAttackRange(Unit* u, Unit* v, u8** item) {
    int r;
    int b;
#if TARGET_PC   /* item slot: 32-bit data pointer */
    u8* it = (u8*)fe10_p32(*(u32*)item);
    r = it != NULL ? (u8)itemMaxRangeWithSkill(it, u) : 0;
    b = it != NULL ? (u8)itemMinRangeBase(it, u) : 0;
#else
    if (*item != NULL) {
        r = (u8)itemMaxRangeWithSkill(*item, u);
    } else {
        r = 0;
    }
    if (*item != NULL) {
        b = (u8)itemMinRangeBase(*item, u);
    } else {
        b = 0;
    }
#endif
    aiMarkAttackDiamond(v->x, v->y, b, r, 7);
}

extern int aiScoreTile(Unit*, AiBest*, void*);
extern u8 lbl_803E7320[];
#if TARGET_PC
extern FE10_PROTO void recordListAppendInit(void*, int, int, u8, p32arg);
#else
extern void recordListAppendInit(void*, int, int, u8, int);
#endif
extern u8* recordListFindByPair(void*, int, int);
extern void neighbourUnitsOpenVisit(void*, int, int);

#pragma use_lmw_stmw off
void aiTileScoreAccumulate(Reach* r, Unit* v) {
    BOOL same = SameSide(r->u, v);
    AiBest t;
    Fn2 f;
    memset(&t, 0, 0x10);
    t.x = r->a->x;
    t.y = r->a->y;
    t.t = v;
    t.item = r->b->item;
    Fn2Init(&f, r->u);
    if (aiScoreTile(r->u, &t, &f)) {
        if (same) {
            r->b->score += t.score;
        } else {
            r->b->score -= t.score;
        }
    }
}

#if TARGET_PC
struct Vis {
    void* vt;
    Filter* f;  /* 0x4 */
    s8 x;       /* 0x8 */
    s8 y;       uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int visit(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
};
#else
struct Vis {
    void* vt;
    Filter* f;  /* 0x4 */
    s8 x;       /* 0x8 */
    s8 y;       /* 0x9 */
    virtual int visit(Unit*);
};
#endif

#pragma use_lmw_stmw off
void aiTackleTileVisit(Vis* p, Unit* v) {
    if (SameSide(lbl_803CA870.unit, v) && !p->f->check(v)) {
        return;
    }
    recordListAppendInit(lbl_803E7320, v->x, (s8)*(u8*)&v->y, ((u8*)v)[0xFC], 0);
}

#pragma use_lmw_stmw off
void aiTargetCallbackConsiderUnit(Vis* p, Unit* v) {
    if (unitPairNotInRelationList(lbl_803CA870.unit, v) && p->f->check(v)) {
        u8* e = recordListFindByPair(lbl_803E7320, p->x, (s8)*(u8*)&p->y);
        if (e == NULL) {
            recordListAppendInit(lbl_803E7320, p->x, (s8)*(u8*)&p->y, 0, 1);
        } else {
            int n = *(int*)(e + 4) + 1;
            s8 y = p->y;
            s8 x = p->x;
            e[0] = x;
            e[1] = y;
            e[2] = 0;
            *(int*)(e + 4) = n;
        }
    }
}

#pragma use_lmw_stmw off
void aiTargetCallbackConsiderUnitAlt(Vis* p, Unit* v) {
    if (unitPairNotInRelationList(lbl_803CA870.unit, v) && p->f->check(v)) {
        recordListAppendInit(lbl_803E7320, v->x, (s8)*(u8*)&v->y, ((u8*)v)[0xFC], 0);
    }
}

extern u8* mapCellTerrainRecord(Map*, int, int);
extern int skillTableHasName(void*, void*);
extern char* lbl_804CA500;
extern int aiThreatValueAtTile(int, int);
extern int surroundingsScore(Unit*, int, int, int);
extern s8 lbl_8036A090[];
static inline u32 IsFoeT(Unit* a, Unit* b) { return (u8)armyRelation(a->team, b->team) == 1; }

static inline int Terrain(Unit* u, u8* t) {
    int a;
    if (skillTableHasName((u8*)u + 0x12C, lbl_804CA500)) {
#if TARGET_PC
        s8* s = ((s8*)fe10_p32(fe10_ld32(t + 8)));   /* TerrainData: big-endian */
#else
        s8* s = *(s8**)(t + 8);
#endif
        a = s[3] + s[4];
        a += s[5];
        a += (u8)s[6];
    } else {
#if TARGET_PC
        s8* s = ((s8*)fe10_p32(fe10_ld32(t + 8)));   /* TerrainData: big-endian */
#else
        s8* s = *(s8**)(t + 8);
#endif
        a = s[0] + s[1];
        a += s[2];
        a += (u8)s[6];
    }
    return a;
}

#pragma use_lmw_stmw off
int aiTileBonusHalfThunk(Unit* u, s8 x, s8 y) {
    u8* t = mapCellTerrainRecord(&lbl_803EC898, x, y);
    int h = Terrain(u, t) >> 1;
    return h;
}

/* from fn_80152C20.cpp */
extern s8 lbl_8036A090[];
extern s8 lbl_8036A0DC[];
extern void neighbourUnitsOpenVisit(void*, int, int);
#if TARGET_PC
extern FE10_PROTO int aiExpectedDamage(Unit*, Unit*, ptr32<const void>, int);
#else
extern int aiExpectedDamage(Unit*, Unit*, void*, int);
#endif
static inline int TerrainH(Unit* u, u8* t) { return Terrain(u, t) >> 1; }
#pragma use_lmw_stmw on
int surroundingsScore(Unit* u, int x, int y, int k) {
    int r = 0;
    s8* p;
    for (p = lbl_8036A090; *p != 0x7F; p += 3) {
        BOOL out;
        s16 tx = x + p[0];
        out = 0;
        s16 ty = y + p[1];
        if (tx < lbl_803EC898.x0 || lbl_803EC898.x1 - 1 < tx || ty < lbl_803EC898.y0 || lbl_803EC898.y1 - 1 < ty) {
            out = 1;
        }
        if (!out && lbl_803EC898.ter[0][(s8)tx + (s8)ty * 0x40] != 0) {
            if (IsFoeT(u, UnitGet(lbl_803EC898.ter[0][(s8)tx + (s8)ty * 0x40])) == 1) {
                r -= p[2];
            } else {
                r += p[2];
            }
        }
    }
    return r;
}
extern u8 lbl_803C8E80[];
extern s8 lbl_8036A0DC[];
extern char* lbl_804CA4D8;
extern void neighbourUnitsOpenVisit(void*, int, int);
#if TARGET_PC
extern FE10_PROTO int aiExpectedDamage(Unit*, Unit*, ptr32<const void>, int);
#else
extern int aiExpectedDamage(Unit*, Unit*, void*, int);
#endif
#pragma use_lmw_stmw off
void aiTargetCallbackSetTile(Vis* p, s8 x, s8 y) {
    p->x = x;
    p->y = y;
    if (lbl_803EC898.ter[0][x + y * 0x40] != 0) {
        ((Filter*)p)->check(UnitGet(lbl_803EC898.ter[0][x + y * 0x40]));
    }
    neighbourUnitsOpenVisit(p, x, y);
}

#pragma use_lmw_stmw off
int aiTargetTypeScore(u8* w) {
    u8* b = lbl_803C8E80;
    int r = 0;
#if TARGET_PC
    u16 f = *(u16*)(((u8*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(b + 0x890))) + 0xF0))) + 0xEE);
#else
    u16 f = *(u16*)(*(u8**)(*(u8**)(b + 0x890) + 0xF0) + 0xEE);
#endif
    if (f & 1) {
        r = (s8)w[0xE];
    }
    if (f & 2) {
        r += (s8)w[0xF];
    }
    if (f & 4) {
        r += (s8)w[0x10];
    }
    if (f & 8) {
        r += (s8)w[0x11];
    }
    if (f & 0x10) {
        r += (s8)w[0x12];
    }
    if (f & 0x20) {
        r += (s8)w[0x13];
    }
    if (f & 0x40) {
        r += (s8)w[0x14];
    }
    if (f & 0x80) {
        r += (s8)w[0x15];
    }
    if (f & 0x100) {
        r += (s8)w[0x16];
    }
    if ((f & 0x400) || skillTableHasName(b + 0x5CC, lbl_804CA4D8)) {
        r += (s8)w[0x17];
    }
    return 0.03125f * ((f32)r * (f32)(s8)w[8]);
}

#pragma use_lmw_stmw on

}
