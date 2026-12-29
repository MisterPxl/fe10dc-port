#include "game/names.h"
#ifndef RQ_BASE_H
#define RQ_BASE_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;
typedef double f64;
typedef int BOOL;
#ifndef NULL
#define NULL 0
#endif

typedef struct Vec {
    f32 x, y, z;
} Vec;

/* Process object, copied from rJ_800799AC/proc.h. */
struct Proc;
typedef void (*ProcFunc)(Proc*);
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct Proc {
    FE10_P32(u32) script;   FE10_P32(u32) cur;      /* 0x04 */
    FE10_P32(void(Proc*)) onEnd;  /* 0x08 */
    FE10_P32(void(Proc*)) onIdle; /* 0x0C */
    FE10_P32(void(Proc*)) loop;   /* 0x10 */
    FE10_P32(const char) name; /* 0x14 */
    FE10_P32(Proc) parent;  /* 0x18 */
    FE10_P32(Proc) child;   /* 0x1C */
    FE10_P32(Proc) next;    /* 0x20 */
    FE10_P32(Proc) prev;    /* 0x24 */
    s16 sleep;     /* 0x28 */
    u8 mark;       /* 0x2A */
    u8 layer;      /* 0x2B */
    u8 flags;      /* 0x2C */
    u8 lockCnt;    /* 0x2D */
    u8 pause;      /* 0x2E */
    u8 pad2F;
};
static_assert(sizeof(Proc) == 0x30, "Proc: Wii size");
#else
struct Proc {
    u32* script;   /* 0x00 */
    u32* cur;      /* 0x04 */
    ProcFunc onEnd;  /* 0x08 */
    ProcFunc onIdle; /* 0x0C */
    ProcFunc loop;   /* 0x10 */
    const char* name; /* 0x14 */
    Proc* parent;  /* 0x18 */
    Proc* child;   /* 0x1C */
    Proc* next;    /* 0x20 */
    Proc* prev;    /* 0x24 */
    s16 sleep;     /* 0x28 */
    u8 mark;       /* 0x2A */
    u8 layer;      /* 0x2B */
    u8 flags;      /* 0x2C */
    u8 lockCnt;    /* 0x2D */
    u8 pause;      /* 0x2E */
    u8 pad2F;
};
#endif

extern "C" {
Proc* procCreate(void* script, void* parent); /* Proc_Create */
Proc* spriteCreateActive(void* script, void* parent); /* Proc_CreateBlocking */
void nodeDestroy(void* p);      /* Proc_End */
void nodeUnblock(void* p);      /* Proc_Break */
Proc* procFindByScript(void* script); /* Proc_Find by class */
void nodeReleaseParent(void* p);      /* clear blocking */
int nodeUsedCount(void);          /* free slot count */
Proc* nodeTableFindByName(const char* name); /* find by name */
}

#endif
