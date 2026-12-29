#include "game/names.h"
/* Forward the child-process flag update when a child exists. */
#if TARGET_PC
struct O { unsigned char pad[0x48]; FE10_P32(void) child; };
#else
struct O { unsigned char pad[0x48]; void* child; };
#endif
extern "C" {
void textEffectDtor(void*, int);
void tradeTextEffectRelease(O* o) { if (o->child) textEffectDtor(o->child, 1); }
}
