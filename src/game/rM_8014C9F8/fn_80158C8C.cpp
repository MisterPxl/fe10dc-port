#include "game/names.h"
/* AI script: per-command handlers, table at lbl_804CB8B8. 80158C8C.. */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

#if TARGET_PC   /* AI script commands: big-endian data (file scripts and the DOL defaults) */
struct AiCmd {
    FE10_BES32 op;      /* 0x00 */
    FE10_BES32 a;       /* 0x04: often percent chance */
    FE10_BES32 b;       /* 0x08 */
    FE10_BES32 c;       /* 0x0C */
    FE10_BES32 d;       /* 0x10 */
    FE10_BE32 fl;      /* 0x14 */
    FE10_BE32 x;       /* 0x18 */
    FE10_BE32 y;       /* 0x1C */
    FE10_BE32 z;       /* 0x20 */
    FE10_BE32 w;       /* 0x24 */
};
#else
struct AiCmd {
    int op;      /* 0x00 */
    int a;       /* 0x04: often percent chance */
    int b;       /* 0x08 */
    int c;       /* 0x0C */
    int d;       /* 0x10 */
    u32 fl;      /* 0x14 */
    u32 x;       /* 0x18 */
    u32 y;       /* 0x1C */
    u32 z;       /* 0x20 */
    u32 w;       /* 0x24 */
};
#endif

struct Fn4 {
    void* vt;
    Unit* u;
    u32 x;
    u8 k;
};

static inline void Fn2Set(Fn2* f, void* vt, Unit* u) {
    f->u = u;
    f->vt = vt;
}
static inline void Fn4Set(Fn4* f, void* vt, Unit* u, u32 x, u8 k) {
    f->u = u;
    f->vt = vt;
    f->x = x;
    f->k = k;
}

