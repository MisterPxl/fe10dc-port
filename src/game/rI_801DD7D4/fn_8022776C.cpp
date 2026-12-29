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
#if TARGET_PC
FE10_PROTO void skillAddAnimSpawn(void*, ptr32<const void>, ptr32<const void>);
#else
void skillAddAnimSpawn(void*, void*, void*);
#endif
void* skillGetItem(void*);
s8 unitIndexOfItem(void*, void*);
s8 unitFindItemSlotById(void*, void*);
void unitRemoveItemSlot(void*, int);
int gameDataHasConvoy(void*);
void* convoyListForCurrentArmy(void);
int itemListFindItem(void*, void*);
void itemListClearAt(void*, int);
void* memset(void*, int, u32);
extern u8 lbl_803CA870[];
extern u8 lbl_803CAB38[];
extern int lbl_804CAA70;
extern u8* lbl_804CB810;
#if TARGET_PC
struct S { u8 p[0x4c]; FE10_P32(void) a4c; };
#else
struct S { u8 p[0x4c]; void* a4c; };
#endif
struct J { u8 p[8]; u8 cls; };
#if TARGET_PC
struct Un { u8 p[0xec]; FE10_P32(void) aec; u8 pf0[4]; FE10_P32(J) af4; };
#else
struct Un { u8 p[0xec]; void* aec; u8 pf0[4]; J* af4; };
#endif
struct Rv { u8 c[3]; };
static inline Un* unitAt(u8 id) { if (id != 0) return (Un*)(lbl_804CB810 + (id - 1) * 0x3f0); return NULL; }
static inline void mk(u8* buf, u8* t) { for (u8* q = t; *q != 0xff; q++) buf[*q] = 1; }
static inline void useK(int k) { itemListClearAt(convoyListForCurrentArmy(), k); }
void fn_801053DC2(int);
void eduSkillGetItemApply(S* s) {
/*P*/
    void* it;
    void* g;
    void* x;
    Un* u;
    int i;
    u8* q;
    int n;
/*E*/
    u8 buf[0xb];
    uiTaskWindowFindById(s, 0x86, 0);
#if TARGET_PC
    it = skillRecordAt(((void*)fe10_p32(*(u32*)(lbl_803CA870 + 0x18))));
#else
    it = skillRecordAt(*(void**)(lbl_803CA870 + 0x18));
#endif
    skillAddAnimSpawn(s->a4c, it, s);
#if TARGET_PC
    g = ((void*)fe10_p32(*(u32*)(lbl_803CA870)));
#else
    g = *(void**)lbl_803CA870;
#endif
    if (it != NULL) x = skillGetItem(it); else x = NULL;
    if (x == NULL) return;
    if (unitIndexOfItem(g, x) >= 0) {
        unitRemoveItemSlot(g, unitFindItemSlotById(g, x));
        return;
    }
    if (gameDataHasConvoy(lbl_803CAB38) != 0 && itemListFindItem(convoyListForCurrentArmy(), x) >= 0) {
        useK(itemListFindItem(convoyListForCurrentArmy(), x));
        return;
    }
    {
        u8 t[3] = {0, 5, 0xff};
        memset(buf, (u8)lbl_804CAA70, 0xb);
        u8 kk; q = t; while ((kk = *q) != 0xff) { buf[kk] = 1; q++; }
    }
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->aec != NULL && buf[u->af4->cls] != 0 && unitIndexOfItem(u, x) >= 0) {
            unitRemoveItemSlot(u, unitFindItemSlotById(u, x));
            return;
        }
    }
}
}
