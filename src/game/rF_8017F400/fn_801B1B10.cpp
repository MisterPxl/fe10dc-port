#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* picture list: open the selected picture, and mark it seen */
#if TARGET_PC
struct PInfo { s8 id; u8 pad[0xF]; FE10_BP32(const char) x10; FE10_BP32(const char) x14; };   /* picture list file: big-endian */
#else
struct PInfo { s8 id; u8 pad[0xF]; const char* x10; const char* x14; };
#endif
#if TARGET_PC
struct LNode { FE10_P32(LNode) prev; FE10_P32(LNode) next; FE10_P32(PInfo) val; };
#else
struct LNode { LNode* prev; LNode* next; PInfo* val; };
#endif
struct PList { u32 x0; LNode s; };
#if TARGET_PC
typedef struct LData { u8 pad[0x18]; FE10_P32(PList) list; u8 p1C[8]; int x24; u8 p28[4]; int x2C; u8 p30[8]; int x38; } LData;
#else
typedef struct LData { u8 pad[0x18]; PList* list; u8 p1C[8]; int x24; u8 p28[4]; int x2C; u8 p30[8]; int x38; } LData;
#endif
extern LData* lbl_804CB9BC;
extern void* lbl_804CB9B8;
extern int lbl_804CB9C0, lbl_804CB9C4, lbl_804CB9C8;
extern u8 lbl_803CAB38[];
extern char lbl_8036DCE0[];
extern void procScriptGotoState(void*, int);
extern void soundSfxStart(const char*, f32);
extern void* scriptVmGetCurrent(void);
#if TARGET_PC
extern FE10_PROTO void scriptVmPushWordAlt(void*, ptr32<const void>);
#else
extern void scriptVmPushWordAlt(void*, const char*);
#endif
extern void scriptVmLoadByName(void*, const char*);
extern void eventStartFromResident(const char*, void*);

static inline LNode* Adv(LNode* it, int n) {
    if (n >= 0) {
        for (int k = n; k > 0; k--) it = it->next;
    } else {
        for (int k = n; k < 0; k++) it = it->prev;
    }
    return it;
}
static inline u32 Lk(u32* w, u32 k) {
    while (k >= 32) { k -= 32; w++; }
    return *w & (1 << k);
}
void tutorialMenuSelectEntry(void) {
    LNode* it = Adv(lbl_804CB9BC->list->s.next, lbl_804CB9BC->x2C);
    if (Lk((u32*)(lbl_803CAB38 + 0xDC), it->val->id) == 0) {
        procScriptGotoState(lbl_804CB9B8, 1);
        soundSfxStart(lbl_8036DCE0 + 0xAB, 0.0f);
    } else if (it->val->x10 == 0 || it->val->x14 == 0) {
        procScriptGotoState(lbl_804CB9B8, 1);
        soundSfxStart(lbl_8036DCE0 + 0xAB, 0.0f);
    } else {
        lbl_804CB9C0 = lbl_804CB9BC->x24;
        lbl_804CB9C4 = lbl_804CB9BC->x2C;
        lbl_804CB9C8 = lbl_804CB9BC->x38;
        soundSfxStart(lbl_8036DCE0 + 0xB9, 0.0f);
    }
}
static inline void Bit(u32* w, u32 k) {
    while (k >= 32) { k -= 32; w++; }
    *w |= 1 << k;
}
void tutorialMenuStartSelected(void) {
    LNode* it = Adv(lbl_804CB9BC->list->s.next, lbl_804CB9BC->x2C);
    Bit((u32*)(lbl_803CAB38 + 0xF0), it->val->id);
#if TARGET_PC
    scriptVmPushWordAlt(scriptVmGetCurrent(), (const char*)it->val->x10);
    scriptVmPushWordAlt(scriptVmGetCurrent(), (const char*)it->val->x14);
#else
    scriptVmPushWordAlt(scriptVmGetCurrent(), it->val->x10);
    scriptVmPushWordAlt(scriptVmGetCurrent(), it->val->x14);
#endif
    scriptVmLoadByName(scriptVmGetCurrent(), lbl_8036DCE0 + 0x103);
    eventStartFromResident(lbl_8036DCE0 + 0x112, lbl_804CB9B8);
}
}
