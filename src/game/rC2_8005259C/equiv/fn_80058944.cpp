#include "game/names.h"
/* EQUIVALENT (sched, round 19b): prepScreenSetup: start of the sortie ("Sally") menu: clears unit flags, rebuilds the deploy tile list and its neighbour links, creates the menu procs and the token sprite, then picks the proc script by mode.
 * Moved instructions (checked with dd.py): the same three constant loads in the inlined sprite constructor as the prepOutfitBackdropWindowBuild family.
 * Caveats: the options block is written through a local view `SOpt` (decls.h has it as bitfield struct Opt44) and a named zero `z`; the sprite constructor is a copy of the one in equiv/fn_8005B508.cpp. */
#include "game/rC2_8005259C/more.h"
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
static inline void sprBaseInit(Spr* p) {
        p->f4 = 0;
        p->vt = lbl_8038CB1C;
        p->f8 = -1;
        p->fa = 0;
        p->fc = 0x190;
        p->fe = 0x260;
        p->f10 = 0x1c0;
        p->f12 = 0;
        p->f14 = 0;
        p->f16 = 0x260;
        p->f18 = 0x30;
        p->f1a = 0;
        p->f1c = 0;
        p->f1e = 0;
        p->f20 = 0;
        p->f22 = 0xff;
        p->f23 = 0xff;
        p->f24 = 0xff;
        p->f25 = 0xff;
        p->f26 = 0x316;
        p->f28 = 0;
        p->f2c = 1.0f;
        p->f30 = 1.0f;
        p->f34 = 1.0f;
        p->f38 = 0x10;
        p->f3c = 0;
        p->f40 = 0;
        p->f44 = 0;
        p->f48 = 0;
        p->f4c = 0;
        p->f50 = 1;
        p->f5a = 0;
        p->f5e = 0;
}
static inline void sprInit(Spr* p) {
        sprBaseInit(p);
        p->vt = lbl_8038C1C0;
        p->f60 = 0;
        p->f64 = 0;
        p->f58 = 0x30;
        p->f5c = 0x30;
        p->f54 = 0.75f;
}
static inline Spr* newSpr(void) {
    Spr* p = (Spr*)fn_80079150(0x68);
    if (p) {
        sprInit(p);
    }
    return p;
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
    Spr* s;
    Spr* s2;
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
    s = newSpr();
    s->f8 = -0x1000;
    s->f4c = 1;
    s->f64 = lbl_80361F9C + 0x6f;
    s->f38 |= 0x10;
    s->f60 = 0;
    s->f28 = 8;
    uiSlideTaskInsertEntry(p, s);
    s2 = uiTaskWindowFindById(p, -0x1000, 0);
    if (s2) {
        s2->f60 = 1;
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
