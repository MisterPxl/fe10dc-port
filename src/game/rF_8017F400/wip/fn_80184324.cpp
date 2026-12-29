#include "game/names.h"
/* worldMapDestroy: near miss (14 of 29 words). Original keeps the u8 idx in r30 and re-shifts it for each
   index; CW here keeps idx*4 instead. Best attempt below (two stores: reloaded g->idx, then cached idx). */
#include "game/rF_8017F400/gmap.h"
extern "C" {
extern void nodeDestroy(void* proc);
extern void gameHeapFree(void* p);
void worldMapDestroy(GMap* g)
{
    nodeDestroy(g->proc);
    u8 idx = g->idx;
    if (lbl_804CB908[idx] != NULL) {
        gameHeapFree(lbl_804CB908[idx]);
        lbl_804CB908[g->idx] = NULL;
        lbl_804CB908[idx] = NULL;
    }
}
}
