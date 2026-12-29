#include "game/names.h"
/* Round 20 draft, NOT at a counted level (check_regs.py: other): pauseNodeHoldAdd. Self-contained, complete source. Instruction count ours 25 orig 26. What differs: same cause as screenFadeNodesCreate: the original forms the pool base lbl_80382930 once at entry and compares against addi r0,r5,0 / 0x80 / 0x70; also ends in b procHoldCountInc; blr (26 vs 25 instructions). */
#include "game/rG_800A3D88/types.h"
extern "C" {
extern u8 lbl_80382930[];
extern u8 lbl_803829D8[];
struct P { void* vt; u8 pad[0x14]; u32 m18; u8 pad1c[0xF]; u8 m2b; };
void procHoldCountInc(P*);
void nodeTableForEachLive(void*);

struct Q { u8 pad[0x36]; s16 m36; };
void pauseNodeHoldAdd(P*);
void pauseProcInit(Q* p);


extern int lbl_804CB6F4;
extern void* lbl_803E7260[6];
void fontLoadDefault(int);
void* textSourceSwap(int);
void* fontCurrentGet();
void fontDefaultLoadOnce();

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

void fontFilesPreload();

int escapeCodeLength(char* s);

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
void* procCreate(void*,int);
extern u8 lbl_803829A0[];
void pauseCaptureBufferAlloc(S92* p);

#if TARGET_PC
struct V986 { void* vt; void* m4; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void a0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } };
#else
struct V986 { void* vt; void* m4; virtual void a0(); };
#endif
}

#pragma use_lmw_stmw off
/* ---- from rG_800A3D88/wip/fn_800C9230.cpp ---- */
extern "C" {
// Near misses, see NOTES.md. Needs declarations from ../fn_800C9230.cpp.
void pauseNodeHoldAdd(P* p) {
    if (p->m2b == 0x7B) return;
    if (p->vt == lbl_803829D8) return;
    if (p->vt == lbl_80382930 + 0) return;
    if (p->vt == lbl_80382930 + 0x80) return;
    if (p->vt == lbl_80382930 + 0x70) return;
    if (p->m18 == 1) return;
    if (p->m18 == 7) return;
    procHoldCountInc(p);
}
}
