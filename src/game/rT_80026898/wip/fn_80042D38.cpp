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
void mapMainSpawn(void* a) {
    Scripts* b = (Scripts*)lbl_80379F58;
    spriteCreateActive(b->b, procCreate(b->a, spriteCreateActive(b->c, a)));
    gameControllerSetWord60(0x13);
}

#pragma use_lmw_stmw off
#if TARGET_PC
FE10_PROTO void unitTurnAnimStart(Unit*, int, p32arg, f32, p32arg);
#else
void unitTurnAnimStart(Unit*, int, int, f32, int);
#endif
void mapUnitsAndFogRefresh(void*);
void unitsStartPhaseReset(void) {
    u8 m1[0xC];
    u8 m0[0xC];
    u8* t;
    int o;
    int n;
    Unit* h;
    Unit* w;
    int s;
    int i;
    Unit* u;
    int i2;
    Unit* u2;
    s = 0;
    t = (u8*)&lbl_803CAB38;
    o = 0;
    for (; s < 4; s++, t++, o += 0xC) {
        if (t[0x14] && ((gameDataSettingsPtr(&lbl_803CAB38)[1] >> 28) & 3) == 2) {
            n = 0;
#if TARGET_PC
            h = ((Unit*)fe10_p32(*(u32*)((u8*)lbl_804CB814 + o)));
#else
            h = *(Unit**)((u8*)lbl_804CB814 + o);
#endif
            for (w = h; w;) {
                u32 f = w->f10c;
                w = w->next;
                if ((f & 1) == 0) n++;
            }
            if (n == 0) {
                while (h) { Unit* nx = h->next; FLAGS(h) &= ~1ULL; h = nx; }
            }
        }
    }
    armyRelationTableBuild((char*)m1, 3);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m1[u->f4[8]]) {
            if (((gameDataSettingsPtr(&lbl_803CAB38)[1] >> 28) & 3) != 2) FLAGS(u) &= ~1ULL;
            if (!((*gameDataSettingsPtr(&lbl_803CAB38) >> 12) & 1) && mapSquareInBounds(lbl_803EC898, u->x102, u->y103)) {
                unitTurnAnimStart(u, 0x10, 0, 0.0f, 0);
            }
            FLAGS(u) &= ~0x800ULL;
        }
    }
    armyRelationTableBuild((char*)m0, 0);
    for (i2 = 1; i2 <= 0xfe; i2++) {
        u2 = unitAt(i2);
        if (u2->ec && m0[u2->f4[8]]) {
            u8 d = *((u8*)u2 + 0x379);
            if ((s8)d < 0) d = *((u8*)u2->ec + 0xE3);
            u2->f37c += d;
            {u64 mm = ~0ULL; FLAGS(u2) &= mm;}
        }
    }
    mapUnitsAndFogRefresh(lbl_803EC898);
}
}
