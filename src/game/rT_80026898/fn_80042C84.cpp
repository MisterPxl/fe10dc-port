#include "game/names.h"
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
extern "C" {
extern GameState lbl_803CAB38;
extern u8 lbl_803EC898[];
extern Unit** lbl_804CB814;
extern u8* lbl_804CB810;
extern u8 lbl_80379F58[];
void procScriptGotoState(void*, int);
int mapSquareInBounds(void*, int, int);
Unit* armyFindHeroUnit(u8);
Unit* armyGetFirstUnit(u8);
void mapCursorSetTilePos(f32, f32, void*);
u32* gameDataSettingsPtr(void*);
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void gameControllerSetWord60(int);
void armyRelationTableBuild(char*, int);
void unitTeamRefreshFromBlock(Unit*);
#if TARGET_PC
struct Group { FE10_P32(Unit) head; u8 pad[8]; };
#else
struct Group { Unit* head; u8 pad[8]; };
#endif

static inline Unit* unitAt(u8 id) {
    return id ? (Unit*)(lbl_804CB810 + (id - 1) * 0x3f0) : 0;
}

void unitsRefreshTeamForCurrentArmy(void) {
    u8 m[0x10];
    int i;
    Unit* u;
    armyRelationTableBuild((char*)m, 0);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            {u64 mm = ~0ULL; FLAGS(u) &= mm;}
            unitTeamRefreshFromBlock(u);
        }
    }
}

void phaseCheckAnyUnitOnMap(void* p) {
    Unit* u = ((Group*)lbl_804CB814)[lbl_803CAB38.side].head;
    while (u) {
        Unit* n = u->next;
        if (mapSquareInBounds(lbl_803EC898, u->x102, (s8)*(u8*)&u->y103)) return;
        u = n;
    }
    procScriptGotoState(p, 5);
}

void cursorMoveToLordAtPhaseStart(void) {
    if (lbl_803CAB38.side == 0 && !((*gameDataSettingsPtr(&lbl_803CAB38) >> 14) & 1) && lbl_803CAB38.sideOn[lbl_803CAB38.side]) {
        Unit* u = armyFindHeroUnit(lbl_803CAB38.side);
        if (u == 0) u = armyGetFirstUnit(lbl_803CAB38.side);
        if (u && (u->f10c & 0x10000DC) == 0) {
            mapCursorSetTilePos(u->x102, u->y103, &lbl_803CAB38);
        }
    }
}

struct Scripts { u8 a[0x34]; u8 b[0x1c]; u8 c[0x10]; };
}
