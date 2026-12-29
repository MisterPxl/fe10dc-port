#include "game/names.h"
/* dialogMenuTablesStaticInit: static initialiser of the choice/text box unit
   (fn_8006AA70.cpp). Hand-written stand-in, level `other`: 76 instructions
   against 77. Every store, the store order and the __construct_array call are
   the original's; the one missing instruction is `addi r27,r29,0`: the
   original addresses the pointer list at lbl_8037FA70 as "pool base + 0"
   because the unit's .data pool holds more objects (the vtables at +0x118,
   +0x1ac, +0x2dc, +0x370, +0x404), and it saves r20..r31 where this saves
   r21..r31.

   What the original source must look like (for the port):

       static Item itemA("....");            // lbl_804CB570, name lbl_804CA398, vtable lbl_8037FAD8
       static Item itemB("....");            // lbl_804CB578, name lbl_804CA390, vtable lbl_8037FA80
       static Item* const sList[] = { &itemA, &itemB, 0, 0 };     // lbl_8037FA70
       static MenuA m00(sList);              // lbl_803CB7B8+0x00, vtable lbl_8037FF60
       static MenuB m10(sList);              // +0x10, vtable lbl_8037FA70+0x404
       static MenuC m24(sList);              // +0x24, vtable +0x370
       static MenuD m38(sList);              // +0x38, vtable +0x2dc
       static MsgEnt sEnt[4];                // +0x50, constructor menuDescInitPlateTable
       static MsgEnt* sTab[6];               // +0x70
       static BoxA b88(sTab, 0, 0x46);       // +0x88, vtable +0x1ac
       static BoxB b98(sTab, 0, 0x46);       // +0x98, vtable +0x118

   All of the m.. and b.. classes derive from the base with vtable
   lbl_80383F28 (pointer at 0, vtable at 4); the items from the base with
   vtable lbl_8037FF08 (vtable at 0, pointer at 4).

   Port caveats: `VT(off)` stands for the five pooled vtables, and the o..
   statics are the objects above with their fields reduced to what the
   initialiser writes. Needs dialogMenuTablesStaticInit.symbols.json for the two pools. */
#include "game/rO_80065D64/types.h"
#if TARGET_PC
/* Host: the objects are the real window statics (Wii layout), not file statics:
   lbl_803CB7B8 (o00), lbl_803CB7C8 (o10 at +0, o24 at +0x14), lbl_803CB7F0 (o38 at +0, sEnt at
   +0x18, sTab at +0x38, o88 at +0x50, o98 at +0x60); the pointer list is lbl_8037FA70. A vptr
   is the window address of the vtable's slot 0 (host_data.c "host vptr points at slot 0"); the
   pooled vtables VT(off) lie inside lbl_8037FAD8 (= lbl_8037FA70 + 0x68), whose host image has
   8-byte words, so a vtable whose header is at Wii offset w of it has slot 0 at host offset 2w. */
extern "C" {
void fn_8028BFD8(void*, void*, void*, u32, u32);   /* __construct_array */
void menuDescInitPlateTable(void*);
extern u8 lbl_80383F28[];
extern u8 lbl_8037FA70[];
extern u8 lbl_8037FA80[];
extern u8 lbl_8037FAD8[];
extern u8 lbl_8037FF08[];
extern u8 lbl_8037FF60[];
extern char lbl_804CA390[8];
extern char lbl_804CA398[8];
extern u8 lbl_804CB570[8];
extern u8 lbl_804CB578[8];
extern u8 lbl_803CB7B8[];
extern u8 lbl_803CB7C8[];
extern u8 lbl_803CB7F0[];
}
namespace {
struct VPw { FE10_P32(void) vt; FE10_P32(void) p; };          /* vtable, then pointer */
struct PVw { FE10_P32(void) p; FE10_P32(void) vt; };          /* pointer, then vtable */
struct PVHw { FE10_P32(void) p; FE10_P32(void) vt; u8 pad[4]; s16 xc; s16 xe; };
inline void* VTw(u32 off) { return lbl_8037FAD8 + 2 * (off - 0x68); }
}
extern "C" void dialogMenuTablesStaticInit(void) {
    VPw* ia = (VPw*)lbl_804CB570;
    VPw* ib = (VPw*)lbl_804CB578;
    PVw* o00 = (PVw*)lbl_803CB7B8;
    PVw* o10 = (PVw*)lbl_803CB7C8;
    PVw* o24 = (PVw*)(lbl_803CB7C8 + 0x14);
    PVw* o38 = (PVw*)lbl_803CB7F0;
    u8* sEnt = lbl_803CB7F0 + 0x18;
    u8* sTab = lbl_803CB7F0 + 0x38;
    PVHw* o88 = (PVHw*)(lbl_803CB7F0 + 0x50);
    PVHw* o98 = (PVHw*)(lbl_803CB7F0 + 0x60);
    ia->p = lbl_804CA398;
    ia->vt = lbl_8037FAD8;
    ib->p = lbl_804CA390;
    ib->vt = lbl_8037FA80;
    o00->p = lbl_8037FA70;
    o00->vt = lbl_8037FF60;
    o10->p = lbl_8037FA70;
    o10->vt = VTw(0x404);
    o24->p = lbl_8037FA70;
    o24->vt = VTw(0x370);
    o38->p = lbl_8037FA70;
    o38->vt = VTw(0x2dc);
    fn_8028BFD8(sEnt, (void*)menuDescInitPlateTable, 0, 8, 4);
    o88->p = sTab;
    o88->vt = VTw(0x1ac);
    o88->xc = 0;
    o88->xe = 0x46;
    o98->p = sTab;
    o98->vt = VTw(0x118);
    o98->xc = 0;
    o98->xe = 0x46;
}
#else
#pragma use_lmw_stmw on

