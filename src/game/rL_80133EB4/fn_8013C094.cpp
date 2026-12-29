#include "game/names.h"
/* Map events: quake, pitfall, doors, breakable walls, treasure, process callbacks. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

extern u8 lbl_803CB770[];
extern u8 lbl_803CAB38[];
extern u8 lbl_803697B4[];
extern u8 lbl_803EC898[];
extern u8 lbl_80386174[];
extern u8 lbl_803861B8[];
extern u8 lbl_803861FC[];
extern u8 lbl_80386268[];
extern u8 lbl_803862B8[];
extern u8 lbl_803862EC[];
extern u8 lbl_80386320[];
extern u8 lbl_8038634C[];
extern u8 lbl_80386378[];

extern MapModel* sceneryRootGet(void);
extern u32 sceneryIsLoaded(void);
extern void* cameraGetActive(void);
extern u32 randStir(void);
extern void* procFindByScript(void*);
#if TARGET_PC
extern FE10_PROTO void* procCreate(void*, p32arg);
#else
extern void* procCreate(void*, int);
#endif
extern void* procChildSpawnByPriority(void*, void*);
extern void nodeTableDestroyByScript(void*);
extern void nodeUnblock(void*);
extern int sceneryCollectEntriesAtPoint(MapModel*, int, int, u32, u32, Mesh**);
extern Mesh* sceneryFindEntryByFlags(MapModel*, int, int, u32, u32);
extern Mesh* sceneryFindAtFlagged(MapModel*, int, int, u32, u32);
#if TARGET_PC
extern int sceneryCollectAdjacentFresh(MapModel*, Mesh*, ptr32<Mesh>*);
#else
extern int sceneryCollectAdjacentFresh(MapModel*, Mesh*, Mesh**);
#endif
extern void sceneryRefreshTerrainAfterChange(MapModel*, int);
extern void sceneryEntryApplyAction(Mesh*, void*, int);
#if TARGET_PC
extern FE10_PROTO struct Trap * mapObjFindAt(void*, int, int, int);
#else
extern int mapObjFindAt(void*, int, int, int);
#endif
extern void mapObjFindOrInsert(void*, int, int, int, int);
extern void mapObjRemoveAt(void*, int, int, int);
extern void mapCursorSetTilePos(void*, f32, f32);
extern void effectRecordPreload(void*);
extern void sceneryEntrySetAlpha(Mesh*, int);
extern void sceneryEntrySetVisible(Mesh*, int);
extern void sceneryEntryAnimClampEnd(Mesh*);
extern void sceneryEntrySetLampLevel(Mesh*, int, int);
extern int sceneryEntryIsClosed(Mesh*);
extern int sceneryEntryIsOpen(Mesh*);
extern void unitsRefreshMapPositionsActiveArmies(void);
extern void sceneryEntryOpenInstant(Mesh*, int);
extern void sceneryEntryCloseInstant(Mesh*, int);
extern f32 lerpFloat(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void rockFallSpawnStones(void*, Mesh*, p32arg, p32arg);
#else
extern void rockFallSpawnStones(void*, Mesh*, int, int);
#endif

#if TARGET_PC
struct QuakeProc {
    u8 pad0[0x30];
    int count;   /* 0x30 */
    u32 angle;   /* 0x34 */
    int period;  /* 0x38 */
    int t;       /* 0x3C */
    f32 amp;     FE10_P32(void) cam;   /* 0x44 */
};
#else
struct QuakeProc {
    u8 pad0[0x30];
    int count;   /* 0x30 */
    u32 angle;   /* 0x34 */
    int period;  /* 0x38 */
    int t;       /* 0x3C */
    f32 amp;     /* 0x40 */
    void* cam;   /* 0x44 */
};
#endif

void procMapQuakeInit(QuakeProc* p) {
    p->t = 0;
    p->cam = cameraGetActive();
    p->angle = randStir() % 360;
}

