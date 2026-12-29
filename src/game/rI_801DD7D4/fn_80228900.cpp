#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void* uiTaskWindowFindById(void*, int, int);
#if TARGET_PC
FE10_PROTO void* skillRecordAt(ptr32<const void>);
#else
void* skillRecordAt(void*);
#endif
void skillRemoveAnimSpawn(void*, void*, void*);
#if TARGET_PC   /* returns the item record: its first word (the IID) is a 32-bit pointer */
FE10_P32(void)* skillGetItem(void*);
#else
void** skillGetItem(void*);
#endif
int unitFirstFreeItemSlot(void*);
void unitAddItemByName(void*, void*);
int gameDataHasConvoy(void*);
void* convoyListForCurrentArmy(void);
int itemListFirstEmptySlot(void*);
void itemListAddItemByName(void*, void*);
extern u8 lbl_803CA870[];
extern u8 lbl_803CAB38[];
struct B4 { u8 p[0x4c]; u8 a4c; };
#if TARGET_PC
struct S { u8 p[0x4c]; FE10_P32(B4) a4c; };
#else
struct S { u8 p[0x4c]; B4* a4c; };
#endif
void skillScrollAssign(S* s) {
/*P*/
#if TARGET_PC
    FE10_P32(void)* x;
#else
    void** x;
#endif
    void* g;
    void* it;
    B4* b;
/*E*/
    uiTaskWindowFindById(s, 0x86, 0);
#if TARGET_PC
    it = skillRecordAt(((void*)fe10_p32(*(u32*)(lbl_803CA870 + 0x18))));
#else
    it = skillRecordAt(*(void**)(lbl_803CA870 + 0x18));
#endif
    x = NULL;
    { b = s->a4c; b->a4c = 0; skillRemoveAnimSpawn(b, it, s); }
#if TARGET_PC
    g = ((void*)fe10_p32(*(u32*)(lbl_803CA870)));
#else
    g = *(void**)lbl_803CA870;
#endif
    if (it != NULL) x = skillGetItem(it); else x = NULL;
    if (x == NULL) return;
    if (unitFirstFreeItemSlot(g) >= 0) {
        unitAddItemByName(g, *x);
        return;
    }
    if (gameDataHasConvoy(lbl_803CAB38) != 0 && itemListFirstEmptySlot(convoyListForCurrentArmy()) >= 0) {
        itemListAddItemByName(convoyListForCurrentArmy(), *x);
    }
}
}
