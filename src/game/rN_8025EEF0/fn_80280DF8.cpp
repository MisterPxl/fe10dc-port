#include "game/names.h"
/* Create the proc named by lbl_80392A68 unless the boot string matches; the empty early return keeps the dead compare */
#include "game/rN_8025EEF0/types.h"
extern "C" {
extern u8 lbl_803CAB38[];
extern char lbl_803738BC[];
extern char lbl_80392A68[];
void* gameDataCurrentChapterRecord(void* p);
int fn_80291188(const char* a, const char* b);
void* procCreate(void* a, void* b);
void procDeadCountSpawn(void* parent) {
#if TARGET_PC   /* chapter record +0: big-endian relocated name pointer */
    if (fn_80291188((const char*)fe10_p32(fe10_ld32(gameDataCurrentChapterRecord(lbl_803CAB38))), lbl_803738BC + 0x73) == 0) {
#else
    if (fn_80291188(*(const char**)gameDataCurrentChapterRecord(lbl_803CAB38), lbl_803738BC + 0x73) == 0) {
#endif
        void* p = procCreate(lbl_80392A68, parent);
        if (p == 0) return;
    }
}
}
