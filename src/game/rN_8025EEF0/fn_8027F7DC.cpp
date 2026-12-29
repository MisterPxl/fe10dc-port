#include "game/names.h"
/* Teardowns of a few procs and a small helper */
#include "game/rN_8025EEF0/calls.h"

#pragma auto_inline off

#if TARGET_PC
struct Slot { FE10_P32(void) u; s16 a, b; };
#else
struct Slot { void* u; s16 a, b; };
#endif
#if TARGET_PC
struct Vec8 { FE10_P32(u8) data; int size; };
#else
struct Vec8 { u8* data; int size; };
#endif
#if TARGET_PC
struct Pair8x { int a; FE10_P32(void) b; };
#else
struct Pair8x { int a; void* b; };
#endif

extern "C" {

extern Slot lbl_80430740[3][20];
void faceTplRelease(void* p);
void textEffectDtor(void* p, int a);
void unitMoveToStateList(void* u, int a);
void gSceneDeferredCallAdd(void* f, void* p);
void gActorDestroy(void* p);
void faceReleaseAlt(void* p);
void unitsStopModelsArmy5(void);
void unitsStopModelsArmy6(void);
void unitsStopModelsArmies7To10(void);
extern char lbl_80392F30[];
extern char lbl_80392ED8[];
extern int lbl_804CC108;

static inline void vecClear(Vec8* v) { int n = (v->data + v->size) - v->data; v->size -= n; }
static inline void vecFree3(Vec8* v) {
    if (v->data != 0) {
        vecClear(v);
        fn_80079210(v->data);
    }
}
static inline void vecFree2(Vec8* v) { if (v != 0) { vecFree3(v); } }
static inline void vecFree1(Vec8* v) { if (v != 0) { vecFree2(v); } }
static inline void vecFree(Vec8* v) { if (v != 0) { vecFree1(v); } }

#if TARGET_PC
struct Obj7F { u8 pad[0x34]; FE10_P32(void) m34; u8 pad38[0x14]; Vec8 v; };
#else
struct Obj7F { u8 pad[0x34]; void* m34; u8 pad38[0x14]; Vec8 v; };
#endif
void procWarRecordDtor(Obj7F* p) {
    vecClear(&p->v);
    sheetHandleRelease(p->m34);
    if (p != 0) {
        vecFree(&p->v);
    }
}

class V14 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void v14(int del);
};
struct Pad28 { u8 pad[0x28]; };
#if TARGET_PC
class DtorObj : public Pad28 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void dtor(int del) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, del); }
};
#else
class DtorObj : public Pad28 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void dtor(int del);
};
#endif
#if TARGET_PC
struct Obj82 { u8 pad[0x30]; FE10_P32(void) m30; FE10_P32(void) m34; u8 pad38[0x18]; FE10_P32(DtorObj) m50; Vec8 v; };
#else
struct Obj82 { u8 pad[0x30]; void* m30; void* m34; u8 pad38[0x18]; DtorObj* m50; Vec8 v; };
#endif
void procClearRecordDtor(Obj82* p) {
    nodeDestroy(p->m34);
    sheetHandleRelease(p->m30);
    if (p->m50 != 0) {
        p->m50->dtor(1);
    }
    if (p != 0) {
        vecFree(&p->v);
    }
}

#if TARGET_PC
struct Pair8 { int a; FE10_P32(void) b; };
#else
struct Pair8 { int a; void* b; };
#endif
#if TARGET_PC
struct Obj86 { u8 pad[0x38]; FE10_P32(void) m38; u8 pad3C[0x30]; Vec8 v; u8 pad74[4]; u8 m78; u8 pad79[3]; FE10_P32(void) m7C[8]; };
#else
struct Obj86 { u8 pad[0x38]; void* m38; u8 pad3C[0x30]; Vec8 v; u8 pad74[4]; u8 m78; u8 pad79[3]; void* m7C[8]; };
#endif
void procUnitRankingDtor(Obj86* p) {
    Pair8* end;
    Pair8* q;
    int i;
    sheetHandleRelease(p->m38);
    q = (Pair8*)p->v.data;
    end = q + p->v.size;
    for (; q != end; q++) {
        if (q->b != 0) {
            gSceneDeferredCallAdd(gActorDestroy, q->b);
        }
    }
    vecClear(&p->v);
    for (i = p->m78 - 5; i < p->m78; i++) {
        void* o = p->m7C[(u16)(p->m78 - i - 1)];
        if (o != 0) {
            faceReleaseAlt(o);
        }
    }
    unitsStopModelsArmy5();
    unitsStopModelsArmy6();
    unitsStopModelsArmies7To10();
    if (p != 0) {
        vecFree(&p->v);
    }
}

void* homeButtonMenuOpen(int a, void* b) {
    u32 f1 = lbl_804CB700;
    u32 f2 = lbl_804CB700;
    if (f1 & 0x800000) {
        return 0;
    }
    if (f2 & 0x200000) {
        return procCreate(lbl_80392F30, (void*)7);
    }
    lbl_804CC108 = a != 0 ? 2 : 0;
    return procCreate(lbl_80392ED8, b);
}

}
