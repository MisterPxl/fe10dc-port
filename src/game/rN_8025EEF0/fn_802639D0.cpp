#include "game/names.h"
/* Dictionary menu: tables, loaders */
#include "game/rN_8025EEF0/dict.h"

extern "C" {

void* residentFileLoadLinked(const char* path);
void residentFileReleaseRef(void* p);
extern int* lbl_804CC00C;
extern int* lbl_804CC010;

void glossaryLoadDictionary(void) {
    if (lbl_804CC00C == 0) {
        int* raw = (int*)residentFileLoadLinked(lbl_80372C90 + 0x1D8);
        lbl_804CC00C = raw;
        lbl_804306E8.raw = raw;
        DictF8* t0;
        Dict14* t1;
        int* c1;
        Dict18* t2;
        int* c2;
        Dict10* t3;
        int* c3;
        int* c4;
        t0 = (DictF8*)(raw + 1);
        lbl_804306E8.t0 = t0;
#if TARGET_PC
        c1 = (int*)(t0 + fe10_ld32(raw)); /* dictionary file: big-endian counts */
#else
        c1 = (int*)(t0 + *raw);
#endif
        t1 = (Dict14*)(c1 + 1);
        lbl_804306E8.cnt1 = FE10_CNTP(c1);
        lbl_804306E8.t1 = t1;
#if TARGET_PC
        c2 = (int*)(t1 + fe10_ld32(c1)); /* dictionary file: big-endian counts */
#else
        c2 = (int*)(t1 + *c1);
#endif
        t2 = (Dict18*)(c2 + 1);
        lbl_804306E8.cnt2 = FE10_CNTP(c2);
        lbl_804306E8.t2 = t2;
#if TARGET_PC
        c3 = (int*)(t2 + fe10_ld32(c2)); /* dictionary file: big-endian counts */
#else
        c3 = (int*)(t2 + *c2);
#endif
        t3 = (Dict10*)(c3 + 1);
        lbl_804306E8.cnt3 = FE10_CNTP(c3);
        lbl_804306E8.t3 = t3;
#if TARGET_PC
        c4 = (int*)(t3 + fe10_ld32(c3)); /* dictionary file: big-endian counts */
#else
        c4 = (int*)(t3 + *c3);
#endif
        lbl_804306E8.cnt4 = FE10_CNTP(c4);
        lbl_804306E8.t4 = (Dict10*)(c4 + 1);
    }
}

void glossaryDictionaryRelease(void) {
    if (lbl_804CC00C != 0) {
        residentFileReleaseRef(lbl_804CC00C);
        lbl_804CC00C = 0;
    }
}

void glossaryLoadDictionaryFlags(void) {
    if (lbl_804CC010 == 0) {
        int* raw = (int*)residentFileLoadLinked(lbl_80372C90 + 0x1E7);
        lbl_804CC010 = raw;
        lbl_80430710.cnt1 = FE10_CNTP(raw);
        DictF8* t0;
        DictF8* t1;
        int* c1;
        DictF8* t2;
        int* c2;
        int* c3;
        t0 = (DictF8*)(raw + 1);
        lbl_80430710.tbl1 = t0;
#if TARGET_PC
        c1 = (int*)(t0 + fe10_ld32(raw)); /* dictionary file: big-endian counts */
#else
        c1 = (int*)(t0 + *raw);
#endif
        t1 = (DictF8*)(c1 + 1);
        lbl_80430710.cnt2 = FE10_CNTP(c1);
        lbl_80430710.tbl2 = t1;
#if TARGET_PC
        c2 = (int*)(t1 + fe10_ld32(c1)); /* dictionary file: big-endian counts */
#else
        c2 = (int*)(t1 + *c1);
#endif
        t2 = (DictF8*)(c2 + 1);
        lbl_80430710.cnt3 = FE10_CNTP(c2);
        lbl_80430710.tbl3 = t2;
#if TARGET_PC
        c3 = (int*)(t2 + fe10_ld32(c2)); /* dictionary file: big-endian counts */
#else
        c3 = (int*)(t2 + *c2);
#endif
        lbl_80430710.cnt4 = FE10_CNTP(c3);
        lbl_80430710.tbl4 = (DictF8*)(c3 + 1);
    }
}

}
