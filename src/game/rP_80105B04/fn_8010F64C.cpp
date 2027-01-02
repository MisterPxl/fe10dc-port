#include "game/names.h"
#include "game/rP_80105B04/rp.h"
/* Item names and articles ("a" or "an" from the first letter of the name, English only). */
struct Sys { u8 pad[0x1BC8]; u8 lang; };
#if TARGET_PC
/* host: Wii layout (32-bit pointer slots). The flags at 0x38 are one u64 elsewhere
   (ItemF.fl in fn_8010F988.cpp), kept as Wii-order words on the host (fe10_wii_u64). */
extern "C" int fn_80291188(const char* a, const char* b); /* strcmp */
struct ItemN {
    FE10_P32(char) name;  /* 0 */
    FE10_P32(char) id;    /* 4 */
    u8 pad8[0xA];
    u8 x12;      /* 0x12 */
    u8 pad13[2];
    u8 article;  /* 0x15 */
    u8 pad16[0x21 - 0x16];
    u8 x21;      /* 0x21 */
    u8 pad22[0x38 - 0x22];
    u32 fh;      /* 0x38 */
    u32 fl;      /* 0x3C */
};
static_assert(sizeof(ItemN) == 0x40, "ItemN");
#else
struct ItemN {
    char* name;  /* 0 */
    char* id;    /* 4 */
    u8 pad8[0xA];
    u8 x12;      /* 0x12 */
    u8 pad13[2];
    u8 article;  /* 0x15 */
    u8 pad16[0x21 - 0x16];
    u8 x21;      /* 0x21 */
    u8 pad22[0x38 - 0x22];
    u32 fh;      /* 0x38 */
    u32 fl;      /* 0x3C */
};
#endif
extern "C" {
extern char lbl_803680E8[];
extern void* lbl_804CA528;
Sys* saveSystemBlockAddress();
void* residentSymbolFind(const char* s);
char* messageTextResolve(const char* s);
char* articleTextForKind(int a, int b);
int unitEffectiveMagic(void* u);
int skillTableHasName(void* s, void* id);

static inline int Article(ItemN* it) {
    int a = (s8)it->article;
    char* n;
    switch (a) {
    case -1:
        if (it->fh & 0x20000) return 3;
        if (residentSymbolFind(it->id)) n = messageTextResolve(it->id);
        else n = it->name;
        if (n == 0) return 0;
        switch (*n) {
    case 'A':
    case 'E':
    case 'I':
    case 'O':
    case 'U':
    case 'a':
    case 'e':
    case 'i':
    case 'o':
    case 'u':
            return 2;
        default:
            return 1;
        }
    default:
        return a;
    }
}
char* itemNameArticle(ItemN* it, int b) {
    switch (saveSystemBlockAddress()->lang) {
    case 1:
        return articleTextForKind(Article(it), b);
    default:
        return lbl_803680E8 + 0x3E;
    }
}
#if TARGET_PC
struct NSlot { FE10_P32(ItemN) item; u8 uses; u8 lo : 5; u8 f20 : 1; u8 f40 : 1; u8 f80 : 1; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct NSlot { ItemN* item; u8 uses; u8 f80 : 1; u8 f40 : 1; u8 f20 : 1; u8 lo : 5; };
#endif
char* itemSlotNameArticle(NSlot* s, int b) {
    if (s->item == 0) return lbl_803680E8 + 0x3E;
    {
        int l = saveSystemBlockAddress()->lang;
        if (l != 1) return lbl_803680E8 + 0x3E;
    }
    if (s->f20) return articleTextForKind(3, b);
    {
        ItemN* it = s->item;
        switch (saveSystemBlockAddress()->lang) {
        case 1:
            return articleTextForKind(Article(it), b);
        default:
            return lbl_803680E8 + 0x3E;
        }
    }
}
void itemSetTypeFlags(ItemN* it) {
    switch (it->x12) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 13:
        it->fl |= 1;
        break;
    case 5:
#if TARGET_PC   /* 4, only for who has transformed: the attribute blow says it too, which a campaign's copy has not (port/editor/records.cpp) */
        it->fl |= fn_80291188(it->name, "IID_FLUTTER") ? 1 : 5; /* the only one of the disc without it */
#else
        it->fl |= 5;
#endif
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        it->fl |= 3;
        break;
    case 11:
        it->fl |= 0x10;
        break;
    case 15:
        it->fl |= 0x40;
        break;
    case 16:
        it->fl |= 0xA0;
        break;
    case 14:
        it->fl |= 0x20;
        break;
    }
}
char* weaponTypeNameForKind(u32 k) {
    switch (k) {
    case 0:
        return messageTextResolve(lbl_803680E8 + 0x29e);
    case 1:
        return messageTextResolve(lbl_803680E8 + 0x2a5);
    case 2:
        return messageTextResolve(lbl_803680E8 + 0x2ac);
    case 3:
        return messageTextResolve(lbl_803680E8 + 0x2b3);
    case 4:
        return messageTextResolve(lbl_803680E8 + 0x2ba);
    case 5:
        return messageTextResolve(lbl_803680E8 + 0x2c1);
    case 6:
        return messageTextResolve(lbl_803680E8 + 0x2ca);
    case 7:
        return messageTextResolve(lbl_803680E8 + 0x2d1);
    case 8:
        return messageTextResolve(lbl_803680E8 + 0x2d8);
    case 9:
        return messageTextResolve(lbl_803680E8 + 0x2df);
    case 10:
        return messageTextResolve(lbl_803680E8 + 0x2e6);
    case 11:
        return messageTextResolve(lbl_803680E8 + 0x2ed);
    case 13:
        return messageTextResolve(lbl_803680E8 + 0x2f4);
    case 14:
        return lbl_803680E8 + 0x2FB;
    case 15:
        return lbl_803680E8 + 0x2FE;
    case 16:
        return messageTextResolve(lbl_803680E8 + 0x301);
    }
    return lbl_803680E8 + 0x30A;
}
u8 itemMaxRangeWithSkill(ItemN* it, void* u) {
    u8 r = it->x21;
    switch (it->x12) {
    case 11:
        r = 1;
        break;
    default:
        break;
    }
    if (r == 0xFF) {
        r = (s16)unitEffectiveMagic(u) / 2;
        if (r > 15) r = 15;
        if (r < 5) r = 5;
    }
    if (u && skillTableHasName((u8*)u + 0x12C, lbl_804CA528) && (it->fh & 0x800000)) r = r + 1;
    return r;
}
u8 magicRangeClampedWide(void* u) {
    u8 r = unitEffectiveMagic(u);
    if (r < 3) r = 3;
    if (r > 30) r = 30;
    return r;
}
}
