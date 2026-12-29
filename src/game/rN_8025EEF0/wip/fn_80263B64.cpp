#include "game/names.h"
/* glossaryNodesDestroy: 7 words. Second loop: ofs should be r29 and e r26. */
/* Dictionary menu: release the portrait resources */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

void* rectNodeFindByName(const char* s);
void scriptDeleteNoticeFrame(void);

void glossaryNodesDestroy(void) {
    char buf[0x40];
    Dict10* e;
    int ofs;
    const char* name;
    int i2;
    int i;
    int ofs2;

    if (lbl_804CC004->m7C != 0) {
        nodeDestroy(lbl_804CC004->m7C);
    }
    lbl_804CC004->m7C = 0;
    i = 0;
    ofs = 0;
    for (; i < *lbl_804306E8.cnt2; ofs += 0x18, i++) {
#if TARGET_PC
        const char* s = ((const char*)fe10_p32(fe10_ld32((u8*)lbl_804306E8.t2 + ofs)));  /* dictionary.bin: big-endian */
#else
        const char* s = *(const char**)((u8*)lbl_804306E8.t2 + ofs);
#endif
        if (s != 0) {
            fn_80290DDC(buf, lbl_80372C90 + 0x11C, s);
            void* p = rectNodeFindByName(buf);
            if (p != 0) {
                nodeDestroy(p);
            }
        }
    }
    i2 = 0;
    ofs2 = 0;
    for (; i2 < *lbl_804306E8.cnt3; ofs2 += 0x10, i2++) {
        e = (Dict10*)((u8*)lbl_804306E8.t3 + ofs2);
        if (*(int*)((u8*)lbl_804306E8.t3 + ofs2) != 0) {
            if (*(u32*)(saveSystemBlockAddress() + 0x18C0) & 0x80000000) {
                name = e->name;
                if (fn_80291188(name, lbl_80372C90 + 0x1F7) == 0 || fn_80291188(name, lbl_80372C90 + 0x200) == 0) {
                    fn_80290DDC(buf, lbl_80372C90 + 0x20B, name);
                } else {
                    fn_80290DDC(buf, lbl_80372C90 + 0x11C, name);
                }
            } else {
#if TARGET_PC
                fn_80290DDC(buf, lbl_80372C90 + 0x11C, (const char*)(e->name));
#else
                fn_80290DDC(buf, lbl_80372C90 + 0x11C, e->name);
#endif
            }
            void* p = rectNodeFindByName(buf);
            if (p != 0) {
                nodeDestroy(p);
            }
#if TARGET_PC
            fn_80290DDC(buf, lbl_80372C90 + 0x11C, (const char*)(e->b));
#else
            fn_80290DDC(buf, lbl_80372C90 + 0x11C, e->b);
#endif
            p = rectNodeFindByName(buf);
            if (p != 0) {
                nodeDestroy(p);
            }
        }
    }
    scriptDeleteNoticeFrame();
}

}
