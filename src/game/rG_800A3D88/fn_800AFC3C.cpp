#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Particle-model pool for a weapon trail process.
extern "C" {
#if !TARGET_PC
/* Bone names of fxEntityLoad's table lbl_80382538 (.data). The original keeps them as const
   arrays in this TU's .sdata2, after procBFadeActorUpdate's literals (lbl_804CD3CC..lbl_804CD3F4);
   defined here so the unit's pool has them in place. */
extern const char lbl_804CD3CC[] = "lfoot";
extern const char lbl_804CD3D4[] = "rfoot";
extern const char lbl_804CD3DC[] = "lfoot2";
extern const char lbl_804CD3E4[] = "rfoot2";
extern const char lbl_804CD3EC[] = "tail";
extern const char lbl_804CD3F4[] = "root";
#endif
#if TARGET_PC
struct PNode { FE10_P32(PNode) next; FE10_P32(PNode) prev; u8 mdl[0xA4 - 8]; };
#else
struct PNode { PNode* next; PNode* prev; u8 mdl[0xA4 - 8]; };
#endif
#if TARGET_PC
struct Pool { FE10_P32(PNode) items; FE10_P32(PNode*) free0; FE10_P32(PNode*) free; FE10_P32(PNode) head; FE10_P32(PNode) tail; int used; int n; };
#else
struct Pool { PNode* items; PNode** free0; PNode** free; PNode* head; PNode* tail; int used; int n; };
#endif
struct EvI;
#if TARGET_PC
struct TrailP { u8 p[0x30]; FE10_P32(EvI) m30; u8 p34[4]; FE10_P32(void) m38; u8 p3c[0x4C - 0x3C]; f32 m4c; u8 p50[4]; u16 m54; u8 p56[2]; FE10_P32(Pool) m58; };
#else
struct TrailP { u8 p[0x30]; EvI* m30; u8 p34[4]; void* m38; u8 p3c[0x4C - 0x3C]; f32 m4c; u8 p50[4]; u16 m54; u8 p56[2]; Pool* m58; };
#endif
extern char lbl_804CA450[4], lbl_804CA454[4], lbl_804CA458[4];
int battleMapActorHasFootprints(EvI*);
f32 battleMapActorGroundHeight(EvI*);
void* battleMapActorGetTableEntry(EvI*);
void* fxEntryPtrAt(void*, int);
#if TARGET_PC
FE10_PROTO void* residentRecordFindThunk(p32arg);
#else
void* residentRecordFindThunk(void*);
#endif
void* heapAllocActive(int, const char*, int);
void DCFlushRange(void*, u32);
void gActorReset(void*);
void gActorSetDrawPriority(void*, int);
void entryFilesLoad(void*, void*);
static inline Pool* Pool_New(int n) {
    Pool* l = (Pool*)heapAllocActive(0x1C, lbl_804CA458, 0);
    if (l != NULL) {
        l->items = NULL;
        l->free0 = NULL;
        l->free = NULL;
        l->used = 0;
        l->head = NULL;
        l->tail = NULL;
    }
    return l;
}
static inline void Pool_Setup(TrailP* t) {
/*P*/
int j;
void* m;
int bytes;
int fs;
int o;
Pool* l;
int i;
/*E*/
    l = Pool_New(0);
    int n = t->m54;
    t->m58 = l;
    l->n = n;
    bytes = n * 0xA4;
#if TARGET_PC   /* the free list holds host PNode* (8 bytes) */
    fs = (n + 1) * sizeof(PNode*);
#else
    fs = (n + 1) * 4;
#endif
    l->items = (PNode*)heapAllocActive(bytes, lbl_804CA454, 0);
    l->free0 = (PNode**)heapAllocActive(fs, lbl_804CA450, 0);
    DCFlushRange(l->items, bytes);
    DCFlushRange(l->free0, fs);
    l->used = 0;
    for (i = 0; i < l->n; i++) {
        PNode* it = l->items;
        it[i].next = NULL;
        it[i].prev = NULL;
        l->free0[i] = &l->items[i];
    }
    l->free = l->free0;
    l->free0[l->n] = NULL;
    l->head = NULL;
    l->tail = NULL;
    for (j = 0, o = 0; j < t->m54; o += 0xA4, j++) {
        m = (u8*)t->m58->items + o + 8;
        gActorReset(m);
        gActorSetDrawPriority(m, 0x96);
        entryFilesLoad(t->m38, m);
    }
}
#pragma use_lmw_stmw on
void fxFootprintPoolCreate(TrailP* t) {
    if (!battleMapActorHasFootprints(t->m30)) return;
    t->m4c = battleMapActorGroundHeight(t->m30);
    void* a = fxEntryPtrAt(battleMapActorGetTableEntry(t->m30), 4);
    if (a == NULL) return;
    void* g = residentRecordFindThunk(a);
    t->m38 = g;
    if (g == NULL) return;
    Pool_Setup(t);
}
}
