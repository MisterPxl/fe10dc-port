#include "game/names.h"
/* prepScreenSetup: start of the sortie ("Sally") menu: clears unit flags, rebuilds the deploy tile list and its
   neighbour links, creates the menu procs and the help bar (id -0x1000), resets the options and picks the proc
   script by mode.
   Exact (check_func.py --symbol-map prepScreenSetup.symbols.json --strict-references); help bar class in hb316.h. */
#include "game/rC2_8005259C/more.h"
#include "game/helpbar.h"
#pragma use_lmw_stmw off
struct Sally { u8 pad[0x954]; s8 n; s8 pairs[1]; };
#if TARGET_PC
struct SUnit { u8 pad[0xe4]; FE10_P32(SUnit) next; u8 pad2[0x24]; u32 flags10C; };
#else
struct SUnit { u8 pad[0xe4]; SUnit* next; u8 pad2[0x24]; u32 flags10C; };
#endif
#if TARGET_PC
struct SProc { u8 pad[0x40]; int mode; u8 pad2[8]; FE10_P32(void) child; };
#else
struct SProc { u8 pad[0x40]; int mode; u8 pad2[8]; void* child; };
#endif
#if TARGET_PC
struct SChild { u8 pad[0x2c]; u8 f2c; u8 pad2[3]; FE10_P32(void) f30; };
#else
struct SChild { u8 pad[0x2c]; u8 f2c; u8 pad2[3]; void* f30; };
#endif
struct SOpt { u8 pad[0x21]; u8 b21; u8 b22; u8 pad2[5]; int w28; };
extern "C" {
void* recordListAt(Word*, int);
int recordListNearestEntryLeft(void*, int*);
int recordListNearestEntryUp(void*, int*);
int recordListNearestEntryRight(void*, int*);
int recordListNearestEntryDown(void*, int*);
void unitChangeArmy(SUnit*, int);
SChild* procCreate(void*, void*);
void nodeTableDestroyByName(const char*);
void cameraLockCountSave(void);
extern u8 lbl_804CB838;
extern u8 lbl_8037E11C[];
extern u8 lbl_8037E108[];
extern u8 lbl_8037E1E8[];
extern u8 lbl_8037E218[];
}
extern "C" void prepScreenSetup(SProc* p) {
    int a, b, c, d;
    Sally* g;
    s8* q;
    int i2;
    int i;
    void* tt;
    int n;
    SUnit* u;
    SUnit* next;
    SChild* ch;
    int t;
    switch (p->mode) {
    case 5:
        lbl_804CB838 |= 0x10;
        break;
    }
    lbl_804CB550 = 0;
    lbl_804CB700 &= ~1;
#if TARGET_PC
    for (u = ((SUnit*)fe10_p32(*(u32*)(lbl_804CB814 + 4))); u != 0; u = next)
#else
    for (u = *(SUnit**)(lbl_804CB814 + 4); u != 0; u = next)
#endif
    {
        next = u->next;
        if (u->flags10C & 0x10000dc) {
            unitChangeArmy(u, 5);
        }
    }
    {
        g = (Sally*)&lbl_803CAB38;
        n = g->n;
        pairListInit(&lbl_803E7320);
        q = g->pairs;
        for (i = 0; i < n; i++) {
            recordListAppendInit(&lbl_803E7320, q[0], q[1], 0, 0);
            q += 2;
        }
    }
    if (lbl_803E7320.i0 >= 2) {
        for (i2 = 0; i2 < lbl_803E7320.i0; i2++) {
            tt = recordListAt(&lbl_803E7320, i2);
            recordListNearestEntryLeft(tt, &a);
            recordListNearestEntryUp(tt, &b);
            recordListNearestEntryRight(tt, &c);
            recordListNearestEntryDown(tt, &d);
        }
    }
    ch = procCreate(lbl_8037E11C, p);
    if (ch) {
        ch->f30 = recordListCurrent(&lbl_803E7320);
    }
    procCreate(lbl_8037E108, ch);
    p->child = ch;
    ch->f2c |= 8;
    nodeTableDestroyByName(lbl_80361F9C + 0x62);
    {
        HbHelpBar* hb = new HbHelpBar(0x316);
        int one = 1;
        hb->id = -0x1000;
        hb->s.w[3] = one;
        hb->a64 = lbl_80361F9C + 0x6f;
        hb->flags |= 0x10;
        hb->a60 = 0;
        hb->a28 = 8;
        uiSlideTaskInsertEntry(p, (Spr*)hb);
        HbHelpBar* h = (HbHelpBar*)uiTaskWindowFindById(p, -0x1000, 0);
        if (h != 0) h->a60 = one;
    }
    {
        SOpt* op = (SOpt*)gameDataSettingsPtr(&lbl_803CAB38);
        int z = 0;
        op->b21 = z;
        ((SOpt*)gameDataSettingsPtr(&lbl_803CAB38))->b22 = z;
        ((SOpt*)gameDataSettingsPtr(&lbl_803CAB38))->w28 = z;
    }
    if (!(lbl_804CB700 & 0x10)) {
        t = soundMapBgmPrepFind(gameDataCurrentChapterRecord(&lbl_803CAB38));
        if (soundBgmFindByName(t)) {
            soundBgmStartInSlot(0, t, 0.0f);
        }
    }
    lbl_804CB700 |= 0x10000;
    switch (p->mode) {
    case 1:
    case 2:
    case 3:
    case 6:
        lbl_804CB554 = lbl_8037E1E8;
        break;
    case 4:
    case 5:
        lbl_804CB554 = lbl_8037E218;
        break;
    }
    cameraLockCountSave();
}
