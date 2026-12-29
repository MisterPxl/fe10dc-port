#include "game/names.h"
#include "game/rP_80105B04/rp.h"
/* Save-file records. */
struct SlotArr { u8 pad[8]; u8 a[1]; };
struct SaveA {
    u32 w0, w4, w8, wC;
    u16 x10;
    u8 s12[0x1E];
    u8 pad30[4];
    u32 w34, w38, w3c, w40;
    u8 x44, x45, x46, x47;
    u8 x48;
    u8 pad49[2];
    u8 x4b;
};
extern "C" {
extern char lbl_80367E9C[];
extern u8 lbl_803856B8[];
extern u32 lbl_804CB700;
#if TARGET_PC
FE10_PROTO void fn_8028C0D0(void* a, void* d, int sz, int n);
#else
void* fn_8028C0D0(void* a, void* d, int sz, int n);
#endif
void itemSlotDtor(void* p, int d);
void fn_80079210(void* p);
SlotArr* convoyListDtor(SlotArr* p, int d);
s64 fn_8028C418(s64 a, s64 b);
#if TARGET_PC   /* big-endian card data */
struct TimeS { u8 pad[0x58]; FE10_BE64 ticksBE; };
#define TICKS(t) ((s64)(u64)(t)->ticksBE)
#else
struct TimeS { u8 pad[0x58]; s64 ticks; };
#define TICKS(t) t->ticks   /* no extra tokens for MWCC (tools/port/ppcheck.py) */
#endif
void saveHeaderCopy(SaveA* d, const SaveA* s);
#if TARGET_PC
struct Bank { FE10_P32(u8) base; };
#else
struct Bank { u8* base; };
#endif
struct FHdr {
    u8 pad[0x40];
#if TARGET_PC   /* Path of Radiance's save as read from the card: big-endian */
    FE10_BE32 magic;
    FE10_BE32 ver;
#else
    u32 magic;
    u32 ver;
#endif
    u8 pad48[0x18];
    u8 x60, x61, x62, x63;
};
extern u8* lbl_804CB778;
static inline FHdr* At(Bank* b, int i) {
    return (FHdr*)(b->base + i * 0x4000 + 0x2000);
}
static inline BOOL Valid(FHdr* h) {
    if (h->magic != 0x4645384A) return 0;
    return h->ver == 0x20050201;
}
int saveHeaderIsLoadable(FHdr* h);
}
extern "C" {
void* heapAllocFromHeap(int a, int n, const char* s, int b);
#if TARGET_PC
struct NProc { u8 pad[0x54]; FE10_P32(void) buf; u8 pad58[8]; FE10_P32(void) cb; };
#else
struct NProc { u8 pad[0x54]; void* buf; u8 pad58[8]; void* cb; };
#endif
NProc* spriteCreateActive(void* s, void* p);
void cardImageLayOut(void** p);
void* memset(void* p, int v, u32 n);
void cardWorkSetResult(int r);
#if TARGET_PC   /* big-endian card data */
struct SFile {
    u8 pad[0x40];
    FE10_BE32 magic, ver, n;
    u8 pad4c[0xC];
    FE10_BE32 tickHi, tickLo;
    u8 x60, x61, x62, x63, x64, x65, x66;
    u8 lo : 7;
    u8 pad67 : 1;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct SFile {
    u8 pad[0x40];
    u32 magic, ver, n;
    u8 pad4c[0xC];
    u32 tickHi, tickLo;
    u8 x60, x61, x62, x63, x64, x65, x66;
    u8 pad67 : 1;
    u8 lo : 7;
};
#endif
#define SF(p, o) ((SFile*)((u8*)(p) + (o)))
void cardImageLayOut(void** p);

void saveHeaderCopy(SaveA* d, const SaveA* s) {
    int i;
    d->w0 = s->w0;
    d->w4 = s->w4;
    *(u64*)&d->w8 = *(const u64*)&s->w8;
    d->x10 = s->x10;
    d->x44 = s->x44;
    d->x45 = s->x45;
    d->x46 = s->x46;
    d->x47 = s->x47;
    if (d->x48 == -1) d->x48 = s->x48;
    d->x4b = s->x4b;
    for (i = 0; i < 0x1E; i++) {
        d->s12[i] = s->s12[i];
    }
    d->w34 = 0;
    d->w38 = 0;
    d->w3c = 0;
    d->w40 = 0;
    d->w34 = s->w34;
    d->w38 = s->w38;
    d->w3c = s->w3c;
    d->w40 = s->w40;
}


}
