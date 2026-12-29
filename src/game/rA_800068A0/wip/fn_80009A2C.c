#include "game/names.h"
/* gActorTrailRecordPose (GActor_UpdateTrail): near miss, 36 of 103 words differ, all
 * volatile-register numbering inside the inlined gActorTrailSetColour (theirs uses
 * one register more: list in r5, i in r3). Same issue as wip/fn_80009454.c.
 * Needs ../fn_80006CF8.c. */
/* GActor_UpdateTrail */
void gActorTrailRecordPose(GActor* a) {
    GChildList* list;
    s32 i;
    if (a == NULL || (list = a->children) == NULL) {
        return;
    }
    for (i = list->count - 1; i >= 0; i--) {
        gAnimPoseCopy(i == 0 ? a : list->items[i - 1], list->items[i]);
    }
    {
        GColor col = list->color;
        gActorTrailSetColour(a, &col);
    }
    if (list->x2 < list->count) {
        list->x2++;
    }
}
