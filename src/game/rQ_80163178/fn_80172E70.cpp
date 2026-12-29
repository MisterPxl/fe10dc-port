#include "game/names.h"
#include "game/rQ_80163178/common.h"
struct Sb { u8 d[0xC]; };
extern "C" {
extern u8 lbl_80387308[];
extern struct Sb* lbl_804CB814;
extern u8 lbl_803CAB38[];
int unitLinkChainLength(void*);
extern u8 lbl_803872F8[];
extern u8 lbl_80387338[];
void* memset(void*, int, u32);
void aiHookNop(AiCfg*, Unit*);
void moveSessionStartForUnit(AiAct*, Unit*);
void moveSessionRestorePosition(AiAct*);
void aiBuildDangerMap(Unit*);
void armyRelationTableBuild(u8*, int);
int aiSearchAttack(void*, void*, int);
}
static inline BOOL IsNz(int v) {
    return v != 0;
}
static inline BOOL SideOn(int i, int k) {
    BOOL r = 0;
    if (unitLinkChainLength(&lbl_804CB814[i]) > 0 && lbl_803CAB38[k] == 1) {
        r = 1;
    }
    return r;
}
static inline bool Not(bool v) { return !v; }
extern "C" u8 aiPickUnitSeqStart(void) {
    AiAct* act;
    int m;
    Unit* best;
    Unit* v;
    bool y;
    int id;
    bool x;
    u8 tbl[0xB];
    Filt a1;
    Filt c1;
    Filt a;
    Filt c;
    Filt b1;
    Filt b;
    act = &lbl_803CA870;
    x = IsNz(SideOn(0, 0x14));
    x = x | SideOn(3, 0x17);
    x = x | SideOn(1, 0x15);
    x = x | SideOn(2, 0x16);
    m = 0x80000000;
    best = 0;
    armyRelationTableBuild(tbl, 0);
    y = Not(x);
    for (id = 1; id <= 0xFE; id++) {
        v = UnitGet(id);
        if (v->person) {
            if (tbl[v->team[8]] && !(v->flags10C & 0x9D)) {
                v->m3D0[0] = 0x40;
                v->b3BC = 0;
                aiHookNop(&lbl_804183F0, v);
                lbl_804183F0.done = 0;
                memset(lbl_804183F0.res, 0, 0x14);
                moveSessionStartForUnit(act, v);
                aiBuildDangerMap(v);
                {
                    Filt* s;
                    a1.u = v;
                    a1.vt = lbl_80387308;
                    c1.u = v;
                    c1.vt = lbl_803872F8;
                    s = &c1;
                    if (y) {
                        s = &a1;
                    }
                    b1.vt = lbl_80387338;
                    b1.u = v;
                    if (aiSearchAttack(s, &b1, 0xF) && (v->b3BC & 2) && v->h3BE > m) {
                        m = v->h3BE;
                        best = v;
                    }
                }
                lbl_804183F0.done = 0;
                moveSessionRestorePosition(act);
            }
        }
    }
    if (best) {
        Filt* s;
        best->m3D0[0] = 0x40;
        best->b3BC = 0;
        aiHookNop(&lbl_804183F0, best);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, best);
        aiBuildDangerMap(best);
        a.u = best;
        a.vt = lbl_80387308;
        c.u = best;
        c.vt = lbl_803872F8;
        s = &c;
        if (y) {
            s = &a;
        }
        b.vt = lbl_80387338;
        b.u = best;
        aiSearchAttack(s, &b, 0xF);
    }
    return lbl_804183F0.done;
}
