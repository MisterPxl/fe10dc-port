#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void chapterStartInitForGameData(void) {
    chapterStartInit(&lbl_803CAB38);
}

extern "C" void gameDataPhaseFieldsReset(GameData* g) {
    g->t_a8 = 0;
    lbl_803CAB38.b9d = 0;
    lbl_803CAB38.b91 = 0;
    g->w104[0] = 0;
    g->w104[1] = 0;
    g->w104[2] = 0;
    g->w104[3] = 0;
    g->w104[4] = 0;
    g->w104[5] = 0;
    g->w104[6] = 0;
    g->w104[7] = 0;
    g->w104[8] = 0;
    g->w104[9] = 0;
    g->w104[10] = 0;
    g->w104[11] = 0;
}
