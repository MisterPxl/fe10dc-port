#include "game/names.h"
/* sceneryLoadLinks: map model, .maplink loaders (three tile link tables read into the map's link array). */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

extern char lbl_803694D4[];
extern u8 lbl_803EC898[];

extern void fn_80290DDC(char*, const char*, ...);
extern int residentSymbolFind(char*);
extern u8* residentDataFindByName(char*);
extern u8 bufReadU8(u8**);
extern u16 bufReadBE16(u8**);

struct ML { u8 pad[0x508E]; u16 link[0x1000]; };
#define L(i) ((ML*)lbl_803EC898)->link[i]
/* No unbalanced brace inside a macro: the build's TU generator counts braces. */
#define HDR(off) fn_80290DDC(path, lbl_803694D4 + off, mm->name); if (residentSymbolFind(path))
#define HDR_READ r = residentDataFindByName(path); bufReadU8(&r); bufReadU8(&r);

/* Declaration order found by a hill climb; s8 x/y put the hoisted map base above them. */
void sceneryLoadLinks(MapModel* mm) {
    char path[0x48];
    u8* r = 0;
    u8 v3;
    s8 y1;
    s8 x3;
    u8 v2;
    s8 x1;
    s8 x2;
    int n2;
    s8 y3;
    int n3;
    u8 v1;
    s8 y2;
    int n1;
    int i1;
    int i3;
    int i2;
    int o;
    HDR(0xDD) { HDR_READ
        n1 = bufReadBE16(&r);
        for (i1 = 0; i1 < n1; i1++) {
            x1 = bufReadU8(&r);
            y1 = bufReadU8(&r);
            v1 = bufReadU8(&r);
            L(x1 + y1 * 0x40) = v1;
        }
    }
    HDR(0xE8) { HDR_READ
        n2 = bufReadBE16(&r);
        for (i2 = 0; i2 < n2; i2++) {
            x2 = bufReadU8(&r);
            y2 = bufReadU8(&r);
            v2 = bufReadU8(&r);
            o = L(x2 + y2 * 0x40); o &= ~0xF00; o |= v2 << 8; L(x2 + y2 * 0x40) = o;
        }
    }
    HDR(0xF5) { HDR_READ
        n3 = bufReadBE16(&r);
        for (i3 = 0; i3 < n3; i3++) {
            x3 = bufReadU8(&r);
            y3 = bufReadU8(&r);
            v3 = bufReadU8(&r);
            L(x3 + y3 * 0x40) = v3 + (~v3 & 0xF) * 0x10;
        }
    }
}

#undef HDR
#undef HDR_READ
#undef L

} /* extern "C" */
