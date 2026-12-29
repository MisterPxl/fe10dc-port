#include "game/names.h"
/* Count linked units whose 0x8000 flag is set. */
extern "C" {
#if TARGET_PC
struct Unit { unsigned char pad[0xe8]; FE10_P32(Unit) next; unsigned char pad2[0x10c-0xec]; unsigned int flags; };
#else
struct Unit { unsigned char pad[0xe8]; Unit* next; unsigned char pad2[0x10c-0xec]; unsigned int flags; };
#endif
#if TARGET_PC
struct List { unsigned char pad[0x48]; FE10_P32(Unit) first; };
#else
struct List { unsigned char pad[0x48]; Unit* first; };
#endif
extern List* lbl_804CB814;
int scriptGetDiedPlayerCount() { int n=0; for(Unit* u=lbl_804CB814->first;u;) { unsigned int f=u->flags; u=u->next; if(f & 0x8000ULL) ++n; }return n; }
}
