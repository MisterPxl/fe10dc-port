#include "game/names.h"
/* itemTradeRefresh, zero-idiom family, round 20 copy: complete self-contained draft, class `other`.
 * Source: wip/r19zero/fn_801F6C54.cpp (unchanged; same instructions as tradePartnerRefreshAfterTrade). 264 of 264.
 * Is the mr/li instruction the only difference? YES (apart from register numbers): `mr r26,r29` in the
 * original, `li r23,0` here. Functionally equal.
 */
/* WIP (round 19, zero-idiom family): complete draft for the port, class `other` like its sibling.
   itemTradeRefresh is instruction-for-instruction identical to tradePartnerRefreshAfterTrade (same references); this is
   wip/fn_801F3D28.cpp renamed. The `mr rZ,rI` zero idiom is not reproduced. */
#pragma auto_inline off
extern "C" {
void* spriteCreateActive(void*, void*);
#include "game/rI_801DD7D4/fn_shop.h"
void* memcpy(void*, const void*, u32);
void outfitScrollListRemoveUnitEntries(void*, void*);
void rowListMergeSort(void*, void*);
void uiPagedListScrollClamp(void*, int);
void procLockDec(void*);
extern u8 lbl_8038D690[];
#if TARGET_PC
class VT { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } };
#else
class VT { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); };
#endif
#if TARGET_PC
class VQ { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C(void* a0, void* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C, a0, a1); } };
#else
class VQ { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(void*, void*); };
#endif
#if TARGET_PC
struct Sl { int size; FE10_P32(LS) prev; FE10_P32(LS) next; };
#else
struct Sl { int size; LS* prev; LS* next; };
#endif
struct PS { u8 p[0x70]; s16 cur[12]; u8 p88[0x10]; Sl l[12]; };
struct Ent { u8 p[0x1bc]; int e[7][10]; };
struct EC { u8 c; EC() { c = 0; } };
#define G0 (((void**)lbl_803CA870)[0])
#define G1 (((void**)lbl_803CA870)[1])
#pragma use_lmw_stmw on
static inline void clamp(int j, Sl* l, s16* c) {
    for (j = 0; j < 12; l++, c++, j++) {
        if (*c >= (u32)l->size) *c = l->size - 1;
    }
}
static inline void fill(PS* s, u8*& a, int*& p, int& i, u8* b) {
    memcpy(b, s->cur, 0x18);
    outfitScrollListRemoveUnitEntries(s, a);
    p = (int*)(a + 0x1bc);
    for (i = 0; i < 7; i++, p += 10) {
        if (p == NULL || *p == 0) break;
        ((VQ*)s)->v4C(p, a);
    }
    memcpy(s->cur, b, 0x18);
}
static inline void erase(PS* s, Sl* ll, Sl*& l2, int& j, Item* it) {
                l2 = ll;
                for (j = 0; j < 12; l2++, j++) {
                    LS* f = findIf(l2->next, (LS*)&l2->prev, B2(it));
                    if (f != (LS*)&l2->prev) {
                        f->prev->next = f->next;
                        f->next->prev = f->prev;
                        fn_80079210(f);
                        {
                            u32 sz = --l2->size;
                            s16& c = s->cur[j];
                            if (c >= sz) c = sz - 1;
                        }
                        break;
                    }
                }
}
#if TARGET_PC
struct Gs { FE10_P32(u8) a; FE10_P32(u8) b; };
#else
struct Gs { u8* a; u8* b; };
#endif
static inline Gs* gp() { return (Gs*)lbl_803CA870; }
static inline Gs& gr() { return *(Gs*)lbl_803CA870; }
void itemTradeRefresh(Sc* o) {
    /*P*/
    int* p1;
    u8* a1;
    int* p0;
    int i0;
    u8* a0;
    Sl* l2;
    s16* cc;
    int j;
    PS* s;
    int k;
    Sl* ll;
    int i;
    void* w;
/*E*/
    u8 b0[0x18];
    u8 b1[0x18];
    {
        w = o->x50;
        ((VT*)o->x4c)->v34(((Gs*)lbl_803CA870)->a);
        ((VT*)w)->v34(((Gs*)lbl_803CA870)->b);
    }
    s = (PS*)o->x54;
    a0 = ((Gs*)lbl_803CA870)->a;
    fill(s, a0, p0, i0, b0);
    ll = s->l;
    cc = s->cur;
    clamp(0, ll, cc);
    a1 = ((u8**)lbl_803CA870)[1];
    fill(s, a1, p1, i0, b1);
    clamp(0, ll, cc);
    i = 0;
    while (1) { EC e; rowListMergeSort((u8*)s + i * 0xc + 0x98, &e); if (++i == 12) break; }
    {
        for (k = 0; k < 7; k++) {
            u8* q = (u8*)G0 + k * 0x28;
            Item* it = (Item*)(q + 0x1bc);
            if (*(int*)(q + 0x1bc) != 0) {
                erase(s, ll, l2, j, it);
            }
        }
    }
    {
        int q = ((VL*)s)->v34();
        uiPagedListScrollClamp(s, s->cur[q]);
    }
    procLockDec(o);
    spriteCreateActive(lbl_8038D690, o);
    nodeUnblock(o);
}
#pragma use_lmw_stmw off
}
