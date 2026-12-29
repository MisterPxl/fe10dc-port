#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void phaseAdvance(RankData* g) {
    switch (g->b11) {
    case 0:
        g->b11 = 3;
        break;
    case 3:
        g->b11 = 1;
        break;
    case 1:
        g->b11 = 2;
        break;
    case 2:
        g->b11 = 0;
        g->h12++;
        if (g->h12 > 0x270f) {
            g->h12 = 0x270f;
        }
        break;
    }
}

extern "C" void gameDataPlayTimeAccumulate(GameData* g) {
    g->t_a0 += gameTimeElapsedTicks();
    g->t_a8 += gameTimeElapsedTicks();
}

extern "C" void gameDataChapterSet(GameData* g, u8 id) {
    if (g->b10 != id) {
        g->b10 = id;
        if (chapterDataFind(id)) {
            g->b92 = chapterAffinityIndex(chapterDataFind(g->b10));
        }
    }
}
