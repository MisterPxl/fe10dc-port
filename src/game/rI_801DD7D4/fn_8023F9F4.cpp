#include "game/names.h"
/* fileTableFlagsOfName: state of a named file: the entry's flags when it is known and not flagged 0x40000;
   otherwise 0 when the name is in the third (pending) list or exists on disc (fn_802F63A8 >= 0),
   else 0x40000 (missing). */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#if TARGET_PC
#define VO0N VO0NHost   /* sLock is a host lock object (vobj.h) */
#endif
#pragma auto_inline off
#if TARGET_PC
/* Host: the file manager's pad list and lock are the shared host copies of fn_fe.h
   (os_min.cpp); lbl_80425490/lbl_8042549C are their Wii statics */
#define lbl_80425490 fe10_fe_sPad
#define lbl_8042549C fe10_fe_sLock
#endif
struct FE { u8 p[0x50]; volatile u32 flags; };
extern "C" {
FE* sound_ut_list_get_next(void*, FE*);
FE* fileTableFindByName(const char*);
int archiveHasFile(FE*, const char*);
int fn_802F63A8(const char*);
extern u8 lbl_80425490[0xC];
extern u8 lbl_8042549C[0x1C];
#pragma use_lmw_stmw on
u32 fileTableFlagsOfName(const char* name) {
    FE* a;
    VO0N* k;
    FE* found;
    u32 r = 0x40000;
    FE* e = fileTableFindByName(name);
    u32 f;
    if (e == NULL) f = 0x40000; else f = e->flags;
    if (!(f & 0x40000)) {
        r = f;
    } else {
        found = NULL;
        k = (VO0N*)lbl_8042549C;
        k->v08();
        for (a = sound_ut_list_get_next(lbl_80425490, NULL); a != NULL; a = sound_ut_list_get_next(lbl_80425490, a)) {
            if (archiveHasFile(a, name)) { found = a; break; }
        }
        k->v10();
        if (found != NULL) {
            r = 0;
        } else if (fn_802F63A8(name) >= 0) {
            r = 0;
        }
    }
    return r;
}
}
