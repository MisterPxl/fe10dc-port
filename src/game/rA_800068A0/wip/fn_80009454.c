#include "game/names.h"
/* gActorTrailBuild (GActor_CreateTrail): near miss, 17 of 164 words differ.
 * The colour tail is gActorTrailSetColour inlined with a stack copy of a->color.
 * Only r6/r7 (trail list pointer vs. item offset) are swapped inside the
 * inlined loop. Paste into ../fn_80006CF8.c before gActorTrailRebuildFlaggedParts to test. */
static inline void GActor_SetTrailColorP(GActor* a, const GColor* c) {
    GChildList* list;
    s32 i;
    if (a == NULL || (list = a->children) == NULL) {
        return;
    }
    list->color = *c;
    for (i = 0; i < list->count; i++) {
        s32 al = a->color.a - (a->color.a * i) / list->x2;
        al = al * c->a / 255;
        gActorSetAlpha(list->items[i], al);
        gActorSetRgb(list->items[i], c->r, c->g, c->b);
    }
}

#pragma use_lmw_stmw on
/* GActor_CreateTrail */
void gActorTrailBuild(GActor* a, s32 n, u8 mode) {
    GRes48* r48 = GActor_Find48(a);
    void* save48 = r48->x48;
    GRes44* save44;
    s32 i;
    GActor* c;
    if (n == 0) {
        return;
    }
    if (mode != 1) {
        s32 cnt = 0;
        s32 j;
        for (j = 0; j < r48->entryCount; j++) {
            if (r48->entries[j].flags & 0x200) {
                cnt++;
            }
        }
        if (cnt == 0) {
            return;
        }
        r48->x48 = NULL;
    }
    save44 = a->x44;
    a->children = (GChildList*)heapAllocActive(0xC, lbl_80360AAC + 0x24, 0);
    a->children->mode = mode;
    a->children->count = n;
    a->children->x2 = 0;
    a->children->items = (GActor**)heapAllocActive(n * 4, lbl_80360AAC + 0x24, 0);
    for (i = 0; i < n; i++) {
        c = gActorCreate();
        a->children->items[i] = c;
        c->parent = a;
        c->flags = a->flags;
        c->x84 = a->x84;
        c->x88 = a->x88;
        c->x82 = a->x82;
        gActorBuffersAllocate(c);
        gAnimPoseCopy(a, c);
    }
    {
        GColor col = a->color;
        GActor_SetTrailColorP(a, &col);
    }
    r48->x48 = save48;
    a->x44 = save44;
}
#pragma use_lmw_stmw off

