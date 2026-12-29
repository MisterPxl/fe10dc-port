#include "game/names.h"
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
extern u8 lbl_804CB870, lbl_804CB871, lbl_804CB830;
extern s16 lbl_804CB872, lbl_804CB874;
extern u8* lbl_80413F00[];
extern u8 lbl_80413EA0[];
extern u8 lbl_803EC898[];
extern u8 lbl_804CA734;
extern char lbl_80369BA8[];
extern void DCFlushRange(void*, u32);
extern void wordFill8(void*, int, int);
extern void* heapAllocFileCacheMode(int, const char*, int);
extern void gameHeapFree(void*);
extern int mapSquareInBounds(void*, int, int);
extern void fn_80312D2C(void*, f32, f32, f32, f32, f32, f32, f32, f32);
extern void fn_803128AC(void*, f32, f32, f32);
extern void gModelBoneMatrixBuild(void*);
extern void fn_80312378(void*, void*, void*);
extern int gMaterialTevStageAlloc(void);
extern int gMaterialTexCoordAlloc(void);
extern int gMaterialTexMapAlloc(void);
extern int gMaterialTexMatrixAlloc(void);
extern void gfxLoadTextureObjectCached(void*, int);
extern void fn_80307F10(void*, int, int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerColorInputCached(int, int, int, int, int);
extern void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
extern void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);

void shadeBufferToTexture4bpp(u8* src);

int fogBufferRebuild(void) {
    if (lbl_804CB870 == 0) return 0;
    lbl_804CB871 = (u8)(lbl_804CB871 + 1) % 3;
    if (lbl_804CB830 == 0) {
        shadeBufferToTexture4bpp(0);
    } else {
        u8* b = (u8*)heapAllocFileCacheMode(-lbl_804CB874 * lbl_804CB872, lbl_80369BA8, 0);
        u32 c = (lbl_804CA734 << 8) + lbl_804CA734 + (lbl_804CA734 << 16) + (lbl_804CA734 << 24);
        switch (lbl_804CB830) {
        case 1:
        case 2:
        {
            int x;
            int y;
            u8* p;
            wordFill8(b, c, lbl_804CB874 * lbl_804CB872);
            p = b + lbl_804CB872;
            for (y = 1; y < lbl_804CB874 - 1; y++) {
                p++;
                for (x = 1; x < lbl_804CB872 - 1; x++, p++) {
                    if ((lbl_803EC898 + 0x200D)[(s8)(y - 1) * 0x40 + (s8)(x - 1)]) *p = 0xFF;
                }
                p++;
            }
            break;
        }
        case 3:
        {
            u8* p;
            int y;
            wordFill8(b, c, lbl_804CB874 * lbl_804CB872);
            p = b + lbl_804CB872;
            for (y = 1; y < lbl_804CB874 - 1; y++) {
                int x;
                p++;
                for (x = 1; x < lbl_804CB872 - 1; x++, p++) {
                    if (mapSquareInBounds(lbl_803EC898, (s8)(x - 1), (s8)(y - 1))) *p = 0xFF;
                }
                p++;
            }
            break;
        }
        }
        shadeBufferToTexture4bpp(b);
        gameHeapFree(b);
    }
    return 1;
}


