#include "game/names.h"
#include "game/rG_800A3D88/types.h"
extern "C" {
extern u8 lbl_80382930[];
extern u8 lbl_803829D8[];
struct P { void* vt; u8 pad[0x14]; u32 m18; u8 pad1c[0xF]; u8 m2b; };
void procHoldCountInc(P*);
void nodeTableForEachLive(void*);

struct Q { u8 pad[0x36]; s16 m36; };
void pauseNodeHoldAdd(P*);
void pauseProcInit(Q* p) { p->m36 = 0; nodeTableForEachLive(pauseNodeHoldAdd); }

extern int lbl_804CB6F4;
extern void* lbl_803E7260[6];
void fontLoadDefault(int);
#if TARGET_PC
FE10_PROTO void* textSourceSwap(p32arg);
#else
void* textSourceSwap(int);
#endif
void* fontCurrentGet();
void fontDefaultLoadOnce() {
    if (lbl_804CB6F4 == 0) {
        fontLoadDefault(0);
        textSourceSwap(0);
        lbl_803E7260[0] = fontCurrentGet();
        lbl_804CB6F4 = 1;
    }
}
}
extern "C" {
extern const f32 lbl_804CD5A0, lbl_804CD5D8, lbl_804CD5FC;
void tplLoadAndBind(void*, const char*);
void tplRelease(void*);
#if TARGET_PC
struct Hold { FE10_P32(void) p; void Set(const char* n) { tplLoadAndBind(this, n); } void Free() { tplRelease(this); } };
#else
struct Hold { void* p; void Set(const char* n) { tplLoadAndBind(this, n); } void Free() { tplRelease(this); } };
#endif
struct Res { 
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual char* v6();
  void* volatile p;
 void Load() { if (p == NULL) tplLoadAndBind((void*)&p, v6()); }
 void Unload() { if (p != NULL) tplRelease((void*)&p); }
};
extern u8 lbl_804CB6E0[8];
extern u8 lbl_804CB6E8[8];
extern Res* lbl_804CB6F0;
extern char* lbl_80382A20[6][2];
int widescreenFlagGet();
void filePreloadByName(const char*, int);
void* fn_80079150(int);
void* fontTplEntryClear(void*);
void gameFontLoad(void*, const char*, int, int);
void bufferHolderClear(void*);
#define RA ((Res*)lbl_804CB6E0)
#define RB ((Res*)lbl_804CB6E8)
void fontFilesPreload() {
    char** s = lbl_80382A20[1];
    int i;
    for (i = 1; i < 6; i++, s += 2) {
        filePreloadByName(s[widescreenFlagGet()], 0xC80);
    }
    filePreloadByName(RA->v6(), 0x400);
    filePreloadByName(RB->v6(), 0x400);
}


int escapeCodeLength(char* s) {
    if (s[0] != '#') return 0;
    switch (s[1]) {
    case 'A': case 'B': case 'C': case 'F': case 'G': case 'I': case 'R': case 'S': case 'X': case 'Y':
        return 4;
    case 'P':
        return 5;
    case '#': case 'D': case 'E': case 'K': case 'O': case 'c': case 'e': case 'i': case 'k': case 'o': case 's': case 'x': case 'y':
        return 2;
    default: return -1;
    }
}
#if TARGET_PC
struct S92 { u8 pad[0x30]; u8 m30; u8 p31[3]; s16 m34; u8 p36[2]; f32 m38; f32 m3c; u8 p40[8]; FE10_P32(void) m48; u8 m4c[8]; };
#else
struct S92 { u8 pad[0x30]; u8 m30; u8 p31[3]; s16 m34; u8 p36[2]; f32 m38; f32 m3c; u8 p40[8]; void* m48; u8 m4c[8]; };
#endif
int fn_8030585C(int,int,int,int,int);
void* heapAllocAlignedTail(int,int);
void DCInvalidateRange(void*,int);
void fn_80305A40(void*,void*,int,int,int,int,int,int);
void fn_80305C94(f32,f32,f32,void*,int,int,int,int,int);
#if TARGET_PC
FE10_PROTO void* procCreate(void*, p32arg);
#else
void* procCreate(void*,int);
#endif
extern u8 lbl_803829A0[];
void pauseCaptureBufferAlloc(S92* p) {
    int sz;
    p->m48 = 0;
    sz = fn_8030585C(0x260, 0x1C0, 4, 0, 0);
    if (p->m48 == 0) p->m48 = heapAllocAlignedTail(sz, 0x40);
    DCInvalidateRange(p->m48, sz);
    fn_80305A40(p->m4c, p->m48, 0x260, 0x1C0, 4, 0, 0, 0);
    fn_80305C94(lbl_804CD5A0, lbl_804CD5A0, lbl_804CD5A0, p->m4c, 0, 0, 0, 0, 0);
#if TARGET_PC
    *(u32*)((u8*)procCreate(lbl_803829A0, 6) + 0x54) = fe10_c32((const void*)(p));
#else
    *(S92**)((u8*)procCreate(lbl_803829A0, 6) + 0x54) = p;
#endif
    p->m38 = lbl_804CD5D8;
    p->m3c = lbl_804CD5FC;
    p->m34 = 0;
    p->m30 = 0;
}
#if TARGET_PC
struct V986 { void* vt; void* m4; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void a0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } };
#else
struct V986 { void* vt; void* m4; virtual void a0(); };
#endif
}
