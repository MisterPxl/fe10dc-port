#include "game/names.h"
/* sellShopSellChosen, zero-idiom family, round 20 copy: complete self-contained draft, class `other`.
 * Source: wip/fn_802038BC.cpp (unchanged). 326 of 326 instructions.
 * Is the mr/li instruction the only difference? NO: besides `mr r30,r26` (original) vs `li r29,0`, one
 * `addi r4,r31,0x88` (address of a list header) is scheduled a slot apart. Functionally equal.
 */
// Round 8 near miss: 16 of 326 words. See NOTES_round8_a.md.
#pragma auto_inline off
extern "C" {
#include "game/rI_801DD7D4/fn_shop.h"
void* memcpy(void*, const void*, u32);
void* spriteCreateActive(void*, void*);
void sellShopListRemoveUnitEntries(void*, void*);
void sellShopRowListMergeSort(void*, void*);
void sellShopListCursorSet(void*, int);
int itemSlotSellPrice(void*);
void* itemSlotAttrsPtr(void*);
void itemSlotClear(void*);
void unitCompactItems(void*);
void unitAnimRecordStartByName(void*, void*, int, int, int);
extern u8 lbl_8038E4C0[];
extern u8 lbl_804CA9B8[8];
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
struct PF { u8 p[0x68]; s16 cur[8]; u8 p78[0x10]; Sl l[8]; };
struct EC { u8 c; EC() { c = 0; } };
#if TARGET_PC
struct Msgs2 { int x0; int x4; int x8; int xc; u8 p[0x18]; FE10_P32(const char) x28; };
#else
struct Msgs2 { int x0; int x4; int x8; int xc; u8 p[0x18]; const char* x28; };
#endif
#define HELPS(o, fld) {     const char* s = o->x48->fld;     W* p = uiTaskWindowFindById(o, -0x1000, 0);     if (p != NULL) {         p->x64 = s;     } }
#if TARGET_PC
struct Sf { u8 p[0x40]; FE10_P32(PF) x40; u8 p44[4]; FE10_P32(Msgs2) x48; };
#else
struct Sf { u8 p[0x40]; PF* x40; u8 p44[4]; Msgs2* x48; };
#endif
#if TARGET_PC
struct It2 { u8 p[5]; u8 rest : 7; u8 f7 : 1; };   /* host: Wii bit-field order (f7 = 0x80, tools/port/bitfix.py) */
#else
struct It2 { u8 p[5]; u8 f7 : 1; u8 rest : 7; };
#endif
ATS(atC, 0x88, 0x68)
#pragma use_lmw_stmw on
static inline void clamp(int j, Sl* l, s16* c) {
    for (j = 0; j < 8; l++, c++, j++) {
        if (*c >= (u32)l->size) *c = l->size - 1;
    }
}
void sellShopSellChosen(Sf* o) {
    /*P*/
    PF* w;
    int j;
    u8* u;
    int a;
    int i;
    int* p;
    Sl* l;
    It2* it;
    int i2;
    const char* h;
/*E*/
    u8 buf[0x10];
    switch (lbl_803CA870[0xc]) {
    case 0x81: {
#if TARGET_PC
        ptr32<void>* s;   /* atC: 32-bit list value slots (item, unit) */
#else
        void** s;
#endif
        w = o->x40;
        s = atC((VL*)w, ((VL*)w)->v34());
        it = (It2*)s[0];
        u = (u8*)s[1];
        a = itemSlotSellPrice(it);
        { int m = gameDataMoneyGet(lbl_803CAB38); gameDataMoneySet(lbl_803CAB38, m + a); }
        if (it->f7 && (*(int*)itemSlotAttrsPtr(it) & 0x100) && (*(u32*)(u + 0x10c) & 0x800000)) {
            it->f7 = 0;
#if TARGET_PC
            ((u32*)lbl_803CA870)[1] = fe10_c32(u);   /* 32-bit slot at +4 */
#else
            ((u8**)lbl_803CA870)[1] = u;
#endif
            spriteCreateActive(lbl_8038E4C0, o);
        }
        itemSlotClear(it);
        if (u != NULL) {
            unitCompactItems(u);
            memcpy(buf, w->cur, 0x10);
            sellShopListRemoveUnitEntries(w, u);
            p = (int*)(u + 0x1bc);
            for (i = 0; i < 7; i++, p += 10) {
                if (p == NULL || *p == 0) break;
                ((VQ*)w)->v4C(p, u);
            }
            memcpy(w->cur, buf, 0x10);
            clamp(0, w->l, w->cur);
            unitAnimRecordStartByName(u, lbl_804CA9B8, 2, 0, 0);
        } else {
            l = w->l;
            for (j = 0; j < 8; l++, j++) {
                LS* f = findIf(l->next, (LS*)&l->prev, B2((Item*)it));
                if (f != (LS*)&l->prev) {
                    f->prev->next = f->next;
                    f->next->prev = f->prev;
                    fn_80079210(f);
                    {
                        u32 sz = --l->size;
                        s16& c = w->cur[j];
                        if (c >= sz) c = sz - 1;
                    }
                    break;
                }
            }
        }
        i2 = 0;
        while (1) { EC e; sellShopRowListMergeSort((u8*)w + i2 * 0xc + 0x88, &e); if (++i2 == 8) break; }
        {
            int q = ((VL*)w)->v34();
            sellShopListCursorSet(w, w->cur[q]);
        }
        talkWindowResetForMessage(o->x48->x8);
        HELPS(o, x28);
        procScriptGotoState(o, 5);
        break;
    }
    case 0x80:
        talkWindowResetForMessage(o->x48->xc);
        HELPS(o, x28);
        procScriptGotoState(o, 5);
        break;
    }
}
#pragma use_lmw_stmw off
}
