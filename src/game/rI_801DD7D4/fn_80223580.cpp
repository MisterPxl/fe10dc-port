#include "game/names.h"
/* eduUnitListMoveCursor: up/down selection in a short list whose length comes from skillTableCountRestricted (wraps on a fresh press).
   m26: all locals declared at the top C89-style, declaration order from a hill (held, cur, nw0, trig, nw, n, m). */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void soundSfxStart(const char*, f32);
int skillTableCountRestricted(void*);
extern char lbl_80371DCC[];
}
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual int v3C(); virtual void v40(); virtual void v44(); virtual int v48(); };
extern "C" Pad* lbl_804CB5B8;
struct Lst { u8 p[0x50]; s16 cur; u8 p52[0xa]; u8* x5c; };
extern "C" void eduUnitListMoveCursor(Lst* o) {
    int held;
    int cur;
    s16 nw0;
    int trig;
    int nw;
    u8 n;
    s16 m;

    if (!inputBlocked()) {
        held = lbl_804CB5B8->v3C();
        trig = lbl_804CB5B8->v48();
        nw0 = o->cur;
        nw = nw0;
        cur = nw0;
        n = skillTableCountRestricted(o->x5c + 0x12c);
        m = n;
        if (cur < 0 || m == 0) return;
        if (held & 0x800008) {
            nw = cur - 1;
            if ((s16)nw < 0) {
                if (trig & 0x800008) nw = (s16)(n - 1); else nw = cur;
            }
        } else if (held & 0x400004) {
            nw = cur + 1;
            if ((s16)nw > m - 1) {
                nw = (trig & 0x400004) ? 0 : cur;
            }
        }
        if ((s16)cur != (s16)nw) {
            o->cur = nw;
            soundSfxStart(lbl_80371DCC, 0.0f);
        }
    }
}
