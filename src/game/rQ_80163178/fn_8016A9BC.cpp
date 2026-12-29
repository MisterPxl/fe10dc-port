#include "game/names.h"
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

int aiCountHurtAlliesInRing(Unit* u, int x, int y, int a, int r) {
    int n = 0;
    int x0, y0, x1, y1, yy;
    mapPlaneSelect(&lbl_803EC898, 7);
    mapPlaneFill(&lbl_803EC898, 0xC, -1);
    mapGridAddDiamond(&lbl_803EC898, (s8)x, (s8)y, (s8)r, 1);
    mapGridAddDiamond(&lbl_803EC898, (s8)x, (s8)y, (s8)(a - 1), -1);
    mapPlaneSelect(&lbl_803EC898, 6);
    x0 = x - r;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y0 = y - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = x + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = y + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(x - xx) + ABS(y - yy) && lbl_803EC898.cost2S[(s8)xx + (s8)yy * 0x40] >= 0 && lbl_803EC898.b5S[(s8)xx + (s8)yy * 0x40] == 0 && !aiTileClosedToArmy2Unit(0, (s8)xx, (s8)yy) && lbl_803EC898.ter[0][(s8)xx + (s8)yy * 0x40]) {
                Unit* v = UnitGet(lbl_803EC898.ter[0][(s8)xx + (s8)yy * 0x40]);
                if (!SameT(u, v, 1) && (v->w3B4 & 1)) {
                    n++;
                }
            }
        }
    }
    return n;
}
}