void procMapQuakeSpawn(
#if TARGET_PC
f32 amp, int period, int count, void* parent
#else
f32 amp, int period, int count, int parent
#endif
) {
    if (amp != 0.0f && period != 0 && count != 0 && cameraGetActive() != 0 &&
        (count <= 0 || procFindByScript(lbl_80386174) == 0)) {
        QuakeProc* p = (QuakeProc*)procCreate(lbl_80386174, parent);
        p->period = period;
        p->amp = amp;
        p->count = count;
    }
}

BOOL sceneryDamageAtTile(int x, int y, void* a) {
    Mesh* list[16];
    int n = sceneryCollectEntriesAtPoint(sceneryRootGet(), x, y, 0x4200, 0x10, list);
    MapGroup* g;
    Mesh** lp = list;
    int i;
    for (i = 0; i < n; i++) {
        Mesh* m = *lp;
        g = m->group;
        if (!(m->flags & 4)) {
            sceneryEntryApplyAction(m, a, 5);
            if (g->flags & 0x1000000) {
                if (mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 0x12) == 0) {
                    mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x12, 0);
                }
            }
        }
        lp++;
    }
    return n != 0;
}

#if TARGET_PC
struct DoorProc {
    u8 pad0[0x18];
    FE10_P32(void) x18;
    u8 pad1C[0x30 - 0x1C];
    int x;        /* 0x30 */
    int y;        FE10_P32(Mesh) m38;    FE10_P32(Mesh) m3c;    FE10_P32(Mesh) m40;    FE10_P32(Mesh) m44;    /* 0x44 */
    int t;        /* 0x48 */
    int dur;      /* 0x4C */
};
#else
struct DoorProc {
    u8 pad0[0x18];
    void* x18;
    u8 pad1C[0x30 - 0x1C];
    int x;        /* 0x30 */
    int y;        /* 0x34 */
    Mesh* m38;    /* 0x38 */
    Mesh* m3c;    /* 0x3C */
    Mesh* m40;    /* 0x40 */
    Mesh* m44;    /* 0x44 */
    int t;        /* 0x48 */
    int dur;      /* 0x4C */
};
#endif

void procBuildDestStart(DoorProc* p) {
    mapCursorSetTilePos(lbl_803CAB38, p->x, p->y);
    effectRecordPreload(lbl_803697B4);
}

void procBuildDestDtor(DoorProc* p) {
    sceneryEntrySetVisible(p->m38, 0);
    if (p->m44) sceneryEntrySetVisible(p->m44, 0);
    if (p->m3c) {
        sceneryEntrySetAlpha(p->m3c, 0xFF);
        sceneryEntryAnimClampEnd(p->m3c);
        sceneryEntrySetVisible(p->m3c, 1);
    }
    if (sceneryIsLoaded()) sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1);
}

DoorProc* buildDestructionProcSpawn(int x, int y, int dur, void* parent) {
    MapModel* mm = sceneryRootGet();
    int tx;
    int ty;
    Mesh* door;
    if (mm == 0) return 0;
    door = sceneryFindAtFlagged(mm, x, y, 0x800, 0);
    if (door == 0) return 0;
    {
        tx = door->tx;
        ty = door->ty;
        Mesh* a = sceneryFindEntryByFlags(mm, tx, ty, 0x20000, 0);
        Mesh* b = sceneryFindAtFlagged(mm, tx, ty, 0x10000000, 0);
        Mesh* c = sceneryFindAtFlagged(mm, tx, ty, 0x40000000, 0);
        mapObjRemoveAt(lbl_803CB770, tx, ty, 6);
        mapObjRemoveAt(lbl_803CB770, tx, ty, 0x13);
        mapObjFindOrInsert(lbl_803CB770, tx, ty, 0x25, 0);
        if (dur == 0) {
            sceneryEntrySetVisible(door, 0);
            if (c) sceneryEntrySetVisible(c, 0);
            if (a) {
                sceneryEntrySetAlpha(a, 0xFF);
                sceneryEntryAnimClampEnd(a);
                sceneryEntrySetVisible(a, 1);
            }
            if (sceneryIsLoaded()) sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1);
            return 0;
        } else {
            DoorProc* p;
            if (dur < 0) dur = 0x5A;
            p = (DoorProc*)procChildSpawnByPriority(lbl_803861B8, parent);
            p->m38 = door;
            p->m3c = a;
            p->m40 = b;
            p->m44 = c;
            p->dur = dur;
            p->x = tx;
            p->y = ty;
            return p;
        }
    }
}

