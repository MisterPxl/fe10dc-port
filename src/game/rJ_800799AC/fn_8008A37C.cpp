#include "game/names.h"
/* String cursor: returns the current position and advances it by `n`, or past
   the terminator when n < 0 (names guessed). */
#include "game/rJ_800799AC/types.h"

extern "C" u32 strlen(const char*);
#if TARGET_PC
struct Cur { void* x0; char* pos; };   /* host: the MemStream host layout (rD fn_80089AA8.cpp), cursor at +8 */
#else
struct Cur { void* x0; char* pos; };
#endif

static inline int step(const char* p, int n) {
    if (n >= 0) {
        return n;
    }
    return strlen(p) + 1;
}

extern "C" char* streamReadStringPtr(Cur* c, int n) {
    char* p = c->pos;
    c->pos += step(p, n);
    return p;
}
