#include "game/names.h"
/* Delete the process once its incremented timer exceeds the limit. */
struct Timer { unsigned char pad[0x34]; int elapsed; int pad38; int limit; };
extern "C" {
void nodeUnblock(void*);
void procMuDeadWait(Timer* t) {
    if (++t->elapsed > t->limit) nodeUnblock(t);
}
}
