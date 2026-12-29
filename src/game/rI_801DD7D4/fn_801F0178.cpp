#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
extern "C" {
extern char lbl_8041EB20[];
int helpWindowIsOpen(void*);
void helpWindowClose(void*);
void helpWindowShowItem(void*, void*, f32, f32);
#if TARGET_PC
typedef struct LN { FE10_P32(struct LN) prev; FE10_P32(struct LN) next; FE10_P32(void) val; } LN;
#else
typedef struct LN { struct LN* prev; struct LN* next; void* val; } LN;
#endif
#if TARGET_PC
class VF { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class VF { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(int); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual u32 v48();
};
#endif
#if TARGET_PC
struct Slot { int size; FE10_P32(LN) prev; FE10_P32(LN) next; };
#else
struct Slot { int size; LN* prev; LN* next; };
#endif
struct Tw { u8 pad[0x34]; RList list; s16 x40; u8 p42[2]; int x44; };
struct Pt { s16 x, y; };
static inline VF* back(Tw* o) { return o->list.size != 0 ? (VF*)o->list.prev->val : NULL; }
static inline LN* adv(LN* it, s16 n) {
    if (n >= 0) {
        for (; n > 0; n--) it = it->next;
    } else {
        for (; n < 0; n++) it = it->prev;
    }
    return it;
}
struct WS { u8 pad[0x68]; s16 cur[0x10]; Slot sl[4]; };
#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline Pt mk(u32 r) { Pt p; p.x = (s16)r; p.y = (s16)(r >> 16); return p; }
#else
static inline Pt mk(u32 r) { Pt p; p.x = r >> 16; p.y = r; return p; }
#endif
#if TARGET_PC
#define ATS(name, SZ, CU) \
static inline ptr32<void>* name(VF* w, int i) { \
    u8* c; u8* s; \
    c = (u8*)w + i * 2; \
    s = (u8*)w + i * 12; \
    if (*(int*)(s + SZ) == 0) return NULL; \
    { \
        s16 n = *(s16*)(c + CU); \
        LN* it = adv(((LN*)fe10_p32(*(uint32_t*)(s + SZ + 8))), n); \
        return &it->val; \
    } \
}
#else
#define ATS(name, SZ, CU) \
static inline void** name(VF* w, int i) { \
    u8* c; u8* s; \
    c = (u8*)w + i * 2; \
    s = (u8*)w + i * 12; \
    if (*(int*)(s + SZ) == 0) return NULL; \
    { \
        s16 n = *(s16*)(c + CU); \
        LN* it = adv(*(LN**)(s + SZ + 8), n); \
        return &it->val; \
    } \
}
#endif
#if TARGET_PC
#define PICK(fn, base) \
void fn(Tw* o) { \
    ptr32<void>* v; \
    o->x40 = 0; \
    back(o)->v30(o->x44); \
    if (helpWindowIsOpen(lbl_8041EB20) != 0) { \
        VF* w; \
        if (o->list.size != 0) w = (VF*)o->list.prev->val; else w = NULL; \
        { \
        v = base(w, w->v34()); \
        } \
        if (v != NULL) { \
            Pt q = mk(back(o)->v48()); \
            helpWindowShowItem(lbl_8041EB20, *v, q.x, q.y); \
        } else { \
            helpWindowClose(lbl_8041EB20); \
        } \
    } \
}
#else
#define PICK(fn, base) \
void fn(Tw* o) { \
    void** v; \
    o->x40 = 0; \
    back(o)->v30(o->x44); \
    if (helpWindowIsOpen(lbl_8041EB20) != 0) { \
        VF* w; \
        if (o->list.size != 0) w = (VF*)o->list.prev->val; else w = NULL; \
        { \
        v = base(w, w->v34()); \
        } \
        if (v != NULL) { \
            Pt q = mk(back(o)->v48()); \
            helpWindowShowItem(lbl_8041EB20, *v, q.x, q.y); \
        } else { \
            helpWindowClose(lbl_8041EB20); \
        } \
    } \
}
#endif
ATS(at0, 0x88, 0x68)
ATS(at1, 0x74, 0x5e)
ATS(at2, 0x80, 0x64)
ATS(at3, 0x98, 0x70)
PICK(procBaseItemListPageFlipInput, at0)
PICK(procBaseTabListPageFlipInput, at1)
PICK(procBasePageListPageFlipSwapPage, at2)
PICK(procBaseOutfitListPageFlipSwapPage, at3)
}
