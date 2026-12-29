#include "game/names.h"
#include "game/rP_80105B04/rp.h"
#if TARGET_PC
#include <stdio.h>
#include <stdlib.h>
#endif
#if TARGET_PC   /* the 0x80-entry unit list holds host pointers (void**): twice the Wii bytes */
#define FE10_PTRLIST(...) ((__VA_ARGS__) * (int)(sizeof(void*) / 4))
#else
#define FE10_PTRLIST(...) __VA_ARGS__
#endif
/* Deployment files: a header {count, kind, [x, id if kind == 7]} then records read by spawnRecordRead. */
#if TARGET_PC   /* Wii layout (deployment record, spawnRecordRead) */
struct Rec {
    u16 a0, a2;
    FE10_P32(void) p4, p8;
    u8 xc, xd;
    s8 xe, xf;
    s8 x10, x11;
    u8 pad12[2];
    u8 w14[0x58 - 0x14];
    u8 x58[0x60 - 0x58];
    u8 x60;
    u8 pad61[7];
};
#else
struct Rec {
    u16 a0, a2;
    void* p4, *p8;
    u8 xc, xd;
    s8 xe, xf;
    s8 x10, x11;
    u8 pad12[2];
    u8 w14[0x58 - 0x14];
    u8 x58[0x60 - 0x58];
    u8 x60;
    u8 pad61[7];
};
#endif
#if TARGET_PC
struct DProc {
    u8 pad[0x30];
    u8 file[0x31];
    u8 x61;
    u8 x62;
    u8 idx;  /* 0x63 */
    u8 n;    /* 0x64 */
    u8 t65;  /* 0x65 */
    u16 x66;
    FE10_P32(struct DEnt*) list; /* 0x68 */
};
#else
struct DProc {
    u8 pad[0x30];
    u8 file[0x31];
    u8 x61;
    u8 x62;
    u8 idx;  /* 0x63 */
    u8 n;    /* 0x64 */
    u8 t65;  /* 0x65 */
    u16 x66;
    struct DEnt** list; /* 0x68 */
};
#endif
#if TARGET_PC
struct DEnt { u8 pad[4]; FE10_P32(void) unit; };
#else
struct DEnt { u8 pad[4]; void* unit; };
#endif
extern "C" {
u8* residentSymbolFind(const char* s);
u8 bufReadU8(u8** s);
void disposRecordClear(Rec* r);
void spawnRecordRead(u8** s, Rec* r, u8 id, int kind);
void nodeUnblock(void* p);
void formationEntryPlace(DEnt* e, int k, void* a, void* b);
void unitModelFilesPreload(void* u, int k);
int unitModelFilesReady(void* u);
void unitModelStart(void* u, int k);

struct USlot { u8 pad[0xFC]; u8 id; };
#if TARGET_PC
struct SideL { FE10_P32(USlot) head; FE10_P32(USlot) tail; u8 idx; };
#else
struct SideL { USlot* head; USlot* tail; u8 idx; };
#endif
struct Roster { u8 lock; u8 pad; u16 n; u16 ids[0x100]; };
extern SideL* lbl_804CB814;
extern Roster lbl_803EC1D0;
void unitsLoadPostNop();
USlot* unitFindByPersonName(void* id);
void unitMoveToStateList(USlot* u, int k);
void unitInitFromSpawnRecord(USlot* u, Rec* r);
void unitApplySpawnFlags(USlot* u, Rec* r);

static inline USlot* Spawn(Rec* r) {
    USlot* u;
    if (r->p4 == 0) return 0;
    u = lbl_804CB814[4].head;
    switch (r->xc) {
    case 4:
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        unitMoveToStateList(u, r->xc);
        break;
    }
    unitInitFromSpawnRecord(u, r);
    if (u) lbl_803EC1D0.ids[lbl_803EC1D0.n++] = u->id;
    return u;
}
static inline u8* Hdr(const char* name, u8& count, u8& kind, u8& id) {
    u8* s = residentSymbolFind(name);
    if (s == 0) return 0;
    count = bufReadU8(&s);
    kind = bufReadU8(&s);
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        break;
    case 7:
        bufReadU8(&s);
        id = bufReadU8(&s);
        break;
    }
    s = (u8*)(((u32)s + 3) & ~3);
    return s;
}

