#include "game/names.h"
/* Support bit set, 8012E3AC. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
static inline void BitSet(u32* p, u32 k) {
    while (k >= 32) {
        k -= 32;
        p++;
    }
    *p |= 1 << k;
}
void unitSupportMarkTalked(Unit* u, int k) {
    if (k >= 0) {
        BitSet((u32*)((u8*)u + 0x2f0), k);
    }
}
}
