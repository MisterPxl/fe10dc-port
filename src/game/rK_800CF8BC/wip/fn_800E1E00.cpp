#include "game/names.h"
/* Near misses from fn_800E1E00.cpp. Same declarations as that file.
 * effectRecordPreload: 17 words with the body written in place (see below it is the
 *   wrapper form, 31 words). Only m/mode/snd/base registers rotate: m should sit
 *   in r29 below the lis base (r31), but always lands in r31.
 * effectCameraFramingUpdate: 11 words in plain form, 19 with this wrapper. Outer h should be
 *   r30 and the inlined quakeOf h r29; they come out swapped. Writing quakeOf in
 *   place fixes the registers but mirrors the stack slots. */
static inline int openFile(const char* path, int mode) {
    if (fileTableFlagsOfName(path) == 0x40000) {
        return 0;
    }
    filePreloadByName(path, mode);
    return 1;
}

static inline void loadChain(ModelDef* m) {
    /*P*/
    SndLoad* l;
    WaitProc* w;
    void* snd;
    int mode;
/*E*/
    char name[0x40];
    char path[0x40];
    fn_80290DDC(path, "%s%s.cmp", "yme/", effectFilePathBuild(m, name));
    mode = 0;
    {
        u16 fl = m->flags;
        if (fl & 0x400) mode = 0x2040;
        if (fl & 0x200) mode = 0x2080;
        if (fl & 0x800) mode |= 0x200;
    }
    if (openFile(path, mode)) {
        snd = m->snd;
        if (snd) {
            l = sceneryRootGet();
            if (l && l->parent) {
                if (soundRequestCountGet() >= 0x18) {
                    nodeTableDestroyByScript(lbl_80384218);
                }
                w = procFindByScript(lbl_80384218);
                if (!w) {
                    w = (WaitProc*)procCreate(lbl_80384218, l->parent);
                }
                if (!soundRequestExistsByName(snd)) {
                    soundRequestAddByName(snd, 0x10000);
                    w->n34++;
                }
                w->n30++;
                w->t38 = 0;
            }
            {
                WaitProc* w2 = procFindByScript(lbl_80384218);
                if (w2) {
                    w2->n30--;
                    w2->t38 = 0;
                }
            }
        }
        if (subName(m->sub10)) {
            effectRecordPreload(subName(m->sub10));
        }
        if (subName(m->sub12)) {
            effectRecordPreload(subName(m->sub12));
        }
    }
}

#pragma use_lmw_stmw on
#pragma push
#pragma auto_inline off
void effectRecordPreload(const char* s) {
    if (s) {
        ModelDef* m = residentSymbolFind(s);
        if (m) {
            loadChain(m);
        }
    }
}
#pragma pop
#pragma use_lmw_stmw off

static inline Vec quakeOf(ModelProc* p) {
    Vec r = {0.0f, 0.0f, 0.0f};
    AnimHost* h = p->d->h;
    if (h) {
        int i = gActorFindBoneByName(h, "quake");
        if (i >= 0) {
            Vec a;
            Vec b;
            gActorBoneAt(h, i)->flags |= 0x08000000;
            a = gActorBoneWorldPosition(h, i);
            matrixGetTranslation(&h->o10, &b);
            fn_80313484(&a, &b, &r);
        }
    }
    return r;
}

static inline void quakeTick(ModelProc* p, AnimHost* h) {
    if (h) {
        Vec v = quakeOf(p);
        if (fn_80313508(&v) > 0.0f) {
            CamH* c = cameraGetActive();
            if (c) {
                Vec t = v;
                c->v08(&t);
            }
        }
        if (gActorHasAnyEvent(h)) {
            if (gActorHasEventId(h, 0xF)) {
                cameraSetZoomTier(cameraGetActive(), 0);
            }
            if (gActorHasEventId(h, 0x10)) {
                cameraSetZoomTier(cameraGetActive(), 2);
            }
        }
    }
}

void effectCameraFramingUpdate(ModelProc* p) {
    quakeTick(p, p->d->h);
}