#pragma use_lmw_stmw on
int disposJoinSpawn(const char* name, s8 layer) {
    Rec r;
    u8 count, kind, id;
    u8* s;
    int i;
    USlot* u;
    disposRecordClear(&r);
    lbl_803EC1D0.lock = 0;
    lbl_803EC1D0.n = 0;
    unitsLoadPostNop();
    s = Hdr(name, count, kind, id);
#if TARGET_PC
    if (getenv("FE10_TRACE_DISPOS")) fprintf(stderr, "fe10: dispos group %s layer %d: %s\n", name, layer, s ? "found" : "missing");
#endif
    if (s) {
        for (i = 0; i < count; i++) {
            spawnRecordRead(&s, &r, id, kind);
            if (layer >= 0) r.xc = layer;
            u = unitFindByPersonName(r.p4);
#if TARGET_PC
            if (getenv("FE10_TRACE_DISPOS")) fprintf(stderr, "fe10: dispos %s %d/%d kind %d person %#x layer %d existing %p pool %p\n", name, i, count, kind, fe10_c32((void*)r.p4), r.xc, (void*)u, (void*)lbl_804CB814[4].head);
#endif
            if (u == 0) {
                Spawn(&r);
            } else {
                unitApplySpawnFlags(u, &r);
            }
        }
    }
    lbl_803EC1D0.lock = 1;
    unitsLoadPostNop();
    return 1;
}
int spawnTableDestinationAverage(const char* name, s8* ox, s8* oy) {
    u8 count, kind, id;
    u8* s = Hdr(name, count, kind, id);
    Rec r;
    if (s && count) {
        int sx, sy, minx, miny, maxx, maxy, i;
        disposRecordClear(&r);
        sx = 0;
        sy = 0;
        minx = 1000;
        miny = 1000;
        maxx = -1000;
        maxy = -1000;
        for (i = 0; i < count; i++) {
            spawnRecordRead(&s, &r, id, kind);
            sx += r.x10;
            sy += r.x11;
            if (minx > r.x10) minx = r.x10;
            if (miny > r.x11) miny = r.x11;
            if (maxx < r.x10) maxx = r.x10;
            if (maxy < r.x11) maxy = r.x11;
        }
        *ox = sx / count;
        *oy = sy / count;
        return 1;
    }
    return 0;
}
#if TARGET_PC
struct DEnt2 { u8 pad[4]; FE10_P32(void) unit; u8 pad8[2]; s8 xa; s8 xb; u8 padC[5]; u8 x11; u8 path[1]; };
#else
struct DEnt2 { u8 pad[4]; void* unit; u8 pad8[2]; s8 xa; s8 xb; u8 padC[5]; u8 x11; u8 path[1]; };
#endif
#if TARGET_PC
FE10_PROTO void mapUnitWarpStart(void* u, int k, p32arg, p32arg, void* p);
#else
void mapUnitWarpStart(void* u, int k, int x, int y, void* p);
#endif
void muWalkSpawnForPath(void* u, u8* path, u16 m, void* p);
void mapUnitsAndFogRefresh(void* m);
#if TARGET_PC
FE10_PROTO void unitTurnByDirection(void* u, u16 d, p32arg, p32arg, p32arg);
#else
void unitTurnByDirection(void* u, u16 d, int a, int b, int c);
#endif
void gameHeapFree(void* p);
#if TARGET_PC
struct UList { u8 pad[0xE8]; FE10_P32(struct UList) next; };
#else
struct UList { u8 pad[0xE8]; struct UList* next; };
#endif
#if TARGET_PC
struct UFull {
    u8 pad[0xEC];
    FE10_P32(void) person;
    u8 padF0[4];
    FE10_P32(SideL) side;
    u8 padF8[0x37E - 0xF8];
    u16 x37E;
    u8 pad380[0x3F0 - 0x380];
};
#else
struct UFull {
    u8 pad[0xEC];
    void* person;
    u8 padF0[4];
    SideL* side;
    u8 padF8[0x37E - 0xF8];
    u16 x37E;
    u8 pad380[0x3F0 - 0x380];
};
#endif
extern UFull* lbl_804CB810;
extern u8 lbl_804CB830;
struct MGrid { u8 pad[0x200D]; u8 g[64][64]; };
extern MGrid lbl_803EC898;
static inline u8 GridAt(MGrid* m, s8 x, s8 y) { return *((u8*)m + x + (y << 6) + 0x200D); }
void armyRelationTableBuild(u8* t, int mode);

