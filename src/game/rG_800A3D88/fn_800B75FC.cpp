#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Picks the attack animation for a character from the scene state.
extern "C" {
#if TARGET_PC
struct Ch { u8 p[0x56]; s8 m56; u8 p57[0x78 - 0x57]; FE10_P32(void) data; };
#else
struct Ch { u8 p[0x56]; s8 m56; u8 p57[0x78 - 0x57]; void* data; };
#endif
struct Sc;
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
int battleEventRecordCode(Sc*);
int battleEventRecordIsFinishing(Sc*);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(void*, const char*);
#else
void* fxEntryHasNamedFlag(void*, const char*);
#endif
int fxEntityGetFlagsMasked(Ch*, int);
int fxEntityKeyHasChildAnim(Ch*, const char*);
int fxEntityChildKind(Ch*);
int fxEntityGetFlagBit14(void*, int);
u32 randStir();
void fxEntityAttackAnimUsedClear(Ch*);
static inline int Random(Ch* c, int n) {
    int k;
    if (fxEntityGetFlagBit14(c->data, fxEntityChildKind(c))) {
        k = randStir() % n;
        for (int j = 0; j < 3; j++) {
            if (j == 2) {
                fxEntityAttackAnimUsedClear(c);
                break;
            }
            if (!(c->m56 & (1 << k))) break;
            k = (k + 1) % n;
        }
        c->m56 |= 1 << k;
    } else {
        k = c->m56 % n;
        c->m56 = (k + 1) % n;
    }
    return k;
}
int fxEntityAttackAnimPick(Ch* c, Sc* s) {
    int t[4];
    int r;
    int k;
    int n;
    if (s == NULL) return -1;
    if (c->data == NULL) return -1;
    r = -1;
    if (battleEventRecordCode(s) == 0x6F) {
        if (fxEntryHasNamedFlag(c->data, STR(0x1ED)) && fxEntityGetFlagsMasked(c, 0x10000)) {
            if (battleEventRecordIsFinishing(s)) r = fxEntityKeyHasChildAnim(c, STR(0x1F2));
            if (r < 0) r = fxEntityKeyHasChildAnim(c, STR(0x1FF));
        }
        if (r < 0) {
            if (battleEventRecordIsFinishing(s)) r = fxEntityKeyHasChildAnim(c, STR(0x208));
            if (r < 0) r = fxEntityKeyHasChildAnim(c, STR(0xEE));
        }
    }
    if (battleEventRecordCode(s) == 0x70 && fxEntryHasNamedFlag(c->data, STR(0x218))) {
        r = fxEntityKeyHasChildAnim(c, STR(0x211));
    }
    if (r < 0) {
        n = 0;
        if (fxEntryHasNamedFlag(c->data, STR(0x1ED))) {
            if (fxEntityGetFlagsMasked(c, 0x10000)) {
                k = fxEntityKeyHasChildAnim(c, STR(0x221));
                if (k >= 0) { t[0] = k; n = 1; }
                k = fxEntityKeyHasChildAnim(c, STR(0x228));
                if (k >= 0) { t[n] = k; n++; }
            } else {
                k = fxEntityKeyHasChildAnim(c, STR(0x211));
                if (k >= 0) { t[0] = k; n = 1; }
                k = fxEntityKeyHasChildAnim(c, STR(0x22F));
                if (k >= 0) { t[n] = k; n++; }
            }
        } else {
            k = fxEntityKeyHasChildAnim(c, STR(0x211));
            if (k >= 0) { t[0] = k; n = 1; }
            k = fxEntityKeyHasChildAnim(c, STR(0x22F));
            if (k >= 0) { t[n] = k; n++; }
            k = fxEntityKeyHasChildAnim(c, STR(0x221));
            if (k >= 0) { t[n] = k; n++; }
        }
        if (n == 0) return -1;
        r = t[Random(c, n)];
    }
    return r;
}
}
