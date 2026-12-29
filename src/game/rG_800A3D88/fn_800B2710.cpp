#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

// Battle character: release the model, sounds and effects.
extern "C" {
extern u8 lbl_80382550[];
void gActorDestroy(void*);
void fileTableReleaseByHandle(void*);
void gSceneDeferredCallAdd(void (*)(void*), void*);
void nodeDestroy(void*);
void nodeDestroyChildrenWithScript(Chr*, void*);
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
        c->flags = 0;
        c->flags |= 0x204C;
    }
}
}
