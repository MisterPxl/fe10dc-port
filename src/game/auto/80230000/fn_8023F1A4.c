#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
/* Host: the name is a pointer and the loaded data is returned (tail call). */
#ifdef FE10_M1_LOADER
void* fileTableLoad(const char*, s32);
#else
FE10_PROTO u32 fileTableLoad(const char*, s32);   /* fe10_host: the game's loader returns the 32-bit data address */
#endif

void* fileLoadByName(const char* arg0, s32 arg1) {
#ifdef FE10_M1_LOADER
    return fileTableLoad(arg0, arg1);
#else
    return fe10_p32(fileTableLoad(arg0, arg1));
#endif
}
#else
M2C_UNK fileTableLoad(s32, s32);

void fileLoadByName(s32 arg0, s32 arg1) {
    fileTableLoad(arg0, arg1);
}
#endif
