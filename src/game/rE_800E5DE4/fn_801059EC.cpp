#include "game/names.h"
/* convoyListsStaticInit: static initialiser of the item/save unit that starts at
   convoyListDtor (rP_80105B04). Round 21, exact (needs convoyListsStaticInit.symbols.json:
   "...bss.0" = lbl_803E8FF0). Hand-written; the original is the compiler's
   __sinit for roughly

       static FixedArray<Item, 16> sObj;        // lbl_803E8FF0+0x10, destructor convoyListDtor
       static Something sObj2;                  // +0x298 (12 bytes, zeroed), destructor itemSlotArrayDestruct
       static Item sPool[300];                  // +0x2b0, Item ctor itemSlotClearReturnSelf, dtor itemSlotDtor
       Span all   = { 300, sPool };             // lbl_804CB750
       Span a     = { 100, sPool };             // lbl_804CB758
       Span b     = { 100, sPool + 100 };       // lbl_804CB760
       Span c     = { 100, sPool + 200 };       // lbl_804CB768
       Span bc    = { 200, sPool + 100 };       // lbl_804CB770

   Port caveats: sChainA/sChainB are the compiler's destructor-chain records
   (use real static objects instead); the local `ca` only fixes the order of
   the pooled statics; __register_global_object is called with object 0 for
   the second record exactly as the original does. */
#include "game/rE_800E5DE4/types.h"

struct Item { u8 b[0x28]; };
#if TARGET_PC
struct Arr16 { int n; FE10_P32(Item) p; Item a[16]; };
#else
struct Arr16 { int n; Item* p; Item a[16]; };
#endif
#if TARGET_PC
struct Span { int n; FE10_P32(Item) p; };
#else
struct Span { int n; Item* p; };
#endif

extern "C" {
void fn_8028BFD8(void*, void*, void*, u32, u32);   /* __construct_array */
void __register_global_object(void* o, void* dtor, void* chain);
void* memset(void*, int, u32);
void itemSlotClearReturnSelf(void*);
void itemSlotDtor(void*, int);
void convoyListDtor(void*, int);
void itemSlotArrayDestruct(void*, int);
extern Span lbl_804CB750;
extern Span lbl_804CB758;
extern Span lbl_804CB760;
extern Span lbl_804CB768;
extern Span lbl_804CB770;

#if TARGET_PC   /* the pooled statics are read elsewhere by their window symbols (save code:
                   lbl_803E9000 convoy-waiting list, lbl_803E9288 FGPT), so use those objects */
static u32 sChainA[4];      /* +0x000 */
extern Arr16 lbl_803E9000;  /* +0x010 */
extern u32 lbl_803E9288[3]; /* +0x298 */
static u32 sChainB[3];      /* +0x2a4 */
extern Item lbl_803E92A0[300]; /* +0x2b0 */
#define sObj lbl_803E9000
#define sObj2 lbl_803E9288
#define sPool lbl_803E92A0
#else
static u32 sChainA[4];      /* +0x000 */
static Arr16 sObj;          /* +0x010 */
static u32 sObj2[3];        /* +0x298 */
static u32 sChainB[3];      /* +0x2a4 */
static Item sPool[300];     /* +0x2b0 */
#endif

void convoyListsStaticInit(void) {
    void* ca = sChainA;
    sObj.n = 0x10;
    sObj.p = sObj.a;
    fn_8028BFD8(sObj.a, itemSlotClearReturnSelf, itemSlotDtor, 0x28, 0x10);
    __register_global_object(&sObj, convoyListDtor, ca);
    memset(sObj2, 0, 0xc);
    fn_8028BFD8(sPool, itemSlotClearReturnSelf, itemSlotDtor, 0x28, 300);
    __register_global_object(0, itemSlotArrayDestruct, sChainB);
    lbl_804CB750.n = 300;
    lbl_804CB750.p = sPool;
    lbl_804CB758.n = 100;
    lbl_804CB758.p = sPool;
    lbl_804CB760.n = 100;
    lbl_804CB760.p = sPool + 100;
    lbl_804CB768.n = 100;
    lbl_804CB768.p = sPool + 200;
    lbl_804CB770.n = 200;
    lbl_804CB770.p = sPool + 100;
}
}
