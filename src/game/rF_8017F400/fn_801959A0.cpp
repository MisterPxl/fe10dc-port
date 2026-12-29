#include "game/names.h"
/* fileMenuInheritUpdate (0x1428): exact (round m7) with fileMenuInheritUpdate.symbols.json
   (check_func.py --symbol-map fileMenuInheritUpdate.symbols.json --strict-references).
   Lever: the memory stream on the stack is a real class hierarchy instead of a struct with hand-written vtable
   stores: MB (buffer, vtable lbl_80380940, constructor `own = 0`, destructor frees an owned buffer), MB2 : MB
   (vtable lbl_80380928, constructor sets own/p/q/n/z) and SS holding an MB2 with its own vptr after it (vtable
   lbl_80388858). The base constructor's dead `own = 0` creates the zero before the derived vtable address, which
   gives the original registers (vtable r4, zero r5); the destructors are inlined at the end of the block. */
/* Round 17: 2 words. Loop y as 0x3e + ib*0x38 fixed the slot loop; an SInit(&st, buf, 0x1000) inline fixed the Stream registers. Left: store order vt before p. */
/* File menu: save-data inherit state machine. The statics s_c1..s_b2 stand in for lbl_8041C9F8 and neighbours, as in fn_80196E14.cpp. */
#include "game/rF_8017F400/types.h"
#pragma inline_max_size(4000)
extern "C" {
typedef struct SInfo { u8 pad[0x28]; s64 time; u8 x30[4]; u8 x34, x35, x36, x37; u8 pad38[8]; u32 x40; } SInfo;
typedef struct SEnt { s16 flags; s16 x2; s16 x4; u8 pad6[0x14-6]; s16 x14; u8 pad16[0x1a-0x16]; s16 x1a; u8 pad1c[0x26-0x1c]; s16 x26; int x28, x2c, x30; s16 x34; s16 x36; char x38[0x40]; f32 x78; } SEnt;
#if TARGET_PC
/* host: the shared function statics themselves (rF fn_801945C0.cpp uses them by label) */
extern "C" u8 lbl_8041C9F8[], lbl_8041CA08[], lbl_8041DA78[], lbl_8041DA88[];
#define s_c1 lbl_8041C9F8
#define s_b1 lbl_8041CA08
#define s_c2 lbl_8041DA78
#define s_b2 lbl_8041DA88
#else
static u8 s_c1[0x10]; static u8 s_b1[0x1070]; static u8 s_c2[0x10]; static u8 s_b2[0x1070];
#endif
extern s8 lbl_804CB938;
extern s8 lbl_804CB939;
extern int lbl_804CBFCC;
#if TARGET_PC
FE10_PROTO extern u8 lbl_804CB778[];   /* the bank object; rP reads its first word as a host pointer */
#else
extern char lbl_804CB778[8];
#endif
extern void* memset(void*, int, u32);
extern char* strcpy(char*, const char*);
extern void saveSlotHeaderInit(void*);
extern void saveBufferFreeIfPositive(void*, int);
extern void __register_global_object(void*, void*, void*);
#if TARGET_PC
extern FE10_PROTO void saveStartReadSlotHeaderA(int, ptr32<const void>, p32arg);
extern FE10_PROTO void saveStartReadSuspendHeader(int, ptr32<const void>, p32arg);
#else
extern void saveStartReadSlotHeaderA(int, void*, int);
extern void saveStartReadSuspendHeader(int, void*, int);
#endif
extern void saveWaitUntilReady(void);
extern int chapterPreviousPlayableFind(int);
extern void* saveBlockFindById(void*, int);
extern int saveFileHeaderCheck(void*);
extern int saveHeaderIsLoadable(void*);
extern void playTimeSplit(void*, int*, int*, int*);
extern void* saveHeaderDataPtr(void*);
extern int saveBlocksCountUsed(void*);
extern char lbl_803889DC[], lbl_803889CC[], lbl_803889BC[], lbl_803889AC[], lbl_803889A0[], lbl_80388994[], lbl_80388988[], lbl_8038897C[], lbl_80388970[], lbl_80388964[], lbl_80388958[], lbl_8038894C[], lbl_80388940[], lbl_80388934[], lbl_80388928[];
#if TARGET_PC
#define OS_BUS_CLOCK (*(u32*)FE10_ABS(0x800000F8))
#else
#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#endif
static inline SInfo* Sv1(int slot) {
    if (!lbl_804CB938) {
        saveSlotHeaderInit(s_b1);
        __register_global_object(s_b1, saveBufferFreeIfPositive, s_c1);
        lbl_804CB938 = 1;
    }
    saveStartReadSlotHeaderA(slot, s_b1, 0);
    saveWaitUntilReady();
    if (lbl_804CBFCC == 0) return (SInfo*)(s_b1);
    return 0;
}
static inline SInfo* Sv2(int slot) {
    if (!lbl_804CB939) {
        saveSlotHeaderInit(s_b2);
        __register_global_object(s_b2, saveBufferFreeIfPositive, s_c2);
        lbl_804CB939 = 1;
    }
    saveStartReadSuspendHeader(slot, s_b2, 0);
    saveWaitUntilReady();
    if (lbl_804CBFCC == 0) return (SInfo*)(s_b2);
    return 0;
}
static inline void P2(SEnt* e) { void* p = saveBlockFindById(lbl_804CB778, e->x4);
        if (p == 0) return;
        if (saveFileHeaderCheck(p) == 0) return;
        e->flags |= 4;
        if (saveHeaderIsLoadable(p)) e->flags |= 8;
        e->x26 = *((u8*)p + 0x64);
        playTimeSplit(p, &e->x28, &e->x2c, &e->x30);
        if (e->x28 >= 0x63) { e->x28 = 0x63; e->x2c = 0x3b; e->x30 = 0x3b; }
        e->x34 = *((u8*)p + 0x66);
        e->x36 = (u8)saveBlocksCountUsed(saveHeaderDataPtr(p)) - 1;
        if (e->x36 < 0) e->x36 = 0;
        if (e->x26 == 0x20) e->flags |= 0x10; }
static inline void Fill(SEnt* e) {
    if (e->x2 == 0) {
        SInfo* s = Sv1(e->x4);
        SInfo* s2 = Sv2(e->x4);
        if (s == 0) return;
        e->flags |= 4;
        if (s2) { e->flags |= 8; s = s2; }
        e->x26 = s->x36;
        switch (s->x37) {
        case 3: e->flags |= 0x40; break;
        case 1: strcpy(e->x38, lbl_803889DC); break;
        case 2:
            if (s->x40 & 8) strcpy(e->x38, lbl_803889CC);
            else if (s->x40 & 0x10) strcpy(e->x38, lbl_803889BC);
            else if (s->x40 & 0x20) strcpy(e->x38, lbl_803889AC);
            else if (s->x40 & 0x40) {
                switch (e->x26) {
                case 0x32: strcpy(e->x38, lbl_803889A0); break;
                case 0x34: strcpy(e->x38, lbl_80388994); break;
                case 0x33:
                default: strcpy(e->x38, lbl_80388988); break;
                }
            } else strcpy(e->x38, lbl_8038897C);
            break;
        case 5: strcpy(e->x38, lbl_80388970); break;
        case 6: strcpy(e->x38, lbl_80388964); break;
        case 7: strcpy(e->x38, lbl_80388958); break;
        case 9:
            if (e->x26 != 0x37) { e->x26 = (u8)chapterPreviousPlayableFind(e->x26); strcpy(e->x38, lbl_8038894C); }
            else e->x38[0] = 0;
            break;
        case 8:
            if (s->x40 & 8) strcpy(e->x38, lbl_80388940);
            else if (s->x40 & 0x10) strcpy(e->x38, lbl_80388934);
            else if (s->x40 & 0x20) strcpy(e->x38, lbl_80388928);
            else e->x38[0] = 0;
            break;
        default: e->x38[0] = 0; break;
        }
        {
        u32 sec = s->time / (OS_BUS_CLOCK / 4);
        e->x30 = sec % 60;
        e->x2c = (sec / 60) % 60;
        e->x28 = sec / 3600;
        if (e->x28 > 0x63) { e->x28 = 0x63; e->x2c = 0x3b; e->x30 = 0x3b; }
        }
        e->x34 = s->x35;
        e->x36 = s->x34 - 1;
        if (s->x40 & 4) e->flags |= 0x10;
    } else {
        P2(e);
    }
}

typedef struct FMRect { s16 flags; s16 x2; s16 x4; s16 x6; s16 x8; s16 xa; s16 xc; s16 xe; s16 x10; s16 x12; s16 x14; s16 x16; s16 x18; } FMRect;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct FM { u32 flags; u8 pad4[0x17-4]; s8 sel; u8 pad18[0x1c-0x18]; int mode; u8 pad20[0x80-0x20]; FE10_P32(const char) text; u8 pad84[0x88-0x84]; FE10_P32(void) x88; u8 pad8c[0x1a0-0x8c]; SEnt ent[6]; u8 pad[0x4b0-0x1a0-0x7c*6]; FMRect cur; } FM;
#else
typedef struct FM { u32 flags; u8 pad4[0x17-4]; s8 sel; u8 pad18[0x1c-0x18]; int mode; u8 pad20[0x80-0x20]; const char* text; u8 pad84[0x88-0x84]; void* x88; u8 pad8c[0x1a0-0x8c]; SEnt ent[6]; u8 pad[0x4b0-0x1a0-0x7c*6]; FMRect cur; } FM;
#endif
#if TARGET_PC
struct Pad { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
#if TARGET_PC
struct Pad { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
struct Pad { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
#endif
extern Pad* lbl_804CB5B8;
extern FM* lbl_804CB934;
extern s16 lbl_804CB93C;
extern s16 lbl_804CB93E;
extern s16 lbl_804CC0CC;
extern u8 lbl_803886D8[0x14];
extern const char lbl_8036C5E8[0x3D0];
extern void saveBufferFree(void*);
#if TARGET_PC
extern FE10_PROTO void cardOpen(void*, void*, p32arg);
#else
extern void cardOpen(void*, void*, int);
#endif
extern int scriptMCResult(void);
extern void sysMessWinOpenWithSounds(const char*, const char*, int, const char*, const char*, const char*, int, void*, int);
#if TARGET_PC
extern FE10_PROTO void sysMessWinOpenConfirm(const char*, int, const char*, int, void*, int);
#else
extern void sysMessWinOpenConfirm(const char*, int, const char*, int, void*, int);
#endif
extern void sysMessWinRequestClose(void);
extern u8* spriteCreateActive(void*, void*);
extern void fadeOverlayStartMapped(int, int);
extern void nodeUnblock(void*);
extern void soundSfxStart(const char*, f32);
extern u32 fe8DataImportFile(void*, const char*, void*);
extern void gameHeapFree(void*);
extern u8 lbl_80388858[], lbl_80380928[], lbl_80380940[];
#define STR(n) (lbl_8036C5E8 + (n))
#if TARGET_PC
struct Stream { void* p; void* q; int n; int nHi; u8 own; void* vt; int z; void* vt2; };   /* host MemStream layout (rD fn_80089AA8.cpp) */
#else
struct Stream { void* p; void* q; int n; u8 own; void* vt; int z; void* vt2; };
#endif
class MB { public: void* p; void* q; int n; u8 own; virtual void v0(); MB() { own = 0; } ~MB() { if (own) { gameHeapFree(p); p = 0; own = 0; } } };
class MB2 : public MB { public: int z; virtual void v0(); MB2(void* b, int n_) { own = 0; p = b; q = b; n = n_; z = 0; } ~MB2() {} };
class SS { public: MB2 buf; virtual void v0(); SS(void* b, int n_) : buf(b, n_) {} ~SS() {} };

static inline void Wait(void* proc, f32 end) { u8* p = spriteCreateActive(lbl_803886D8, proc); *(f32*)(p + 0x30) = 0.0f; *(f32*)(p + 0x34) = end; }
static inline void Clr(void) {
    lbl_804CB934->ent[0].flags = 0; lbl_804CB934->ent[1].flags = 0; lbl_804CB934->ent[2].flags = 0; lbl_804CB934->ent[3].flags = 0; lbl_804CB934->ent[4].flags = 0; lbl_804CB934->ent[5].flags = 0;
}
static inline void CurMove(FMRect* c, int x, int y, int d) {
    c->xc = c->x8 ;
}
#define CURHIDE { FMRect* c = &lbl_804CB934->cur; c->xa = c->x6; c->xc = c->x8; c->xe = -1000; c->x10 = -1000; c->x14 = 0; c->x12 = 0; c->x6 = -1000; c->x8 = -1000; c->flags |= 1; }
void fileMenuInheritUpdate(void* proc) {
    /*P*/
    u32 rep;
    u32 trig;
    SEnt* e;
    int ofs;
    int i;
    u8* q;
    FMRect* m;
    int yy;
    int i2;
    int ofs3;
/*E*/
    trig = lbl_804CB5B8->v48();
    rep = lbl_804CB5B8->v3C();
    switch (lbl_804CB93C) {
    case 0:
        saveBufferFree(lbl_804CB778);
        cardOpen(lbl_804CB778, proc, 0);
        lbl_804CB93C = 10;
        break;
    case 10:
        switch (scriptMCResult()) {
        case 0: lbl_804CB93C = 0x14; break;
        case -1: lbl_804CB93C = 0; break;
        case -2: lbl_804CB93C = 400; break;
        case -0x42: case -0xd: case -6: lbl_804CB93C = 0x1a4; break;
        case -5: lbl_804CB93C = 0x1ae; break;
        case -0x41: lbl_804CB93C = 0x19a; break;
        case -4: case -3: lbl_804CB93C = 0x46; break;
        default: lbl_804CB93C = 0x46; break;
        }
        break;
    case 0x14: {
        int i;
        lbl_804CB93C = 0x46;
        for (i = 0; i < 5; i++) {
            u8* p = (u8*)saveBlockFindById(lbl_804CB778, i);
            if (p && saveFileHeaderCheck(p) && p[0x64] == 0x20) { lbl_804CB93C = 0x1e; break; }
        }
        saveBufferFree(lbl_804CB778);
        break;
    }
    case 0x1e:
        lbl_804CB934->mode = 2;
        sysMessWinOpenWithSounds(STR(0xad), STR(0xba), 1, STR(0x71), STR(0x71), STR(0x81), 0, proc, 2);
        lbl_804CB93C = 0x28;
        break;
    case 0x28:
        switch (lbl_804CC0CC) {
        case 1: lbl_804CB93C = 0x32; Wait(proc, 5.0f); break;
        case 2: lbl_804CB93C = 0x46; break;
        default: lbl_804CB93C = 0x50; break;
        }
        break;
    case 0x32:
        fadeOverlayStartMapped(7, 500);
        lbl_804CB93E = 0;
        lbl_804CB93C = 0x3c;
        break;
    case 0x3c:
        Clr();
        CURHIDE
        lbl_804CB93C = 100;
        lbl_804CB934->flags |= 2;
        Wait(proc, 30.0f);
        break;
    case 0x46:
        saveBufferFree(lbl_804CB778);
        lbl_804CB93E = 1;
        nodeUnblock(proc);
        break;
    case 0x50:
        saveBufferFree(lbl_804CB778);
        lbl_804CB93E = 2;
        nodeUnblock(proc);
        break;
    case 100:
        Clr();
        lbl_804CB934->flags |= 4;
        lbl_804CB93C = 0x6e;
        lbl_804CB934->text = 0;
        CURHIDE
        break;
    case 0x6e:
        Clr();
        lbl_804CB93C = 0x78;
        saveBufferFree(lbl_804CB778);
        cardOpen(lbl_804CB778, proc, 0);
        break;
    case 0x78:
        switch (scriptMCResult()) {
        case 0: lbl_804CB93C = 0x82; break;
        case -1: lbl_804CB93C = 0x6e; break;
        case -3: lbl_804CB93C = 600; break;
        case -2: lbl_804CB93C = 0x262; break;
        case -0x41: lbl_804CB93C = 0x26c; break;
        case -0x42: case -0xd: case -6: lbl_804CB93C = 0x276; break;
        case -5: lbl_804CB93C = 0x280; break;
        case -4: lbl_804CB93C = 0x28a; break;
        }
        break;
    case 0x82: {
        i = 0;
        ofs = 0;
        for (; i < 5; i++, ofs += 0x7c) {
            e = (SEnt*)((u8*)lbl_804CB934->ent + ofs);
            memset(e, 0, 0x7c);
            e->x4 = i;
            e->x2 = 1;
            e->x14 = 0;
            e->x78 = 0.0f;
            e->x1a = 0xff;
            e->flags = 1;
            Fill(e);
        }
        { int y; int ofs2; int ib;
        lbl_804CB934->sel = -1;
        {
            ib = 0;
            for (; ib < 5; ib++) { y = 0x3e + ib * 0x38;
                if (ib % 2 == 0) {
                    m = (FMRect*)&lbl_804CB934->ent[ib];
                    m->xc = m->x8; m->xe = m->xa; m->x10 = -0x3b0; m->x12 = y; m->x18 = 0; m->x16 = 0; m->x8 = -0x3b0; m->xa = y; m->flags |= 1;
                } else {
                    m = (FMRect*)&lbl_804CB934->ent[ib];
                    m->xc = m->x8; m->xe = m->xa; m->x10 = 0x420; m->x12 = y; m->x18 = 0; m->x16 = 0; m->x8 = 0x420; m->xa = y; m->flags |= 1;
                }
                m = (FMRect*)&lbl_804CB934->ent[ib];
                m->xc = m->x8; m->xe = m->xa; m->x10 = 0x38; m->x12 = y; m->x18 = 0x19; m->x16 = 0x19; m->x14 = 4; m->flags |= 1;
                {
                    SEnt* e2 = &lbl_804CB934->ent[ib];
                    e2->x1a = 0; *(s16*)((u8*)e2 + 0x1c) = 0; *(s16*)((u8*)e2 + 0x1e) = 0xff; *(s16*)((u8*)e2 + 0x22) = 0x24; *(s16*)((u8*)e2 + 0x20) = 0x24;
                }
                if ((lbl_804CB934->ent[ib].flags & 0x10) && lbl_804CB934->sel == -1) lbl_804CB934->sel = ib;
            }
        }
        }
        lbl_804CB93C = 0x87;
        lbl_804CB934->text = STR(0xc8);
        lbl_804CB934->mode = 1;
        Wait(proc, 25.0f);
        break;
    }
    case 0x87:
        if (lbl_804CB934->sel == -1) {
            lbl_804CB93C = 600;
            sysMessWinOpenConfirm(STR(0xd7), 0, 0, 1, proc, 1);
        } else {
            lbl_804CB934->ent[lbl_804CB934->sel].flags |= 2;
            {
                FMRect* c = &lbl_804CB934->cur;
                s16 y = ((FMRect*)&lbl_804CB934->ent[lbl_804CB934->sel])->xa + 0x1a;
                s16 x = ((FMRect*)&lbl_804CB934->ent[lbl_804CB934->sel])->x8 - 0x10;
                c->xa = c->x6; c->xc = c->x8; c->xe = x; c->x10 = y; c->x14 = 0; c->x12 = 0; c->x6 = x; c->x8 = y; c->flags |= 1;
            }
            lbl_804CB93C = 0x8c;
        }
        break;
    case 0x8c:
        if (trig & 0x400) {
            lbl_804CB93C = 0x96;
            soundSfxStart(STR(0x71), 0.0f);
            lbl_804CB934->mode = 2;
            sysMessWinOpenConfirm(STR(0xec), 0, STR(0x71), 0, proc, 2);
        } else if (trig & 0x800) {
            lbl_804CB93C = 0xa0;
            soundSfxStart(STR(0x81), 0.0f);
            lbl_804CB934->mode = 2;
            sysMessWinOpenConfirm(STR(0xfe), 1, STR(0x71), 0, proc, 2);
        } else {
            int old = lbl_804CB934->sel;
            if ((rep & 0x800008) || (trig & 0x800008)) {
                do {
                    lbl_804CB934->sel--;
                    if (lbl_804CB934->sel < 0) {
                        if (trig & 0x800008) lbl_804CB934->sel = 4; else { lbl_804CB934->sel = old; break; }
                    }
                } while (!(lbl_804CB934->ent[lbl_804CB934->sel].flags & 0x10));
            }
            if (rep & 0x400004) {
                do {
                    lbl_804CB934->sel++;
                    if (lbl_804CB934->sel > 4) {
                        if (trig & 0x400004) lbl_804CB934->sel = 0; else { lbl_804CB934->sel = old; break; }
                    }
                } while (!(lbl_804CB934->ent[lbl_804CB934->sel].flags & 0x10));
            }
            if (old != lbl_804CB934->sel) {
                int s = lbl_804CB934->sel;
                s16 y = ((FMRect*)&lbl_804CB934->ent[s])->xa + 0x1a;
                s16 x = ((FMRect*)&lbl_804CB934->ent[s])->x8 - 0x10;
                FMRect* c = &lbl_804CB934->cur;
                c->xa = c->x6; c->xc = c->x8; c->xe = x; c->x10 = y; c->x14 = 4; c->x12 = 4; c->flags |= 1;
                lbl_804CB934->ent[old].flags &= ~2;
                lbl_804CB934->ent[lbl_804CB934->sel].flags |= 2;
                soundSfxStart(STR(0x91), 0.0f);
            }
        }
        break;
    case 0x96:
        if (lbl_804CC0CC == 1) {
#if TARGET_PC   /* host MemStream layout with the MB2 vtable at 0x20 and SS's after z (see Stream) */
            Stream st = { lbl_804CB934->x88, lbl_804CB934->x88, 0x1000, 0, 0, lbl_80380928, 0, lbl_80388858 };
#else
            SS st(lbl_804CB934->x88, 0x1000);
#endif
            if (fe8DataImportFile(&st, STR(0x118), saveBlockFindById(lbl_804CB778, lbl_804CB934->sel)) == 1) {
                lbl_804CB93C = 200;
                lbl_804CB934->flags |= 8;
                lbl_804CB934->flags &= ~4;
            } else {
                lbl_804CB93C = 0x87;
                lbl_804CB934->mode = 1;
                sysMessWinOpenConfirm(STR(0x124), 0, 0, 1, proc, 0);
            }
        } else {
            lbl_804CB934->mode = 1;
            lbl_804CB93C = 0x87;
        }
        break;
    case 0xa0:
        if (lbl_804CC0CC == 1) { lbl_804CB93C = 200; lbl_804CB934->flags &= ~8; }
        else { lbl_804CB93C = 0x87; lbl_804CB934->mode = 1; }
        break;
    case 200:
        saveBufferFree(lbl_804CB778);
        lbl_804CB93C = 0xd2;
        lbl_804CB934->flags &= ~4;
        Wait(proc, 5.0f);
        break;
    case 0xd2:
        nodeUnblock(proc);
        fadeOverlayStartMapped(7, 500);
        break;
    case 400: sysMessWinOpenConfirm(STR(0x133), 0, 0, 1, proc, 1); lbl_804CB93C = 500; break;
    case 0x19a: sysMessWinOpenConfirm(STR(0x140), 0, 0, 1, proc, 1); lbl_804CB93C = 500; break;
    case 0x1a4: sysMessWinOpenConfirm(STR(0x14d), 0, 0, 1, proc, 1); lbl_804CB93C = 500; break;
    case 0x1ae: sysMessWinOpenConfirm(STR(0x15b), 0, 0, 1, proc, 1); lbl_804CB93C = 500; break;
    case 500: lbl_804CB93C = 0x1fe; lbl_804CB934->mode = 3; break;
    case 0x1fe:
        if (trig & 0x400) { sysMessWinRequestClose(); lbl_804CB93C = 0; }
        else if (trig & 0x800) { sysMessWinRequestClose(); lbl_804CB93C = 0x46; }
        break;
    case 600: sysMessWinOpenConfirm(STR(0x165), 0, 0, 1, proc, 1); lbl_804CB93C = 700; break;
    case 0x262: sysMessWinOpenConfirm(STR(0x133), 0, 0, 1, proc, 1); lbl_804CB93C = 700; break;
    case 0x26c: sysMessWinOpenConfirm(STR(0x140), 0, 0, 1, proc, 1); lbl_804CB93C = 700; break;
    case 0x276: sysMessWinOpenConfirm(STR(0x14d), 0, 0, 1, proc, 1); lbl_804CB93C = 700; break;
    case 0x280: sysMessWinOpenConfirm(STR(0x15b), 0, 0, 1, proc, 1); lbl_804CB93C = 700; break;
    case 0x28a: sysMessWinOpenConfirm(STR(0x173), 0, 0, 1, proc, 1); lbl_804CB93C = 700; break;
    case 700: lbl_804CB93C = 0x2c6; lbl_804CB934->mode = 4; break;
    case 0x2c6:
        if (trig & 0x400) { sysMessWinRequestClose(); lbl_804CB93C = 0x6e; }
        else if (trig & 0x800) { sysMessWinRequestClose(); lbl_804CB93C = 200; }
        break;
    }
}
}
