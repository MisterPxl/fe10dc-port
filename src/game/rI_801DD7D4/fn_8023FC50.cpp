#include "game/names.h"
/* menuGaldrAnyActive and listWindowMenuTablesStaticInit (round 22, agent r22b): both exact.
 *
 * A menu definition with five entries. The entries are global objects that hold only a
 * vtable pointer (lbl_804CBFA8..lbl_804CBFB8, vtables lbl_80390E08, ...DB0, ...D58, ...D00,
 * ...CA8, 0x58 bytes each, methods in rS_8023FD30); lbl_80390C90 is the NULL-terminated
 * .data table of their addresses {804CBFA8, 804CBFAC, 804CBFB0, 804CBFB4, 804CBFB8, 0}.
 * lbl_804CBFC0 is the menu definition object {Item** tbl; vptr} (base vtable lbl_80383F28,
 * derived vtable lbl_803802CC), as in divForceCursorInput's lbl_80430730; menuGaldrListWindowOpen passes it to
 * menuNodeCreate.
 *
 * menuGaldrAnyActive (proposed: AnyMenuItemSelectable): returns 1 when some entry's vfunc 0x24
 *   returns 0 or 1. The binary passes the entry itself as the second argument (`mr r4,r3`);
 *   the entry implementations seen (menuIsActiveFullRecover) ignore it.
 * listWindowMenuTablesStaticInit is the file's static initialiser. For the port it is the definitions
 *     static ItemA s_a; ... static ItemE s_e;          // 804CBFA8..B8, vptr only
 *     static Item* s_tbl[] = { &s_a, ..., &s_e, 0 };   // lbl_80390C90
 *     static MenuDef s_def(s_tbl);                     // lbl_804CBFC0
 *   written here as the stores the compiler emits (base vptr, table, derived vptr).
 */
typedef unsigned char u8;
#if TARGET_PC
struct Item {   /* MWCC vptr at 0 (fe10/vcall.h): the items are Wii-layout statics */
    uint32_t fe10_vt;
    u8 v24(Item* self) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x24, self); }
};
struct VObj { FE10_P32(void) vt; };
#else
struct Item {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20();
    virtual u8 v24(Item* self);
};
struct VObj { void* vt; };
#endif
#if TARGET_PC
struct MDef { FE10_P32(void) tbl; FE10_P32(void) vt; };
#else
struct MDef { void* tbl; void* vt; };
#endif
extern "C" {
extern Item* lbl_80390C90[];
extern VObj lbl_804CBFA8, lbl_804CBFAC, lbl_804CBFB0, lbl_804CBFB4;
extern VObj lbl_804CBFB8[2]; /* symbol size 8: needed for the li r5,sym@sda21 base */
extern MDef lbl_804CBFC0;
extern char lbl_80390E08[], lbl_80390DB0[], lbl_80390D58[], lbl_80390D00[], lbl_80390CA8[];
extern char lbl_80383F28[], lbl_803802CC[];

#if TARGET_PC
int menuGaldrAnyActive(void) {
    uint32_t* p = (uint32_t*)lbl_80390C90;   /* Wii-layout table (tools/port/wii_data.txt) */
    for (; *p != 0; p++) {
        Item* it = (Item*)fe10_p32(*p);
        switch (it->v24(it)) {
        case 0:
        case 1:
            return 1;
        }
    }
    return 0;
}
#else
int menuGaldrAnyActive(void) {
    Item** p = lbl_80390C90;
    for (; *p != 0; p++) {
        switch ((*p)->v24(*p)) {
        case 0:
        case 1:
            return 1;
        }
    }
    return 0;
}
#endif

void listWindowMenuTablesStaticInit(void) {
    lbl_804CBFA8.vt = lbl_80390E08;
    lbl_804CBFAC.vt = lbl_80390DB0;
    lbl_804CBFB0.vt = lbl_80390D58;
    lbl_804CBFB4.vt = lbl_80390D00;
    lbl_804CBFB8[0].vt = lbl_80390CA8;
    lbl_804CBFC0.vt = lbl_80383F28;
    lbl_804CBFC0.tbl = lbl_80390C90;
    lbl_804CBFC0.vt = lbl_803802CC;
}
}
