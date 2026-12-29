#include "game/names.h"
#include "game/rP_80105B04/rp.h"
#if TARGET_PC
struct ItemE {
    FE10_P32(char) name;  FE10_P32(char) id;    /* 4 */
    u8 pad8[6];
    u16 idx;     /* 0xE */
    u16 price;   /* 0x10 */
    u8 pad12[9];
    u8 maxUses;  /* 0x1B */
    u8 pad1C[0x38 - 0x1C];
    u32 fh;      /* 0x38 */
    u32 fl;      /* 0x3C */
};
#else
struct ItemE {
    char* name;  /* 0 */
    char* id;    /* 4 */
    u8 pad8[6];
    u16 idx;     /* 0xE */
    u16 price;   /* 0x10 */
    u8 pad12[9];
    u8 maxUses;  /* 0x1B */
    u8 pad1C[0x38 - 0x1C];
    u32 fh;      /* 0x38 */
    u32 fl;      /* 0x3C */
};
#endif
struct Color { u8 r, g, b, a; };
#if TARGET_PC
struct FSlot {
    FE10_P32(ItemE) item; /* 0 */
    u8 uses;
    u8 f01 : 1;
    u8 f02 : 1;
    u8 f04 : 1;
    u8 f08 : 1;
    u8 f10 : 1;
    u8 f20 : 1;  /* 5 */
    u8 f40 : 1;     /* 4 */
    u8 f80 : 1;
    char name[0x18]; /* 6 */
    s8 mt;   /* 0x1E */
    s8 hit;  /* 0x1F */
    s8 crt;  /* 0x20 */
    s8 wt;   /* 0x21 */
    Color col; /* 0x22 */
    u8 x26;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct FSlot {
    ItemE* item; /* 0 */
    u8 uses;     /* 4 */
    u8 f80 : 1;  /* 5 */
    u8 f40 : 1;
    u8 f20 : 1;
    u8 f10 : 1;
    u8 f08 : 1;
    u8 f04 : 1;
    u8 f02 : 1;
    u8 f01 : 1;
    char name[0x18]; /* 6 */
    s8 mt;   /* 0x1E */
    s8 hit;  /* 0x1F */
    s8 crt;  /* 0x20 */
    s8 wt;   /* 0x21 */
    Color col; /* 0x22 */
    u8 x26;
};
#endif
struct Flags2 { u32 h, l; };
extern "C" {
extern s8 lbl_804CB7E8;
extern u32 lbl_804CB7F0;
extern u32 lbl_804CB7F4;

#if TARGET_PC
struct ItemHook {
    FE10_P32(int(void*, void*)) f0;
    u8 pad4[4];
    FE10_P32(void(void*)) f8;
    FE10_P32(int(void*)) fC;
    FE10_P32(int(void*)) f10;
};
#else
struct ItemHook {
    int (*f0)(void*, void*);
    u8 pad4[4];
    void (*f8)(void*);
    int (*fC)(void*);
    int (*f10)(void*);
};
#endif
extern char lbl_803680E8[];
extern char lbl_803EC390[];
extern const void* const lbl_804CB7F8;
char* strcpy(char* a, const char* b);
char* fn_80291110(char* a, const char* b);
ItemHook* residentSymbolFind(const char* s);
void* itemRecordByName(const char* s);
void itemSlotClear(FSlot* s);
void streamWriteU32Be(void* w, int v);
void streamWriteU16(void* w, int v);
void streamWriteU8(void* w, int v);
void streamWriteString(void* w, const char* v);

static inline Flags2* SlotFlags(FSlot* s) {
    if (!lbl_804CB7E8) {
        lbl_804CB7F4 = 0;
        lbl_804CB7F0 = 0;
        lbl_804CB7E8 = 1;
    }
    if (s->item) return (Flags2*)&s->item->fh;
    return (Flags2*)&lbl_804CB7F0;
}
static inline ItemHook* Hook(const ItemE* x) {
    ItemHook* h;
    if (lbl_804CB7F8 != x) {
        *(const void**)&lbl_804CB7F8 = x;
        strcpy(lbl_803EC390, x->name);
        fn_80291110(lbl_803EC390, lbl_803680E8 + 0x657);
    }
    h = residentSymbolFind(lbl_803EC390);
    if (h == 0) return 0;
    return h;
}
static inline u32 BaseVal(FSlot* s) {
    u16 p = 0;
    if (s->item) p = s->item->price;
    return p * s->uses;
}
u32 itemSlotTotalPrice(FSlot* s);
u32 itemSlotSellPrice(FSlot* s);
static inline int Calc(FSlot* s, s8 w) {
    return (f32)(w * w) * (0.1f * (f32)BaseVal(s));
}
static inline void FlagGuard() {
    if (!lbl_804CB7E8) {
        lbl_804CB7F4 = 0;
        lbl_804CB7F0 = 0;
        lbl_804CB7E8 = 1;
    }
}
static inline u32 PriceOf(ItemE* it) {
    return it ? it->price : 0;
}
void itemSlotWriteToSave(FSlot* s, void* w);

#if TARGET_PC
/* host: the MemStream layout (rD fn_80089AA8.cpp): 8-byte pointers, owned +0x18, vtable +0x20 */
struct Reader { u8 pad[8]; u8* pos; };
#else
struct Reader { u8 pad[4]; int pos; };
#endif
extern void* lbl_804CBFC8;
void* nameRegistryIidName(void* a, int id);
void* itemRecordById(int id);
u16 streamReadU16Be(Reader* r);
u8 streamReadU8(Reader* r);
void streamReadStringCopy(Reader* r, char* s, int n);

int itemSlotInit(FSlot* s, ItemE* it);


static inline int P1(FSlot* s, s8 v) {
    if (v < 0) v = s->f20 ? s->mt : 0;
    return (f32)(v * v) * (0.1f * (f32)BaseVal(s));
}
static inline int P2(FSlot* s, s8 v) {
    if (v < 0) v = s->f20 ? s->hit : 0;
    return Calc(s, v / 5);
}
static inline int P3(FSlot* s, s8 v) {
    if (v < 0) v = s->f20 ? s->crt : 0;
    return Calc(s, v / 3);
}
static inline int P4(FSlot* s, s8 v) {
    if (v < 0) v = s->f20 ? s->wt : 0;
    return (f32)(v * v) * (0.1f * (f32)BaseVal(s));
}
static inline int fn_80112364x(int a, int b, int c, int d) { return a + b + c + d; }
void* messageTextResolve(const char*);
char* itemSlotForgedNameOrItemName(FSlot*);
static inline char* N0(FSlot* s) {
    ItemE* it = s->item;
    if (it == 0) return 0;
    if (s->f20 == 0) {
        if (residentSymbolFind(it->id)) return (char*)messageTextResolve(it->id);
        return it->name;
    }
    return itemSlotForgedNameOrItemName(s);
}
#define LV(N, P) static inline char* N(FSlot* s) { \
    ItemE* it = s->item; \
    if (it == 0) return 0; \
    if (s->f20 == 0) { \
        if (residentSymbolFind(it->id)) return (char*)messageTextResolve(it->id); \
        return it->name; \
    } \
    if (s->f20) return s->name; \
    return P(s); \
}
LV(N1, N0)
LV(N2, N1)
LV(N3, N2)
char* itemSlotNameText(FSlot* s) {
    ItemE* it = s->item;
    if (it == 0) return 0;
    if (s->f20 == 0) {
        if (residentSymbolFind(it->id)) return (char*)messageTextResolve(it->id);
        return it->name;
    }
    if (s->f20) return s->name;
    return N3(s);
}
void itemWeaponRankArrayFromName(u16* o, const char* s) {
    int i;
    if (s == 0 || *s == 0) {
        o[0] = 0;
        o[1] = 0;
        o[2] = 0;
        o[3] = 0;
        o[4] = 0;
        o[5] = 0;
        o[6] = 0;
        o[7] = 0;
        o[8] = 0;
        o[9] = 0;
        o[10] = 0;
        o[11] = 0;
        return;
    }
    for (i = 0; i < 0xC; i++) {
        switch (*s) {
        case '*': *o = 0x14B; break;
        case 'S': *o = 0xFB; break;
        case 'A': *o = 0xB5; break;
        case 'B': *o = 0x79; break;
        case 'C': *o = 0x47; break;
        case 'D': *o = 0x1F; break;
        case 'E': *o = 1; break;
        case '-': *o = 0; break;
        }
        o++;
        s++;
    }
}
}
