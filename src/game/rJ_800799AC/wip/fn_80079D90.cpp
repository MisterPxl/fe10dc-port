#include "game/names.h"
/* Near misses from fn_800799AC.cpp (fragments, need its declarations).
 * cardOpDone: only the epilogue order differs (lwz r0 before lwz r31).
 * cardOpenAndStartRead: base register should be r6, then reused for the 0 argument;
 * here the base goes to r8.
 */
void cardOpDone(int) {
    lbl_803CD8E0.result = fn_802F1C8C(lbl_803CD8E0.fd);
    lbl_803CD8E0.busy = 0;
}

void cardOpenAndStartRead(Proc* p) {
    if (checkError(p)) {
        return;
    }
    lbl_803CD8E0.result = cardFileFindAndOpen(lbl_803CD8E0.fd, lbl_80362390 + 8, lbl_803CD8E0.cmdBlock);
    switch (lbl_803CD8E0.result) {
    case -4:
        nodeDestroy(p);
        break;
    default:
        lbl_803CD8E0.dirOpen = 1;
        lbl_803CD8E0.busy = 1;
        lbl_803CD8E0.result = fn_802F531C(lbl_803CD8E0.cmdBlock, lbl_803CD8E0.data, 0x26000, 0, cardOpDone);
        if (lbl_803CD8E0.result < 0) {
            procScriptGotoState(p, 0x63);
            lbl_803CD8E0.busy = 0;
        }
        break;
    }
}

