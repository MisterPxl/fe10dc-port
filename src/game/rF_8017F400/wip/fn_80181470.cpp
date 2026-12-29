#include "game/names.h"
/* gmap: load resources; curve definitions are byte-swapped once on first load. */
#include "game/rF_8017F400/gmap.h"
#pragma auto_inline off
extern "C" {
extern void* memcpy(void*, const void*, u32);
extern void tplLoadAndBind(void* out, const char* path);
extern void** tplGetEntry(void* res, int i);
extern void residentFileLoadLinked(const char* path);
extern int widescreenFlagGet(void);
extern u8* lbl_8041C9D8[8];
struct LFile { u64 a; u64 b; u32 flag; };
static inline u64 Sw(u64 v) {
    return ((v & 0xFF00000000000000ULL) >> 56) | ((v & 0xFF000000000000ULL) >> 40) | ((v & 0xFF0000000000ULL) >> 24) | ((v & 0xFF00000000ULL) >> 8) | ((v & 0xFF000000ULL) << 8) | ((v & 0xFF0000ULL) << 24) | ((v & 0xFF00ULL) << 40) | (v << 56);
}
static inline void SwapIn(u64* p) { u64 v = Sw(*p); memcpy(p, &v, 8); }
void worldMapLoadFiles(GMap* g) {
    /*P*/
    u8** w;
    int i;
    u32 r0;
    /*E*/
    char path[0x80];
    char name[0x80];
    if (widescreenFlagGet() == 0) {
        tplLoadAndBind(g, lbl_8036BA4C);
    } else {
        tplLoadAndBind(g, lbl_8036BA4C + 0x12);
    }
    tplLoadAndBind(&g->tpl2, (char*)g + 0x220);
    {
        u16** d = (u16**)tplGetEntry(g->tpl2, 0);
        g->width = (*d)[1];
        g->height = (*d)[0];
    }
    if (g->info->mess != NULL) {
#if TARGET_PC
        fn_80290DDC(path, lbl_8036BA4C + 0x26, (const char*)(g->info->mess));
#else
        fn_80290DDC(path, lbl_8036BA4C + 0x26, g->info->mess);
#endif
        residentFileLoadLinked(path);
    }
    if (g->info->rect != NULL) {
        if (fn_80291188(lbl_80387D10[0].id, lbl_8036BA4C + 0x32) == 0 && widescreenFlagGet()) {
#if TARGET_PC
            fn_80290DDC(path, lbl_8036BA4C + 0x3B, (const char*)(g->info->rect));
#else
            fn_80290DDC(path, lbl_8036BA4C + 0x3B, g->info->rect);
#endif
        } else {
#if TARGET_PC
            fn_80290DDC(path, lbl_8036BA4C + 0x4E, (const char*)(g->info->rect));
#else
            fn_80290DDC(path, lbl_8036BA4C + 0x4E, g->info->rect);
#endif
        }
        residentFileLoadLinked(path);
    }
    w = lbl_8041C9D8 + 1;
    for (i = 1; i <= 8; i++, w++) {
        u8* f;
        fn_80290DDC(name, lbl_8036BA4C + 0x5F, i);
        f = (u8*)fileLoadByName(name, 0);
        w[-1] = f;
        if (*(int*)(f + 0x10) == 0) {
            *(int*)(f + 0x10) = 1;
#if TARGET_PC
            /* linedefine%d.bin holds little-endian doubles: native on the host, no swap */
#else
            SwapIn((u64*)w[-1]);
            SwapIn((u64*)(w[-1] + 8));
#endif
        }
    }
}
}