#if TARGET_PC
struct PV { FE10_P32(void) p; FE10_P32(void) vt; };          /* pointer, then vtable */
#else
struct PV { void* p; void* vt; };          /* pointer, then vtable */
#endif
struct VP { void* vt; void* p; };          /* vtable, then pointer */
#if TARGET_PC
struct PVH { FE10_P32(void) p; FE10_P32(void) vt; u8 pad[4]; s16 xc; s16 xe; };
#else
struct PVH { void* p; void* vt; u8 pad[4]; s16 xc; s16 xe; };
#endif

extern "C" {
void fn_8028BFD8(void*, void*, void*, u32, u32);   /* __construct_array */
void menuDescInitPlateTable(void*);
extern u8 lbl_80383F28[];
extern u8 lbl_8037FA80[];
extern u8 lbl_8037FAD8[];
extern u8 lbl_8037FF08[];
extern u8 lbl_8037FF60[];
extern char lbl_804CA390[8];
extern char lbl_804CA398[8];
extern VP lbl_804CB570;
extern VP lbl_804CB578;


static VP* sList[4] = { &lbl_804CB570, &lbl_804CB578, 0, 0 };   /* lbl_8037FA70 */
#define VT(off) ((u8*)sList + (off))

struct Ent { void* vt; u32 x4; };
#if TARGET_PC
struct O10 { FE10_P32(void) p; FE10_P32(void) vt; u32 x8[2]; };
#else
struct O10 { void* p; void* vt; u32 x8[2]; };
#endif
#if TARGET_PC
struct O14 { FE10_P32(void) p; FE10_P32(void) vt; u32 x8[3]; };
#else
struct O14 { void* p; void* vt; u32 x8[3]; };
#endif
#if TARGET_PC
struct O18 { FE10_P32(void) p; FE10_P32(void) vt; u32 x8[4]; };
#else
struct O18 { void* p; void* vt; u32 x8[4]; };
#endif
static O10 o00;         /* +0x00 */
static O14 o10;         /* +0x10 */
static O14 o24;         /* +0x24 */
static O18 o38;         /* +0x38 */
static Ent sEnt[4];     /* +0x50 */
static Ent* sTab[6];    /* +0x70 */
static PVH o88;         /* +0x88 */
static PVH o98;         /* +0x98 */

void dialogMenuTablesStaticInit(void) {
    lbl_804CB570.vt = lbl_8037FF08;
    lbl_804CB578.vt = lbl_8037FF08;
    o00.vt = lbl_80383F28;
    o10.vt = lbl_80383F28;
    o24.vt = lbl_80383F28;
    o38.vt = lbl_80383F28;
    lbl_804CB570.p = lbl_804CA398;
    lbl_804CB570.vt = lbl_8037FAD8;
    lbl_804CB578.p = lbl_804CA390;
    lbl_804CB578.vt = lbl_8037FA80;
    o00.p = sList;
    o00.vt = lbl_8037FF60;
    o10.p = sList;
    o10.vt = VT(0x404);
    o24.p = sList;
    o24.vt = VT(0x370);
    o38.p = sList;
    o38.vt = VT(0x2dc);
    fn_8028BFD8(sEnt, menuDescInitPlateTable, 0, 8, 4);
    o88.vt = lbl_80383F28;
    o98.vt = lbl_80383F28;
    o88.p = sTab;
    o88.vt = VT(0x1ac);
    o88.xc = 0;
    o88.xe = 0x46;
    o98.p = sTab;
    o98.xc = 0;
    o98.xe = 0x46;
    o98.vt = VT(0x118);
}
}
#endif
