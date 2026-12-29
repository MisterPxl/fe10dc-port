#include "game/names.h"
/* AI: build and sort the turn order list (names guessed). */
#include "game/rQ_80163178/common.h"
#if TARGET_PC
struct SideL { FE10_P32(Unit) head; FE10_P32(Unit) tail; int n; };
#else
struct SideL { Unit* head; Unit* tail; int n; };
#endif
extern "C" {
extern SideL* lbl_804CB814;
extern u8 lbl_803CAB38[];
void aiBuildThreatMap(SideL*);
int aiBuildUnitOrder(void);
int turnOrderLess(Unit*, Unit*);
void sortWordRangeByFunction(Unit**, Unit**, int (*)(Unit*, Unit*));
}
static inline void Sort(Unit** const& b, int n) {
    sortWordRangeByFunction(b, b + n, turnOrderLess);
}
#if TARGET_PC
/* host: AiCfg.order holds 32-bit slots */
static inline void Sort(ptr32<Unit>* b, int n) {
    /* sortWordRangeByFunction sorts 32-bit elements (u32* in its body); turnOrderLess maps them back */
    sortWordRangeByFunction((Unit**)b, (Unit**)(b + n), turnOrderLess);
}
#endif
extern "C" void procCpSetupOrderStep(void) {
    AiCfg* c = &lbl_804183F0;
    u32 n;
    aiBuildThreatMap(&lbl_804CB814[lbl_803CAB38[0x11]]);
    n = aiBuildUnitOrder();
    Sort(c->order, n);
    c->order[n] = 0;
    c->cursor = c->order;
}