#if TARGET_PC
struct MeshListProc {
    u8 pad0[0x30];
    FE10_P32(Mesh) list[16];  /* 0x30 */
    int n;           /* 0x70 */
    int t;           /* 0x74 */
};
#else
struct MeshListProc {
    u8 pad0[0x30];
    Mesh* list[16];  /* 0x30 */
    int n;           /* 0x70 */
    int t;           /* 0x74 */
};
#endif

void procBuildRoofOpenSpawn(MeshListProc* p) {
    if (sceneryEntryIsClosed(p->list[0])) {
        Mesh* m = p->list[0];
        MeshListProc* q = (MeshListProc*)procChildSpawnByPriority(lbl_803862B8, p);
        q->n = sceneryCollectAdjacentFresh(sceneryRootGet(), m, q->list);
    } else {
        Mesh* m = p->list[0];
        MeshListProc* q = (MeshListProc*)procChildSpawnByPriority(lbl_803862EC, p);
        q->n = sceneryCollectAdjacentFresh(sceneryRootGet(), m, q->list);
    }
}

void procBuildPitFallSpawn(int x, int y, void* parent) {
    Mesh* m;
    mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 9);
    mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x26, 0);
    m = sceneryFindEntryByFlags(sceneryRootGet(), x, y, 0x800, 0x10);
    if (m) {
        MeshListProc* p = (MeshListProc*)procChildSpawnByPriority(lbl_803861FC, parent);
        p->list[0] = m;
        mapCursorSetTilePos(lbl_803CAB38, x, y);
    }
}

void procBuildRockSpawn(
#if TARGET_PC
int x, int y, void* a, void* b, void* parent
#else
int x, int y, int a, int b, void* parent
#endif
) {
    Mesh* m;
    mapObjRemoveAt(lbl_803CB770, (s8)(x - 1), (s8)y, 10);
    mapObjRemoveAt(lbl_803CB770, (s8)(x + 1), (s8)y, 10);
    mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)(y - 1), 10);
    mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)(y + 1), 10);
    mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x27, 0);
    m = sceneryFindEntryByFlags(sceneryRootGet(), x, y, 0x10000, 0);
    if (m) rockFallSpawnStones(procChildSpawnByPriority(lbl_80386268, parent), m, a, b);
}

void procBuildRoofOpenStep(MeshListProc* p) {
    int i;
    p->t = 0;
    for (i = 0; i < p->n; i++) p->list[i]->flags |= 8;
    sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1);
    unitsRefreshMapPositionsActiveArmies();
}

void procBuildRoofOpenUpdate(MeshListProc* p) {
    int i;
    p->t++;
    for (i = 0; i < p->n; i++) {
        Mesh* m = p->list[i];
        int v = lerpFloat(255.0f, 0.0f, 60.0f, p->t);
        sceneryEntrySetAlpha(m, (u8)v);
        if (m->group->flags & 0x10000000) sceneryEntrySetLampLevel(m, (u8)v, 1);
    }
    if (p->t == 0x3C) nodeUnblock(p);
}

void procBuildRoofOpenDtor(MeshListProc* p) {
    int i;
    if (sceneryIsLoaded()) {
        for (i = 0; i < p->n; i++) {
            Mesh* m = p->list[i];
            if (i == p->n - 1) {
                sceneryEntryOpenInstant(m, 1);
            } else {
                sceneryEntryOpenInstant(m, 0);
            }
        }
    }
}

void buildRoofOpenStart(Mesh* m, void* parent) {
    MeshListProc* q = (MeshListProc*)procChildSpawnByPriority(lbl_803862B8, parent);
    q->n = sceneryCollectAdjacentFresh(sceneryRootGet(), m, q->list);
}

