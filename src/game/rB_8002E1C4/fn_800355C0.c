#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

#if TARGET_PC   /* process: Wii layout, 32-bit pointer slot */
/* FE10_PROTO: host-only declaration */ typedef struct Obj355C0 { u8 pad[0x34]; u32 x34; } Obj355C0;
#define FE10_X34(...) fe10_p32(__VA_ARGS__)
#else
typedef struct Obj355C0 {
    u8 pad[0x34];
    void* x34;
} Obj355C0;
#define FE10_X34(...) __VA_ARGS__
#endif

void gameHeapFree(void* p); /* free/release */

void noticeFrameDestroy(Obj355C0* o)
{
    if (o->x34 != 0) {
        gameHeapFree(FE10_X34(o->x34));
        o->x34 = 0;
    }
}
