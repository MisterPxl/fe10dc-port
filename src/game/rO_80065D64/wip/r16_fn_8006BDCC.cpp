#include "game/names.h"
/* Round 16: scriptDialog2ItemsSetup 7 of 25 words. Walking e pointer (*t++ = e++) keeps the e base register; the t base (addi r6,r31,0x70) still folds into r31 offsets. The other three of the family follow the same pattern. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
#if TARGET_PC
struct MsgEnt { u32 f0; FE10_P32(const char) s; };
#else
struct MsgEnt { u32 f0; const char* s; };
#endif
#if TARGET_PC
struct MsgTab {
    u8 pad0[0x50];
    MsgEnt e[4];   FE10_P32(MsgEnt) t[6];  /* 70 */
    u8 o88[0x10];  /* 88 */
    u8 o98[0x10];  /* 98 */
};
#else
struct MsgTab {
    u8 pad0[0x50];
    MsgEnt e[4];   /* 50 */
    MsgEnt* t[6];  /* 70 */
    u8 o88[0x10];  /* 88 */
    u8 o98[0x10];  /* 98 */
};
#endif
extern "C" {
extern MsgTab lbl_803CB7B8;
void* eventParentGet(void);
void* menuNodeCreate(void*, void*, int);
}
extern "C" void scriptDialog2ItemsSetup(const char* a, const char* b) {
    MsgTab* g = &lbl_803CB7B8;
    MsgEnt* e = g->e;
#if TARGET_PC
    ptr32<MsgEnt>* t = g->t;
#else
    MsgEnt** t = g->t;
#endif
    e->s = a; *t++ = e++; *t++ = e; e->s = b; *t = 0;
    menuNodeCreate(g->o88, eventParentGet(), 0);
}