void procBuildRoofCloseUpdate(MeshListProc* p) {
    int i;
    p->t++;
    for (i = 0; i < p->n; i++) {
        Mesh* m = p->list[i];
        int v = lerpFloat(0.0f, 255.0f, 60.0f, p->t);
        sceneryEntrySetAlpha(m, (u8)v);
        if (m->group->flags & 0x10000000) sceneryEntrySetLampLevel(m, (u8)v, 1);
    }
    if (p->t == 0x3C) nodeUnblock(p);
}

void procBuildRoofCloseDtor(MeshListProc* p) {
    int i;
    if (sceneryIsLoaded()) {
        for (i = 0; i < p->n; i++) {
            Mesh* m = p->list[i];
            if (i == p->n - 1) {
                sceneryEntryCloseInstant(m, 1);
            } else {
                sceneryEntryCloseInstant(m, 0);
            }
        }
    }
}

void buildRoofCloseStart(Mesh* m, void* parent) {
    MeshListProc* q = (MeshListProc*)procChildSpawnByPriority(lbl_803862EC, parent);
    q->n = sceneryCollectAdjacentFresh(sceneryRootGet(), m, q->list);
}

void procBuildDoorOpenStep(MeshListProc* p) {
    Mesh* m;
    Mesh* o;
    p->list[0]->flags |= 8;
    sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1);
    unitsRefreshMapPositionsActiveArmies();
    sceneryEntryApplyAction(p->list[0], p, 0);
    m = p->list[0];
    o = sceneryFindAtFlagged(sceneryRootGet(), m->tx, m->ty, 0x800, 0x10);
    if (o && sceneryEntryIsClosed(o)) {
        MeshListProc* q = (MeshListProc*)procChildSpawnByPriority(lbl_803862B8, p);
        q->n = sceneryCollectAdjacentFresh(sceneryRootGet(), o, q->list);
    }
}

void procBuildDoorCloseStep(MeshListProc* p) {
    Mesh* m;
    Mesh* o;
    p->list[0]->flags &= ~8;
    sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1);
    unitsRefreshMapPositionsActiveArmies();
    sceneryEntryApplyAction(p->list[0], p, 1);
    m = p->list[0];
    o = sceneryFindAtFlagged(sceneryRootGet(), m->tx, m->ty, 0x800, 0);
    if (o && sceneryEntryIsOpen(o)) {
        MeshListProc* q = (MeshListProc*)procChildSpawnByPriority(lbl_803862EC, p);
        q->n = sceneryCollectAdjacentFresh(sceneryRootGet(), o, q->list);
    }
}

extern u8 lbl_803861A0[];
#if TARGET_PC   /* pooled .data: the process scripts after lbl_803861A0 are separate window objects */
#define FE10_PL(...) fe10_pool_expr(__VA_ARGS__)
static inline u8* fe10_pool_expr(u8* p) { return FE10_POOL(lbl_803861A0, (unsigned)(p - lbl_803861A0)); }
#else
#define FE10_PL(...) __VA_ARGS__
#endif

void buildProcsStopAll(void) {
    nodeTableDestroyByScript(FE10_PL(lbl_803861A0 + 0x1D8));
    nodeTableDestroyByScript(FE10_PL(lbl_803861A0 + 0x1AC));
    nodeTableDestroyByScript(FE10_PL(lbl_803861A0 + 0x180));
    nodeTableDestroyByScript(FE10_PL(lbl_803861A0 + 0x14C));
    nodeTableDestroyByScript(FE10_PL(lbl_803861A0 + 0x118));
    nodeTableDestroyByScript(FE10_PL(lbl_803861A0 + 0xC8));
    nodeTableDestroyByScript(FE10_PL(lbl_803861A0 + 0x18));
    nodeTableDestroyByScript(FE10_PL(lbl_803861A0 + 0x5C));
}

extern u8 lbl_804CB84C;
extern s8 lbl_804CB84D;
extern s8 lbl_804CB84E;
extern s8 lbl_804CB84F;
extern s8 lbl_804CB850;
extern u8 lbl_804CB852;
struct MapDim { u32 w, h; };

