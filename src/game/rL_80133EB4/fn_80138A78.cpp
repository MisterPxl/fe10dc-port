#include "game/names.h"
/* Minimap start: allocates the render target and queues the capture of the map. */
#include "game/rL_80133EB4/map3d.h"
#if TARGET_PC
struct Mini {
    f32 x, y, sx, sy;
    f32 w, h;
    u8 pad18[4];
    FE10_P32(void) tex;
};
#else
struct Mini {
    f32 x, y, sx, sy;
    f32 w, h;
    u8 pad18[4];
    void* tex;
};
#endif
extern "C" {
extern Mini* lbl_804CB85C;
extern u8 lbl_804CB830;
extern char lbl_803694D4[];
extern u8 lbl_803EC898[];
extern u8 lbl_80386090[];
extern Mini* fn_80079150(int);
extern int fn_8030585C(u16, u16, int, int, int);
extern void* heapAllocFileCacheMode(int, char*, int);
extern void DCInvalidateRange(void*, u32);
extern void mapOverviewCameraSetup(MapModel*);
extern void mapOverviewCopyToTexture(MapModel*);
extern void sceneCallbackRegister(int, int, void (*)(MapModel*), MapModel*);
extern void sceneryEntryUpdate(Mesh*, int, int);
extern void spriteCreateActive(void*, void*);

static inline BOOL IsShadow() {
    BOOL r = 1;
    if (lbl_804CB830 != 1 && lbl_804CB830 != 2) r = 0;
    return r;
}

static inline Mesh* MeshI(MapModel* mm, int i) { return &mm->mesh[i]; }
static inline void Cull(MapModel* mm) {
    int i;
    Mesh* m;
    for (i = 0; i < mm->nMesh; i++) {
        m = MeshI(mm, i);
        if ((m->group->flags & 0x20000000) && (lbl_803EC898 + 0x200D)[m->ty * 0x40 + m->tx] == 0) m->flags |= 0x20;
    }
}
static inline void Start(MapModel* mm) {
    sceneCallbackRegister(1, 0x41, mapOverviewCameraSetup, mm);
    if (mm->x04) {
        int i; Mesh* m = mm->mesh;
        for (i = 0; i < mm->nMesh; i++, m++) m->flags &= ~0x20;
    }
    if (IsShadow()) Cull(mm);
    {
        int i; Mesh* m = mm->mesh;
        for (i = 0; i < mm->nMesh; i++, m++) sceneryEntryUpdate(m, 0, 0);
    }
    sceneCallbackRegister(3, 0x9D, mapOverviewCopyToTexture, mm);
}
void mapOverviewCreate(MapModel* mm, void* proc, f32 x, f32 y, f32 s, f32 mn, f32 w, f32 h) {
    lbl_804CB85C = fn_80079150(0x20);
    lbl_804CB85C->x = x;
    lbl_804CB85C->y = y;
    lbl_804CB85C->w = w;
    lbl_804CB85C->h = h;
    if (s * h / w < mn) s = mn;
    if (s > 64.0f) s = 64.0f;
    lbl_804CB85C->sx = s;
    lbl_804CB85C->sy = s;
    if (w > h) {
        lbl_804CB85C->sx *= w / h;
    } else {
        lbl_804CB85C->sy *= h / w;
    }
    int sz = fn_8030585C((u16)w, (u16)h, 4, 0, 0);
    lbl_804CB85C->tex = heapAllocFileCacheMode(-sz, lbl_803694D4 + 0x103, 0);
    DCInvalidateRange(lbl_804CB85C->tex, sz);
    if (proc == 0) {
        Start(mm);
    } else {
        spriteCreateActive(lbl_80386090, proc);
    }
}
}