void fogLayerRenderSetUp(void) {
    u8 trans[0x30];
    u8 proj[0x30];
    u8 mtx[0x30];
    int a, b, c, d;
    if (lbl_804CB830 == 0) return;
    fn_80312D2C(proj, 64.0f, -64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_803128AC(trans, -63.0f, -63.0f, 0.0f);
    gModelBoneMatrixBuild(mtx);
    fn_80312378(trans, mtx, mtx);
    fn_80312378(proj, mtx, mtx);
    a = gMaterialTevStageAlloc();
    b = gMaterialTexCoordAlloc();
    c = gMaterialTexMapAlloc();
    d = gMaterialTexMatrixAlloc();
    gfxLoadTextureObjectCached(lbl_80413EA0 + lbl_804CB871 * 0x20, c);
    fn_80307F10(mtx, d, 1);
    gfxSetTextureCoordGenCached(b, 1, 0, d);
    gfxSetCombinerOrderCached(a, b, c, 4);
    switch (lbl_804CB830) {
    case 1:
        gfxSetCombinerColorInputCached(a, 0xF, 0, 8, 0xF);
        gfxSetCombinerColorOpCached(a, 0, 0, 0, 1, 0);
        break;
    case 2:
        gfxSetCombinerColorInputCached(a, 0xC, 0xF, 8, 0);
        gfxSetCombinerColorOpCached(a, 0, 0, 0, 1, 0);
        break;
    case 3:
        gfxSetCombinerColorInputCached(a, 0xF, 0, 8, 0xF);
        gfxSetCombinerColorOpCached(a, 0, 0, 0, 1, 0);
        break;
    }
    gfxSetCombinerAlphaInputCached(a, 7, 7, 7, 0);
    gfxSetCombinerAlphaOpCached(a, 0, 0, 0, 1, 0);
}

void textureBuffersBlend(int k) {
    u8* a = lbl_80413F00[(lbl_804CB871 + 2) % 3];
    u8* b = lbl_80413F00[(lbl_804CB871 + 1) % 3];
    u8* d = lbl_80413F00[lbl_804CB871];
    int m = 0x80 - k;
    int i;
    for (i = 0; i < 0x80; i++) {
        int j;
        for (j = 0; j < 0x40; j++) {
            *d++ = ((*a & 0xF) * k + (*b & 0xF) * m >> 7) + (((*a & 0xF0) * k + (*b & 0xF0) * m >> 7) & 0xF0);
            a++;
            b++;
        }
    }
    DCFlushRange(lbl_80413F00[lbl_804CB871], 0x2000);
}

extern u8 lbl_803CAB38[];
extern char lbl_80369B30[];
extern void* gameDataCurrentChapterRecord(void*);
extern int fn_8024F7EC_(const char*);
extern s8 soundBgmFindByName(const char*);
#if TARGET_PC
extern const char* soundMapBgmSlotFind(void*, u8);
#else
extern int soundMapBgmSlotFind(void*, u8);
#endif
#if TARGET_PC
class Snd { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } };
#else
class Snd { public: virtual int v08(); virtual int v0C(); virtual int v10(); };
#endif
extern Snd* soundBgmSlotGet(int);
#if TARGET_PC
extern FE10_PROTO void soundBgmStartInSlot(int, p32arg, float);
#else
extern void soundBgmStartInSlot(f32, int, int);
#endif
extern void* effectNodeCreateByName(const char*, void*);
extern void effectSetSlotAlt(void*, int, void*);
extern void phaseEffectClearLink(void*);
#if TARGET_PC
struct PhaseP { u8 pad[0x30]; int x30, x34; f32 x38, x3c; int pad40; int x44, x48; FE10_P32(u8) x4c; };
#else
struct PhaseP { u8 pad[0x30]; int x30, x34; f32 x38, x3c; int pad40; int x44, x48; u8* x4c; };
#endif
void phaseBannerStep(PhaseP* p) {
    void* m = gameDataCurrentChapterRecord(lbl_803CAB38);
    const char* s;
    p->x30 = 0;
    p->x34 = 0;
    p->x38 = 0.0f;
    p->x3c = 0.0f;
    p->x44 = 0xF;
    p->x48 = 0x1E;
    if (soundBgmFindByName(lbl_80369B30 + 0x3F) == -1) {
#if TARGET_PC
        int k = (int)fe10_c32(soundMapBgmSlotFind(m, lbl_803CAB38[0x11]));   /* Wii address for soundBgmStartInSlot's p32arg */
#else
        int k = soundMapBgmSlotFind(m, lbl_803CAB38[0x11]);
#endif
        if (k) {
            int i;
            for (i = 1; i < 4; i++) {
                Snd* o = soundBgmSlotGet((s8)i);
                if (o == 0 || o->v10() == 0) {
#if TARGET_PC   /* the definition takes (int, name, float): MWCC passed the float in f1 */
                    soundBgmStartInSlot((s8)i, k, 0.0f);
#else
                    soundBgmStartInSlot(0.0f, (s8)i, k);
#endif
                    break;
                }
            }
        }
    }
    switch (lbl_803CAB38[0x11]) {
    case 0: s = lbl_80369B30; break;
    case 1: s = lbl_80369B30 + 0x10; break;
    case 2: s = lbl_80369B30 + 0x1F; break;
    case 3: s = lbl_80369B30 + 0x2E; break;
    default: s = 0; break;
    }
    p->x4c = (u8*)effectNodeCreateByName(s, p);
    if (p->x4c) {
        effectSetSlotAlt(p->x4c, 0, p);
#if TARGET_PC
        *(u32*)(((u8*)fe10_p32(*(u32*)(p->x4c + 0x30))) + 0xA0) = fe10_c32((const void*)((void*)phaseEffectClearLink));
#else
        *(void**)(*(u8**)(p->x4c + 0x30) + 0xA0) = (void*)phaseEffectClearLink;
#endif
    }
}

#if TARGET_PC
struct Unit10 { u8 pad0[0x33]; u8 x33; u8 pad34[0xEC-0x34]; FE10_P32(void) xec; u8 padf0[4]; FE10_P32(u8) xf4; u8 padf8[0x10C-0xF8]; u32 x10c; u8 pad110[0x3F0-0x110]; };
#else
struct Unit10 { u8 pad0[0x33]; u8 x33; u8 pad34[0xEC-0x34]; void* xec; u8 padf0[4]; u8* xf4; u8 padf8[0x10C-0xF8]; u32 x10c; u8 pad110[0x3F0-0x110]; };
#endif
extern Unit10* lbl_804CB810;
extern void nodeUnblock(void*);
extern f32 lerpFloat(f32, f32, f32, f32);
extern void unitModelSetAlpha(Unit10*, int);
extern void* memset(void*, int, u32);
extern u32 lbl_804CA730;
extern const u8 lbl_804CE140[2];
static inline Unit10* UnitAt(int i) {
    return i != 0 ? &lbl_804CB810[i - 1] : 0;
}
struct FadeP { u8 pad[0x60]; int x60; };
static inline void Mark(u8* on, u8* q) {
    while (*q != 0xFF) { on[*q] = 1; q++; }
}
void procUnitSightChangedUpdate(FadeP* p) {
    p->x60++;
    u8 list[2] = {1, 0xFF};
    u8 on[0xB];
    memset(on, (u8)lbl_804CA730, 0xB);
    Mark(on, list);
    {
        int i;
        for (i = 1; i <= 0xFE; i++) {
            Unit10* u = UnitAt((u8)i);
            if (u->xec && on[u->xf4[8]] && (u->x10c & 0x200)) {
                int a;
                if (u->x10c & 0x40) {
                    if (u->x33 == 0) continue;
                    a = lerpFloat(255.0f, 0.0f, 16.0f, p->x60);
                } else {
                    if ((s32)u->x33 == 0xFF) continue;
                    a = lerpFloat(0.0f, 255.0f, 16.0f, p->x60);
                }
                unitModelSetAlpha(u, a);
            }
        }
    }
    if (p->x60 == 0x10) nodeUnblock(p);
}
}
