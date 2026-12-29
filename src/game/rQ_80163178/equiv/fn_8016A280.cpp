#include "game/names.h"
/* aiUseItemBestTileSearch: functionally equal (regs level per tools/check_regs.py; registers differ from the original). AI: best tile from which to use an item on t. Declarations copied from fn_8016A9BC.cpp (bodies stripped). */
/* symcheck: (b) block 17: operands of an inequality test the other way round (cmplw), tested by bne only (clean with --eqsym). */
/* AI: closest tile searches on the map. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
struct Ar { void* vt; u32 k; };
extern "C" {
extern ListHdr lbl_803E7320[];
extern s16 lbl_8036B278[];
extern s16 lbl_8036B060[][2];
extern u8 lbl_80387308[];
extern u8 lbl_80387800[];
void aiBuildMoveRangeAnyArmy(Unit*, int, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
void pairListInit(ListHdr*);
void neighboursTilesVisitAll(void*, int, int);
int kind5NodeExists(int, int, int);
u16 aiThreatValueAtTile(int, int);
void* mapCellTerrainRecord(Map*, int, int);
int aiCountFilteredNeighbourUnits(int, int, Filt*);
void aiFillAndMoveToward(Unit*, int, int, int, u16, int, int, int);
void mapPlaneFill(Map*, int, int);
void mapPlaneSelect(Map*, int);
s8 unitEffectiveMovement(Unit*);
int mapSquareInBounds(Map*, int, int);
u8 mapCellTerrainId(Map*, int, int);
u8* terrainRecordById(u8);
u8 itemMaxRange(u8*, Unit*);
u8 itemMinRangeByte(u8*, Unit*);
void aiMarkAttackDiamond(int, int, u8, u8, int);
int aiMoveLimitHpOrDefault(Unit*);
int aiTileBonusHalfThunk(Unit*, int, int, int);
int surroundingsScore(Unit*, int, int, int);
void mapGridAddDiamond(Map*, int, int, int, int);
static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)armyRelation(a->team, b->team) == w;
}

BOOL aiFindEventMoveTile(Unit* u, u32 fl, u32 k, s16* ox, s16* oy);

u8 aiMoveToHealingTileAnywhere(Unit* u, u32 lim);


BOOL aiUseItemBestTileSearch(Unit* u, Unit* t, Inv* p, Filter* f, s16* ox, s16* oy);

int aiCountHurtAlliesInRing(Unit* u, int x, int y, int a, int r);
}


/* ---- aiUseItemBestTileSearch ---- */
#define GM ((Map*)&lbl_803EC898)
extern "C" {
BOOL aiUseItemBestTileSearch(Unit* u, Unit* t, Inv* p, Filter* f, s16* ox, s16* oy) {
/*P*/
    Map* m = &lbl_803EC898;
    int best;
    int s;
    int y;
    int x;
/*E*/
    {
        u8 a = p->item ? itemMaxRange(p->item, u) : 0;
        u8 b = p->item ? itemMinRangeByte(p->item, u) : 0;
        aiMarkAttackDiamond(t->x, t->y, b, a, 7);
    }
    best = 0x80000000;
    for (y = GM->y0; y <= GM->y1 - 1; y++) {
        for (x = GM->x0; x <= GM->x1 - 1; x++) {
            if (GM->costS[(s8)x + (s8)y * 0x40] >= 0 && GM->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y) && m->g4[(s8)x + (s8)y * 0x40] != 0 &&
                (m->ter[0][(s8)x + (s8)y * 0x40] == 0 || m->ter[0][(s8)x + (s8)y * 0x40] == u->tid)) {
                if (f->at((int)t, (s16)x, (s16)y)) {
                    int d = aiThreatValueAtTile((s8)x, (s8)y);
                    if (aiMoveLimitHpOrDefault(u) >= d) {
                        s = aiTileBonusHalfThunk(u, x, y, 0);
                        s += surroundingsScore(u, x, y, 0);
                        s -= (aiThreatValueAtTile((s8)x, (s8)y) >> 4);
                        s -= m->cost2S[(s8)x + (s8)y * 0x40];
                        if (best < s) {
                            *ox = x;
                            best = s;
                            *oy = y;
                        }
                    }
                }
            }
        }
    }
    return best != 0x80000000;
}
}
