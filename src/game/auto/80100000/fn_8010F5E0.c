#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * residentSymbolFind(char *);
FE10_PROTO char * messageTextResolve(char *);
#else
s32 residentSymbolFind();
s32 messageTextResolve(s32);
#endif

s32
#if TARGET_PC
*
#endif
itemDisplayName(s8 *arg0) {
#if TARGET_PC
    if (residentSymbolFind(((s8 *)fe10_p32((u32)M2C_FIELD(arg0, s32 *, 4)))) != 0) {
#else
    if (residentSymbolFind(M2C_FIELD(arg0, s32 *, 4)) != 0) {
#endif
#if TARGET_PC
        return messageTextResolve(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 4)));
#else
        return messageTextResolve(M2C_FIELD(arg0, s32 *, 4));
#endif
    }
    return FE10_I2P(M2C_FIELD(arg0, s32 *, 0));
}
