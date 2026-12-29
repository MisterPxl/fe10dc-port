#include "game/names.h"
// faceBrightProcInit 7/17 (r4/r5/r6 colours). faceSystemInit size 0x9C vs 0xAC: loop unrolled over per-array base registers r5..r9.
// sheetCacheAge 36/40 and sheetCacheAcquire 50/59: need stmw and per-array induction pointers; structure right, registers not.
void faceBrightProcInit(DimP* p) {
    FaceX* f = (FaceX*)lbl_803E50D0[p->idx];
    p->t = 0;
    int v = f->m41;
    p->from = v;
    if (v < p->to) {
        p->mode = 0;
        return;
    }
    p->mode = 4;
}

void* faceSystemInit() {
    FaceCache* c = &lbl_803E7200;
    for (int i = 0; i < 8; i++) {
        c->res[i] = NULL;
        c->key[i] = NULL;
        c->del[i] = 0;
        c->ref[i] = 0;
    }
    return procCreate(lbl_80382918, (void*)2);
}

void sheetCacheAge() {
    char buf[0x40];
    FaceCache* c = &lbl_803E7200;
    int z = 0;
    void** r = c->res;
    s16* n = c->ref;
    s16* d = c->del;
    void** k = c->key;
    for (int i = 0; i < 8; i++, n++, d++, k++, r++) {
        if (*r != NULL && *n == 0) {
            if ((*d = *d - 1) == 0) {
                facePathForSheet(*k, buf);
                tplRelease(r);
                *k = (void*)z;
            }
        }
    }
}

void* sheetCacheAcquire(void* name) {
    char buf[0x40];
    FaceCache* c = &lbl_803E7200;
    void* k = faceIdDummy(name);
    void* r = NULL;
    for (int i = 0; i < 8; i++) {
        if (k == c->key[i]) {
            c->ref[i]++;
            return c->res[i];
        }
    }
    for (int j = 0; j < 8; j++) {
        if (c->res[j] == NULL) {
            facePathForSheet(k, buf);
            void** pr = &c->res[j];
            tplLoadAndBindFlags(pr, buf, 0x2080);
            c->ref[j] = 1;
            r = *pr;
            c->key[j] = k;
            break;
        }
    }
    return r;
}

