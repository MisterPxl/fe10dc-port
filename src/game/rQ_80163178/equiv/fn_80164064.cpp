#include "game/names.h"
/* aiMoveToHealingTileAnywhere: functionally equal (regs level per tools/check_regs.py; registers differ from the original). AI: move toward a tile near a unit that needs help. Declarations copied from fn_8016A9BC.cpp (bodies stripped). */
/* symcheck: (b) block 39: the two bytes of an equality test are compared the other way round (cmplw a,b / cmplw b,a), tested by beq only (clean with --eqsym). */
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


/* ---- aiMoveToHealingTileAnywhere ---- */
#if TARGET_PC
struct T181 { u8 pad[8]; FE10_BP32(u8) p8; };   /* TerrainData record: big-endian file data */
#else
struct T181 { u8 pad[8]; u8* p8; };
#endif
extern "C" {
u8 aiMoveToHealingTileAnywhere(Unit* u, u32 lim) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    } else {
/*P*/
        Map* m = &lbl_803EC898;
        int cb = 0x7FFFFFFF;
        int best = 0xFF;
        int bx;
        int by;
        int y;
        int x;
        Unit* v;
/*E*/
        Filt g;
        aiBuildMoveRangeOwnArmy(u, 6, lbl_803EC898.w * m->h);
        for (y = m->y0; y <= m->y1 - 1; y++) {
            for (x = m->x0; x <= m->x1 - 1; x++) {
                if (m->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y) && lim >= aiThreatValueAtTile((s8)x, (s8)y)) {
                    if (((T181*)mapCellTerrainRecord(m, (s8)x, (s8)y))->p8[6]) {
                        if (m->ter[0][(s8)x + (s8)y * 0x40]) {
                            v = UnitGet(m->ter[0][(s8)x + (s8)y * 0x40]);
                            if (SameT(u, v, 1)) continue;
                            if (!(v->w3B4 & 0x7000000) || (v->w3B4 & 4)) {} else continue;
                        }
                    } else {
                        if (m->ter[0][(s8)x + (s8)y * 0x40] == 0) continue;
                        v = UnitGet(m->ter[0][(s8)x + (s8)y * 0x40]);
                        if (SameT(u, v, 1)) continue;
                        if (!(v->w3B4 & 4)) continue;
                    }
                    {
                        int c;
                        g.u = u;
                        g.vt = lbl_80387308;
                        c = aiCountFilteredNeighbourUnits((s16)x, (s16)y, &g);
                        if (c <= cb && m->curS[(s8)x + (s8)y * 0x40] < best) {
                            cb = c;
                            best = (u8)m->curS[(s8)x + (s8)y * 0x40];
                            bx = (s16)x;
                            by = (s16)y;
                        }
                    }
                }
            }
        }
        if (cb != 0x7FFFFFFF && m->ter[0][(s8)bx + (s8)by * 0x40] != u->tid) {
            int K = 0x10000;
            aiFillAndMoveToward(u, bx, by, 1, (u16)(K - 1), 0, 0, -1);
        }
        return lbl_804183F0.done;
    }
}
}
