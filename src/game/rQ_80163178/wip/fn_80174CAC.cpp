#include "game/names.h"
/* procCpTwiceMoveSeqVSStep: near miss, 172 scorer lines; &lbl_803CA870 gets CSE'd into a saved register (orig rematerialises lis/addi at each call), and y/x1 swap. */
/* AI: pick the best-scoring tile in move range for a unit with no target (names guessed). */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
#define B116(u) (*((u8*)(u) + 0x116))
#define B3BB(u) (*((u8*)(u) + 0x3BB))
extern "C" {
void aiHookNop(AiCfg*, Unit*);
void* memset(void*, int, u32);
void actionStateLockAndClearActed(AiAct*);
void moveSessionResetFromUnit(AiAct*);
void aiRecomputeFlagsForUnit(Unit*);
void aiBuildDangerMap(Unit*);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
s8 unitEffectiveMovement(Unit*);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
int aiTileScoreWithSurroundings(Unit*, int, int);
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
void moveSessionCommit(AiAct*, int);

u8 procCpTwiceMoveSeqVSStep(void) {
    /*P*/
    int y1;
    int d;
    int v;
    Map* m;
    int best;
    int bx;
    int by;
    int ux;
    int uy;
    int rng;
    int x0;
    int y;
    int x1;
    Unit* u;
    int x;
/*E*/
    m = &lbl_803EC898;
    best = 0x80000000;
    u = lbl_803CA870.unit;
    u->m3D0[0] = 0x40;
    u->b3BC = 0;
    aiHookNop(&lbl_804183F0, u);
    lbl_804183F0.done = 0;
    memset(lbl_804183F0.res, 0, 0x14);
    actionStateLockAndClearActed(&lbl_803CA870);
    moveSessionResetFromUnit(&lbl_803CA870);
    aiRecomputeFlagsForUnit(u);
    aiBuildDangerMap(u);
    v = *((u8*)&lbl_803CA870 + 0x15);
    d = v - unitEffectiveMovement(u);
    B116(u) += d;
    B3BB(u) = d;
    aiBuildMoveRangeOwnArmy(u, 6, -1);
    ux = u->x;
    uy = u->y;
    rng = unitEffectiveMovement(u);
    x0 = ux - rng;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y = uy - rng;
    if (y < lbl_803EC898.y0) {
        y = lbl_803EC898.y0;
    }
    x1 = ux + rng;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + rng;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            if (rng >= ABS(ux - x) + ABS(uy - y)) {
                if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) {
                    u8 t = m->ter[0][(s8)x + (s8)y * 0x40];
                    if (t == 0 || t == u->tid) {
                        int s = aiTileScoreWithSurroundings(u, x, y);
                        if (s > best) {
                            best = s;
                            bx = x;
                            by = y;
                        }
                    }
                }
            }
        }
    }
    B116(u) -= d;
    B3BB(u) = 0;
    if (best > (int)0x80000000) {
        aiStartMove(1, (s8)bx, (s8)by, 0, (s8)bx, (s8)by, -1, 0, 0);
    } else {
        moveSessionCommit(&lbl_803CA870, 0);
    }
    return lbl_804183F0.done;
}
}
