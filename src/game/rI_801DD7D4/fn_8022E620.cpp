#include "game/names.h"
/* forgeShopCapacityCheck: exact (round m5); the kind-mark loop is an inline (Mark) with its own pointer. */
/* forgeShopCapacityCheck: decides whether any unit (or the convoy) can use the shop/forge service: marks the job
   kinds listed in a 0xff-terminated table, scans units 1..254 for a deployed unit of a marked kind that
   passes unitFirstFreeItemSlot, then the convoy; plays the matching voice line and, when nobody qualifies, shows
   the refusal help text and jumps to state 0x2d. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
struct Job { u8 p[8]; u8 kind; };
#if TARGET_PC
struct Un { u8 p[0xec]; int xec; u8 pf0[4]; FE10_P32(Job) xf4; };
#else
struct Un { u8 p[0xec]; int xec; u8 pf0[4]; Job* xf4; };
#endif
#if TARGET_PC
struct Wi { u8 p[0x64]; FE10_P32(const char) a64; };
#else
struct Wi { u8 p[0x64]; const char* a64; };
#endif
#if TARGET_PC
struct Dat { u8 p[0xc]; FE10_P32(void) xc; u8 p10[0x60]; FE10_P32(void) x70; u8 p74[0x30]; FE10_P32(const char) xa4; };
#else
struct Dat { u8 p[0xc]; void* xc; u8 p10[0x60]; void* x70; u8 p74[0x30]; const char* xa4; };
#endif
#if TARGET_PC
struct Sm { u8 p[0x88]; FE10_P32(Dat) a88; };
#else
struct Sm { u8 p[0x88]; Dat* a88; };
#endif
extern "C" {
void* memset(void*, int, u32);
int unitFirstFreeItemSlot(Un*);
int gameDataHasConvoy(void*);
void* convoyListForCurrentArmy(void);
int itemListFirstEmptySlot(void*);
void talkWindowResetForMessage(void*);
void* uiTaskWindowFindById(void*, int, int);
void procScriptGotoState(void*, int);
extern u8 lbl_803CAB38[];
extern u8* lbl_804CB810;
extern int lbl_804CAA88;
}
static inline Un* unitAt(u8 id) { if (id != 0) return (Un*)(lbl_804CB810 + (id - 1) * 0x3f0); return NULL; }
static inline void setHelpV(void* s, const char* str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
static inline void Mark(u8* map, u8* p) { for (; *p != 0xff; p++) map[*p] = 1; }
extern "C" void forgeShopCapacityCheck(Sm* s) {
    BOOL found = FALSE;
    u8 map[0xb];
    u8 kinds[3] = { 0, 5, 0xff };
    int i;
    memset(map, (u8)lbl_804CAA88, 0xb);
    Mark(map, kinds);
    for (i = 1; i <= 0xfe; i++) {
        Un* u = unitAt(i);
        if (u->xec != 0 && map[u->xf4->kind] != 0 && unitFirstFreeItemSlot(u) >= 0) {
            found = TRUE;
            break;
        }
    }
    if (!found && gameDataHasConvoy(lbl_803CAB38)) {
        if (itemListFirstEmptySlot(convoyListForCurrentArmy()) >= 0) found = TRUE;
    }
    if (found) {
        talkWindowResetForMessage(s->a88->xc);
    } else {
        talkWindowResetForMessage(s->a88->x70);
        setHelpV(s, s->a88->xa4);
        procScriptGotoState(s, 0x2d);
    }
}
