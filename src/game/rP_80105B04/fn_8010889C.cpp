#include "game/names.h"
#include "game/rP_80105B04/rp.h"

/* Packed record, likely a set of per-stat shift registers, cleared by chained
   bitfield assignment (each field reads back the previous one). */
#if TARGET_PC
struct Hist {
    u16 lock : 1;
    u16 f0 : 3;
    u16 f1 : 3;
    u16 f2 : 3;
    u16 f3 : 3;
    u16 f4 : 3;
    u16 lo : 2;
    u16 h0 : 3;
    u16 h1 : 3;
    u16 g0 : 2;
    u16 g1 : 2;
    u16 g2 : 2;
    u16 g3 : 2;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Hist {
    u16 f4 : 3;
    u16 f3 : 3;
    u16 f2 : 3;
    u16 f1 : 3;
    u16 f0 : 3;
    u16 lock : 1;
    u16 g3 : 2;
    u16 g2 : 2;
    u16 g1 : 2;
    u16 g0 : 2;
    u16 h1 : 3;
    u16 h0 : 3;
    u16 lo : 2;
};
#endif
struct Side { u8 pad[8]; u8 idx; };
#if TARGET_PC
struct UnitA { u8 pad[0xF4]; FE10_P32(Side) side; };
#else
struct UnitA { u8 pad[0xF4]; Side* side; };
#endif
struct Game { u8 pad[0x11]; u8 side; };
static inline int Count(Hist* h) {
    int n = 0;
    if (h->f4) n++;
    if (h->f2) n++;
    if (h->f1) n++;
    if (h->f3) n++;
    if (h->f0) n++;
    if (h->lock) n++;
    return n;
}
extern "C" {
void unitTimersTick(Hist* h, int mode);
extern Game lbl_803CAB38;

static inline void Reset(Hist* h) {
#if TARGET_PC
    h->lo = 0;
#endif
    h->f0 = 0;
    h->f1 = h->f0;
    h->f2 = h->f1;
    h->f3 = h->f2;
    h->f4 = h->f3;
    h->g0 = 0;
    h->g1 = h->g0;
    h->g2 = h->g1;
    h->g3 = h->g2;
}
static inline u8 Adj(UnitA* u, u8 v) {
    Game* g = &lbl_803CAB38;
    if (g->side != u->side->idx) v++;
    return v;
}
void unitStatusSetSlotE(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->f4 = v;
}
void unitStatusSetSlotC(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->f2 = v;
}
void unitStatusSetSlotB(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->f1 = v;
}
void unitStatusSetSlotD(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->f3 = v;
}
#if TARGET_PC
/* A campaign's staff that enrages (port/editor/campaign_host.cpp): the turns of the Shock status, with a mark in two bits that the
   game never uses, but saves. No disc item has the effect IID_BERSERK_UFX; its code here only ended the other statuses. */
void fe10_enrage(Hist* h, UnitA* u, u8 v) {
    unitStatusSetSlotD(h, u, v);
    if (!h->lock) h->lo = 1;
}
int fe10_enraged(void* p) {
    Hist* h = (Hist*)p;
    return h->f3 != 0 && h->lo == 1;
}
/* A campaign's item that raises a number of its target for one turn, 1 to 4: in the same two bits. G0 says so with 3 turns, which
   the game never gives it. The next phase of the side of the unit ends it, whatever is set after it too. */
void fe10_raise(void* p, int kind) {
    Hist* h = (Hist*)p;
    if (h->lock) return;
    Reset(h);
    h->g0 = 3;
    h->lo = kind - 1;
}
int fe10_raised(void* p) {
    Hist* h = (Hist*)p;
    return h->g0 == 3 ? h->lo + 1 : 0;
}
#endif
void unitStatusSetSlotA(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->f0 = v;
}
void unitStatusSetSlotG3(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->g3 = v;
}
void unitStatusSetSlotG2(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->g2 = v;
}
void unitStatusSetSlotG1(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->g1 = v;
}
void unitStatusSetSlotG0(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    v = Adj(u, v);
    Reset(h);
    h->g0 = v;
}
void unitStatusClearAll(Hist* h) {
    if (h->lock) return;
    Reset(h);
}
void unitStatusHeaderReset(Hist* h, UnitA* u, int v) {
    if (h->lock) return;
    Reset(h);
    h->lock = v;
}
void unitHolyWaterStatusSet(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    h->h1 = Adj(u, v);
}
void unitLightStatusSet(Hist* h, UnitA* u, u8 v) {
    if (h->lock) return;
    h->h0 = Adj(u, v);
}

int unitStatusWearsOffAfterTick(Hist* h, int mode) {
    Hist t;
    if (Count(h) == 0) return 0;
    t = *h;
    unitTimersTick(&t, mode);
    if (Count(&t) == 0) return 1;
    return 0;
}
void unitTimersTick(Hist* h, int mode) {
    switch (mode) {
    case 0:
        break;
    case 1:
        if (h->f4) h->f4--;
        if (h->f2) h->f2--;
        if (h->f1) h->f1--;
        if (h->f3) h->f3--;
        if (h->f0) h->f0--;
        if (h->g3) h->g3--;
        if (h->g2) h->g2--;
        if (h->g1) h->g1--;
#if TARGET_PC
        if (h->g0 == 3) h->g0 = h->lo = 0; /* fe10_raise */
        else
#endif
        if (h->g0) h->g0--;
        if (h->h1) h->h1--;
        if (h->h0) h->h0--;
        break;
    }
}
int unitStatusAnyActive(Hist* h);
void unitStatusTimersClearAll(Hist* h) {
    h->f4 = 0;
    h->f2 = 0;
    h->f1 = 0;
    h->f3 = 0;
    h->f0 = 0;
    h->lock = 0;
    h->g3 = 0;
    h->g2 = 0;
    h->g1 = 0;
    h->g0 = 0;
    h->h1 = 0;
    h->h0 = 0;
}
void unitStatusSetSlotByIndex(Hist* h, u32 i, int v) {
    switch (i) {
    case 0: h->f4 = v; break;
    case 2: h->f2 = v; break;
    case 3: h->f1 = v; break;
    case 4: h->f3 = v; break;
    case 5: h->f0 = v; break;
    case 6: h->lock = v; break;
    case 15: h->g3 = v; break;
    case 16: h->g2 = v; break;
    case 17: h->g1 = v; break;
    case 18: h->g0 = v; break;
    case 19: h->h1 = v; break;
    case 20: h->h0 = v; break;
    }
}
int unitStatusCountActiveSlots(Hist* h) {
    return Count(h);
}
int unitStatusSlotKindAt(Hist* h, int i) {
    int n = 0;
    if (h->f4) n++;
    if (i + 1 == n) return 0x1A;
    if (h->f2) n++;
    if (i + 1 == n) return 0x1B;
    if (h->f1) n++;
    if (i + 1 == n) return 0x1C;
    if (h->f3) n++;
    if (i + 1 == n) return 0x1D;
    if (h->f0) n++;
    if (i + 1 == n) return 0x1E;
    if (h->lock) n++;
    if (i + 1 == n) return 0x1F;
    return 0;
}
int unitStatusAnyActiveAlt(Hist* h);
int unitStatusBlocksAttack(Hist* h) {
    if (h->f2) return 1;
    if (h->f0) return 1;
    return h->lock;
}
int unitMoveStopStatusAny(Hist* h) {
    if (h->f2) return 1;
#if TARGET_PC
    if (h->f3 && !fe10_enraged(h)) return 1;
#else
    if (h->f3) return 1;
#endif
    if (h->f0) return 1;
    return h->lock;
}
int unitStatusBlocksAttackAlt(Hist* h) {
    if (h->f2) return 1;
    if (h->f0) return 1;
    return h->lock;
}
int unitStatusAnyActiveNoFirst(Hist* h) {
    if (h->f2) return 1;
    if (h->f1) return 1;
    if (h->f0) return 1;
    return h->lock;
}
int unitLightStatusBelowMax(Hist* h);
}
