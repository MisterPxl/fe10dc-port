#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void procScriptGotoState(void*, int);
void* spriteCreateActive(void*, void*);
void soundSfxStart(const char*, f32);
extern u8 lbl_8038FDC8[];
extern char lbl_80371DCC[];
struct It { u8 p[0x1c]; u8 x1c; u8 p2[2]; u8 x1f; u8 x20; };
#if TARGET_PC
struct Sl { FE10_P32(It) x0; u8 x4; u8 x5; };
#else
struct Sl { It* x0; u8 x4; u8 x5; };
#endif
#if TARGET_PC
struct T2 { u8 p[0x5c]; FE10_P32(u8) x5c; u8 p2[8]; s16 x68; };
#else
struct T2 { u8 p[0x5c]; u8* x5c; u8 p2[8]; s16 x68; };
#endif
#if TARGET_PC
struct C3 { u8 p[0x30]; FE10_P32(T2) x30; u8 p2[4]; FE10_P32(It) x38; };
#else
struct C3 { u8 p[0x30]; T2* x30; u8 p2[4]; It* x38; };
#endif
void skillRemoveAnimSpawn(T2* o, It* t, void* p2) {
    C3* c = (C3*)spriteCreateActive(lbl_8038FDC8, p2);
        int off;
    It* q;
    Sl* s;
    int j;
    int i;
    j = 0;
    i = 0;
    off = 0;
    for (; i < 18; i++) {
        s = (Sl*)(o->x5c + 0x12c + off);
        if (s && (q = s->x0) != 0 && q->x1f) {
            if (t->x1c == q->x1c) {
                o->x68 = j;
                break;
            }
            j++;
        }
        off += 8;
    }
    c->x30 = o;
    c->x38 = t;
    procScriptGotoState(c, 3);
}
#if TARGET_PC
struct D8 { FE10_P32(void) p; u8 k; bool f; };
#else
struct D8 { void* p; u8 k; bool f; };
#endif
#if TARGET_PC
FE10_PROTO void skillRowDrawEntry(D8*, ptr32<const void>, int, int, void*);
#else
void skillRowDrawEntry(D8*, void*, int, int, void*);
#endif
void scrollListRowFrameDraw(int, s16, s16, int);
#if TARGET_PC
struct T4 { u8 p[0x12]; s16 x12, x14, x16, x18; u8 p1[4]; s16 x1e; u8 p2[0x2e]; FE10_P32(void) x50; u8 p3[0xc]; u8 x60_[2]; s16 x62; };
#else
struct T4 { u8 p[0x12]; s16 x12, x14, x16, x18; u8 p1[4]; s16 x1e; u8 p2[0x2e]; void* x50; u8 p3[0xc]; u8 x60_[2]; s16 x62; };
#endif
#if TARGET_PC   /* row callback of the skill list: the list hands its entry over as a 32-bit Wii address (as unitListWindowRowDraw) */
void eduSkillListRowDraw(T4* o, int a, int b, int c, int t_, int e_) {
    It* t = (It*)fe10_p32((u32)t_);
    void* e = (void*)(uintptr_t)(u32)e_;   /* the slot hands over an int: 6th argument, upper half undefined on Win64 */
#else
void eduSkillListRowDraw(T4* o, int a, int b, int c, It* t, void* e) {
#endif
    D8 d;
    d.p = t;
    d.k = 2;
    d.f = false;
    if (t) d.f = t->x20 == 0;
    skillRowDrawEntry(&d, e, a, b, o->x50);
    gfxStateBegin();
    gfxDepthAdd(0.5f);
    gfxStateEnd();
    scrollListRowFrameDraw(a, b + o->x62 - 0xc, (s16)(o->x16 - o->x12) - o->x1e * 2, 0x10);
    gfxStateBegin();
    gfxDepthAdd(-0.5f);
    gfxStateEnd();
}
}
