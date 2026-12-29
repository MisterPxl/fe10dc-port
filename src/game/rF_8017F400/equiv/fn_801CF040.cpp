#include "game/names.h"
/* functionally equal (regs). Helpers from ../fn_801CFA90.cpp, body from wip/fn_801CFA90.cpp */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
typedef struct SK { s8 x0; u8 pad1[0xB]; u8 xC; u8 padD; u16 xE[32]; } SK;
typedef struct EQ { u8 pad[0xE]; s16 xE; } EQ;
static inline BOOL Is1(int k) {
 switch (k) {
 case 0x42: case 0x43: case 0x44: case 0x48: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x63: return 1;
 case 0x45: case 0x46: case 0x47: case 0x49: case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x61: case 0x62: default: return 0; }
}
static inline BOOL Is2(int k) {
 switch (k) {
 case 0x45: case 0x46: case 0x47: case 0x49: case 0x6F: return 1;
 case 0x48: default: return 0; }
}
static inline BOOL Is3(int k) {
 switch (k) {
 case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x64: case 0x69: case 0x6A: case 0x6D: case 0x7E: case 0x7F: case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87: return 1;
 case 0x61: case 0x62: case 0x63: case 0x65: case 0x66: case 0x67: case 0x68: case 0x6B: case 0x6C: case 0x6E: case 0x6F: case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: case 0x7B: case 0x7C: case 0x7D: default: return 0; }
}
static inline BOOL Is4(int k) {
 switch (k) {
 case 0x57: case 0x58: case 0x59: case 0x5A: case 0x64: case 0x69: return 1;
 case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x61: case 0x62: case 0x63: default: return 0; }
}

#define FIND(NAME, IS) \
int NAME(SK* s) { \
    int i; \
    for (i = 0; i < s->xC; i++) { \
        int k = *(u16*)((u8*)s + 0xE); \
        if (IS(k)) return k; \
        s = (SK*)((u8*)s + 2); \
    } \
    return 0; \
}




static inline BOOL Has(SK* s, int v) {
    int n = s->xC;
    int i;
    SK* q = s;
    for (i = 0; i < n; i++, q = (SK*)((u8*)q + 2)) {
        if (q->xE[0] == v) return 1;
    }
    return 0;
}
EQ* battleFighterSlotAddress(SK* s, int i);
static inline EQ* EqAt(SK* s, int i) {
    if (i < 0) return 0;
    return (EQ*)((u8*)s + (i << 5) + 0x50);
}

BOOL battleEventListHasCode7eTo87(SK* s);







typedef struct BQ { s16 i; u8 pad[2]; struct { u8 k; u8 p[3]; } e[1]; } BQ;
extern u8 lbl_803C8E80[0x1648];
#define Q ((BQ*)(lbl_803C8E80 + 0xDE0))


extern u8 lbl_804CB9F0;
extern const f32 lbl_804CF770;
#if TARGET_PC
extern FE10_PROTO void fn_803080DC(u32, u32, u32, u32);

