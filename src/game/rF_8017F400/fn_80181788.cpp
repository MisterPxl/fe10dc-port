#include "game/names.h"
/* worldMapReleaseFiles: gmap: release resources. */
#include "game/rF_8017F400/gmap.h"

#pragma auto_inline off

extern "C" {

extern void tplRelease(void* p);         /* release resource handle */
extern void fileEntryReleaseInternal(const char* path); /* unload message file */
extern int widescreenFlagGet(void);             /* widescreen? */
extern void* lbl_8041C9D8[8];             /* gmap/curve/linedefine%d.bin */

/* gmap: release resources */
void worldMapReleaseFiles(GMap* g) {
    /*P*/
    int j;
    int i;
    int z;
    GMapCurve* c;
    void** w;
/*E*/
    char path[0x88];

    tplRelease(g);
    tplRelease(&g->tpl2);
    if (g->info->mess != NULL) {
#if TARGET_PC
        fn_80290DDC(path, lbl_8036BA4C + 0x26 /* "mess/e_%s.m" */, (const char*)(g->info->mess));
#else
        fn_80290DDC(path, lbl_8036BA4C + 0x26 /* "mess/e_%s.m" */, g->info->mess);
#endif
        fileEntryReleaseInternal(path);
    }
    if (g->info->rect != NULL) {
        if (fn_80291188(lbl_80387D10[0].id, lbl_8036BA4C + 0x32 /* "GID_0105" */) == 0 && widescreenFlagGet()) {
#if TARGET_PC
            fn_80290DDC(path, lbl_8036BA4C + 0x3B /* "gmap/rect/%s_w.bin" */, (const char*)(g->info->rect));
#else
            fn_80290DDC(path, lbl_8036BA4C + 0x3B /* "gmap/rect/%s_w.bin" */, g->info->rect);
#endif
        } else {
#if TARGET_PC
            fn_80290DDC(path, lbl_8036BA4C + 0x4E /* "gmap/rect/%s.bin" */, (const char*)(g->info->rect));
#else
            fn_80290DDC(path, lbl_8036BA4C + 0x4E /* "gmap/rect/%s.bin" */, g->info->rect);
#endif
        }
        fileEntryReleaseInternal(path);
    }
    w = lbl_8041C9D8 + 1;
    for (i = 1; i <= 8; i++, w++) {
        fileTableReleaseByHandle(w[-1]);
    }
    z = 0;
    c = g->curves;
    for (j = 0; j < 8; j++, c++) {
        c->flags = z;
        if (c->data != NULL) {
            fileTableReleaseByHandle(c->data);
            c->data = NULL;
        }
    }
}

}
