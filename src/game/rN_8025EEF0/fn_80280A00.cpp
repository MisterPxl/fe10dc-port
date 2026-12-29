#include "game/names.h"
/* Screen bars (lbl_804CC0A8 state), save-confirm dialog, game reset screen. */
#define RN_FLAGS_PLAIN
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

f32 easeValue(f32 a, f32 b, f32 t, f32 d, int mode);
void* memset(void* p, int v, unsigned n);
extern u8* lbl_804CC0AC;

struct Bars {
    s16 m0, m2, m4, m6, m8, mA, mC, mE, m10, m12, m14, m16, m18, m1A, m1C;
};
extern Bars* lbl_804CC0A8;
extern char lbl_803738BC[];

extern u8 lbl_80392C18[];
extern const char* lbl_80392C58[][2];
extern const char* lbl_80392DC8[][2];
extern void* lbl_804CC0B0[2];
extern int lbl_804CC0C4;
#if TARGET_PC
extern const char* lbl_804CC0B8;   /* sound name (procSysMessWinStep reads it as a pointer) */
#else
extern int lbl_804CC0B8;
#endif
extern const char* lbl_804CC0BC;
extern const char* lbl_804CC0C0;
extern u8 lbl_804CC0C8;
extern s16 lbl_804CC0CA;
extern char lbl_80373AD0[];

extern char lbl_80373AA0[];
/* host: d is the sound name and b a second message id (pointers; the Wii drafts say int) */
#if TARGET_PC
void sysMessWinOpenConfirm(void* a, int c, const char* d, u8 g, void* parent, int mode)
#else
void sysMessWinOpenConfirm(void* a, int c, int d, u8 g, void* parent, int mode)
#endif
{
    const char* s = lbl_80373AA0 + 0x4D;
    if (mode == 1) {
        procCreate(lbl_80392C18, parent);
    } else {
        spriteCreateActive(lbl_80392C18, parent);
    }
    lbl_804CC0B0[0] = a;
    lbl_804CC0B0[1] = 0;
    lbl_804CC0C4 = c;
    lbl_804CC0B8 = d;
    lbl_804CC0BC = s;
    lbl_804CC0C0 = s;
    lbl_804CC0C8 = g;
    lbl_804CC0CA = mode;
}

#if TARGET_PC
void sysMessWinOpenWithSounds(void* a, const void* b, int c, const char* d, const char* e, const char* f, u8 g, void* parent, int mode)
#else
void sysMessWinOpenWithSounds(void* a, int b, int c, int d, const char* e, const char* f, u8 g, void* parent, int mode)
#endif
{
    if (mode == 1) {
        procCreate(lbl_80392C18, parent);
    } else {
        spriteCreateActive(lbl_80392C18, parent);
    }
    lbl_804CC0B0[0] = a;
    lbl_804CC0B0[1] = (void*)b;
    lbl_804CC0C4 = c;
    lbl_804CC0B8 = d;
    lbl_804CC0BC = e;
    lbl_804CC0C0 = f;
    lbl_804CC0C8 = g;
    lbl_804CC0CA = mode;
}

void unitRankingSheetWait(void* p) {
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    if (fileTableIsReady(lbl_80392C58[lang][widescreenFlagGet()]) != 0) {
        nodeUnblock(p);
    }
}

void staffRollSheetWait(void* p) {
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    if (fileTableIsReady(lbl_80392DC8[lang][widescreenFlagGet()]) != 0) {
        nodeUnblock(p);
    }
}

#if TARGET_PC
class SndObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int isPlaying() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void stop(int a) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a); }
};
#else
class SndObj {
public:
    virtual void v08(); virtual void v0C();
    virtual int isPlaying();
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void stop(int a);
};
#endif
SndObj* soundBgmSlotGet(int a);

void procStaffRollDtor(u8* p) {
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(p + 0x84))) != 0)
#else
    if (*(void**)(p + 0x84) != 0)
#endif
    {
#if TARGET_PC
        residentFileReleaseRef(((void*)fe10_p32(*(u32*)(p + 0x84))));
#else
        residentFileReleaseRef(*(void**)(p + 0x84));
#endif
#if TARGET_PC
        *(u32*)(p + 0x84) = fe10_c32((const void*)(0));
#else
        *(void**)(p + 0x84) = 0;
#endif
    }
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(p + 0x88))) != 0)
#else
    if (*(void**)(p + 0x88) != 0)
#endif
    {
#if TARGET_PC
        residentFileReleaseRef(((void*)fe10_p32(*(u32*)(p + 0x88))));
#else
        residentFileReleaseRef(*(void**)(p + 0x88));
#endif
#if TARGET_PC
        *(u32*)(p + 0x88) = fe10_c32((const void*)(0));
#else
        *(void**)(p + 0x88) = 0;
#endif
    }