extern FE10_PROTO void* skillRecordByName(p32arg);
FE10_PROTO extern void *lbl_804CA5DC;
FE10_PROTO extern void *lbl_804CA5E4;
FE10_PROTO extern void *lbl_804CA5E8;
FE10_PROTO extern void *lbl_804CA5EC;
FE10_PROTO extern void *lbl_804CA5F0;
FE10_PROTO extern void *lbl_804CA5F4;
FE10_PROTO extern void *lbl_804CA5F8;
FE10_PROTO extern void *lbl_804CA5FC;
FE10_PROTO extern void *lbl_804CA600;
FE10_PROTO extern void *lbl_804CA604;
FE10_PROTO extern void *lbl_804CA608;
FE10_PROTO extern void *lbl_804CA60C;
FE10_PROTO extern void *lbl_804CA610;
FE10_PROTO extern void *lbl_804CA614;
FE10_PROTO extern void *lbl_804CA618;
FE10_PROTO extern void *lbl_804CA61C;
FE10_PROTO extern void *lbl_804CA620;
FE10_PROTO extern void *lbl_804CA624;
FE10_PROTO extern void *lbl_804CA628;
FE10_PROTO extern void *lbl_804CA63C;
FE10_PROTO extern void *lbl_804CA640;
FE10_PROTO extern void *lbl_804CA644;
FE10_PROTO extern void *lbl_804CA648;
FE10_PROTO extern void *lbl_804CA64C;
FE10_PROTO extern void *lbl_804CA670;
FE10_PROTO extern void *lbl_804CA674;
FE10_PROTO extern void *lbl_804CA680;
FE10_PROTO extern void *lbl_804CA684;
FE10_PROTO extern void *lbl_804CA688;
FE10_PROTO extern void *lbl_804CA68C;
FE10_PROTO extern void *lbl_804CA690;
FE10_PROTO extern void *lbl_804CA694;
FE10_PROTO extern void *lbl_804CA698;
FE10_PROTO extern void *lbl_804CA69C;
FE10_PROTO extern void *lbl_804CA6A0;
FE10_PROTO extern void *lbl_804CA6A8;
FE10_PROTO extern void *lbl_804CA6E0;
FE10_PROTO extern void *lbl_804CA6F0;
FE10_PROTO extern void *lbl_804CA6F4;
#else
extern u32 fn_803080DC(u32, u32, u32, u32);

extern void* skillRecordByName(u32);
extern u32 lbl_804CA5DC;
extern u32 lbl_804CA5E4;
extern u32 lbl_804CA5E8;
extern u32 lbl_804CA5EC;
extern u32 lbl_804CA5F0;
extern u32 lbl_804CA5F4;
extern u32 lbl_804CA5F8;
extern u32 lbl_804CA5FC;
extern u32 lbl_804CA600;
extern u32 lbl_804CA604;
extern u32 lbl_804CA608;
extern u32 lbl_804CA60C;
extern u32 lbl_804CA610;
extern u32 lbl_804CA614;
extern u32 lbl_804CA618;
extern u32 lbl_804CA61C;
extern u32 lbl_804CA620;
extern u32 lbl_804CA624;
extern u32 lbl_804CA628;
extern u32 lbl_804CA63C;
extern u32 lbl_804CA640;
extern u32 lbl_804CA644;
extern u32 lbl_804CA648;
extern u32 lbl_804CA64C;
extern u32 lbl_804CA670;
extern u32 lbl_804CA674;
extern u32 lbl_804CA680;
extern u32 lbl_804CA684;
extern u32 lbl_804CA688;
extern u32 lbl_804CA68C;
extern u32 lbl_804CA690;
extern u32 lbl_804CA694;
extern u32 lbl_804CA698;
extern u32 lbl_804CA69C;
extern u32 lbl_804CA6A0;
extern u32 lbl_804CA6A8;
extern u32 lbl_804CA6E0;
extern u32 lbl_804CA6F0;
extern u32 lbl_804CA6F4;
#endif




typedef struct UQ { u8 pad[0x48B]; u8 x48B; } UQ;
static inline EQ* At(u8* e, int i) {
    if (i < 0) return 0;
    return (EQ*)e;
}
static inline int Side(UQ* u, int i) {
    if (u) {
        if (u->x48B) return 0;
        return 1;
    }
    return i;
}


#pragma use_lmw_stmw on
typedef struct EC { u32 x0; u8 x4, x5; s16 x6, x8, xA, xC, xE, x10, x12, x14, x16, x18, x1A, x1C, x1E; } EC;

typedef struct SKC {
    u8 x0, x1; s16 x2, x4, x6; u8 x8, x9, xA, xB, xC; u8 padD; u16 xE[32]; EC x50[3]; s16 xB0;
} SKC;

