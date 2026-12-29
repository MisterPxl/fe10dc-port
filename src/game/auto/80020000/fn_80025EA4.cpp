#include "game/names.h"
/* Refuse the command for a disabled entry, otherwise forward its value. */
extern "C" {
#if TARGET_PC
struct R { unsigned char pad[0x18]; FE10_P32(void) p; };
#else
struct R { unsigned char pad[0x18]; void* p; };
#endif
#if TARGET_PC
FE10_PROTO R* menuNodeChainLastSameKind(p32arg);
#else
R* menuNodeChainLastSameKind(int);
#endif
void tutorialMenuSpawn(void*);
int menuSelectMapTutorial(void*,int id,unsigned char* entry) {
 if(entry[0x39]) return 0x10;
 tutorialMenuSpawn(menuNodeChainLastSameKind(id)->p);
 return 5;
}
}
