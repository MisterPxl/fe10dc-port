#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
struct UB { u32 x0, x4; };
UB* itemSlotAttrsPtr(void*);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, int);
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E8;
#else
extern int lbl_804CA4E8;
#endif
#if TARGET_PC
struct IS { int x0; u8 x4; u8 x5c : 4; u8 x5b : 1; u8 x5a : 3; u8 p[0x22]; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct IS { int x0; u8 x4; u8 x5a : 3; u8 x5b : 1; u8 x5c : 4; u8 p[0x22]; };
#endif
static inline BOOL isOk(IS* it) {
    return 0;
}
BOOL outfitNothingToDrop(u8* u) {
        int o2;
    IS* i2;
    IS* it;
    int ok;
    int r;
    int i;
    r = 1;
    if (skillTableHasName(u + 0x12c, lbl_804CA4E8)) {
        it = (IS*)(u + 0x1bc);
        for (i = 0; i < 7; i++, it++) {
            if (it && it->x0) {
                ok = 1;
                if ((itemSlotAttrsPtr(it)->x0 & 0x20000) == 0) { if (!it->x5b) ok = 0; }
                if (!ok && !(itemSlotAttrsPtr(it)->x4 & 4)) {
                    r = 0;
                    break;
                }
            }
        }
    } else {
        i2 = (IS*)(u + 0x1bc);
        for (int j = 0; j < 7; j++, i2++) {
            if (i2 && i2->x0) {
                o2 = 1;
                if ((itemSlotAttrsPtr(i2)->x0 & 0x20000) == 0) { if (!i2->x5b) o2 = 0; }
                if (!o2) {
                    r = 0;
                    break;
                }
            }
        }
    }
    return r;
}
}
