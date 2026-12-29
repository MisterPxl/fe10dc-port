#include "game/names.h"
#include "game/rN_8025EEF0/calls.h"
extern "C" {
extern char lbl_803932EC[];
extern void* lbl_804CC0F0;
void* fn_8029C7D8(void);
void fn_8029D3E8(void*,int,int);
void fn_8030D688(int);
void procChildCountInc(void* proc);
void soundFadeTablesBegin(f32 v);
void soundFxBus0ValuesGet(void* p);
void soundFxBus0Clear(f32 v);
void soundFxBus1ValuesGet(void* p);
void soundFxBus1Clear(f32 v);
u32 fn_8030585C(int w, int h, int a, int b, int c);
void* heapAllocAlignedTail(u32 size, int align);
void DCInvalidateRange(void* p, u32 n);
void fn_80305A40(void* o, void* p, int w, int h, int a, int b, int c, int d);
void fn_80305C94(void* o, int a, int b, int c, int d, int e, f32 x, f32 y, f32 z);


struct TvTex { u8 d[0x20]; };
// The original 0x60-byte block starts at lbl_80430CE0.
// Keep the texture and the two state areas as separately pooled statics.
static TvTex tex;
static u8 stateA[0x2c];
static u8 stateC[0x14];
void homeButtonMenuEnter(void) {
    int i;
    u32 size;
    soundFadeTablesBegin(250.0f);
    soundFxBus0ValuesGet(stateA);
    soundFxBus0Clear(250.0f);
    soundFxBus1ValuesGet(stateC);
    soundFxBus1Clear(250.0f);
    fn_8029D3E8(fn_8029C7D8(), 2, 0xFA);
    {
        int proc = nodeTableFindByName(lbl_803932EC);
        if (proc != 0) {
#if TARGET_PC
            procChildCountInc(fe10_p32(proc));
#else
            procChildCountInc((void*)proc);
#endif
        }
    }
    for (i = 0; i < 4; i++) {
        fn_8030D688(i);
    }
    size = fn_8030585C(0x260, 0x1C0, 4, 0, 0);
    if (lbl_804CC0F0 == 0) {
        lbl_804CC0F0 = heapAllocAlignedTail(size, 0x40);
    }
    DCInvalidateRange(lbl_804CC0F0, size);
    fn_80305A40(&tex, lbl_804CC0F0, 0x260, 0x1C0, 4, 0, 0, 0);
    fn_80305C94(&tex, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
}



}
