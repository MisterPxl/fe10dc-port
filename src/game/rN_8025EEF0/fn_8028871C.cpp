#include "game/names.h"
/* Result report: creation, one row per chapter */
#include "game/rN_8025EEF0/calls.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

struct RepRow { u8 id; u8 pad; s16 m2; int m4; };
#if TARGET_PC
struct Rep { FE10_P32(void) tex; FE10_P32(void) win; s16 m8; u8 padA[2]; RepRow rows[1]; };
#else
struct Rep { void* tex; void* win; s16 m8; u8 padA[2]; RepRow rows[1]; };
#endif
extern Rep* lbl_804CC0D4;
extern u8* lbl_804CC0D0;
extern char lbl_80373CF0[];
extern char lbl_804CA798[8];
extern u8 lbl_803CAB38[];
void* memset(void* p, int v, unsigned n);
int warRecordFirstFreeSlot(void* l);
void warRecordEntryGetFull(void* l, int i, void* a, void* b, void* c, void* d, void* e);
void* scrollbarCtor(void* p);
void scrollbarSetDepth(void* w, f32 v);
void scrollbarSetColour(void* w, C4* c);
void scrollbarArrowsReplace(void* w, int a);
C4* textColourGet(int i);
void pathBuildLanguage(const char* a, const char* b, char* out);

void resultReportInit(void* parent) {
    char name[0x60];
    int a24, a20, a1C, a18;
    C4 col;
    s16 a10, aE, aC, aA;
    u8 k9, k8;
    {
        lbl_804CC0D0 = (u8*)parent;
    }
#if TARGET_PC
    *(u32*)(lbl_804CC0D0 + 0x30) = fe10_c32((const void*)(heapAllocActive(0x29C, lbl_80373CF0 + 0x9F, 0)));
#else
    *(void**)(lbl_804CC0D0 + 0x30) = heapAllocActive(0x29C, lbl_80373CF0 + 0x9F, 0);
#endif
#if TARGET_PC
    memset(((void*)fe10_p32(*(u32*)(lbl_804CC0D0 + 0x30))), 0, 0x29C);
#else
    memset(*(void**)(lbl_804CC0D0 + 0x30), 0, 0x29C);
#endif
#if TARGET_PC
    lbl_804CC0D4 = ((Rep*)fe10_p32(*(u32*)(lbl_804CC0D0 + 0x30)));
#else
    lbl_804CC0D4 = *(Rep**)(lbl_804CC0D0 + 0x30);
#endif
    lbl_804CC0D4->m8 = 0;
    {
        int i;
        void* l = lbl_803CAB38 + 0x554;
        for (i = warRecordFirstFreeSlot(l) - 1; i >= 0; i--) {
            RepRow* r = &lbl_804CC0D4->rows[lbl_804CC0D4->m8];
            if (i == warRecordFirstFreeSlot(l) - 1) {
                warRecordEntryGetFull(l, i, &r->id, &a10, &a24, &r->m2, &r->m4);
                lbl_804CC0D4->m8++;
            } else {
                warRecordEntryGetFull(l, i, &k9, &a10, &a24, &aC, &a1C);
                warRecordEntryGetFull(l, i + 1, &k8, &aE, &a20, &aA, &a18);
                if (k9 != k8) {
                    warRecordEntryGetFull(l, i, &r->id, &a10, &a24, &r->m2, &r->m4);
                    lbl_804CC0D4->m8++;
                }
            }
        }
    }
    {
        void* w = heapAllocActive(0x2C, lbl_804CA798, 0);
        if (w != 0) {
            w = scrollbarCtor(w);
        }
        lbl_804CC0D4->win = w;
    }
    {
        void* w = lbl_804CC0D4->win;
        scrollbarSetDepth(w, 95.0f);
        col = *textColourGet(4);
        scrollbarSetColour(w, &col);
        scrollbarArrowsReplace(w, 1);
    }
    pathBuildLanguage(lbl_80373CF0 + 0x16, lbl_80373CF0 + 0x37, name);
    filePreloadByName(name, 0);
}

}
