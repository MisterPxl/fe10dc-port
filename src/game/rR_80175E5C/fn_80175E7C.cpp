#include "game/names.h"
/* Fades, wallpaper and text panel helpers (0x80175E7C..0x8017F3F0). */
#include "game/rR_80175E5C/types.h"
#if TARGET_PC
#define F(p, t, o) (*(fe10_field_t<t>*)((u8*)(p) + (o)))   /* pointer fields: 32-bit slots */
#else
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#endif

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
    int v0C(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); }
    int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); }
    int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); }
    int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); }
    int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); }
    int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); }
    int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); }
    int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
};
#else
class Pad {
public:
    virtual int v08(int);
    virtual int v0C(int);
    virtual int v10();
    virtual int v14();
    virtual int v18();
    virtual int v1C();
    virtual int v20();
    virtual int v24();
    virtual int v28();
    virtual int v2C();
    virtual int v30();
    virtual int v34();
    virtual int v38();
    virtual int v3C();
    virtual int v40();
    virtual int v44();
    virtual int v48();
};
#endif

extern "C" {
extern Pad* lbl_804CB5B8;
extern u8 lbl_803879F8[], lbl_80387A10[], lbl_80387A40[], lbl_80387AC8[], lbl_80387C60[];
extern char lbl_8036B4C8[];
void* procCreate(void*, void*);
void* spriteCreateActive(void*, void*);
void nodeUnblock(void*);
void procScriptGotoState(void*, int);
#if TARGET_PC
FE10_PROTO void nodeTableFirstResultForScript(void*, void*, p32arg);
#else
void nodeTableFirstResultForScript(void*, void*, int);
#endif
f32 gfxGetQuadCorner1Y();
int textWidthEscaped(const char*, int, f32);
void gfxSetQuadPos(f32, f32);
void gfxAppendText(const char*);
f64 fn_80295CF0(f64);
#if TARGET_PC
FE10_PROTO void procLeafChildEndCheck(void* p, ptr32<const void>);
#else
void procLeafChildEndCheck(void* p, void* arg);
#endif
void* heapAllocActive(int, const char*, int);
void gSceneCaptureTexturesSize(void*, int);
#if TARGET_PC
FE10_PROTO void gSceneCaptureBufferReserve(ptr32<const void>);
#else
void gSceneCaptureBufferReserve(void*, int);
#endif
f32 easeOutCurve(int, f32, f32, f32, f32);
void fn_80290DDC(char*, const char*, ...);
int gActorFindBoneByName(void*, const char*);
void trailRecordInit(void*, void*, const char*, const char*);
void* sheetLoadWithPalette(const char*, int);
void sheetHandleRelease(void*);
void nodeDestroy(void*);
void gameHeapFree(void*);
extern u8 lbl_804CA7C0, lbl_804CA7C1, lbl_804CA7C2, lbl_804CA7C3;



void textDrawAligned(int x, int y, int align, const char* s) {
    int w = textWidthEscaped(s, -1, gfxGetQuadCorner1Y());
    switch (align) {
    case 0:
        x -= w;
        break;
    case 2:
        x -= w / 2;
        break;
    case 1:
        break;
    }
    gfxSetQuadPos(x, y);
    gfxAppendText(s);
}

void
#if TARGET_PC
*
#endif
#if TARGET_PC
procAutoSpawn(uintptr_t v, void* parent) {
    /* callers pass the callback either as a 32-bit Wii address (scripts, FE10_PROTO) or as
       a host function pointer (prototypes with a pointer type): keep a 32-bit code handle */
    void* p = procCreate(lbl_803879F8, parent);
    F(p, int, 0x30) = v >> 32 ? fe10_c32((const void*)v) : (u32)v;
    return p;
}
#else
procAutoSpawn(int v, void* parent) {
    F(procCreate(lbl_803879F8, parent), int, 0x30) = v;
}
#endif

void
#if TARGET_PC
*
#endif
procDelaySpawn(int a, int b, int c, void* parent) {
    u8* p = (u8*)spriteCreateActive(lbl_80387A10, parent);
    F(p, int, 0x30) = a;
    F(p, int, 0x34) = b;
    F(p, int, 0x38) = c;
#if TARGET_PC
    return p;
#endif
}

#if TARGET_PC
void procTreeDtor(s8 *a) /* host: the running Proc* (process-script callback) */
#else
void procTreeDtor(int a)
#endif
{
    nodeTableFirstResultForScript(lbl_80387A40, procLeafChildEndCheck, a);
}



void procFrameWaitAnyKeyUpdate(u8* p) {
    if (lbl_804CB5B8->v48() & 0xFFF0) {
        nodeUnblock(p);
        return;
    }
    F(p, s16, 0x30) += 1;
    if (F(p, s16, 0x30) == F(p, s16, 0x32)) nodeUnblock(p);
}

void trailColourSet(
#if TARGET_PC   /* fe10_rgba: trivially copyable, so it travels in a register like the callers' GXColor (Color has a copy ctor and would be passed by address) */
u8* p, fe10_rgba c
#else
u8* p, const Color& c
#endif
) {
    u8 r = c.r;
    u8 g = c.g;
    u8 b = c.b;
    u8 a = c.a;
    p[0x38] = r;
    p[0x39] = g;
    p[0x3A] = b;
    p[0x3B] = a;
    p[0x3C] = r;
    p[0x3D] = g;
    p[0x3E] = b;
    p[0x3F] = a;
    const volatile u8* q = &c.r;
    if (q[0] < 0x80 && q[1] < 0x80 && q[2] < 0x80) {
        p[0x50] = (p[0x50] & 0xFE) | 2;
    } else {
        p[0x50] = (p[0x50] & ~2) | 1;
    }
}


#pragma use_lmw_stmw on
void* trailCreateFromBonePair(void* a, int b, int c, void* parent) {
    char buf0[0x10];
    char buf1[0x10];
    fn_80290DDC(buf0, lbl_8036B4C8 + 0x2A, b, c);
    fn_80290DDC(buf1, lbl_8036B4C8 + 0x2A, b, c + 1);
    if (gActorFindBoneByName(a, buf0) >= 0) gActorFindBoneByName(a, buf1);
    void* p = procCreate(lbl_80387AC8, parent);
    trailRecordInit(p, a, buf0, buf1);
    return p;
}
#pragma use_lmw_stmw off

static inline void SetCol(u8* p, const Color& c) {
    p[0x1B] = c.r;
    p[0x1C] = c.g;
    p[0x1D] = c.b;
    p[0x1E] = c.a;
}


static inline void FreeTex(u8* t) {
    if (t != NULL) {
        if (F(t, int, 0x34) != 0) sheetHandleRelease(F(t, void*, 0x34));
        if (F(t, int, 0x30) != 0) {
            nodeDestroy(F(t, void*, 0x30));
            F(t, int, 0x30) = 0;
        }
        gameHeapFree(t);
    }
}

u8* scrollbarDtor(u8* p, int del) {
    if (p != NULL) {
        F(p, void*, 0x28) = lbl_80387C60;
        sheetHandleRelease(F(p, void*, 0));
        if (F(p, u8*, 0x20) != NULL) {
            FreeTex(F(p, u8*, 0x20));
            F(p, void*, 0x20) = NULL;
        }
        if (F(p, u8*, 0x24) != NULL) {
            FreeTex(F(p, u8*, 0x24));
            F(p, void*, 0x24) = NULL;
        }
        if (del > 0) gameHeapFree(p);
    }
    return p;
}

void scrollbarSetPageRows(u8* p, s16 v) {
    if (v < 0) v = F(p, s16, 0x12);
    if (v > F(p, s16, 0x12)) v = F(p, s16, 0x12);
    F(p, s16, 0x14) = v;
}

void scrollbarSetScrollRow(u8* p, int v) {
    int m = F(p, s16, 0x12) - F(p, s16, 0x14);
    if (v > m) v = m;
    F(p, s16, 0x16) = v;
}

void scrollbarSetColour(u8* p, const u8* c) {
    p[0x1B] = c[0];
    p[0x1C] = c[1];
    p[0x1D] = c[2];
    p[0x1E] = c[3];
}

void effectSetUniformSize(void*, f32);
void effectSetPosition(void*, f32, f32, f32, f32);
void effectSetAngleZOrRandom(void*, f32);
void effectUpdate(void*);
void effectDraw(void*);
#if TARGET_PC
FE10_PROTO void* effectNodeCreateByNameFlagged(const char*, p32arg);
#else
void* effectNodeCreateByNameFlagged(const char*, int);
#endif
extern u8 lbl_804CE4B8[4];
extern u8 lbl_804CE4C0[8];
extern char lbl_804CA440[8];



extern u8 lbl_803879E8[], lbl_80387B68[], lbl_80387BE8[];
extern u8 lbl_804CB8CA;
extern void* lbl_804CB8CC;
void* procFindChildByOwner(void*, void*);
void gSceneCaptureBufferReleaseDeferred();
void heapFreeAligned(void*);
void* gFogGetRecord();
#if TARGET_PC
FE10_PROTO void* gFogRecordSetColour(void*, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80010B8C(a0, a1) gFogRecordSetColour(a0, *(const fe10_rgba*)&(a1))  /* FE10_PROTO */
#else
void* gFogRecordSetColour(void*, const Color&);
#endif
void gFogApplyBackgroundColour(void*);
void* gLightAt(int);
void* gLightFindByKind(void*, int);
#if TARGET_PC
FE10_PROTO struct GLight * gLightAllocate(void*, int);
#else
int gLightAllocate(void*, int);
#endif
void gLightRelease(void* p, void* arg);
int strlen(const char*);
struct Elem { u8 b; };
void stringReplaceRange(void*, int, int, const char*, const char*, Elem);

void procDelayStep(u8* p) {
    int v = F(p, int, 0x38)--;
    if (v - 1 > 0) return;
    procScriptGotoState(p, 0x63);
}

void procTreeUpdate(u8* p) {
    if (F(p, int, 0x30) != 0) return;
    nodeUnblock(p);
}

void* procChildSpawn(void* parent) { return procCreate(lbl_803879E8, parent); }
void* procPostEffectFindByOwner(void* parent) { return procFindChildByOwner(lbl_80387B68, parent); }
void* procPointLightFindByOwner(void* parent) { return procFindChildByOwner(lbl_80387BE8, parent); }

void postEffectBuffersDestroy(void** p) {
    if (p != NULL && p != NULL) {
        if (*p != NULL) heapFreeAligned(*p);
        gameHeapFree(p);
    }
}

void waveWaterBuffersRelease(void* a) {
    if (gActorFindBoneByName(a, lbl_8036B4C8 + 0xC3) >= 0) {
        if ((s8)--lbl_804CB8CA == 0) {
            gSceneCaptureBufferReleaseDeferred();
            gameHeapFree(lbl_804CB8CC);
            lbl_804CB8CC = 0;
        }
    }
}

void procFogChangeDtor(u8* p) {
    Color c;
    void* o = gFogGetRecord();
    c.r = p[0x42];
    c.g = p[0x43];
    c.b = p[0x44];
    c.a = p[0x45];
    gFogApplyBackgroundColour(gFogRecordSetColour(o, c));
}


}
