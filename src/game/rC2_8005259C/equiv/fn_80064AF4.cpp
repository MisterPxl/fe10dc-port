#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. tradePickDestinationInput: (a) string pool is lbl_80362168 (48 bytes equal); stale
   r5 before messageTextResolve(char*). See docs/SCHED_REVIEW.md. */
/* EQUIVALENT (sched, round 19b): tradePickDestinationInput, input handler of the item exchange screen while picking the second item (sibling of tradePickSourceInput; cancel restores the first cursor).
 * Moved instructions (checked with dd.py): in the up-key block `subi index-1` and `mulli side*0x150` swap places (independent).
 * Strings are the pool lbl_80362168 shared with tradePickSourceInput. prevOn/prevIn/nextIn: see fn_8006436C.cpp. */
#pragma pool_strings on
extern "C" {
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef float f32;
typedef int BOOL;
struct F { u32 f0; u32 flags; };
struct Slot { s16 x, y; u8 item[0x28]; u8 enabled, pad[3]; };
#if TARGET_PC   /* item pointer is a 32-bit slot: an 8-byte read also took uses/flags (+4..+7) */
#define ITEMP(it) (*(u32*)(it))
#else
#define ITEMP(it) (*(void**)(it))
#endif
#if TARGET_PC
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; FE10_P32(void) a; FE10_P32(void) b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; FE10_P32(void) child;
};
#else
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; void* a; void* b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; void* child;
};
#endif
struct Win { u32 flags; u8 pad[0x40]; };
extern Slot lbl_803CB4D0[2][7];
extern Win lbl_8041EB20;
extern char lbl_8037F914[];
void nodeUnblock(void*);
#if TARGET_PC
struct Pad { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
struct Pad { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern Pad* lbl_804CB5B8;
void soundSfxStart(const char*, f32);
const char* messageTextResolve(const char*);
int helpWindowIsOpen(void*);
void helpWindowShowItem(void*, void*, f32, f32);
void helpWindowOpenForItem(void*, void*, void*, f32, f32);
void helpWindowOpenForMessage(int, int, const char*, void*);
void helpWindowClose(void*);
void procScriptGotoState(void* p, int n);
F* itemSlotAttrsPtr(void*);

static inline int prevOn(int row, int i) {
    Slot* p = &lbl_803CB4D0[0][i];
    for (;; p--, i--) {
        if (i < 0) break;
        if (p[row * 7].enabled) break;
    }
    return i;
}
static inline int nextOn(int row, int i) {
    Slot* p = &lbl_803CB4D0[0][i];
    for (;; p++, i++) {
        if (i >= 7) { i = -1; break; }
        if (p[row * 7].enabled) break;
    }
    return i;
}
static inline int prevIn(int row, int i) {
    Slot* p = &lbl_803CB4D0[row][i];
    for (;; p--, i--) {
        if (i < 0) break;
        if (p->enabled) break;
    }
    return i;
}
static inline int nextIn(int row, int i) {
    Slot* p = &lbl_803CB4D0[row][i];
    for (;; p++, i++) {
        if (i >= 7) { i = -1; break; }
        if (p->enabled) break;
    }
    return i;
}
static inline void ask(O* o, int index, int side, const char* key) {
    helpWindowOpenForMessage(lbl_803CB4D0[side][index].x, lbl_803CB4D0[side][index].y + 0x28, messageTextResolve(key), o);
}
static inline BOOL usable(Slot* s) {
    BOOL c = 1;
    F* f = itemSlotAttrsPtr(s->item);
    if (!(f->f0 & 0x1000000)) { if (!((s->item[5] >> 2) & 1)) c = 0; }
    return c;
}
static inline Slot* cur(O* o) { return &lbl_803CB4D0[o->side][o->index]; }

void tradePickDestinationInput(O* o) {
    u32 btn = lbl_804CB5B8->v3C();
    u32 rep = lbl_804CB5B8->v48();
    int side;
    int index;
    index = o->index;
    side = o->side;
    int i;
    if ((btn & 0x100001) && side == 1) {
        i = prevOn(0, o->index);
        if (i < 0) goto end;
        o->index = i;
        o->side = 0;
    }
    if ((btn & 0x200002) && o->side == 0) {
        i = prevOn(1, o->index);
        if (i < 0) goto end;
        o->index = i;
        o->side = 1;
    }
    if (btn & 0x800008) {
        i = prevIn(o->side, o->index - 1);
        if (i < 0) {
            if (!(rep & 0x800008)) goto end;
            i = prevIn(o->side, 6);
        }
        o->index = i;
    }
    if (btn & 0x400004) {
        i = nextIn(o->side, o->index + 1);
        if (i < 0) {
            if (!(rep & 0x400004)) goto end;
            i = nextIn(o->side, 0);
        }
        o->index = i;
    }
    if (side != o->side || index != o->index) {
        soundSfxStart(lbl_8037F914, 0.0f);
        if (helpWindowIsOpen(&lbl_8041EB20)) {
            Slot* s = cur(o);
            if (ITEMP(s->item)) {
                helpWindowShowItem(&lbl_8041EB20, s->item, s->x, s->y + 0x28);
            } else {
                helpWindowClose(&lbl_8041EB20);
            }
        }
    }
end:
    rep = lbl_804CB5B8->v48();
    if (helpWindowIsOpen(&lbl_8041EB20)) {
        if (rep & 0x2800) {
            helpWindowClose(&lbl_8041EB20);
        }
    } else if (rep & 0x400) {
        BOOL a = 0;
        Slot* s = cur(o);
        if (ITEMP(s->item) && (itemSlotAttrsPtr(s->item)->flags & 4)) {
            a = 1;
        }
        if (a) {
            ask(o, o->index, o->side, "MW_IPTR");
        } else {
            BOOL b = 0;
            Slot* s2 = cur(o);
            if (ITEMP(s2->item)) {
                if (usable(s2)) b = 1;
            }
            if (b) {
                ask(o, o->index, o->side, "MW_ISTR");
            } else {
                nodeUnblock(o);
                soundSfxStart("SFX_SYS_SELECT1", 0.0f);
            }
        }
    } else if (rep & 0x800) {
        o->side = o->oldSide;
        o->index = o->oldIndex;
        procScriptGotoState(o, 0);
        soundSfxStart("SFX_SYS_CANCEL1", 0.0f);
    } else if (rep & 0x2000) {
        Slot* s = cur(o);
        if (ITEMP(s->item)) {
            helpWindowOpenForItem(&lbl_8041EB20, o, s->item, s->x, s->y + 0x28);
            lbl_8041EB20.flags |= 2;
        }
    }
}
}
