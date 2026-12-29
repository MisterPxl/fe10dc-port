#include "game/names.h"
#include "game/rF_8017F400/gmap.h"

#pragma auto_inline off

extern "C" {

extern void nodeDestroy(void* proc);  /* delete process */
extern void gameHeapFree(void* p);     /* free */
extern void* heapAllocActive(u32 size, const char* tag, int arg); /* alloc */
extern void* procCreate(void* cls, void* parent);           /* create process */
extern void* memset(void* p, int c, u32 n);
extern void worldMapDispUpdateStep(GMap* g);
extern void worldMapDispDraw(GMap* g);
extern void worldMapReleaseFiles(GMap* g);
extern void worldMapLoadFiles(GMap* g);
extern void worldMapInit(GMap* g, u8 idx, GMapInfo* info, GMapProc* proc);
extern u8 lbl_80387FF0[]; /* process class: GMapProc */

/* GMapProc update / draw */
void procGMapDispUpdate(GMapProc* p)
{
    worldMapDispUpdateStep(lbl_804CB908[p->idx]);
    worldMapDispDraw(lbl_804CB908[p->idx]);
}

static inline void GMapEntC_Stop(GMapEntC* e)
{
    if (e->state) {
        e->state = 3;
    }
}

static inline void GMap_StopAllC(GMap* p)
{
    GMapEntC* e = p->c;
    for (int i = 0; i < 9; i++) {
        if (p->c[i].state) {
            e->state = 3;
        }
        e++;
    }
}

static inline void GMap_ClearA(GMap* g)
{
    GMapEntA* a = g->a;
    for (int i = 0; i < 20; i++, a++) {
        a->state = 0;
        if (a->proc != NULL) {
            nodeDestroy(a->proc);
            a->proc = NULL;
        }
    }
}

static inline void GMap_ClearB(GMap* g)
{
    GMapEntB* b = g->b;
    for (int i = 0; i < 10; i++, b++) {
        b->state = 0;
        if (b->model != NULL) {
            nodeDestroy(b->model);
            b->model = NULL;
        }
    }
}

static inline void Proc_Delete(void*& proc)
{
    if (proc != NULL) {
        nodeDestroy(proc);
        proc = NULL;
    }
}
#if TARGET_PC
static inline void Proc_Delete(ptr32<void>& proc)   /* host: 32-bit proc slots */
{
    if (proc != NULL) {
        nodeDestroy(proc);
        proc = NULL;
    }
}
#endif

/* GMapProc destroy */
void procGMapDispDtor(GMapProc* p)
{
    worldMapReleaseFiles(lbl_804CB908[p->idx]);
    GMap_ClearA(lbl_804CB908[p->idx]);
    GMap_ClearB(lbl_804CB908[p->idx]);
    GMap_StopAllC(lbl_804CB908[p->idx]);
    Proc_Delete(lbl_804CB908[p->idx]->proc21C);
}

/* create gmap for chapter id */
void procGMapDispSpawn(const char* id, void* parent)
{
    GMapInfo* info = lbl_80387D10;
    for (;;) {
        if (fn_80291188(id, info->id) == 0) {
            break;
        }
        info++;
    }
    for (int i = 0; i < 2; i++) {
        if (lbl_804CB908[i] == NULL) {
            GMap* g;
            g = lbl_804CB908[i] = (GMap*)heapAllocActive(sizeof(GMap), lbl_8036BA4C + 0x1A3, 0);
            memset(g, 0, sizeof(GMap));
            g->proc = (GMapProc*)procCreate(lbl_80387FF0, parent);
            g->proc->idx = i;
            worldMapInit(g, i, info, g->proc);
            worldMapLoadFiles(g);
            return;
        }
    }
}

/* find gmap by chapter id */
GMap* worldMapFindByName(const char* id)
{
    for (int i = 0; i < 2; i++) {
        if (lbl_804CB908[i] != NULL && fn_80291188(lbl_804CB908[i]->info->id, id) == 0) {
            return lbl_804CB908[i];
        }
    }
    return NULL;
}

}