#if TARGET_PC
extern FE10_PROTO void muTackleSpawnWithCallback(void*, ptr32<const void>, ptr32<const void>, int, int, p32arg);
#else
extern void muTackleSpawnWithCallback(void*, void*, void*, int, int, int);
#endif
extern int rockFallStepDone(void*);
extern void procScriptGotoState(void*, int);
extern void gameHeapFree(void*);
extern void procBuildBrightSpawn(Mesh*, void*, int, int);
extern int sceneryEntryIsFlag200Set(Mesh*);
extern void* effectNodeCreateByName(void*, void*);
extern void effectSetPositionFromVec(void*, Vec*);
#if TARGET_PC   /* sceneryEntryCenter returns its struct by value on the host (arm64: registers / x8, not an out pointer) */
#ifndef FE10_SRET_fn_801CA5D4
#define FE10_SRET_fn_801CA5D4
struct fe10_ret_fn_801CA5D4 { f32 x, y, z; };
extern "C" fe10_ret_fn_801CA5D4 fe10_sret_fn_801CA5D4(Mesh*) FE10_ASM_SYM("fn_801CA5D4");
#define fn_801CA5D4(o, ...) ((void)(*(fe10_ret_fn_801CA5D4*)(o) = fe10_sret_fn_801CA5D4(__VA_ARGS__)))
#endif
#else
extern void sceneryEntryCenter(Vec*, Mesh*);
#endif

#if TARGET_PC
struct LiftData { FE10_P32(Mesh) m; u8 pad4[4]; FE10_P32(void) x8; u8 padC[8]; f32 x14; f32 x18; };
#else
struct LiftData { Mesh* m; u8 pad4[4]; void* x8; u8 padC[8]; f32 x14; f32 x18; };
#endif
#if TARGET_PC
struct LiftProc { u8 pad0[0x30]; FE10_P32(LiftData) d; };
#else
struct LiftProc { u8 pad0[0x30]; LiftData* d; };
#endif

void procBuildRockDtor(LiftProc* p) {
    sceneryEntrySetVisible(p->d->m, 0);
    if (sceneryIsLoaded()) sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1);
    gameHeapFree(p->d);
    p->d = 0;
}

void procBuildRockFallStart(LiftProc* p) {
    LiftData* d = p->d;
    if (d->x8 == 0) {
        procScriptGotoState(p, 1);
    } else {
        muTackleSpawnWithCallback(d->x8, (void*)rockFallStepDone, p, (int)d->x14, (int)d->x18, 0);
    }
}

extern f32 mapSurfaceHeightAt(void*, f32, f32);
extern void* effectSpawnByName(const char*, void*);
extern void* effectNodeCreateByName(void*, void*);
extern void effectSetPosition(void*, f32, f32, f32);
extern void effectSetAngleYOrRandom(void*, f32);
extern void mapTileSoundPlay(void*, s8, s8, const char*);

#if TARGET_PC
struct TBoxProc { u8 pad0[0x30]; FE10_P32(Mesh) m; };
#else
struct TBoxProc { u8 pad0[0x30]; Mesh* m; };
#endif

void procBuildTBoxEffectStart(TBoxProc* p) {
    Mesh* m = p->m;
    int x = m->tx;
    int y = m->ty;
    void* e;
    sceneryEntryApplyAction(m, p, 0);
    e = effectSpawnByName((const char*)lbl_803697B4 + 0xA4, p);
    if (e) {
        effectSetPosition(e, 0.5f + x, 0.5f + y, mapSurfaceHeightAt(lbl_803EC898, 0.5f + x, 0.5f + y));
        effectSetAngleYOrRandom(e, 0.015625f * *(s16*)((u8*)p->m + 0xA));
    }
}

void pitfallEffect(TBoxProc* p) {
    f32 x = 0.5f + p->m->tx;
    f32 y = 0.5f + p->m->ty;
    f32 z = mapSurfaceHeightAt(lbl_803EC898, x, y);
    void* e = effectNodeCreateByName(lbl_803697B4 + 0x10, 0);
    if (e) effectSetPosition(e, x, y, z);
    mapTileSoundPlay(lbl_803EC898, (s8)x, (s8)y, (const char*)lbl_803697B4 + 0x1D);
}

} /* extern "C" */
