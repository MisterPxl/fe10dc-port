#include "game/names.h"
/* reinforceItemListDone: near miss, 53 of 99 words differ. Depends on types and helpers from ../fn_800235B8.cpp; goes there in address order. */
void reinforceItemListDone(Mnu* p) {
    mnuAdd(p);
    procChildCountDec(p->p50);
    nodeUnblock(p);
}