#pragma use_lmw_stmw off
extern int* battleUnitSecondSlotPtr(void*);
#if TARGET_PC
extern FE10_PROTO BOOL skillTableHasName(void*, p32arg);
#else
extern BOOL skillTableHasName(void*, u32);
#endif
extern u32 lbl_804CA4E8, lbl_804CA4EC;
extern u32* itemSlotAttrsPtr(void*);
#if TARGET_PC
typedef struct UA { u8 pad[0x3F0]; FE10_P32(u8) x3F0; } UA;
#else
typedef struct UA { u8 pad[0x3F0]; u8* x3F0; } UA;
#endif
typedef struct ItemT { u8 pad[0x12]; u8 x12; } ItemT;
#if TARGET_PC
typedef struct EW { FE10_P32(UA) u; } EW;
#else
typedef struct EW { UA* u; } EW;
#endif
typedef struct SKW { s8 x0; u8 x1; u8 pad2[4]; s16 x6; } SKW;
static inline u8 ItT(ItemT* it) { return it ? it->x12 : 0x13; }
static inline EQ* At2(SK* s, int i) {
    if (i < 0) return 0;
    return (EQ*)((u8*)s + (i << 5) + 0x50);
}
static inline void* Wpn(EW* e) {
    if (e->u) {
        void* w = battleUnitSecondSlotPtr(e->u);
        u8* v = e->u ? e->u->x3F0 : 0;
        if (w && v && skillTableHasName(v + 0x12C, lbl_804CA4E8) && !skillTableHasName(v + 0x12C, lbl_804CA4EC)) {
#if TARGET_PC
            if (ItT(((ItemT*)fe10_p32(*(u32*)(w)))) == 5) return 0;
#else
            if (ItT(*(ItemT**)w) == 5) return 0;
#endif
        }
        return w;
    }
    return 0;
}
typedef struct SKV { s8 x0; u8 pad1[5]; s16 x6; u8 pad8; u8 x9; } SKV;
static inline int Ev6E(void) {
    s16 save = Q->i;
    BQ* q = Q;
    int k;
    for (;;) {
        k = q->e[q->i].k;
        switch (k) {
        case 0: case 0x6E: case 0x6F: case 0x70: case 0x71: goto done;
        }
        q->i++;
    }
done:
    Q->i = save;
    return k;
}
static inline int Ev25(void) {
    s16 save = Q->i;
    BQ* q = Q;
    int k;
    for (;;) {
        k = q->e[q->i].k;
        switch (k) {
        case 0: case 0x25: case 0x26: case 0x27: case 0x28: goto done;
        }
        q->i++;
    }
done:
    Q->i = save;
    return k;
}
#if TARGET_PC   /* item/unit flags: two native words in Wii order (fe10/endian.h fe10_wii_u64) */
#define FE10_WU64 fe10_wii_u64
#else
#define FE10_WU64 u64
#endif


void battleEventRecordClassify(SKW* s) {
    s->x1 = 0;
    switch (s->x6) {
    case 0x28:
        s->x1 = 7;
        break;
    default: {
        void* w = At2((SK*)s, s->x0);
        if (w) {
            s->x1 = 1;
            w = Wpn((EW*)w);
            if (w) {
                if (itemSlotAttrsPtr(w)[1] & 2) s->x1 = 2;
                if (itemSlotAttrsPtr(w)[0] & 0x800) s->x1 = 3;
                if (*(FE10_WU64*)itemSlotAttrsPtr(w) & 0x800000000000ULL) s->x1 = 2;
                if (itemSlotAttrsPtr(w)[1] & 0x80) s->x1 = 6;
                if (itemSlotAttrsPtr(w)[1] & 8) s->x1 = 2;
                if (*(int*)(lbl_803C8E80 + 0x15E8) > 1) {
                    if (itemSlotAttrsPtr(w)[1] & 0x200) s->x1 = 2;
                    if (itemSlotAttrsPtr(w)[0] & 0x4000) s->x1 = 4;
#if TARGET_PC
                    if (ItT(((ItemT*)fe10_p32(*(u32*)(w)))) == 4) s->x1 = 5;
#else
                    if (ItT(*(ItemT**)w) == 4) s->x1 = 5;
#endif
                }
            }
        }
    }
    }
}



}