extern "C" {

extern u8 lbl_803872B8[];
extern u8 lbl_803872C8[];
extern AiCmd* lbl_804CB8B8;
#if TARGET_PC
FE10_PROTO extern p32ret lbl_804CB8B4;
#else
extern int lbl_804CB8B4;
#endif
extern u8 lbl_804CB8B0;
extern int scriptGetRnd(int);
extern void unitAiSeqAdvance(Unit*, int);
extern int aiSearchAttack(void*, void*, u8);

#pragma use_lmw_stmw off
void aiActiveSeqRecordClear(void) { lbl_804CB8B8 = NULL; }
#pragma use_lmw_stmw off
u8* aiActiveSeqRecordGet(void) { return (u8*)lbl_804CB8B8; }

extern u8 lbl_8036A128[];
extern u8 lbl_8036A178[];
extern u8 lbl_8036A1C8[];
extern u8 lbl_8036A780[];
extern u8 unitAiSeqGetPos(Unit*, int);
#if TARGET_PC
extern FE10_PROTO AiCmd* residentSymbolFind(p32arg);
extern FE10_PROTO void* residentDataFindByName(p32arg);
extern FE10_PROTO void unitSetAiAttackSeq(Unit*, p32arg);
extern FE10_PROTO void unitSetAiMoveSeq(Unit*, p32arg);
extern FE10_PROTO void unitSetAiTwiceMoveSeq(Unit*, p32arg);
extern FE10_PROTO void unitSetAiHealSeq(Unit*, p32arg);
#else
extern AiCmd* residentSymbolFind(u32);
extern void* residentDataFindByName(u32);
extern void unitSetAiAttackSeq(Unit*, u32);
extern void unitSetAiMoveSeq(Unit*, u32);
extern void unitSetAiTwiceMoveSeq(Unit*, u32);
extern void unitSetAiHealSeq(Unit*, u32);
#endif
extern void unitAiSeqSetPos(Unit*, int, u8);
extern int aiEventNodeAtOrAround(int, int, u32, u32);
extern char* recordListCurrent(void*);
extern u8 lbl_803E7320[];
extern void aiStartAction(u8, Unit*, int, int, int, int, int);
#if TARGET_PC
extern FE10_PROTO int aiRunStaffHandlers(Unit*, ptr32<const void>, ptr32<const void>);
#else
extern int aiRunStaffHandlers(Unit*, void*, void*);
#endif
extern int aiSearchRockTile(void*, void*, u8);
#if TARGET_PC
extern FE10_PROTO int aiPickRockToPush(p32arg, u8);
#else
extern int aiPickRockToPush(u32, u8);
#endif
extern int aiSearchTackleTarget(void*, void*, u8);
#if TARGET_PC
extern FE10_PROTO int aiRunSkillHandler(Unit*, void*, ptr32<const void>);
#else
extern int aiRunSkillHandler(Unit*, void*, void*);
#endif
extern int aiSearchBestShootTileByReach(void*, void*, u8);
extern int aiSearchBestShootTile(void*, void*, u8);
extern int aiSearchAttackNear(void*, void*, u8);
extern int aiSearchAttackFar(void*, void*, u8);
extern u32 aiPersonUnitTargetable(u32);
#if TARGET_PC
extern FE10_PROTO u8* unitFindByPersonName(p32arg);
#else
extern u8* unitFindByPersonName(u32);
#endif
extern u8 lbl_803872D8[];
extern u8 lbl_803872E8[];
extern u8 lbl_80387298[];
extern u8 lbl_803872A8[];
extern char lbl_804CE320[4];
extern void aiCmdBranch(Unit*);

#if TARGET_PC
struct Entry {
    FE10_BES32 key;   /* opcode table: numbers stay big-endian (gen_data) */
    FE10_P32(void(Unit*)) fn;
    int pad;
};
#else
struct Entry {
    int key;
    void (*fn)(Unit*);
    int pad;
};
#endif

static inline Entry* FindOp(AiCmd* c) {
    int n;
    int key;
    int h;
    Entry* m;
    Entry* e;
    e = (Entry*)lbl_8036A780;
    n = 0x52;
    key = c->op;
    while (n > 0) {
        h = n / 2;
        m = e + h;
        if (e[h].key < key) {
            e = m + 1;
            n -= h + 1;
        } else {
            n = h;
        }
    }
    return e;
}

static inline void RunCmd(Unit* u) {
    Entry* e;
    u32 old;
    e = FindOp(lbl_804CB8B8);
    old = *(volatile u32*)&u->w3B4;
    if (lbl_804CB8B8->fl & 0x20) {
        u->w3B4 |= 0x80000;
    }
    e->fn(u);
    if (old & 0x80000) {
        u->w3B4 |= 0x80000;
    } else {
        u->w3B4 &= ~0x80000;
    }
}

#pragma use_lmw_stmw off
void aiCmdName(Unit* u) { unitAiSeqAdvance(u, lbl_804CB8B4); }
#pragma use_lmw_stmw off
void aiCmdIndex(Unit* u) { unitAiSeqAdvance(u, lbl_804CB8B4); }

#pragma use_lmw_stmw off
void aiCmdIf(Unit* u) {
    int r;
    int k = lbl_804CB8B8->b;
    int* p = &lbl_804183F0.res[lbl_804CB8B8->a];
    int v = lbl_804CB8B8->c;
    switch (k) {
    case 0:
        r = v < *p;
        break;
    case 1:
        r = *p >= v;
        break;
    case 2:
        r = *p == v;
        break;
    case 4:
        r = *p < v;
        break;
    case 3:
        r = v >= *p;
        break;
    case 5:
        r = *p != v;
        break;
    default:
        r = 0;
        break;
    }
    if (r) {
        aiCmdBranch(u);
    } else {
        unitAiSeqAdvance(u, lbl_804CB8B4);
    }
}

#pragma use_lmw_stmw off
void aiCmdCall(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        u8 (*fn)(Unit*, AiCmd*) = (u8 (*)(Unit*, AiCmd*))residentDataFindByName(c->x);
        if (fn != NULL) {
            lbl_804CB8B0 = fn(u, c);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdChange(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    BOOL hit = 0;
    if (c->x != 0) {
        if (lbl_804CB8B4 == 0) {
            hit = 1;
        }
        unitSetAiAttackSeq(u, c->x);
    }
    if (c->y != 0) {
        if (lbl_804CB8B4 == 1) {
            hit = 1;
        }
        unitSetAiMoveSeq(u, c->y);
    }
    if (c->z != 0) {
        if (lbl_804CB8B4 == 2) {
            hit = 1;
        }
        unitSetAiTwiceMoveSeq(u, c->z);
    }
    if (c->w != 0) {
        if (lbl_804CB8B4 == 3) {
            hit = 1;
        }
        unitSetAiHealSeq(u, c->w);
    }
    if (!hit) {
        unitAiSeqAdvance(u, lbl_804CB8B4);
    } else {
        lbl_804CB8B0 = 1;
        lbl_804183F0.b1--;
    }
    u32 f = u->w3B4;
    *(u16*)((u8*)u + 0x3B8) = 0;
    u->w3B4 = f & ~8;
}

#pragma use_lmw_stmw off
void aiCmdBranch(Unit* u) {
    int d = lbl_804CB8B8->d;
    int i = 0;
    AiCmd* p;
    if (lbl_804CB8B4 == 0) {
        p = residentSymbolFind(*(u32*)((u8*)u + 0x394));
    } else {
        p = residentSymbolFind(*(u32*)((u8*)u + 0x398));
    }
    if (d != 0) {
        while (p->op != 0 || p->c != d) {
            p++;
            i++;
        }
        unitAiSeqSetPos(u, lbl_804CB8B4, i);
    } else {
        unitAiSeqSetPos(u, lbl_804CB8B4, 0);
    }
}

#pragma use_lmw_stmw off
void aiCmdIfDone(Unit* u) {
    if ((lbl_804CB8B8->a != 0) == (lbl_804183F0.done != 0)) {
        aiCmdBranch(u);
    } else {
        unitAiSeqAdvance(u, lbl_804CB8B4);
    }
}

#pragma use_lmw_stmw off
void aiCmdCancel(Unit* u) {
    lbl_804183F0.done = 0;
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdIfMoved(Unit* u) {
    if ((lbl_804CB8B8->a != 0) == (lbl_804183F0.done != 0) && u->x != lbl_803CA870.x && u->y != lbl_803CA870.y) {
        aiCmdBranch(u);
    } else {
        unitAiSeqAdvance(u, lbl_804CB8B4);
    }
}

#pragma use_lmw_stmw off
void aiCmdPersonAtk(Unit* u) {
    void* s;
    AiCmd* c = lbl_804CB8B8;
    lbl_804183F0.res[0] = 0;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 g1;
        Fn2 g2;
        Fn4Set(&f3, lbl_803872E8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872D8, u, c->x, 1);
        s = &f3;
        u32 fl = c->fl & 1;
        if (fl) {
            s = &f2;
        }
        if (fl) {
            Fn2Set(&g1, lbl_80387338, u);
            aiSearchAttack(s, &g1, 0xF);
        } else if (aiPersonUnitTargetable(c->x) == 1) {
            if (*(u32*)(unitFindByPersonName(c->x) + 0x10C) & 4) {
                lbl_804183F0.res[0] = 4;
            } else {
                g2.vt = lbl_80387338;
            g2.u = u;
                aiSearchAttack(s, &g2, 0xF);
            }
        } else {
            lbl_804183F0.res[0] = 1;
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitAtk(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        aiSearchAttack(s, &g, 0xF);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNoAttack(Unit* u) { unitAiSeqAdvance(u, lbl_804CB8B4); }

#pragma use_lmw_stmw off
void aiCmdNoMoveAtk(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        lbl_804183F0.flags |= 2;
        aiSearchAttack(s, &g, 0xF);
        lbl_804183F0.flags &= ~2;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllJobAtk(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (c->x != 0 && scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 g;
        void* s;
        Fn4Set(&f3, lbl_80387298, u, c->x, lbl_804CE320[c->c & 0xFF]);
        Fn4Set(&f2, lbl_803872A8, u, c->x, lbl_804CE320[c->c & 0xFF]);
        s = &f2;
        if (c->fl & 1) {
            s = &f3;
        }
        Fn2Set(&g, lbl_80387338, u);
        aiSearchAttack(s, &g, 0xF);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitRod(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        aiRunStaffHandlers(u, s, &g);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNoMoveRod(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        lbl_804183F0.flags |= 2;
        aiRunStaffHandlers(u, s, &g);
        lbl_804183F0.flags &= ~2;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNoMoveSteal(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        lbl_804183F0.flags |= 2;
        aiSearchStealTarget(u, s);
        lbl_804183F0.flags &= ~2;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdParamAttack(Unit* u) { unitAiSeqAdvance(u, lbl_804CB8B4); }

#pragma use_lmw_stmw off
void aiCmdAllUnitSkill(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        aiRunSkillHandler(u, residentDataFindByName(lbl_804CB8B8->y), s);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNoMoveSkill(Unit* u) {
    void* s;
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        lbl_804183F0.flags |= 2;
        aiRunSkillHandler(u, residentDataFindByName(lbl_804CB8B8->y), s);
        lbl_804183F0.flags &= ~2;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitShoot(Unit* u) {
    void* s;
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        if (aiSearchBestShootTileByReach(s, &g, 0x32) == 0) {
            Fn2 g2;
            g2.vt = lbl_80387338;
            g2.u = u;
            aiSearchBestShootTile(s, &g2, 0x2B);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitRock(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        aiSearchRockTile(s, &g, 0x2F);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdForceRock(Unit* u) {
    aiPickRockToPush(lbl_804CB8B8->x, 0x2F);
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitTackle(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        aiSearchTackleTarget(s, &g, 0x13);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkDirect(Unit* u) {
    void* s;
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        if (aiSearchAttackNear(s, &g, 0xF) == 0) {
            Fn2 g2;
            g2.vt = lbl_80387338;
            g2.u = u;
            aiSearchAttackFar(s, &g2, 0xF);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

extern u8 lbl_80387218[];
extern u8 lbl_80387208[];
extern u8 lbl_803871F8[];
extern u8 lbl_80387318[];
extern void aiTargetPairFromScript(void*, void*);
extern void aiTargetPairClear(void*);
#if TARGET_PC
extern FE10_PROTO void * itemRecordByName(p32arg);
#else
extern int itemRecordByName(u32);
#endif
#if TARGET_PC
extern FE10_PROTO int aiSearchAttackWithRange(void*, void*, p32arg, u8);
#else
extern int aiSearchAttackWithRange(void*, void*, u32, u8);
#endif
extern int aiRescueSearchBestMove(void*, void*, u8);
extern int aiForceRescueSearchBestMove(void*, void*, u8);
extern int aiFindPersonTile(u32, s16*, s16*, int*);
extern int tileSideOpen(int, int, int, int);
extern int aiMoveLimitHpOrDefault(Unit*);
extern u32 aiDoNearestUnitMoveNoCost(void*, Unit*, s16*, s16*);
extern int aiLooterSelectMove(Unit*);
extern char* lbl_804CA508;
extern int skillTableHasName(void*, void*);
extern int aiFindLooterMoveTile(Unit*, int, s16*, s16*);
extern int aiFindEventMoveTileForKey(Unit*, int, u32, s16*, s16*);
extern int aiFindEventMoveTile(Unit*, int, u32, s16*, s16*);
extern void aiStealOrChooseActionByCode(Unit*, u32);
extern int aiMoveToRetreatTile(Unit*, u16);
extern void aiTryStealAfterMoveDefault(Unit*);

struct Fn3x {
    void* vt;
    Unit* u;
    int v;
};

static inline void Fn3Set(Fn3x* f, void* vt, Unit* u, int v) {
    f->u = u;
    f->vt = vt;
    f->v = v;
}

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkTeamMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn3x g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn3Set(&g, lbl_80387218, u, c->c);
        aiSearchAttack(s, &g, 0xF);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkFlying(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn3x g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn3Set(&g, lbl_80387208, u, c->c);
        aiSearchAttack(s, &g, 0xF);
        if (lbl_804183F0.done != 0) {
            aiTargetPairFromScript((u8*)u + 0x3C4, &lbl_803CA870);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkOnDst(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    lbl_804183F0.done = 0;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_803871F8, u);
        aiSearchAttack(s, &g, 0xF);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitRodOnDst(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    lbl_804183F0.done = 0;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_803871F8, u);
        aiRunStaffHandlers(u, s, &g);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkNetuzo(Unit* u) {
    void* s;
    AiCmd* c = lbl_804CB8B8;
    lbl_804183F0.done = 0;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        u32 it = c->y;
        if (it != 0 && itemRecordByName(it) != 0) {
            Fn2 g;
            Fn2Set(&g, lbl_80387338, u);
            aiSearchAttackWithRange(s, &g, it, 0xF);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitRescue(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a && !(u->flags10C & 6)) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        Fn2Set(&f1, lbl_80387318, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 3);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        aiRescueSearchBestMove(s, &g, 0x1A);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdAllUnitForceRescue(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a && !(u->flags10C & 6)) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2 g;
        void* s;
        f1.vt = lbl_80387338;
        f1.u = u;
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 3);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        Fn2Set(&g, lbl_80387338, u);
        aiForceRescueSearchBestMove(s, &g, 0x1A);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw on
void aiCmdPersonMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    int r;
    lbl_804183F0.res[0] = 0;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        r = 0;
        if (aiFindPersonTile(c->x, &x, &y, &r)) {
            lbl_804183F0.res[0] = r;
            u32 fl = c->fl;
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            if (tileSideOpen(x, y, lbl_803CA870.x, lbl_803CA870.y) && lbl_804183F0.res[0] != 4) {
#if TARGET_PC
                *(u32*)((u8*)&lbl_803CA870 + 4) = fe10_c32((const void*)(unitFindByPersonName(c->x)));
#else
                *(u8**)((u8*)&lbl_803CA870 + 4) = unitFindByPersonName(c->x);
#endif
                lbl_804183F0.res[0] = 2;
                lbl_804183F0.done = 0;
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNoMove(Unit* u) {
    aiStartMove(1, u->x, u->y, u, u->x, u->y, -1, 0, 0);
    lbl_804183F0.done = 0;
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdSafetyMove(Unit* u) {
    s16 x;
    s16 y;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        if (aiFindNearestSafeTile(u, aiMoveLimitHpOrDefault(u), &x, &y) == 1) {
            aiStartMove(1, (s8)x, (s8)y, NULL, (s8)x, (s8)y, -1, 0, 0);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNearestUnitMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
        if (lbl_804CB8B8->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (lbl_804CB8B8->fl & 1) {
                s = &f2;
            }
        }
        if (aiFindNearestUnitTile(s, u, &x, &y) == 1) {
            u32 fl = c->fl;
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNearestUnitMoveNoCost(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
        if (lbl_804CB8B8->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (lbl_804CB8B8->fl & 1) {
                s = &f2;
            }
        }
        if (aiDoNearestUnitMoveNoCost(s, u, &x, &y) == 1) {
            u32 fl = c->fl;
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdRunawayMove(Unit* u) { unitAiSeqAdvance(u, lbl_804CB8B4); }

#pragma use_lmw_stmw off
void aiCmdEventMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    lbl_804183F0.res[c->a] = 0;
    if (!(lbl_804183F0.flags & 2)) {
        if (!(u->w3B4 & 0x7000000)) {
            u32 fl;
            int r;
            int v = c->c;
            if (c->fl & 0x10) {
                r = aiFindEventMoveTile(u, 0, v, &x, &y);
            } else {
                r = aiFindEventMoveTileForKey(u, 0, v, &x, &y);
            }
            if (r != 0) {
                fl = c->fl;
                aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
                if (x == lbl_803CA870.x && y == lbl_803CA870.y) {
                    lbl_804183F0.res[c->a] = 8;
                } else if (lbl_803CA870.action == 1) {
                    aiStealOrChooseActionByCode(u, v);
                }
            } else {
                lbl_804183F0.res[c->a] = 9;
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdEscapeMove(Unit* u) {
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        u->w3B4 |= 8;
        if (aiMoveToRetreatTile(u, aiMoveLimitHpOrDefault(u)) != 0 && lbl_803CA870.action == 1) {
            aiTryStealAfterMoveDefault(u);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdTerrainMove(Unit* u) { unitAiSeqAdvance(u, lbl_804CB8B4); }
#pragma use_lmw_stmw off
void aiCmdTerrainGroupMove(Unit* u) { unitAiSeqAdvance(u, lbl_804CB8B4); }

extern u32 aiDoAttackableUnitMove(void*, Unit*, s16*, s16*);
extern u32 aiDoNearestUnitRescueMove(void*, Unit*, s16*, s16*);
extern u32 aiDoNearestUnitForceRescueMove(void*, Unit*, s16*, s16*);
extern u32 aiDoNearestUnitStealMove(void*, Unit*, s16*, s16*);
extern u8* recordListFindByPair(void*, int, int);
extern int kind8NodePairExists(void);
extern void aiTalkNeighboursCollect(Unit*, int, int);
extern void aiMoveTowardTileScored(Unit*, int, int, int, u16, int, int, int);
extern char* recordListAt(void*, int);
extern u32 aiFindNearestTorchTile(Unit*, int, int, s16*, s16*);
extern s8 unitIndexOfItem(Unit*, u8*);
extern int itemUseEffectUsableNow(Unit*, u8*);
extern s16 unitEffectiveMaxHp(Unit*);
extern s8 unitGetTransformGauge(Unit*);
extern char* lbl_804CA4EC;
extern char* lbl_804CA4E8;
extern char* lbl_804CA5E0;
extern char* lbl_804CA650;
extern char* lbl_804CA4F0;
extern char* lbl_804CA4F4;
extern void aiTrapNeighboursCollect(Unit*, int, int, int);

#pragma use_lmw_stmw off
void aiCmdAttackableUnitMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        void* s;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
        if (lbl_804CB8B8->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (lbl_804CB8B8->fl & 1) {
                s = &f2;
            }
        }
        if (aiDoAttackableUnitMove(s, u, &x, &y) == 1) {
            u32 fl = c->fl;
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNearestUnitRescueMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    if (!(lbl_804183F0.flags & 2)) {
        if (!(u->w3B4 & 0x7000000) && !(u->flags10C & 6)) {
            Fn4 f3;
            Fn4 f2;
            Fn2 f1;
            void* s;
            Fn2Set(&f1, lbl_80387318, u);
            Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
            Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 3);
            if (lbl_804CB8B8->x == 0) {
                s = &f1;
            } else {
                s = &f3;
                if (lbl_804CB8B8->fl & 1) {
                    s = &f2;
                }
            }
            if (aiDoNearestUnitRescueMove(s, u, &x, &y) == 1) {
                u32 fl = c->fl;
                aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNearestUnitForceRescueMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    if (!(lbl_804183F0.flags & 2)) {
        if (!(u->w3B4 & 0x7000000) && !(u->flags10C & 6)) {
            Fn4 f3;
            Fn4 f2;
            Fn2 f1;
            void* s;
            f1.vt = lbl_80387338;
            f1.u = u;
            Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
            Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 3);
            if (lbl_804CB8B8->x == 0) {
                s = &f1;
            } else {
                s = &f3;
                if (lbl_804CB8B8->fl & 1) {
                    s = &f2;
                }
            }
            if (aiDoNearestUnitForceRescueMove(s, u, &x, &y) == 1) {
                u32 fl = c->fl;
                aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdNearestUnitStealMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    if (!(lbl_804183F0.flags & 2)) {
        if (!(u->w3B4 & 0x7000000) && !(u->flags10C & 6)) {
            Fn4 f3;
            Fn4 f2;
            Fn2 f1;
            void* s;
            Fn2Set(&f1, lbl_80387308, u);
            Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
            Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
            if (lbl_804CB8B8->x == 0) {
                s = &f1;
            } else {
                s = &f3;
                if (lbl_804CB8B8->fl & 1) {
                    s = &f2;
                }
            }
            if (aiDoNearestUnitStealMove(s, u, &x, &y) == 1) {
                u32 fl = c->fl;
                aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdCheckLycanthrope(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    char* k = lbl_804CA4EC;
    lbl_804183F0.res[c->a] = 0;
    if (skillTableHasName(u->skills, k)) {
        lbl_804183F0.res[c->a] = 0xB;
    } else {
        lbl_804183F0.res[c->a] = 0;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdCheckReadyToLycanthrope(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    int r = 0;
    if (skillTableHasName(u->skills, lbl_804CA4E8) && !skillTableHasName(u->skills, lbl_804CA4EC)) {
        if (skillTableHasName(u->skills, lbl_804CA5E0)) {
            r = 1;
        } else if (unitGetTransformGauge(u) >= 0x1E) {
            r = 1;
        } else if (skillTableHasName(u->skills, lbl_804CA650)) {
            r = 1;
        }
    }
    lbl_804183F0.res[c->c] = r;
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdCheckBeastPoint(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    lbl_804183F0.res[c->c] = unitGetTransformGauge(u);
    lbl_804183F0.res[c->d] = unitGetTransformGauge(u) * 100 / 30;
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdMetamorphose(Unit* u) {
    s8 k;
    if (skillTableHasName(u->skills, lbl_804CA4E8) && !skillTableHasName(u->skills, lbl_804CA4F0) &&
        !skillTableHasName(u->skills, lbl_804CA4F4) && skillTableHasName(u->skills, lbl_804CA4EC)) {
        k = 2;
    } else {
        k = aiPickMetamorphoseKind(u);
    }
    if (k < 0) {
        lbl_804183F0.done = 0;
    } else {
        s8 x = u->x;
        s8 y = u->y;
        if (lbl_804183F0.done != 0) {
            actionStateSet(&lbl_803CA870, 0x3D);
        } else {
            aiStartMove(0x3D, x, y, u, x, y, 0, k, 0);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

extern int aiDoDetachUnitMove(Unit*, int, int, void*, u8, int, u16, int, int, int);

#pragma use_lmw_stmw on
void aiCmdLooterMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    lbl_804183F0.res[0] = 0;
    lbl_804183F0.res[1] = 0;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        if (aiLooterSelectMove(u) == 0 && skillTableHasName(u->skills, lbl_804CA508) && aiFindLooterMoveTile(u, 0, &x, &y)) {
            u32 fl = c->fl;
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            if (lbl_804183F0.done != 0 && x == lbl_803CA870.x && y == lbl_803CA870.y) {
#if TARGET_PC
                aiStartMove(0x26, lbl_803CA870.x, lbl_803CA870.y, ((Unit*)fe10_p32(*(u32*)((u8*)&lbl_803CA870 + 4))), ((s8*)&lbl_803CA870)[0x13], (s8)((u8*)&lbl_803CA870)[0x14], -1, 0, 0);
#else
                aiStartMove(0x26, lbl_803CA870.x, lbl_803CA870.y, *(Unit**)((u8*)&lbl_803CA870 + 4), ((s8*)&lbl_803CA870)[0x13], (s8)((u8*)&lbl_803CA870)[0x14], -1, 0, 0);
#endif
                lbl_804183F0.res[1] = 0x10;
            }
        }
        if (c->c != 0) {
            u16* h = (u16*)((u8*)u + 0x3B8);
            (*h)++;
            if (*h > c->c) {
                lbl_804183F0.res[0] = 10;
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdTalkNoMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    int r = 0;
    lbl_804183F0.res[0] = 0;
    lbl_804183F0.res[1] = 0;
    if (aiFindPersonTile(c->x, &x, &y, &r)) {
        lbl_804183F0.res[0] = r;
        lbl_804183F0.res[1] = r;
        Unit* t = (Unit*)unitFindByPersonName(c->x);
#if TARGET_PC
        *(u32*)((u8*)&lbl_803CA870 + 4) = fe10_c32((const void*)(t));
#else
        *(Unit**)((u8*)&lbl_803CA870 + 4) = t;
#endif
        if (kind8NodePairExists() == 0) {
            lbl_804183F0.res[0] = 9;
            lbl_804183F0.res[1] = 9;
        } else {
            aiTalkNeighboursCollect(u, -1, -1);
            if (recordListFindByPair(lbl_803E7320, t->x, (s8)*(u8*)&t->y) != NULL && lbl_804183F0.res[0] != 4) {
                aiStartMove(7, (s8)*(u8*)&u->x, u->y, t, (s8)x, (s8)y, -1, 0, 0);
                lbl_804183F0.res[0] = 3;
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdDetachUnitMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        Fn4 f3;
        Fn4 f2;
        Fn4 f5;
        Fn4 f4;
        Fn2 f1;
        void* s;
        void* t;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
        Fn4Set(&f5, lbl_803872C8, u, lbl_804CB8B8->y, 3);
        Fn4Set(&f4, lbl_803872B8, u, lbl_804CB8B8->y, 1);
        if (lbl_804CB8B8->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (lbl_804CB8B8->fl & 1) {
                s = &f2;
            }
        }
        if (lbl_804CB8B8->y == 0) {
            t = &f1;
        } else {
            t = &f5;
            if (lbl_804CB8B8->fl & 1) {
                t = &f4;
            }
        }
        if (aiFindNearestUnitTile(s, u, &x, &y) == 1) {
            u32 fl = c->fl;
            aiDoDetachUnitMove(u, x, y, t, c->c, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
static inline void ActAt(int v, Unit* u, s8 x, s8 y) {
    aiStartAction(v, u, x, y, -1, 0, 0);
}
#pragma use_lmw_stmw on

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off
void aiCmdAllUnitSteal(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (scriptGetRnd(100) < c->a) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        aiSearchStealTarget(u, c->x == 0 ? (void*)&f1 : ((c->fl & 1) ? (void*)&f2 : (void*)&f3));
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw on

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off
void aiCmdUseItem(Unit* u) {
    u8* it = (u8*)itemRecordByName(lbl_804CB8B8->x);
    if (it == NULL || (s8)unitIndexOfItem(u, it) < 0 || !itemUseEffectUsableNow(u, it)) {
        lbl_804183F0.done = 0;
    } else {
        s8 k = unitIndexOfItem(u, it);
        s8 x = u->x;
        s8 y = u->y;
        if (lbl_804183F0.done != 0) {
            actionStateSet(&lbl_803CA870, 4);
            ((s8*)&lbl_803CA870)[0xE] = k;
        } else {
            aiStartMove(4, x, y, u, x, y, k, 0, 0);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off
void aiCmdNearestJobMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    if (lbl_804CB8B8->x != 0) {
        if (!(lbl_804183F0.flags & 2)) {
            if (!(u->w3B4 & 0x7000000)) {
                Fn4 f3;
                Fn4 f2;
                Fn4Set(&f3, lbl_80387298, u, lbl_804CB8B8->x, lbl_804CE320[lbl_804CB8B8->c & 0xFF]);
                Fn4Set(&f2, lbl_803872A8, u, lbl_804CB8B8->x, lbl_804CE320[lbl_804CB8B8->c & 0xFF]);
                if (aiFindNearestUnitTile((lbl_804CB8B8->fl & 1) ? (void*)&f3 : (void*)&f2, u, &x, &y) == 1) {
                    u32 fl = c->fl;
                    aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
                }
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */

static inline s8 ActFlag16(void) { return ((s8*)&lbl_803CA870)[0x16]; }

#pragma use_lmw_stmw on

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw on

extern int aiTileClosedToArmy2Unit(Unit*, s8, s8);
extern int aiDoBreakMove(Unit*, int, s16*, s16*);
extern int aiBreakMoveFindBestTarget(Unit*, int, int, s16*, s16*, s8*);
extern int aiBreakMoveFindBestTargetAlt(Unit*, int, int, s16*, s16*, s8*);

#pragma use_lmw_stmw on
void aiCmdBreakMove(Unit* u) {
    AiCfg* cfg = &lbl_804183F0;
    u32 fl;
    AiCmd* c = lbl_804CB8B8;
    int px;
    int py;
    char* p;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    u8 k;
    cfg->res[0] = 0;
    if (aiDoBreakMove(u, 0, &x, &y) != 0) {
        p = recordListCurrent(lbl_803E7320);
        if (p == NULL) {
            cfg->res[0] = 9;
        } else {
            px = p[0];
            py = p[1];
            if (aiBreakMoveFindBestTarget(u, px, py, &x2, &y2, (s8*)&k) != 0) {
                aiStartMove(0x28, (s8)x2, (s8)*(s16*)&y2, NULL, px, py, (s8)k, 0, 0);
                cfg->res[0] = 0x10;
            } else if (aiBreakMoveFindBestTargetAlt(u, px, py, &x2, &y2, (s8*)&k) != 0) {
                fl = c->fl;
                aiFillAndMoveToward(u, x2, y2, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
                if (x2 == lbl_803CA870.x && y2 == lbl_803CA870.y) {
                    cfg->res[0] = 2;
                }
            } else {
                fl = c->fl;
                aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            }
        }
    } else {
        cfg->res[0] = 9;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw on
void aiCmdTalkMove(Unit* u) {
    AiCfg* cfg = &lbl_804183F0;
    AiCmd* c = lbl_804CB8B8;
    Unit* t;
    u32 fl;
    s16 x;
    s16 y;
    int r;
    cfg->res[0] = 0;
    cfg->res[1] = 0;
    if (!(cfg->flags & 2)) {
        if (!(u->w3B4 & 0x7000000) && ((*(u16*)((u8*)u + 0x110) >> 4) & 7) == 0) {
            r = 0;
            if (aiFindPersonTile(lbl_804CB8B8->x, &x, &y, &r)) {
                cfg->res[0] = r;
                cfg->res[1] = r;
                t = (Unit*)unitFindByPersonName(c->x);
#if TARGET_PC
                *(u32*)((u8*)&lbl_803CA870 + 4) = fe10_c32((const void*)(t));
#else
                *(Unit**)((u8*)&lbl_803CA870 + 4) = t;
#endif
                if (kind8NodePairExists() == 0) {
                    cfg->res[0] = 9;
                    cfg->res[1] = 9;
                } else {
                    fl = c->fl;
                    aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
                    aiTalkNeighboursCollect(u, lbl_803CA870.x, lbl_803CA870.y);
                    if (recordListFindByPair(lbl_803E7320, t->x, (s8)*(u8*)&t->y) != NULL && cfg->res[0] != 4) {
                        aiStartAction(7, t, (s8)x, (s8)y, -1, 0, 0);
                        if (lbl_803CA870.action == 7) {
                            cfg->res[0] = 3;
                        }
                    }
                }
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

extern void pairListInit(void*);

#pragma use_lmw_stmw on
void aiCmdUseTrapItem(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    u8* it = (u8*)itemRecordByName(lbl_804CB8B8->x);
    if (it == NULL || unitIndexOfItem(u, it) < 0 || !itemUseEffectUsableNow(u, it)) {
        lbl_804183F0.done = 0;
    } else {
        s8 k = unitIndexOfItem(u, it);
        s8 x;
        s8 y;
        s8 tx;
        s8 ty;
        if (lbl_804183F0.done != 0) {
            x = lbl_803CA870.x;
            y = lbl_803CA870.y;
        } else {
            x = u->x;
            y = u->y;
        }
        tx = x;
        ty = y;
        switch (c->c) {
        case 1:
            tx = x - 1;
            break;
        case 2:
            tx = x + 1;
            break;
        case 4:
            ty = y + 1;
            break;
        case 8:
            ty = y - 1;
            break;
        }
        pairListInit(lbl_803E7320);
        aiTrapNeighboursCollect(u, 0xC, x, y);
        if (*(int*)lbl_803E7320 == 0 || recordListFindByPair(lbl_803E7320, tx, ty) == NULL) {
            lbl_804183F0.done = 0;
        } else if (lbl_804183F0.done != 0) {
            actionStateSet(&lbl_803CA870, 4);
            ((s8*)&lbl_803CA870)[0xE] = k;
            ((s8*)&lbl_803CA870)[0x13] = tx;
            ((s8*)&lbl_803CA870)[0x14] = ty;
        } else {
            aiStartMove(4, x, y, u, tx, ty, k, 0, 0);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}
#ifndef ABS
#define ABS(a) ((a) < 0 ? -(a) : (a))
#endif
extern u32 aiThreatValueAtTile(int,int);
extern void aiBuildMoveRangeAnyArmy(Unit*, int, int);
#pragma use_lmw_stmw on

#if TARGET_PC
extern FE10_PROTO int aiDoTeamCommanderMove(Unit*, s16*, s16*, p32arg);
#else
extern int aiDoTeamCommanderMove(Unit*, s16*, s16*, int);
#endif
extern int aiCheckInvadeWithMoveScale(void*, Unit*, u32, u32, BOOL, f32);
extern int aiDoCheckInvade(void*, Unit*, int, u32, u32, BOOL);
class FilterV { public: virtual int check(void*); };
#pragma use_lmw_stmw off
void aiCmdTeamCommanderMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s16 x;
    s16 y;
    lbl_804183F0.res[0] = 0;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
#if TARGET_PC
        Unit* o = ((Unit*)fe10_p32(*(u32*)((u8*)u + 0x3C0)));
#else
        Unit* o = *(Unit**)((u8*)u + 0x3C0);
#endif
        if (u == o) {
            lbl_804183F0.res[0] = 9;
        } else if (o == NULL) {
            lbl_804183F0.res[0] = 1;
        }
#if TARGET_PC
        else if (!(o->flags10C & 1) && ((void*)fe10_p32(*(uint32_t*)((u8*)o + 0x3C4))) != NULL)
#else
        else if (!(o->flags10C & 1) && *(void**)((u8*)o + 0x3C4) != NULL)
#endif
        {
            u32 fl;
            x = ((s8*)o)[0x3CC];
            y = ((s8*)o)[0x3CD];
            aiBuildMoveRangeOwnArmy(u, 6, -1);
            lbl_803EC898.costS[(s8)x + (s8)y * 0x40] = -1;
            fl = c->fl;
            aiMoveTowardTileScored(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        } else if (aiDoTeamCommanderMove(o, &x, &y, 0) != 0) {
            u32 fl = c->fl;
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            if (tileSideOpen(x, y, lbl_803CA870.x, lbl_803CA870.y) && lbl_804183F0.res[0] != 4) {
                lbl_804183F0.res[0] = 2;
#if TARGET_PC
                *(u32*)((u8*)&lbl_803CA870 + 4) = fe10_c32((const void*)(o));
#else
                *(Unit**)((u8*)&lbl_803CA870 + 4) = o;
#endif
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdCheckInvade(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    void* s;
    u32 fl;
    Fn2Set(&f1, lbl_80387308, u);
    Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
    Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
    if (lbl_804CB8B8->x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (lbl_804CB8B8->fl & 1) {
            s = &f2;
        }
    }
    fl = c->fl;
    f32 v = c->b;
    v /= 65536.0f;
    if (fl & 8) {
        lbl_804183F0.res[c->a] = aiDoCheckInvade(s, u, (int)v, (fl >> 6) & 1, (fl >> 9) & 1, !(fl & 4));
    } else {
        lbl_804183F0.res[c->a] = aiCheckInvadeWithMoveScale(s, u, (fl >> 6) & 1, (fl >> 9) & 1, !(fl & 4), v);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdCheckLinkUnit(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    void* s;
    Fn2Set(&f1, lbl_80387318, u);
    Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
    Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 3);
    if (lbl_804CB8B8->x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (lbl_804CB8B8->fl & 1) {
            s = &f2;
        }
    }
    lbl_804183F0.res[lbl_804CB8B8->a] = 0;
    void* ac = u->actor;
    if (ac != NULL) {
        lbl_804183F0.res[c->a] = ((FilterV*)s)->check(ac);
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw on

extern void aiDoRouteMove(int, int, Unit*, int, int, int, u16, int, int, int);
extern void mapGridAddDiamond(Map*, int, int, int, int);
extern u8* mapPathDownhillWalk(Map*, void*, int, int, int);
extern int itemMinRangeBase(u8*, Unit*);
static inline int InvRange(Unit* u, Inv* v) {
    if (v->item != NULL) {
        return (u8)itemMinRangeBase(v->item, u);
    }
    return 0;
}
#pragma use_lmw_stmw on

static inline void ActS(u8 a, s8 x, s8 y) { aiStartMove(a, x, y, NULL, x, y, -1, 0, 0); }
#pragma use_lmw_stmw on

}
