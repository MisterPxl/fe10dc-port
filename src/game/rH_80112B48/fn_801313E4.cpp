#include "game/names.h"
/* Battle-speed/bgm-like process at the end of the region, 801313E4..80131534. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_80385E68[];
extern char lbl_803692C0[];
extern void* procCreate(void*, void*);
extern void* procFindByScript(void*);
extern void procScriptGotoState(void*, int);
extern void nodeTableDestroyByScript(void*);
extern void* heapAllocActive(int, char*, int);
extern void eventCameraBeginMode(void*, int);
extern void eventCameraStep(void*, f32);

#if TARGET_PC
struct Fx {
    u8 pad0[0x34];
    FE10_P32(void) v34;
    int v38;
    u8 v3C;
    u8 pad3D[3];
    FE10_P32(void) v40;
    u8 v44;
    u8 v45;
};
#else
struct Fx {
    u8 pad0[0x34];
    void* v34;
    int v38;
    u8 v3C;
    u8 pad3D[3];
    void* v40;
    u8 v44;
    u8 v45;
};
#endif

void eventCameraCreate(void* parent) {
    Fx* p = (Fx*)procCreate(lbl_80385E68, parent);
    p->v40 = heapAllocActive(0xa00, lbl_803692C0 + 0x17, 0);
    p->v44 = 0;
    p->v45 = 0;
    p->v34 = 0;
    p->v3C = 0;
}

void eventCameraStart(u32 k) {
    void* p = procFindByScript(lbl_80385E68);
    if (p) {
        eventCameraBeginMode(p, (u8)k);
    }
}

void eventCameraClearKeys(void) {
    Fx* p = (Fx*)procFindByScript(lbl_80385E68);
    if (p) {
        p->v44 = 0;
        p->v3C = 0;
        procScriptGotoState(p, 0);
    }
}

void eventCameraDelete(void) {
    nodeTableDestroyByScript(lbl_80385E68);
}

void eventCameraSeekToEnd(void) {
    Fx* p = (Fx*)procFindByScript(lbl_80385E68);
    if (p) {
        eventCameraStep(p, p->v38);
    }
}

BOOL eventCameraIsActive(void) {
    Fx* p = (Fx*)procFindByScript(lbl_80385E68);
    if (p && p->v3C == 0) {
        return 1;
    }
    return 0;
}

}
