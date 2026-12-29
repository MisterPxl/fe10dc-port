#include "game/names.h"
#include "game/rQ_80163178/common.h"
extern "C" {
extern ListHdr lbl_803E7320[];
extern u8 lbl_803877B0[];
extern u8 lbl_803CAB38[];
extern struct Sb* lbl_804CB814;
void neighbourUnitsOpenVisit(void*, int, int);
void pairListInit(ListHdr*);
void aiBuildThreatMap(void*);
int aiBuildUnitOrder(void);
int turnOrderLess(Unit*, Unit*);
void sortWordRangeByFunction(Unit**, Unit**, int (*)(Unit*, Unit*));
int fn_8028DB44(int);
u8 itemMaxRangeWithSkill(u8*, Unit*);
s8 unitEffectiveMovement(Unit*);
}
struct Sb { u8 d[0xC]; };
extern "C" void aiTileCallbackVisitNeighboursIfFree(FF* f, s8 x, s8 y) {
    int i = x + y * 0x40;
    Map* m = &lbl_803EC898;
    u8 t;
    if (m->b5S[i]) {
        return;
    }
    if ((f->u->w3B4 & 0x20000) && (m->ter[3][i] & 2)) {
        return;
    }
    f->x = x;
    f->y = y;
    t = m->ter[0][i];
    if (t == 0 || t == f->u->tid) {
        neighbourUnitsOpenVisit(f, x, y);
    }
}
extern "C" void aiTileCallbackAddIfFreeAlt(FF* f, s8 x, s8 y) {
    int i = x + y * 0x40;
    Map* m = &lbl_803EC898;
    u8 t;
    if (m->b5S[i]) {
        return;
    }
    if ((f->u->w3B4 & 0x20000) && (m->ter[3][i] & 2)) {
        return;
    }
    f->x = x;
    f->y = y;
    t = m->ter[0][i];
    if (t == 0 || t == f->u->tid) {
        neighbourUnitsOpenVisit(f, x, y);
    }
}
extern "C" void aiTalkNeighboursCollect(Unit* u, int x, int y) {
    struct G { void* vt; Unit* u; };
    G f;
    G* pf = &f;
    f.vt = lbl_803877B0;
    pairListInit(lbl_803E7320);
    pf->u = u;
    if (y < 0) {
        y = u->y;
    }
    neighbourUnitsOpenVisit(pf, (s8)(x < 0 ? x = u->x : x), (s8)y);
}
/*V*/
/*VE*/