static inline UFull* FindByTag(int tag) {
    u8 mask[0xB];
    UFull* found = 0;
    int i;
    if (tag) {
        armyRelationTableBuild(mask, 3);
        for (i = 1; i < 0xFF; i++) {
            u8 k = i;
            UFull* u = k ? lbl_804CB810 + (k - 1) : 0;
            if (u->person && mask[u->side->idx] && tag == u->x37E) found = u;
        }
    }
    return found;
}
void disposModelsPreload(const char* name) {
    Rec r;
    u8 count, kind, id;
    u8* s;
    int i;
    disposRecordClear(&r);
    s = Hdr(name, count, kind, id);
#if TARGET_PC
    if (getenv("FE10_TRACE_DISPOS")) fprintf(stderr, "fe10: dispos group %s (fn %d): %s\n", name, 278, s ? "found" : "missing");
#endif
    if (s) {
        for (i = 0; i < count; i++) {
            UFull* u;
            spawnRecordRead(&s, &r, id, kind);
            u = FindByTag(r.a0);
            if (u) unitModelStart(u, 0);
        }
    }
}
static inline BOOL StOk() {
    BOOL ok = 1;
    u8 st = lbl_804CB830;
    if (st != 1 && st != 2) ok = 0;
    return ok;
}
int disposGroupMatches(const char* name);
void unitSetTilePosition(void* u, s8 x, s8 y);
void unitMapPositionRefresh(void* u);
void unitModelSetAlpha(void* u, int k);
void unitSetAiFromSpawnRecord(void* u, Rec* r);
extern void* lbl_804CA4D8;
int skillTableHasName(void* s, void* id);

