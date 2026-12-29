#ifndef RE_800E5DE4_TYPES_H
#define RE_800E5DE4_TYPES_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef int BOOL;
#if TARGET_PC && defined(__cplusplus)   /* C files compiled as C++ on the host (host_cxx_c.txt) */
#undef NULL
#define NULL 0
#else
#define NULL ((void*)0)
#endif

/* Unit-like object reachable through a handle; +0x3F0 is a pointer to the
 * attached "map unit"/actor object. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct UnitObj {
    u8 pad0[0x3F0];
    FE10_P32(void) actor; /* 0x3F0 */
} UnitObj;
#else
typedef struct UnitObj {
    u8 pad0[0x3F0];
    void* actor; /* 0x3F0 */
} UnitObj;
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Handle {
    FE10_P32(UnitObj) obj; /* 0x00 */
    u8 pad4[2];
    s16 unk6;     /* 0x06 */
    u8 pad8[6];
    s16 unkE;     /* 0x0E */
} Handle;
#else
typedef struct Handle {
    UnitObj* obj; /* 0x00 */
    u8 pad4[2];
    s16 unk6;     /* 0x06 */
    u8 pad8[6];
    s16 unkE;     /* 0x0E */
} Handle;
#endif

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct Vec {
    f32 x, y, z;
} Vec;

/* Map actor (attached to a unit at UnitObj+0x3F0). */
typedef struct Actor {
    u8 pad0[4];
    Vec pos; /* 0x04 */
} Actor;

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct EvSubObj {
    u8 pad0[0x40];
    FE10_P32(char) str40; FE10_P32(char) str44; FE10_P32(char) str48; /* 0x48 */
} EvSubObj;
#else
typedef struct EvSubObj {
    u8 pad0[0x40];
    char* str40; /* 0x40 */
    char* str44; /* 0x44 */
    char* str48; /* 0x48 */
} EvSubObj;
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct EvSub {
    FE10_P32(EvSubObj) obj;
} EvSub;
#else
typedef struct EvSub {
    EvSubObj* obj;
} EvSub;
#endif

/* Event/script process with two participants (0x34/0x38). */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct EvProc {
    u8 pad0[0x30];
    FE10_P32(void) unk30;          /* 0x30 */
    FE10_P32(Handle) h1;           /* 0x34 */
    FE10_P32(Handle) h2;           /* 0x38 */
    FE10_P32(void) actor1;         /* 0x3C */
    FE10_P32(void) actor2;         /* 0x40 */
    u8 doneCb;            /* 0x44 */
    char name[0x23];      /* 0x45 */
    FE10_P32(struct EvSub) sub;    /* 0x68 */
    s8 unk6C;             /* 0x6C */
    s8 unk6D;             /* 0x6D */
    s8 unk6E;             /* 0x6E */
    u8 pad6F;
    s16 unk70;            /* 0x70 */
    u8 pad72[2];
    FE10_P32(void(struct EvProc*)) cb; /* 0x74 */
    /* 0x78..: subclass fields, differ per process class */
    union {
        u8 b;
        FE10_P32(u8) p;
    } u78;                /* 0x78 */
    s8 unk7C;             /* 0x7C */
    s8 unk7D;             /* 0x7D */
    s8 unk7E;             /* 0x7E */
    s8 unk7F;             /* 0x7F */
    s16 unk80;            /* 0x80 */
    s16 unk82;            /* 0x82 */
} EvProc;
#else
typedef struct EvProc {
    u8 pad0[0x30];
    void* unk30;          /* 0x30 */
    Handle* h1;           /* 0x34 */
    Handle* h2;           /* 0x38 */
    void* actor1;         /* 0x3C */
    void* actor2;         /* 0x40 */
    u8 doneCb;            /* 0x44 */
    char name[0x23];      /* 0x45 */
    struct EvSub* sub;    /* 0x68 */
    s8 unk6C;             /* 0x6C */
    s8 unk6D;             /* 0x6D */
    s8 unk6E;             /* 0x6E */
    u8 pad6F;
    s16 unk70;            /* 0x70 */
    u8 pad72[2];
    void (*cb)(struct EvProc*); /* 0x74 */
    /* 0x78..: subclass fields, differ per process class */
    union {
        u8 b;
        u8* p;
    } u78;                /* 0x78 */
    s8 unk7C;             /* 0x7C */
    s8 unk7D;             /* 0x7D */
    s8 unk7E;             /* 0x7E */
    s8 unk7F;             /* 0x7F */
    s16 unk80;            /* 0x80 */
    s16 unk82;            /* 0x82 */
} EvProc;
#endif

struct EvCmd;

/* Animation/effect controller owned by an EvCmd. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct EvAnimCtl {
    FE10_P32(void) unk0;                      /* 0x00 */
    u8 pad4[0x14];
    u32 flags;                       /* 0x18 */
    u8 pad1C[0x98 - 0x1C];
    FE10_P32(void(struct EvCmd*)) onUpdate; FE10_P32(void(struct EvCmd*)) onEvent;  /* 0x9C */
    u8 padA0[4];
    FE10_P32(u8) unkA4;                       /* 0xA4 */
    s32 unkA8;                       /* 0xA8 */
} EvAnimCtl;
#else
typedef struct EvAnimCtl {
    void* unk0;                      /* 0x00 */
    u8 pad4[0x14];
    u32 flags;                       /* 0x18 */
    u8 pad1C[0x98 - 0x1C];
    void (*onUpdate)(struct EvCmd*); /* 0x98 */
    void (*onEvent)(struct EvCmd*);  /* 0x9C */
    u8 padA0[4];
    u8* unkA4;                       /* 0xA4 */
    s32 unkA8;                       /* 0xA8 */
} EvAnimCtl;
#endif

/* Effect/animation command spawned by an event process (effectSpawnByName /
 * effectNodeCreateByName create these); callbacks receive it. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct EvCmd {
    u8 pad0[0x18];
    FE10_P32(EvProc) proc;    /* 0x18 */
    u8 pad1C[0x14];
    FE10_P32(EvAnimCtl) ctl;  /* 0x30 */
} EvCmd;
#else
typedef struct EvCmd {
    u8 pad0[0x18];
    EvProc* proc;    /* 0x18 */
    u8 pad1C[0x14];
    EvAnimCtl* ctl;  /* 0x30 */
} EvCmd;
#endif

static inline void* HandleActor(Handle* h) {
#if TARGET_PC && !defined(__cplusplus)   /* C includers see the original layout: read the 32-bit slots */
    UnitObj* o = (UnitObj*)fe10_p32(*(u32*)h);
    return o ? fe10_p32(*(u32*)((u8*)o + 0x3F0)) : NULL;
#else
    UnitObj* o = h->obj;
#endif
#if TARGET_PC && defined(__cplusplus)
    return o ? (void*)o->actor : NULL;
#elif !TARGET_PC
    return o ? o->actor : NULL;
#endif
}


#endif
