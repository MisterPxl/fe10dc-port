#include "game/names.h"
/* gSceneCaptureBufferReserve: near miss, 4 of 28 words differ. Depends on types and helpers from ../fn_80017D6C.c; goes there in address order. */
void gSceneCaptureBufferReserve(int size) {
    int a = (size + 0x1F) & ~0x1F;
    int n = lbl_804CB0AC;
    n = n + 1;
    lbl_804CB0AC = n;
    if (a > lbl_804CB0B0) {
        if (lbl_804CB0A8 != 0) {
            heapFreeAligned(lbl_804CB0A8);
        }
        lbl_804CB0B0 = a;
        lbl_804CB0A8 = heapAllocAligned(a, 0x40);
        DCFlushRange(lbl_804CB0A8, a);
    }
}
