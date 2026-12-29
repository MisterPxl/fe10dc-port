#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Eq { int pad; FE10_P32(const u32) v; Eq(const u32& h) { v = &h; } };
#else
struct Eq { int pad; const u32* v; Eq(const u32& h) { v = &h; } };
#endif
#if TARGET_PC
struct LN3 { FE10_P32(LN3) prev; FE10_P32(LN3) next; u32 val; };
#else
struct LN3 { LN3* prev; LN3* next; u32 val; };
#endif
#if TARGET_PC
struct L3 { int size; FE10_P32(LN3) prev; FE10_P32(LN3) next; };
#else
struct L3 { int size; LN3* prev; LN3* next; };
#endif
static inline LN3* erase3(L3* l, LN3* it, LN3* j) {
    if (it == j) return j;
    LN3* last = j->prev;
    it->prev->next = last->next;
    last->next->prev = it->prev;
    while (it != j) {
        LN3* t = it;
        it = it->next;
        fn_80079210(t);
        l->size--;
    }
    return j;
}
void rowListRemoveValue(L3* l, Eq e) {
    LN3* end = (LN3*)&l->prev;
    LN3* it = l->next;
    while (it != end) {
        if (it->val == *e.v) {
            LN3* j = it->next;
            while (j != end) {
                if (j->val != *e.v) break;
                j = j->next;
            }
            it = erase3(l, it, j);
            if (it == end) break;
        }
        it = it->next;
    }
}
struct M1 { u8 p[0x56]; s16 x56; u8 p58[0x1c]; L3 list; };
void uiKeyListRemove(M1* o, u32 v) {
    rowListRemoveValue(&o->list, Eq(v));
    if ((u32)o->x56 >= o->list.size) {
        o->x56 = o->list.size != 0 ? o->list.size - 1 : 0;
    }
}
extern char lbl_803CA870[];
extern char lbl_8036F03C[];
extern char lbl_804CA990[8];
void* uiTaskWindowFindById(void*, int, int);
void procChildCountDec(void*);
void menuNodeRebuildRows(void*);
void nodeHoldParent(void*);
#if TARGET_PC
FE10_PROTO void uiSlideTaskMoveEntryToEnd(void*, p32arg);
#else
void uiSlideTaskMoveEntryToEnd(void*, int);
#endif
void unitAnimRecordStartByName(void*, void*, int, int, int);
#if TARGET_PC
FE10_PROTO void unitPanelModelAttach(void*, p32arg);
#else
void unitPanelModelAttach(void*, int);
#endif
struct F2 { u8 p[0x40]; int x40; };
#if TARGET_PC
struct F1 { u8 p[0x40]; int x40; FE10_P32(F2) x44; u8 p48[0x14]; FE10_P32(u8) x5c; };
#else
struct F1 { u8 p[0x40]; int x40; F2* x44; u8 p48[0x14]; u8* x5c; };
#endif
void outfitMenuReturn(F1* o) {
    
    u8* m;
    char* s;
    int v;

    m = o->x5c;
    procChildCountDec(m);
    v = *(s8*)(m + 0xa6);
    menuNodeRebuildRows(m);
    m[0xa6] = v;
    nodeHoldParent(o->x5c);
    uiSlideTaskMoveEntryToEnd(o, o->x40);
    s = lbl_8036F03C + 0x4b;
    u8* t = (u8*)uiTaskWindowFindById(o, -0x1000, 0);
#if TARGET_PC
    if (t != NULL) *(u32*)(t + 0x64) = fe10_c32((const void*)s);   /* help text: 32-bit slot */
#else
    if (t != NULL) *(char**)(t + 0x64) = s;
#endif
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(lbl_803CA870))) != NULL) unitAnimRecordStartByName(((void*)fe10_p32(*(u32*)(lbl_803CA870))), lbl_804CA990, 4, 0, 0);
#else
    if (*(void**)lbl_803CA870 != NULL) unitAnimRecordStartByName(*(void**)lbl_803CA870, lbl_804CA990, 4, 0, 0);
#endif
    if (o->x44 != NULL && o->x44->x40 != NULL) unitPanelModelAttach(o->x44, o->x44->x40);
}
}
