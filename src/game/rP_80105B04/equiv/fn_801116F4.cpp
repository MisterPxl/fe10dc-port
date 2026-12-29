#include "game/names.h"
/* EQUIVALENT (register-only, round 19): itemSlotWorth (item sale value) at regs level; near.cpp fragment made self-contained. */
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
int weaponExpToRankFloor(int v);

Flags2* itemSlotAttrsPtr(FSlot* s);

bool itemSlotRepairable(FSlot* s);

static inline int Calc(FSlot* s, s8 w) {
    return (f32)(w * w) * (0.1f * (f32)BaseVal(s));
}
int itemForgeMightCost(FSlot* s, s8 v);

int itemForgeHitCost(FSlot* s, s8 v);

int itemForgeCritCost(FSlot* s, s8 v);

int itemForgeWeightCost(FSlot* s, s8 v);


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
ItemHook* itemUseEffectHandlerFind(ItemE* x);

int itemUseEffectCanUse(void* a, ItemE* x);

int itemUseEffectCanUseScript(void* a, ItemE* x, void* b);

int itemUseEffectApplyScript(void* a, ItemE* x, void* b);

int itemUseEffectFinishScript(void* a, ItemE* x, void* b);

FSlot* itemSlotCopyFull(FSlot* d, const FSlot* s);

FSlot* itemSlotAssign(FSlot* d, FSlot* s);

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
void itemSlotReadFromSave(FSlot* s, Reader* r);

int itemSlotInit(FSlot* s, ItemE* it);
int itemSlotConsumeUse(FSlot* s);

}

/* ---- from build/tmp/r19hpbs/frag_f16f4.cpp ---- */
extern "C" {
#if TARGET_PC   /* item/unit flags: two native words in Wii order (fe10/endian.h fe10_wii_u64) */
#define FE10_WU64 fe10_wii_u64
#else
#define FE10_WU64 u64
#endif
static inline FE10_WU64* FlagsOf(ItemE* it) { if (it) return (FE10_WU64*)&it->fh; return (FE10_WU64*)&lbl_804CB7F0; }
int itemSlotWorth(FSlot* s) {
    ItemE* it;
    int v;
    FE10_WU64* f;
    if (s->item == 0) return 0;
    v = 0;
    FlagGuard();
    it = s->item;
    if (it) f = (FE10_WU64*)&it->fh;
    else f = (FE10_WU64*)&lbl_804CB7F0;
    if (*f & 0xFFE00000ULL) v += 50000;
    if (s->f10) v += 50000;
    {
        u16 p = 0;
        if (it) p = it->price;
        v += p * s->uses;
    }
    if (*f & 0x10) v += 10000;
    if (*f & 0x40) v += 10000;
    if (*f & 0x80) v += 10000;
    if (*f & 0x20) v += 10000;
    if (*f & 0x100) v += 2000;
    if (*f & 0x400) v += 2000;
    if (*f & 0x200) v += 2000;
    if (*f & 0x1000) v += 2000;
    if (*f & 0x2000) v += 1000;
    if (*f & 0x10000) v += 1000;
    if (it == itemRecordByName(lbl_803680E8 + 0x64E)) v += 20000;
    return v;
}
}
