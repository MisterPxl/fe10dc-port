#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* std::advance on a list iterator */
#if TARGET_PC
struct LNode { FE10_P32(LNode) prev; FE10_P32(LNode) next; FE10_P32(void) val; };
#else
struct LNode { LNode* prev; LNode* next; void* val; };
#endif
void listAdvanceSigned(LNode** it, int n) {
    if (n >= 0) {
        for (int k = n; k > 0; k--) *it = (*it)->next;
    } else {
        for (int k = n; k < 0; k++) *it = (*it)->prev;
    }
}
}