#if TARGET_PC
    sheetHandleRelease(((void*)fe10_p32(*(u32*)(p + 0x54))));
#else
    sheetHandleRelease(*(void**)(p + 0x54));
#endif
    SndObj* o = soundBgmSlotGet(0);
    if (o != 0 && o->isPlaying() != 0) {
        o->stop(1000);
    }
}

void staffRollEndDelayUpdate(u8* p) {
    if (*(s16*)(p + 0x68) > 0) {
        *(s16*)(p + 0x68) = (f32)*(s16*)(p + 0x68) - 16.666666f;
    } else {
        nodeUnblock(p);
    }
}

void staffRollStartDelayUpdate(u8* p) {
    if (*(s16*)(p + 0x60) > 0) {
        *(s16*)(p + 0x60) = (f32)*(s16*)(p + 0x60) - 16.666666f;
    } else {
        nodeUnblock(p);
    }
}

void fxDataLoadTables(void);
void fxEntityInit(void* p);
#if TARGET_PC
FE10_PROTO void* battleUnitRecordForUnit(p32arg, int b);
#else
void* battleUnitRecordForUnit(int a, int b);
#endif
void fxEntityLoad(void* p);
#if TARGET_PC
FE10_PROTO void fxEntityPaletteApplyForUnit(void* p, p32arg);
#else
void fxEntityPaletteApplyForUnit(void* p, int a);
#endif
#if TARGET_PC
FE10_PROTO void fxEntityFlagsFromSkills(void* p, p32arg);
FE10_PROTO void fxEntityHandEffectsSet(void* p, p32arg, int b);
#else
void fxEntityFlagsFromSkills(void* p, int a);
void fxEntityHandEffectsSet(void* p, int a, int b);
#endif
void fxEntityChildModelLoad(void* p, int a);
void fxEntityMotionStartByKey(void* p, const char* s, int a, u16 b);
extern char lbl_80373720[];

void unitModelPreviewLoad(u8* p) {
#if TARGET_PC
    void* u = ((void*)fe10_p32(*(u32*)(p + 0x78)));
#else
    void* u = *(void**)(p + 0x78);
#endif
    fxDataLoadTables();
    fxEntityInit(p);
    if (u == 0) {
        u = battleUnitRecordForUnit(*(int*)(p + 0x9C), 0);
    }
    if (u == 0) {
        nodeDestroy(p);
        return;
    }
#if TARGET_PC
    *(u32*)(p + 0x78) = fe10_c32((const void*)(u));
#else
    *(void**)(p + 0x78) = u;
#endif
    p[0x57] = 0;
    fxEntityLoad(p);
    fxEntityPaletteApplyForUnit(p, *(int*)(p + 0x9C));
    fxEntityFlagsFromSkills(p, *(int*)(p + 0x9C));
    fxEntityHandEffectsSet(p, *(int*)(p + 0xA0), 0);
    fxEntityChildModelLoad(p, -1);
    int v = 0xFFFF;
    fxEntityMotionStartByKey(p, lbl_80373720, -1, v);
}

void warRecordScrollUpdate(u8* p) {
    p[0x47]++;
    if ((lbl_804CB5B8->v34() & 0x4000) && p[0x31] != 0) {
        procScriptGotoState(p, 0);
    }
    if (p[0x30] == 1) {
        s16 v = *(s16*)(p + 0x44);
        *(s16*)(p + 0x44) = v - 1;
        if (v <= 0) {
            nodeUnblock(p);
        }
    } else if (*(s16*)(p + 0x3E) < 0x18 - *(u16*)(p + 0x48) * 0x4C) {
        p[0x30] = 1;
    }
}


extern u8 lbl_80392E00[];
struct Fade8A {
    u8 pad[0x32];
    s16 m32;
    f32 m34;
    u8 pad38;
    u8 m39;
    u8 pad3A[0x54 - 0x3A];
    int m54;
    s16 m58;
    u8 m5A;
    f32 m5C;
    u8 pad60[0x6A - 0x60];
    u8 m6A;
    u8 pad6B[0x78 - 0x6B];
    f32 m78;
    s16 m7C, m7E, m80, m82;
    int m84, m88;
};
void procStaffRollSpawn(void* parent) {
    Fade8A* f = (Fade8A*)spriteCreateActive(lbl_80392E00, parent);
    if (f != 0) {
        f->m32 = 0;
        f->m34 = 0.0f;
        f->m39 = 0;
        f->m54 = 0;
        f->m58 = 0;
        f->m5A = 0;
        f->m5C = 448.0f;
        f->m6A = 0;
        f->m78 = 0.0f;
        f->m7C = 0;
        f->m7E = 0;
        f->m80 = 0xFF;
        f->m82 = 0;
        f->m84 = 0;
        f->m88 = 0;
    }
}

