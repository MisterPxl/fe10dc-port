#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void streamWriteBytes(char *, int, void *);
#else
M2C_UNK streamWriteBytes();
#endif

#if TARGET_PC
void saveBlock16Write(s8 *arg0, s8 *arg1) /* host: this and the stream (vtable method of the save objects) */
#else
void saveBlock16Write(s32 arg0, s32 arg1)
#endif
{
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(arg1, 0x10, arg0 + 4, "4");
#else
    streamWriteBytes(arg1, 0x10, arg0 + 4);
#endif
}
