#include "game/names.h"
#ifndef RD_8008E3B4_SCRIPT_H
#define RD_8008E3B4_SCRIPT_H

/* Shared declarations for the script command files (0x80092D04..). */

#include "game/rD_8008E3B4/types.h"

extern "C" {

/* Pointer sanity check used by every command that takes a string or object. */
#if TARGET_PC   /* also the widened static data (0x84000000.., gen_data.py WIDE_BASE: buffers such as the
                   rank group name lbl_803EC318 of DisposGetRankGroup live there) and the host data alias */
#define IsValidPtr(p) \
    (((u32)(p) >= 0x80000000 && (u32)(p) < 0x81800000) || ((u32)(p) >= 0x90000000 && (u32)(p) < 0x98000000) \
     || ((u32)(p) >= 0x84000000 && (u32)(p) < 0x88000000) || ((u32)(p) >= 0x60000000 && (u32)(p) < 0x80000000))
#else
#define IsValidPtr(p) \
    (((u32)(p) >= 0x80000000 && (u32)(p) < 0x81800000) || ((u32)(p) >= 0x90000000 && (u32)(p) < 0x98000000))
#endif

extern u32 lbl_804CB700;     /* script run flags: 0x8001 = skipping, 1 = mute */
extern u8* lbl_804CB810;     /* unit array */
extern u8* lbl_804CB814;     /* army list heads */
extern u8 lbl_803E5064[0x24];
extern u8 lbl_803EC898[];    /* map */
extern char lbl_80363B74[];  /* string pool */

void* eventParentGet(void);
void* procCreate(void* cls, void* parent);
void* spriteCreateActive(void* cls, void* parent);
void nodeUnblock(void* proc);
u8* scriptVmGetCurrent(void);
#if TARGET_PC
FE10_PROTO struct Proc * nodeTableFindByName(const char* name);
#else
int nodeTableFindByName(const char* name);
#endif
void* itemRecordByName(void* x);

static inline u8* GetUnit(u8 id)
{
    if (id != 0) {
        return lbl_804CB810 + (id - 1) * 0x3f0;
    }
    return NULL;
}

/* An inline setter keeps the constant 1 out of a callee-saved register. */
static inline void setFlag1C(u8* p)
{
    p[0x1c] = 1;
}

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

}

#endif
