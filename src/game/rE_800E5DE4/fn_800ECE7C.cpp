#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
typedef struct BSeq { u8 b0; u8 b1; s16 kind; } BSeq;
#if TARGET_PC
typedef struct BtlProc { u8 pad[0x30]; FE10_P32(BSeq) seq; } BtlProc;
#else
typedef struct BtlProc { u8 pad[0x30]; BSeq* seq; } BtlProc;
#endif
typedef struct MAct { u8 pad[4]; Vec pos; } MAct;
#if TARGET_PC
typedef struct Ctl { u8 pad[4]; u16 h4; u8 pad6[0x62]; f32 m68[3][4]; u8 pad98[0xC]; FE10_P32(BtlProc) a4; FE10_P32(MAct) a8; FE10_P32(MAct) aC; int b0; int b4; u8 padb8[0xC]; FE10_P32(void) c4; } Ctl;
#else
typedef struct Ctl { u8 pad[4]; u16 h4; u8 pad6[0x62]; f32 m68[3][4]; u8 pad98[0xC]; BtlProc* a4; MAct* a8; MAct* aC; int b0; int b4; u8 padb8[0xC]; void* c4; } Ctl;
#endif
#if TARGET_PC
typedef struct Cmd { u8 pad[0x30]; FE10_P32(Ctl) ctl; } Cmd;
#else
typedef struct Cmd { u8 pad[0x30]; Ctl* ctl; } Cmd;
#endif
extern "C" {
extern u8 lbl_803672A0[];
extern int effectNodeChainMatchesId(Cmd*, int);
extern int battleEventHasCode67WithRecord(BSeq*);
extern char* effectRecordForEntry(void*);
extern Cmd* effectNodeCreateByName(char*, Cmd*);
extern void effectAimAtUnit(Cmd*, MAct*);
extern void unitModelSetFlag8(void*, int);
extern void effectFadeOutStart(Cmd*, int);
extern void fn_80313484(const Vec*, const Vec*, Vec*);
extern void fn_803134C4(const Vec*, Vec*);
extern void fn_803134A8(const Vec*, Vec*, f32);
extern void fn_80313460(const Vec*, const Vec*, Vec*);
#if TARGET_PC
extern FE10_PROTO int unitModelBonePosition(MAct*, ptr32<const void>, Vec*);
#else
extern int unitModelBonePosition(MAct*, const char*, Vec*);
#endif
extern void fn_80312654(f32 (*)[4], int, f32);
extern void fn_80312494(f32 (*)[4], f32 (*)[4]);
extern void fn_80312DB4(f32 (*)[4], const Vec*, Vec*);
extern void matrixRotationBetweenVectors(Vec*, Vec*, f32 (*)[4]);
extern void fn_80312344(f32 (*)[4], f32 (*)[4]);
#if TARGET_PC
extern FE10_PROTO void effectSetPositionFromVec(Cmd*, const void*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800E48C8(a0, a1) effectSetPositionFromVec(a0, FE10_ADDR(a1))  /* FE10_PROTO */
#else
extern void effectSetPositionFromVec(Cmd*, Vec);
#endif
extern void effectSetAngleXOrRandom(Cmd*, f32);
extern void effectSetAngleYOrRandom(Cmd*, f32);
extern void effectSetAngleZOrRandom(Cmd*, f32);
extern void effectCameraFramingUpdate(Cmd*);
void battleSeqWeaponEffectStep(Cmd* c) {
    BtlProc* o = c->ctl->a4;
    MAct* a = c->ctl->a8;
    MAct* b = c->ctl->aC;
    int n = c->ctl->b4;
    Cmd* nc;
    switch (c->ctl->b0) {
    case 0x6E:
    case 0x6F:
        if (effectNodeChainMatchesId(c, 5)) {
            if (battleEventHasCode67WithRecord(o->seq)) {
                char* s = effectRecordForEntry(c->ctl->c4);
                if (s) {
                    nc = effectNodeCreateByName(s, c);
                    if (nc) {
                        effectAimAtUnit(nc, a);
                        nc->ctl->h4 = c->ctl->h4;
                        c->ctl->h4 = 0;
                        break;
                    }
                }
            }
            c->ctl->h4 = 2;
            unitModelSetFlag8(a, 0);
        }
        break;
    case 0x70:
        if (effectNodeChainMatchesId(c, 1)) {
            effectFadeOutStart(c, -1);
        }
        break;
    }
    if (n == 3) {
        f32 m[3][4];
        Vec pa = a->pos;
        Vec pb = b->pos;
        Vec d;
        fn_80313484(&pb, &pa, &d);
        fn_803134C4(&d, &d);
        fn_803134A8(&d, &d, 0.5f);
        fn_80313460(&pb, &d, &pb);
        if (unitModelBonePosition(a, (char*)lbl_803672A0 + 0x159, &pa)) {
            fn_80313484(&pb, &pa, &d);
            Vec up = {0.0f, 0.0f, 1.0f};
            fn_80312654(m, 0x58, 4.712389f);
            fn_80312494(m, m);
            fn_80312DB4(m, &d, &d);
            matrixRotationBetweenVectors(&up, &d, m);
            fn_80312344(m, c->ctl->m68);
            effectSetPositionFromVec(c, pa);
            effectSetAngleXOrRandom(c, 0.0f);
            effectSetAngleYOrRandom(c, 0.0f);
            effectSetAngleZOrRandom(c, 0.0f);
        }
    }
    effectCameraFramingUpdate(c);
}
}
