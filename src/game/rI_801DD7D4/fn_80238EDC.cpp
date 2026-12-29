#include "game/names.h"
/* Archive/file entry manager: reference counts run up the parent chain. */
#include "game/rI_801DD7D4/fn_thp.h"

#if TARGET_PC
/* Host: Wii layout like fn_fe.h (docs/port/P3_BOOT.md 3) */
struct FE {
    u8 p0[0x50];
    u32 flags;
    u16 rc;
    u8 p56[6];
    FE10_P32(FE) parent;
};
#else
struct FE {
    u8 p0[0x50];
    u32 flags;
    u16 rc;
    u8 p56[6];
    FE* parent;
};
#endif
extern "C" {
inline int fileNodeFlagsTest(FE* e, int m) { return e->flags & m; }
inline FE* fileNodeParent(FE* e) { return e->parent; }
#pragma push
#pragma use_lmw_stmw on
#pragma inline_depth(4)
int fileNodeUnrefChain(FE* e) {
    if (fileNodeFlagsTest(e, 0x10000000) != 0) {
        fileNodeUnrefChain(fileNodeParent(e));
    }
    return --e->rc;
}
int fileNodeRefChain(FE* e) {
    if (fileNodeFlagsTest(e, 0x10000000) != 0) {
        fileNodeRefChain(fileNodeParent(e));
    }
    return ++e->rc;
}
#pragma pop
}
