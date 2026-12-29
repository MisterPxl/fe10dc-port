#include "game/names.h"
// 11/63: original has li r0,0; ori r0,r0,0x204C at the end (one extra word); no spelling found.
void fxEntityRelease(Chr* c) {
    if (c->mdl != NULL) {
        gSceneDeferredCallAdd(gActorDestroy, c->mdl);
        if (c->m34 != NULL) {
            gSceneDeferredCallAdd(fileTableReleaseByHandle, c->m34);
        }
        if (c->m38 != NULL) {
            gSceneDeferredCallAdd(fileTableReleaseByHandle, c->m38);
            c->m38 = NULL;
        }
        c->mdl = NULL;
        c->m7c = NULL;
        c->m34 = NULL;
        for (int i = 0; i < 2; i++) {
            if (c->m3c[i] != NULL) {
                nodeDestroy(c->m3c[i]);
                c->m3c[i] = NULL;
            }
        }
        nodeDestroyChildrenWithScript(c, lbl_80382550);
        if (c->m98 != NULL) {
            nodeDestroy(c->m98);
            c->m98 = NULL;
        }
        c->flags = 0x204C;
    }
}
