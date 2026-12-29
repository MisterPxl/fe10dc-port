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
int weaponExpToRankFloor(int v) {
    if (v >= 0x14B) return 0x14B;
    if (v >= 0xFB) return 0xFB;
    if (v >= 0xB5) return 0xB5;
    if (v >= 0x79) return 0x79;
    if (v >= 0x47) return 0x47;
    if (v >= 0x1F) return 0x1F;
    return v >= 1;
}
Flags2* itemSlotAttrsPtr(FSlot* s) {
    if (!lbl_804CB7E8) {
        lbl_804CB7F4 = 0;
        lbl_804CB7F0 = 0;
        lbl_804CB7E8 = 1;
    }
    if (s->item) return (Flags2*)&s->item->fh;
    return (Flags2*)&lbl_804CB7F0;
}
bool itemSlotRepairable(FSlot* s) {
    Flags2* f;
    ItemE* it;
    if (!lbl_804CB7E8) {
        lbl_804CB7F4 = 0;
        lbl_804CB7F0 = 0;
        lbl_804CB7E8 = 1;
    }
    it = s->item;
    if (it) f = (Flags2*)&it->fh;
    else f = (Flags2*)&lbl_804CB7F0;
    if (f->l & 0x864) return 0;
    if ((u32)s->uses == (u32)(it ? it->maxUses : 0)) return 0;
    return s->f10 == 0;
}
static inline int Calc(FSlot* s, s8 w) {
    return (f32)(w * w) * (0.1f * (f32)BaseVal(s));
}
int itemForgeMightCost(FSlot* s, s8 v) {
    if (v < 0) v = s->f20 ? s->mt : 0;
    return (f32)(v * v) * (0.1f * (f32)BaseVal(s));
}
int itemForgeHitCost(FSlot* s, s8 v) {
    if (v < 0) v = s->f20 ? s->hit : 0;
    return Calc(s, v / 5);
}
int itemForgeCritCost(FSlot* s, s8 v) {
    if (v < 0) v = s->f20 ? s->crt : 0;
    return Calc(s, v / 3);
}
int itemForgeWeightCost(FSlot* s, s8 v) {
    if (v < 0) v = s->f20 ? s->wt : 0;
    return (f32)(v * v) * (0.1f * (f32)BaseVal(s));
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
ItemHook* itemUseEffectHandlerFind(ItemE* x) {
    return Hook(x);
}
int itemUseEffectCanUse(void* a, ItemE* x) {
    ItemHook* h = Hook(x);
    if (h == 0) return 0;
    return h->f0(a, x);
}
int itemUseEffectCanUseScript(void* a, ItemE* x, void* b) {
    ItemHook* h = Hook(x);
    if (h->f8) {
        h->f8(b);
        return 1;
    }
    return 0;
}
int itemUseEffectApplyScript(void* a, ItemE* x, void* b) {
    return Hook(x)->fC(b);
}
int itemUseEffectFinishScript(void* a, ItemE* x, void* b) {
    ItemHook* h = Hook(x);
    if (h->f10) return h->f10(b);
    return 0;
}
FSlot* itemSlotCopyFull(FSlot* d, const FSlot* s) {
    d->item = s->item;
    d->uses = s->uses;
    d->f80 = s->f80;
    d->f40 = s->f40;
    d->f10 = s->f10;
    d->f08 = s->f08;
    d->f04 = s->f04;
    d->f20 = s->f20;
    strcpy(d->name, s->name);
    d->mt = s->mt;
    d->hit = s->hit;
    d->crt = s->crt;
    d->wt = s->wt;
    d->col.r = s->col.r;
    d->col.g = s->col.g;
    d->col.b = s->col.b;
    d->col.a = s->col.a;
    d->x26 = s->x26;
    return d;
}
FSlot* itemSlotAssign(FSlot* d, FSlot* s) {
    if (d != s) {
        d->item = s->item;
        d->uses = s->uses;
        d->f80 = s->f80;
        d->f40 = s->f40;
        d->f10 = s->f10;
        d->f08 = s->f08;
        d->f04 = s->f04;
        d->f20 = s->f20;
        strcpy(d->name, s->name);
        d->mt = s->mt;
        d->hit = s->hit;
        d->crt = s->crt;
        d->wt = s->wt;
        d->col.r = s->col.r;
        d->col.g = s->col.g;
        d->col.b = s->col.b;
        d->col.a = s->col.a;
        d->x26 = s->x26;
    }
    return d;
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

void itemSlotReadFromSave(FSlot* s, Reader* r) {
    u16 id = streamReadU16Be(r);
    if (id == 0) {
        r->pos += 2;
        itemSlotClear(s);
        return;
    }
    if (lbl_804CBFC8) {
        s->item = (ItemE*)itemRecordByName((char*)nameRegistryIidName(lbl_804CBFC8, id));
    } else {
        s->item = (ItemE*)itemRecordById(id);
    }
#if TARGET_PC   /* uses (+4) and flags (+5): big-endian u16 in the save */
    { u16 v = streamReadU16Be(r); (&s->uses)[0] = (u8)(v >> 8); (&s->uses)[1] = (u8)v; }
#else
    *(u16*)&s->uses = streamReadU16Be(r);
#endif
    if (s->f20) {
        streamReadStringCopy(r, s->name, 0x18);
        s->mt = streamReadU8(r);
        s->hit = streamReadU8(r);
        s->crt = streamReadU8(r);
        s->wt = streamReadU8(r);
        s->col.r = streamReadU8(r);
        s->col.g = streamReadU8(r);
        s->col.b = streamReadU8(r);
        s->col.a = streamReadU8(r);
    }
    s->x26 = 0xFF;
}
int itemSlotInit(FSlot* s, ItemE* it);
int itemSlotConsumeUse(FSlot* s) {
    if (SlotFlags(s)->h & 0x10000) return 0;
    if (s->f10) return 0;
    if (--s->uses == 0) {
        itemSlotClear(s);
        return 1;
    }
    return 0;
}
}
