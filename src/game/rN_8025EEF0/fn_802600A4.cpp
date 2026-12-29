#include "game/names.h"
/* Dictionary menu: state switches and lookups */
#include "game/rN_8025EEF0/dict.h"

extern "C" {

int fn_80291188(const char* a, const char* b);
void glossaryNodesDestroy(void);
void faceRelease(void* p);
void glossaryListViewUpdate(void);
void glossaryRelationUpdate(void);
void glossaryScreenDraw(void);
void relationChartDraw(void);
void dictionaryFlagOpByName(const char* s, int mode);


Dict14* glossaryPersonEntryFindByFlagName(const char* s) {
    DictF8* e;
    int n;
    int i;
    i = 0;
    e = lbl_80430710.tbl1;
    n = *lbl_80430710.cnt1;
    for (; i < n; e++, i++) {
        if (fn_80291188(s, e->name) == 0) {
            return lbl_804306E8.t1 + i;
        }
    }
    return 0;
}

void procDictionaryStep(void) {
    glossaryNodesDestroy();
    switch (lbl_804CC000->state) {
    case 0:
        lbl_804CC000->state = 1;
        if (lbl_804CC004->m74 != 0) {
            faceRelease(lbl_804CC004->m74);
            lbl_804CC004->m74 = 0;
        }
        break;
    case 1:
        lbl_804CC000->state = 0;
        break;
    }
}

void procDictionaryUpdate(void) {
    switch (lbl_804CC000->state) {
    case 0: glossaryListViewUpdate(); break;
    case 1: glossaryRelationUpdate(); break;
    }
}

void procDictionaryDraw(void) {
    switch (lbl_804CC000->state) {
    case 0: glossaryScreenDraw(); break;
    case 1: relationChartDraw(); break;
    }
}

}
