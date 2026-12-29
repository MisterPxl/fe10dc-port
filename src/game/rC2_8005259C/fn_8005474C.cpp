#include "game/names.h"
#include "game/rC2_8005259C/base.h"
/* Picks spawn points for the event table: fills two lists, then writes map marks. */
struct Ev { s8 x, y; u8 kind; u8 p3; u8 p4; u8 id; u8 flag; u8 p7; };
#if TARGET_PC
struct EvList { FE10_P32(Ev) e[0x20]; int n; };
#else
struct EvList { Ev* e[0x20]; int n; };
#endif
struct Mk { s8 x, y; u8 k; u8 p3; int a; int b; int c; };
extern "C" {
extern u8 lbl_803CAB38[];
extern u8 lbl_803CB770[];
extern u8 lbl_803E7320[];
void* fn_80079150(int);
void fn_80079210(void*);
int mapObjCountGet(void*);
int intervalIsDue(Ev*, s16);
int randPercentCheck(u8);
int mapMarkByteAt(Ev*);
int randomRangeBelow(int, int);
Mk* recordListAppendEmpty(void*);
f32 angleBetween(f32, f32, f32, f32);
}
static inline EvList* newList() {
    EvList* l = (EvList*)fn_80079150(0x84);
    if (l) l->n = 0;
    return l;
}
extern "C" {
#pragma use_lmw_stmw off
void lavaTurnEntriesCollect(void) {
    /*P*/
    int v;
    Ev* best;
    EvList* a;
    EvList* b;
    int fl;
#if TARGET_PC
    ptr32<Ev>* q;
#else
    Ev** q;
#endif
    int k;
    int n;
    Ev* e;
    int x;
    int y;
    int z;
    /*E*/
    if (lbl_803CAB38[0x11] != 0) return;
    a = newList();
    b = newList();
    for (n = 0; n < mapObjCountGet(lbl_803CB770); n++) {
#if TARGET_PC
        e = &(((Ev*)fe10_p32(*(u32*)(lbl_803CB770))))[n];
#else
        e = &(*(Ev**)lbl_803CB770)[n];
#endif
        if (e->kind == 0xE) {
            if (e->flag == 0) {
                if (b->n < 0x20) {
                    b->e[b->n++] = e;
                }
            } else if (intervalIsDue(e, *(s16*)(lbl_803CAB38 + 0x12)) != 0 && randPercentCheck(e->id) != 0 && mapMarkByteAt(e) != 0) {
                if (a->n < 0x20) {
                    a->e[a->n++] = e;
                }
            }
        }
    }
    if (a->n > 0) {
        if (b->n == 0) {
            best = 0;
        } else {
            best = b->e[randomRangeBelow(0, b->n)];
        }
        if (best) {
            Mk* m = recordListAppendEmpty(lbl_803E7320);
            u8 yy = *(u8*)&best->y;
            u8 xx = *(u8*)&best->x;
            m->x = xx;
            m->y = yy;
            m->k = 0;
            m->a = 4;
        }
        q = a->e;
        for (k = 0; k < a->n; q++, k++) {
            z = 0;
            Ev* c = *q;
            x = c->x;
            y = c->y;
            fl = c->flag;
            v = mapMarkByteAt(c);
            if (best) {
                z = angleBetween(best->x, best->y, x, y);
            }
            Mk* m = recordListAppendEmpty(lbl_803E7320);
            m->x = x;
            m->y = y;
            m->k = v;
            m->a = 4;
            m->b = -fl;
            m->c = z;
        }
    }
    fn_80079210(a);
    fn_80079210(b);
}
}