extern u8 lbl_80430920[];
extern u8 lbl_80430D00[];
extern u8 lbl_80430D2C[];
extern u8 lbl_80430CE0[];
extern char lbl_803932EC[], lbl_803932FC[];
extern void* lbl_804CC0F0;
int fn_80348D78(void);
void systemButtonRequestSet(int a);
void soundFadeTablesEnd(f32 v);
#if TARGET_PC
FE10_PROTO void soundReverbHiDpl2Setup(ptr32<const void>);
FE10_PROTO void soundChorusSetup(ptr32<const void>);
#else
void soundReverbHiDpl2Setup(void* p);
void soundChorusSetup(void* p);
#endif
void* fn_8029C7D8(void);
void fn_8029D3E8(void* a, int b, int c);
void fn_8030D66C(int i);
void fn_8030D688(int i);
void procChildCountDec(void* proc);
void procChildCountInc(void* proc);

void homeButtonMenuLeave(void) {
    switch (fn_80348D78()) {
    case 1:
        systemButtonRequestSet(0xFE);
        break;
    case 2:
        systemButtonRequestSet(0);
        break;
    default: {
        int i;
        soundFadeTablesEnd(250.0f);
        soundReverbHiDpl2Setup(lbl_80430D00);
        soundChorusSetup(lbl_80430D2C);
        fn_8029D3E8(fn_8029C7D8(), 2, 0);
        for (i = 0; i < 4; i++) {
            fn_8030D66C(i);
        }
        break;
    }
    }
    {
        int proc = nodeTableFindByName(lbl_803932FC);
        if (proc != 0) {
#if TARGET_PC
            procChildCountDec(fe10_p32(proc));
#else
            procChildCountDec((void*)proc);
#endif
        }
    }
    lbl_804CB700 &= ~0x100000;
}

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

extern u8 lbl_80392ED8[];
extern u8 lbl_80392F30[];
#if TARGET_PC
class PadV {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    u32 v24() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    u32 v2C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x2C); }
};
#else
class PadV {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20();
    virtual u32 v24();
    virtual void v28();
    virtual u32 v2C();
};
#endif
PadV* inputSlotAt(int i);

static inline BOOL procFound(void* c) { return procFindByScript(c) != 0; }

PadV* homeButtonFindPressedController(void) {
    PadV* found;
    int i;
    PadV* p;
    if (procFindByScript(lbl_80392F30) != 0) {
        return 0;
    }
    found = 0;
    if (!procFound(lbl_80392ED8)) {
        for (i = 0; i < 4; i++) {
            p = inputSlotAt(i);
            if ((p->v2C() & 0x10000) && (p->v24() & 0x10000)
                && (p->v2C() & ~0x30000) == 0 && (p->v24() & ~0x30000) == 0) {
                found = p;
                break;
            }
        }
    }
    return found;
}

void sysMessWinRequestClose(void) {
    if (procFound(lbl_80392C18)) {
        *(s16*)(lbl_80430920 + 0x14) = 0x12C;
        *(s16*)lbl_80430920 = 0;
        procScriptGotoState(procFindByScript(lbl_80392C18), 0xE7);
    }
}

void deadCountFadeInUpdate(void) {
    lbl_804CC0A8->m4 = easeValue(556.0f, 556.0f, lbl_804CC0A8->m12, 8.0f, 4);
    lbl_804CC0A8->m6 = easeValue(63.0f, 63.0f, lbl_804CC0A8->m12, 8.0f, 4);
    lbl_804CC0A8->m18 = easeValue(0.0f, 255.0f, lbl_804CC0A8->m12, 8.0f, 0);
    if (lbl_804CC0A8->m12 < 8) {
        lbl_804CC0A8->m12++;
    } else {
        nodeUnblock(lbl_804CC0AC);
    }
}

void deadCountFadeOutUpdate(void) {
    lbl_804CC0A8->m4 = easeValue(556.0f, 556.0f, lbl_804CC0A8->m12, 8.0f, 4);
    lbl_804CC0A8->m6 = easeValue(63.0f, 63.0f, lbl_804CC0A8->m12, 8.0f, 4);
    lbl_804CC0A8->m18 = easeValue(0.0f, 255.0f, lbl_804CC0A8->m12, 8.0f, 0);
    if (lbl_804CC0A8->m12 > 0) {
        lbl_804CC0A8->m12--;
    } else {
        nodeUnblock(lbl_804CC0AC);
    }
}

}
