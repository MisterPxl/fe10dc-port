#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
#if TARGET_PC
struct ChrE2 { u8 pad[0x30]; FE10_P32(Mdl) mdl; u8 p34[8]; FE10_P32(void) e[2]; u8 p44[0xC]; u32 flags; };
#else
struct ChrE2 { u8 pad[0x30]; Mdl* mdl; u8 p34[8]; void* e[2]; u8 p44[0xC]; u32 flags; };
#endif
void gModelQueueShadowDraw(Mdl*);
void modelChildShadowQueue(void*);
void fxEntityShadowDraw(ChrE2* c) {
    int i;
    if (c->mdl != NULL) {
        u32 f = c->flags;
        if (!(f & 1) && (f & 0x2000) && !(f & 0x8000)) {
            gModelQueueShadowDraw(c->mdl);
            for (i = 0; i < 2; i++, c = (ChrE2*)((u8*)c + 4)) {
                if (c->e[0] != NULL) modelChildShadowQueue(c->e[0]);
            }
        }
    }
}
}
