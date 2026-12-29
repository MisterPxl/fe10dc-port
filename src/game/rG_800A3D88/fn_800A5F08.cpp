#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Battle camera: start a camera effect if it differs from the running one.
extern "C" {
#if TARGET_PC
struct Cam { u8 p[8]; FE10_BE16 m8; u8 pA; u8 mB; };
#else
struct Cam { u8 p[8]; u16 m8; u8 pA; u8 mB; };
#endif
struct CamR { u8 p[0x18]; int m18; };
#if TARGET_PC
struct Mod { u8 p[0x44]; FE10_P32(CamR) m44; u8 p48[0x58 - 0x48]; f32 m58; };
#else
struct Mod { u8 p[0x44]; CamR* m44; u8 p48[0x58 - 0x48]; f32 m58; };
#endif
#if TARGET_PC
struct Tgt { u8 p[0x80]; FE10_P32(void) m80; };
#else
struct Tgt { u8 p[0x80]; void* m80; };
#endif
#if TARGET_PC
struct Body {
    u8 p[0x72];
    u16 m72;
    u8 p74;
    u8 m75;
    s8 m76;
    u8 p77;
    FE10_P32(Mod) m78;
    FE10_P32(Cam) m7c;
    u8 p80[0x94 - 0x80];
    FE10_P32(void) m94;
    FE10_P32(Tgt) m98;
    FE10_P32(void) m9c;
};
#else
struct Body {
    u8 p[0x72];
    u16 m72;
    u8 p74;
    u8 m75;
    s8 m76;
    u8 p77;
    Mod* m78;
    Cam* m7c;
    u8 p80[0x94 - 0x80];
    void* m94;
    Tgt* m98;
    void* m9c;
};
#endif
Cam* fxEntryWeightedPick(void*);
Cam* bcamFocusMoveEntry(Body*);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntityVariantFind(void*, int);
#else
void* fxEntityVariantFind(void*, int);
#endif
int bcamSetMove(Body*, Cam*, int);
#if TARGET_PC
FE10_PROTO void* battleCamEffectByName(p32arg);
#else
void* battleCamEffectByName(int);
#endif
void* battleCamGroupForEffect(void*, int);
static inline void* Target(Body* b) {
    Tgt* t = b->m98;
    if (t == NULL) return NULL;
    switch (b->m72 & 0xE000) {
    case 0:
    case 0x4000:
    case 0x8000:
    case 0xA000:
        return t;
    case 0x2000:
        return t->m80;
    case 0x6000:
        return b->m94;
    }
    return NULL;
}
static inline BOOL Differs(Body* b, Cam* c) {
    if (b->m7c != NULL && b->m9c == Target(b)) {
        Cam* r = b->m7c;
        if (c->m8 & 0x80) return 1;
        if (c == r) return 0;
        if (c->mB != 0 && c->mB == r->mB) return 0;
    }
    return 1;
}
static inline int Start(Body* b, Cam* c, BOOL adj) {
    if (!Differs(b, c)) return 0;
    int r = bcamSetMove(b, c, -1);
    if (adj && b->m78 != NULL && b->m78->m44 != NULL) {
        b->m78->m58 = b->m78->m44->m18;
    }
    return r;
}
int fxSeqReplaceEntry(Body* b, void* e, int k) {
    BOOL adj = 0;
    if (e == NULL) return 0;
    if (k < 0) return 0;
    void* q = fxEntityVariantFind(e, k);
    if (q == NULL) return 0;
    Cam* c = fxEntryWeightedPick(q);
    if (c == NULL) return 0;
    if (b->m75 == 1 && !(c->m8 & 0x40)) {
        c = bcamFocusMoveEntry(b);
        adj = 1;
    }
    return Start(b, c, adj);
}
int fxSeqReplaceEntryByKey(Body* b, int k) {
    BOOL adj = 0;
    void* q = battleCamEffectByName(k);
    if (q == NULL) return 0;
    q = battleCamGroupForEffect(q, b->m76);
    if (q == NULL) return 0;
    Cam* c = fxEntryWeightedPick(q);
    if (c == NULL) return 0;
    if (b->m75 == 1 && !(c->m8 & 0x40)) {
        c = bcamFocusMoveEntry(b);
        adj = 1;
    }
    return Start(b, c, adj);
}
}
