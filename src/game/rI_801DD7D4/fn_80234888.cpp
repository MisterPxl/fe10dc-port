#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
extern char lbl_803905A0[];
extern char lbl_80390984[];
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void uiWindowTaskInit(void*);
void itemSlotClearReturnSelf(void*);
u8 shopPersonLookupForge(void);
#if TARGET_PC
struct P9 { u8 p[0x40]; u8 s[0x28]; int x68, x6c, x70, x74, x78, x7c; u8 x80, x81; u8 p82[2]; f32 x84; FE10_P32(void) x88; int x8c; };
#else
struct P9 { u8 p[0x40]; u8 s[0x28]; int x68, x6c, x70, x74, x78, x7c; u8 x80, x81; u8 p82[2]; f32 x84; void* x88; int x8c; };
#endif
P9* procBaseForgeShopSpawn(void* parent) {
    P9* p;
    if (parent != NULL) {
        p = (P9*)spriteCreateActive(lbl_803905A0, parent);
    } else {
        p = (P9*)procCreate(lbl_803905A0, parent);
    }
    if (p != NULL) {
        uiWindowTaskInit(p);
        itemSlotClearReturnSelf(p->s);
        p->x68 = 0;
        p->x6c = 0;
        p->x70 = 0;
        p->x74 = 0;
        p->x78 = 0;
        p->x7c = 0;
        p->x80 = 0;
        p->x81 = 0;
        p->x84 = 1.0f;
        p->x88 = 0;
        p->x8c = 0;
    }
    p->x80 = shopPersonLookupForge();
    switch (p->x80) {
    case 4:
        p->x88 = lbl_80390984;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    default:
        break;
    }
    return p;
}
}
