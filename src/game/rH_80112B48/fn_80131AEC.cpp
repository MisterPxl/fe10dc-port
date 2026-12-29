#include "game/names.h"
/* Camera work area set-up: two models with their four resources, then 4+4 child objects, then cleared rotations. */
#include "game/rH_80112B48/types.h"
extern "C" {
#if TARGET_PC
struct Obj {
    u32 flags;
    u8 pad4[0x40 - 4];
    FE10_P32(void) p40;
    FE10_P32(void) p44;
    FE10_P32(void) p48;
    FE10_P32(void) p4C;
    u8 pad50[0x9c - 0x50];
};
#else
struct Obj {
    u32 flags;
    u8 pad4[0x40 - 4];
    void* p40;
    void* p44;
    void* p48;
    void* p4C;
    u8 pad50[0x9c - 0x50];
};
#endif
struct Quat { f32 x, y, z, w; };
struct CamW {
    u8 pad0[8];
    Obj a;
    Obj b;
    Obj c[4];
    Obj d[4];
    u8 pad620[0x658 - 0x620];
    f32 f658;
    f32 f65C;
    f32 f660[4];
    Quat q[4];
    int i6B0;
    u8 pad6B4[0x6d4 - 0x6b4];
    u8 b6D4;
    u8 b6D5;
};
extern CamW lbl_80413510;
extern void gActorReset(Obj*);
extern void* gAnimSkeletonOpenDefault(const char*);
extern void* gModelResourceOpen(const char*);
extern void* gAnimClipOpenDefault(const char*);
extern int fileTableFlagsOfName(const char*);
extern void* sheetLoad(const char*);
extern void gActorSetDrawPriority(Obj*, int);
extern void gActorBuffersAllocate(Obj*);
extern void gActorSetParent(Obj*, Obj*);
extern void gActorSetAlpha(Obj*, int);
extern void gActorSetRgb(Obj*, int, int, int);
extern char lbl_80386008[], lbl_80385FF8[], lbl_80385FE8[], lbl_80385FD8[], lbl_80385FC8[];
extern char lbl_80385FB8[], lbl_80385FA8[], lbl_80385F98[], lbl_80385F88[], lbl_80385F78[];
void cursorSpritesLoad(void) {
    /*P*/
    int i;
    Obj* pc;
    Obj* pw;
    Obj* pd;
/*E*/
    gActorReset(&lbl_80413510.b);
    lbl_80413510.b.p40 = gAnimSkeletonOpenDefault(lbl_80386008);
    lbl_80413510.b.p48 = gModelResourceOpen(lbl_80385FF8);
    lbl_80413510.b.p44 = gAnimClipOpenDefault(lbl_80385FE8);
    if (fileTableFlagsOfName(lbl_80385FD8) != 0x40000) {
        lbl_80413510.b.p4C = sheetLoad(lbl_80385FC8);
    }
    gActorSetDrawPriority(&lbl_80413510.b, 0x99);
    gActorBuffersAllocate(&lbl_80413510.b);
    gActorReset(&lbl_80413510.a);
    lbl_80413510.a.p40 = gAnimSkeletonOpenDefault(lbl_80385FB8);
    lbl_80413510.a.p48 = gModelResourceOpen(lbl_80385FA8);
    lbl_80413510.a.p44 = gAnimClipOpenDefault(lbl_80385F98);
    if (fileTableFlagsOfName(lbl_80385F88) != 0x40000) {
        lbl_80413510.a.p4C = sheetLoad(lbl_80385F78);
    }
    gActorSetDrawPriority(&lbl_80413510.a, 0x99);
    gActorBuffersAllocate(&lbl_80413510.a);
    for (i = 0, pc = lbl_80413510.c, pd = lbl_80413510.d, pw = (Obj*)&lbl_80413510; i < 4; i++, pc++, pd++, pw++) {
        gActorReset(pc);
        gActorSetDrawPriority(pc, 0x99);
        gActorSetParent(pc, &lbl_80413510.a);
        ((CamW*)pw)->c[0].flags |= 0x10000;
        gActorReset(pd);
        gActorSetDrawPriority(pd, 0x99);
        gActorSetParent(pd, &lbl_80413510.a);
        gActorSetAlpha(pd, 0xf0);
        gActorSetRgb(pd, 0x80, 0x20, 0x80);
        ((CamW*)pw)->d[0].flags |= 0x80010000;
    }
    lbl_80413510.f65C = 0.0f;
    lbl_80413510.f658 = 0.0f;
    for (i = 0; i < 4; i++) {
        lbl_80413510.f660[i] = 0.0f;
        lbl_80413510.q[i].x = 0.0f;
        lbl_80413510.q[i].y = 0.0f;
        lbl_80413510.q[i].z = 0.0f;
        lbl_80413510.q[i].w = 1.0f;
    }
    lbl_80413510.i6B0 = -2;
    lbl_80413510.b6D4 = 0;
    lbl_80413510.b6D5 = 1;
}
}
