#include "game/names.h"
#ifndef RB_STATEFN_H
#define RB_STATEFN_H
#include "game/rB_8002E1C4/types.h"

/* Map-action range setup (0x8003CA20..0x8003DCAC): highlight the range,
 * then start a menu/state object with cursorProcSpawn. Each object is a C++
 * local static of a class derived from a base with a vtable at +4: the
 * inlined constructors store the base vtable (a dead store) and then the
 * real one. Writing both stores is what gives the original register
 * choice. lbl_StateBaseVt never appears in the output. */

typedef struct MapUnit MapUnit;
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct RangeState {
    FE10_P32(MapUnit) unit;
    u32 x4;
    u8 pad8[6];
    s8 xe;
    u8 padf[0x13 - 0xf];
    u8 x13;
    u8 x14;
    u8 pad15[2];
    u8 x17;
    u8 pad[0x130 - 0x18];
} RangeState;
#else
typedef struct RangeState {
    MapUnit* unit;
    u32 x4;
    u8 pad8[6];
    s8 xe;
    u8 padf[0x13 - 0xf];
    u8 x13;
    u8 x14;
    u8 pad15[2];
    u8 x17;
    u8 pad[0x130 - 0x18];
} RangeState;
#endif
extern RangeState lbl_803CA870;
void* cursorProcSpawn(void* a, void* b);
void** selectedItemSlotAddress(RangeState* s);

typedef struct Sprite {
    u8 pad[8];
    s16 x8;
    u8 pada[0x18 - 0xa];
    u32 flags;
} Sprite;
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Effect {
    u8 pad[0x30];
    FE10_P32(Sprite) x30;
} Effect;
#else
typedef struct Effect {
    u8 pad[0x30];
    Sprite* x30;
} Effect;
#endif
Effect* effectNodeCreateByNameOnScreen(const char* name, void* p);
void effectSetUniformSize(Effect* e, f32 v);
extern char lbl_803615A8[];

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct StateObj {
    u32 x0;
    FE10_P32(void) desc;
} StateObj;
#else
typedef struct StateObj {
    u32 x0;
    void* desc;
} StateObj;
#endif
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct MidStateObj {
    u32 x0;
    FE10_P32(void) desc;
    FE10_P32(Effect) x8;
} MidStateObj;
#else
typedef struct MidStateObj {
    u32 x0;
    void* desc;
    Effect* x8;
} MidStateObj;
#endif
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct BigStateObj {
    u32 x0;
    FE10_P32(void) desc;
    int x8;
    FE10_P32(Effect) xc;
} BigStateObj;
#else
typedef struct BigStateObj {
    u32 x0;
    void* desc;
    int x8;
    Effect* xc;
} BigStateObj;
#endif

extern u8 lbl_StateBaseVt[];
#if TARGET_PC   /* the base vtable store is dead (overwritten at once) and lbl_StateBaseVt has no Wii address on the host */
#define CTOR(o, d) ((o)->desc = (d))
#else
#define CTOR(o, d) ((o)->desc = lbl_StateBaseVt, (o)->desc = (d))
#endif

#define INIT_CG(guard, obj, dsc) do { CTOR(&obj, dsc); guard = 1; } while (0)
#define INIT_GC(guard, obj, dsc) do { guard = 1; CTOR(&obj, dsc); } while (0)

#if TARGET_PC   /* the item slot's data pointer is a 32-bit word */
#define TARGET (fe10_p32(*(u32*)selectedItemSlotAddress(&lbl_803CA870)))
#else
#define TARGET (*selectedItemSlotAddress(&lbl_803CA870))
#endif

/* plain: obj = {x0, desc}. MID_FN/BIG_FN take one of statefn_bss.h's objects. */
#define STATE_FN(name, INIT, guard, obj, dsc, call) \
    extern s8 guard; \
    extern StateObj obj; \
    extern u8 dsc[]; \
    void name(void* a) \
    { \
        call; \
        if (!guard) INIT(guard, obj, dsc); \
        cursorProcSpawn(&obj, a); \
    }

/* with an arrow effect at +8 */
#define MID_FN(name, INIT, guard, obj, dsc, call) \
    extern s8 guard; \
    extern u8 dsc[]; \
    void name(void* a) \
    { \
        call; \
        if (!guard) INIT(guard, obj, dsc); \
        obj.x8 = effectNodeCreateByNameOnScreen(lbl_803615A8, cursorProcSpawn(&obj, a)); \
        obj.x8->x30->flags |= 4; \
        effectSetUniformSize(obj.x8, 0.03f); \
        obj.x8->x30->x8 = 0x14; \
    }

/* with a value at +8 and an arrow effect at +0xC */
#define BIG_FN(name, INIT, guard, obj, dsc, call, setval) \
    extern s8 guard; \
    extern u8 dsc[]; \
    void name(void* a) \
    { \
        call; \
        if (!guard) INIT(guard, obj, dsc); \
        setval; \
        obj.xc = effectNodeCreateByNameOnScreen(lbl_803615A8, cursorProcSpawn(&obj, a)); \
        obj.xc->x30->flags |= 4; \
        effectSetUniformSize(obj.xc, 0.03f); \
        obj.xc->x30->x8 = 0x14; \
    }

#endif
