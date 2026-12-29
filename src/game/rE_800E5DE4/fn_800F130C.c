#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct MEnt { u8 pad[0x18]; u8 b18; } MEnt;
#if TARGET_PC   /* character data file: big-endian 32-bit pointer */
/* FE10_PROTO: host-only declaration */ typedef struct MObj { u8 pad[0x10]; u32 tbl; } MObj;
#define FE10_TBL(...) ((u8*)fe10_p32(__builtin_bswap32(__VA_ARGS__)))
#else
typedef struct MObj { u8 pad[0x10]; u8* tbl; } MObj;
#define FE10_TBL(...) __VA_ARGS__
#endif
typedef struct Snd { u16 id; u16 k; } Snd;
typedef struct Sm { u8 pad[0x5C]; f32 f5C; u8 pad60[0x2C]; Snd s[4]; } Sm;

extern u8 lbl_803674B4[];
#if TARGET_PC
extern FE10_PROTO unsigned int animEventTagResolve(u32);
#else
extern void* animEventTagResolve(u32);
#endif
extern int gActorFindBoneByName(void*, char*);
extern Vec gActorBoneWorldPosition(void*, int);
extern void soundSfxStartAt(void*, Vec, f32);
extern void soundSfxStart(void*, f32);

#pragma auto_inline on
#pragma push
#pragma inline_depth(3)
static inline int unitAnimSlotByte(MObj* o, int i, int j) {
    return (FE10_TBL(o->tbl) + i * 0x30)[j + 0x18];
}
#pragma use_lmw_stmw on
int unitAnimSlotHasEntry(MObj* o, int i, int j) {
    if (j < 0) {
        int k;
        for (k = 0; k < 0x30; k++) {
            if (unitAnimSlotHasEntry(o, i, k)) return 1;
        }
    } else {
        if (unitAnimSlotByte(o, i, j)) return 1;
    }
    return 0;
}
#pragma use_lmw_stmw off
#pragma pop
#pragma auto_inline off

