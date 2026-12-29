#include "game/names.h"
/* procDeadCountSpawn: dead cmpwi r3,0 at the end. clearRecordSheetPreloadWait: base r31, lang r30. resultReportSpawn: no tail call in the original although the call is last. */
static inline void emptyInit(void*) {}
void procDeadCountSpawn(void* parent) {
    if (fn_80291188(*(const char**)gameDataCurrentChapterRecord(lbl_803CAB38), lbl_803738BC + 0x73) == 0) {
        void* p = procCreate(lbl_80392A68, parent);
        if (p != 0) {
            emptyInit(p);
        }
    }
}


extern const char* lbl_80392AE0[][2];
void clearRecordSheetPreloadWait(void* p) {
    const char* (*tbl)[2];
    int lang;
    lang = (s8)saveSystemBlockAddress()[0x1BC8];
    tbl = lbl_80392AE0;
    filePreloadByName(tbl[lang][widescreenFlagGet()], 0);
    lang = (s8)saveSystemBlockAddress()[0x1BC8];
    if (fileTableIsReady(tbl[lang][widescreenFlagGet()]) != 0) {
        nodeUnblock(p);
    }
}


void resultReportSpawn(void* parent) { void* p = spriteCreateActive(lbl_80392D50, parent); if (p != 0) { emptyInit(p); } }

