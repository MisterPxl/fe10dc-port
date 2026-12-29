#include "game/names.h"
/* Dictionary menu: list building and paging */
#include "game/rN_8025EEF0/dict.h"

#pragma use_lmw_stmw on

extern "C" {

int fn_80291188(const char* a, const char* b);
BOOL dictionaryFlagOpByName(const char* s, int mode);
void gameHeapFree(void* p);
const char* messageTextResolve(const char* s);
void* heapAllocActive(int size, const char* name, int a);
void faceRelease(void* p);
void faceIdDummy(void* p);
void* faceCreateInFreeSlot(void* a, int b, int c, int d, void* e);
void* residentSymbolFind(const char* s);

void glossaryEntriesFilterLoad(void) {
    Dict14* t1;
    DictF8* f1;
    Dict10* t4;
    DictF8* f4;
    int n;
    int i;
    FE10_CNTP_T c;
    DictState* st = lbl_804CC004;
    switch (st->page) {
    case 0:
        c = lbl_804306E8.cnt1;
        t1 = lbl_804306E8.t1;
        f1 = lbl_80430710.tbl1;
        n = *c;
        break;
    case 1:
        c = lbl_804306E8.cnt4;
        t4 = lbl_804306E8.t4;
        f4 = lbl_80430710.tbl4;
        n = *c;
        break;
    }
    if (st->list != 0) {
        gameHeapFree(st->list);
        lbl_804CC004->list = 0;
        lbl_804CC004->list = 0;
    }
    lbl_804CC004->list = (FE10_LIST_T)heapAllocActive(0x1E0, lbl_80372C90 + 0x26, 0);
    lbl_804CC004->listCount = 0;
    for (i = 0; i < n; i++) {
        switch (st->page) {
        case 0:
            if (dictionaryFlagOpByName(f1->name, 0)) {
                if (lbl_804CC004->listCount != 0) {
                    FE10_LIST_T p = lbl_804CC004->list + lbl_804CC004->listCount;
#if TARGET_PC   /* entries of dictionary.bin: big-endian name pointer at +0 */
                    if (fn_80291188(t1->name, ((const char*)fe10_p32(fe10_ld32((const void*)p[-1])))) == 0) {
#else
                    if (fn_80291188(t1->name, *(const char**)p[-1]) == 0) {
#endif
                        p[-1] = t1;
                    } else {
                        p[0] = t1;
                        lbl_804CC004->listCount++;
                    }
                } else {
                    lbl_804CC004->list[lbl_804CC004->listCount] = t1;
                    lbl_804CC004->listCount++;
                }
            }
            t1++;
            f1++;
            break;
        case 1:
            if (dictionaryFlagOpByName(f4->name, 0)) {
                lbl_804CC004->list[lbl_804CC004->listCount] = t4;
                lbl_804CC004->listCount++;
            }
            t4++;
            f4++;
            break;
        }
    }
}



}
