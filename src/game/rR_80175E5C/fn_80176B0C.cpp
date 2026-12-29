#include "game/names.h"
/* Small leftovers: widget counter, palette refresh, null u64, position setter. */
#include "game/rR_80175E5C/types.h"
#if TARGET_PC
#define F(p, t, o) (*(fe10_field_t<t>*)((u8*)(p) + (o)))   /* pointer fields: 32-bit slots */
#else
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#endif
extern "C" {
extern u8 lbl_80387A40[];
void* procCreate(void*, void*);
void gLightRelease(void*, void*);
#if TARGET_PC
FE10_PROTO void numberReadoutDrawThunk(f32, f32, i32arg, int);
#else
void numberReadoutDrawThunk(f32, f32, void*, int);
#endif

void* procLeafSpawn(u8* o, void* parent) {
    void* p = procCreate(lbl_80387A40, parent);
    F(p, u8*, 0x30) = o;
    F(o, int, 0x30)++;
    return p;
}

unsigned long long savedTimestampGetStub() {
    return 0;
}

void procPointLightDtor(u8* p) {
    void* a = F(p, void*, 0x64);
    void* b;
    if (a != NULL && (b = F(p, void*, 0x68)) != NULL) {
        gLightRelease(a, b);
        if (p[0x54] != 0) {
            u8* q = F(p, u8*, 0x64);
            q[2] = p[0x59];
            q[3] = p[0x5A];
            q[4] = p[0x5B];
            q[5] = p[0x5C];
            u8* r = F(p, u8*, 0x6C);
            if (r != NULL) {
                r[4] = p[0x5D];
                r[5] = p[0x5E];
                r[6] = p[0x5F];
                r[7] = p[0x60];
            }
        }
    }
}

#if TARGET_PC   /* the third argument is the number to draw (rI unitParamRowDraw passes a difference) */
void unitParamNumberDraw(int x, int y, int p) {
    numberReadoutDrawThunk(x, y, p, 0);
}
#else
void unitParamNumberDraw(int x, int y, void* p) {
    numberReadoutDrawThunk(x, y, p, 0);
}
#endif
}
