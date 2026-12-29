#include "game/names.h"
/* 800F199C: registers only, m and q swapped (m r30, q r29 in the original). Everything else matches. */
#include "game/rE_800E5DE4/types.h"
typedef struct CC { u8 pad[0x25]; u8 b25; u8 pad26[2]; u16 h28; } CC;
#if TARGET_PC
typedef struct Obj { u8 pad[0x30]; FE10_P32(CC) ctl; } Obj;
#else
typedef struct Obj { u8 pad[0x30]; CC* ctl; } Obj;
#endif
extern "C" {
extern u16 gActorTagIdsFindInList(void*, const u16*);
extern void* procPostEffectFindByOwner(void*);
extern u32 gActorEventSlotValue(void*, u16);
extern void postEffectFadeToOff(void*, u16);
extern Obj* postEffectCreate(int, void*);
extern void postEffectFadeToOn(Obj*, u16);
#pragma use_lmw_stmw on
Obj* animEventPostEffectSpawn(void* m0, void* q0) {
/*P*/
    Obj* o;
    void* mm;
    void* qq;
    u16 k;
/*E*/
    mm = m0;
    qq = q0;
    if (mm == 0) return 0;
    const u16 t[] = {0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xFFFF};
    k = gActorTagIdsFindInList(mm, t);
    if (k == 0xFFFF) return 0;
    o = 0;
    if (k == 0x96) {
        void* x = procPostEffectFindByOwner(qq);
        if (x) {
            postEffectFadeToOff(x, ((gActorEventSlotValue(mm, k) >> 10) & 0x3F) * 10);
        }
        return 0;
    }
    switch (k) {
    case 0x97: o = postEffectCreate(0, qq); break;
    case 0x98: o = postEffectCreate(1, qq); break;
    case 0x99: o = postEffectCreate(2, qq); break;
    case 0x9A: o = postEffectCreate(3, qq); break;
    case 0x9B: o = postEffectCreate(4, qq); break;
    case 0x9C: o = postEffectCreate(5, qq); break;
    case 0x9D: o = postEffectCreate(6, qq); break;
    case 0x9E: o = postEffectCreate(7, qq); break;
    case 0x9F: o = postEffectCreate(8, qq); break;
    case 0xA0: o = postEffectCreate(9, qq); break;
    case 0xA1: o = postEffectCreate(10, qq); break;
    }
    if (o) {
        u32 v = gActorEventSlotValue(mm, k);
        u8 a = (int)(v & 0x7F) * 255 / 100;
        int h = (v >> 7) & 7;
        u16 d = (int)((v >> 10) & 0x3F) * 10;
        if ((u16)v) {
            if (a) o->ctl->b25 = a;
            if (h) o->ctl->h28 = h;
            if (d) postEffectFadeToOn(o, d);
        }
    }
    return o;
}
}
