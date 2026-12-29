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
#if TARGET_PC
    /* The computer can sleep while the game is open: such a frame takes hours. A frame adds at most
       one second to the play time (60750000 ticks). */
    u64 d = gameTimeElapsedTicks();
    if (d > 60750000) d = 60750000;
    g->t_a0 += d;
    g->t_a8 += d;
#else
    g->t_a0 += gameTimeElapsedTicks();
    g->t_a8 += gameTimeElapsedTicks();
#endif
}

extern "C" void gameDataChapterSet(GameData* g, u8 id) {
    if (g->b10 != id) {
        g->b10 = id;
        if (chapterDataFind(id)) {
            g->b92 = chapterAffinityIndex(chapterDataFind(g->b10));
        }
    }
}
