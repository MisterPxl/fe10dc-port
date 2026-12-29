#include "game/names.h"
/* gActorBlendDelete (GActor_PopAnims): not matching. The original inlines
 * gActorBlendChainDestroy four levels deep (a->child .. 4th generation, then a call to
 * gActorBlendChainDestroy). With plain C, gActorBlendChainDestroy being self-recursive is never
 * inlined here; declaring gActorBlendChainDestroy `inline` inlines just one level
 * (0xAC of 0x148 bytes). Needs the GActor types from ../fn_80006CF8.c. */
/* GActor_PopAnims */
BOOL gActorBlendDelete(GActor* a) {
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x3FC, lbl_80360AAC + 0x42);
    }
    if (a->child == NULL) {
        return 0;
    }
    gActorBlendChainDestroy(a->child);
    a->child = NULL;
    a->x78 = 1.0f;
    return 1;
}
