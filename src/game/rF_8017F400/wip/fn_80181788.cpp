#include "game/names.h"
/* worldMapReleaseFiles: near miss, 14 of 86 words differ (r29/r30 swapped between loop counter and pointer in both loops) */
#include "game/rF_8017F400/gmap.h"

#pragma auto_inline off

extern "C" {

extern void tplRelease(void* p);         /* release resource handle */
extern void fileEntryReleaseInternal(const char* path); /* unload message file */
extern int widescreenFlagGet(void);             /* widescreen? */
extern void* lbl_8041C9D8[8];             /* gmap/curve/linedefine%d.bin */

/* gmap: release resources */
void worldMapReleaseFiles(GMap* g)
{
    int i;
    GMapCurve* c;
    char path[0x88];

    tplRelease(g);
    tplRelease(&g->tpl2);
    if (g->info->mess != NULL) {
        fn_80290DDC(path, lbl_8036BA4C + 0x26 /* "mess/e_%s.m" */, g->info->mess);
        fileEntryReleaseInternal(path);
    }
    if (g->info->rect != NULL) {
        if (fn_80291188(lbl_80387D10[0].id, lbl_8036BA4C + 0x32 /* "GID_0105" */) == 0 && widescreenFlagGet()) {
            fn_80290DDC(path, lbl_8036BA4C + 0x3B /* "gmap/rect/%s_w.bin" */, g->info->rect);
        } else {
            fn_80290DDC(path, lbl_8036BA4C + 0x4E /* "gmap/rect/%s.bin" */, g->info->rect);
        }
        fileEntryReleaseInternal(path);
    }
    for (i = 1; i <= 8; i++) {
        fileTableReleaseByHandle(lbl_8041C9D8[i - 1]);
    }
    for (i = 0; i < 8; i++) {
        c = &g->curves[i];
        c->flags = 0;
        if (c->data != NULL) {
            fileTableReleaseByHandle(c->data);
            c->data = NULL;
        }
    }
}

}