#if TARGET_PC
struct DFile {
    FE10_P32(u8) cur;   FE10_P32(USlot) unit; /* 4 */
    s8 x8, x9, xa, xb;
    u8 xc, xd, xe, xf;
};
#else
struct DFile {
    u8* cur;   /* 0 */
    USlot* unit; /* 4 */
    s8 x8, x9, xa, xb;
    u8 xc, xd, xe, xf;
};
#endif
#if TARGET_PC
struct UX {
    u8 pad[0xE8];
    FE10_P32(UX) next;
    u8 padEC[8];
    FE10_P32(SideL) side;
    u8 padF8[0x10C - 0xF8];
    u32 fl;
    u8 x110[0x12C - 0x110];
    u8 skills[0x37E - 0x12C];
    u16 x37E;
};
#else
struct UX {
    u8 pad[0xE8];
    UX* next;
    u8 padEC[8];
    SideL* side;
    u8 padF8[0x10C - 0xF8];
    u32 fl;
    u8 x110[0x12C - 0x110];
    u8 skills[0x37E - 0x12C];
    u16 x37E;
};
#endif
int disposSpawnOne(DFile* f) {
    Rec r;
    UX* u;
    UX* nx;
    disposRecordClear(&r);
#if TARGET_PC
    spawnRecordRead(fe10_slot(&f->cur), &r, f->xd, f->xf);
#else
    spawnRecordRead(&f->cur, &r, f->xd, f->xf);
#endif
    u = (UX*)unitFindByPersonName(r.p4);
    if (u == 0 && (f->xc & 0x20)) {
        u = (UX*)Spawn(&r);
        unitMoveToStateList((USlot*)u, 5);
    }
    if (u) {
        switch (u->side->idx) {
        case 5:
        case 0:
            if ((f->xc & 0x10) || skillTableHasName(u->skills, lbl_804CA4D8)) {
                unitMoveToStateList((USlot*)u, 0);
                unitApplySpawnFlags((USlot*)u, &r);
                goto ok;
            }
            break;
        }
    }
    u = (UX*)lbl_804CB814[5].head;
    while (u) {
        nx = u->next;
        if (skillTableHasName(u->skills, lbl_804CA4D8) == 0 && !(u->fl & 0x200000)) {
            unitMoveToStateList((USlot*)u, 0);
            u->x37E = r.a0;
            goto ok;
        }
        u = nx;
    }
    f->unit = 0;
    return 0;
ok:
    unitSetTilePosition(u, r.xe, r.xf);
    unitMapPositionRefresh(u);
    unitModelSetAlpha(u, 0);
    unitSetAiFromSpawnRecord(u, &r);
    f->unit = (USlot*)u;
    return 1;
}
int unitsPlaceOnTable(const char* name);
int spawnTableDestinationsList(const char* name, s8* out) {
    Rec r;
    u8 count, kind, id;
    u8* s = Hdr(name, count, kind, id);
    int i;
    if (s == 0) return 0;
    disposRecordClear(&r);
    for (i = 0; i < count; i++) {
        spawnRecordRead(&s, &r, id, kind);
        out[0] = r.x10;
        out[1] = r.x11;
        out += 2;
    }
    *out = -1;
    return count;
}
void formationStep3(DProc* p);
void slotFinalize(DProc* p);
#pragma use_lmw_stmw off
extern char lbl_80368054[];
extern u8 lbl_803CAB38[];
void* heapAllocFileCacheMode(int n, const char* s, int k);
int disposReadAndFind(void* f, int k, void* list);
void procScriptGotoState(void* p, int k);
void mapCursorSetTilePos(void* g, f32 x, f32 y);
#if TARGET_PC
struct DProc2 {
    u8 pad[0x30];
    char file[0x31];
    u8 x61, x62, idx, n, t65;
    u16 x66;
    FE10_P32(void*) list;
};
#else
struct DProc2 {
    u8 pad[0x30];
    char file[0x31];
    u8 x61, x62, idx, n, t65;
    u16 x66;
    void** list;
};
#endif
void formationStep(DProc2* p) {
    s8 ox, oy;
    int i;
    void** l;
    void** q;
    l = (void**)heapAllocFileCacheMode(FE10_PTRLIST(-0x200), lbl_80368054 + 0x31, 0);
    q = l;
    for (i = 0; i < 0x80; i++) {
        *q = heapAllocFileCacheMode(-0x94, lbl_80368054 + 0x31, 0);
        q++;
    }
    p->list = l;
    p->n = disposReadAndFind(p->file, p->x61, l);
    p->idx = 0;
    p->x62 = 0;
    if (p->n == 0) {
        procScriptGotoState(p, 0x63);
    } else if ((p->x66 & 0x40) && disposGroupMatches((const char*)p->file)) {
        spawnTableDestinationAverage((const char*)p->file, &ox, &oy);
        mapCursorSetTilePos(lbl_803CAB38, ox, oy);
    }
}
void formationUpdate2(DProc* p) {
    int i;
    if ((int)p->t65++ <= 0x2A30) {
        for (i = 0; i < p->n; i++) {
            if (p->list[i]->unit && unitModelFilesReady(p->list[i]->unit) == 0) return;
        }
    }
    nodeUnblock(p);
}
void formationModelsStart(DProc* p) {
    int i;
    for (i = 0; i < p->n; i++) {
        if (p->list[i]->unit) unitModelStart(p->list[i]->unit, 0);
    }
    nodeUnblock(p);
}
}
