#include "game/names.h"
/* Menus around the dictionary: creation, slot tables at lbl_80430740. */
#include "game/rN_8025EEF0/dict.h"

#pragma use_lmw_stmw on

extern "C" {

void* spriteCreateActive(void* script, void* parent);
void* heapAllocActive(int size, const char* name, int a);
void* memset(void* p, int v, unsigned n);
f32 easeValue(f32 a, f32 b, f32 t, f32 d, int mode);
void nodeUnblock(void* p);
void procScriptGotoState(void* p, int label);
int widescreenFlagGet(void);
void tplLoadAndBind(void* p, void* q);
void tplRelease(void* p);
void faceTplLoadForAspect(void* p);
void faceTplRelease(void* p);
void soundSfxStart(void* p, f32 v);
void* gameDataSettingsPtr(void* p);
void unitMoveToStateList(void* unit, int a);

extern u8 lbl_80391970[];
extern void* lbl_80391A10[][2];
extern u8 lbl_80391E28[];
extern u8 lbl_80391E38[];
extern u8 lbl_803CAB38[];
extern u8 lbl_803CA870[];
extern u8 lbl_80391AA8[];
extern u8 lbl_80391AD8[];

#if TARGET_PC
struct Slot { FE10_P32(void) unit; s16 a; s16 b; };
#else
struct Slot { void* unit; s16 a; s16 b; };
#endif
extern Slot lbl_80430740[3][20];

static inline BOOL dictCreate(void* parent) {
    if (lbl_804CC000 != 0) {
        return 0;
    }
    if ((lbl_804CC000 = (DictMenu*)spriteCreateActive(lbl_80391970, parent)) == 0) {
        return 0;
    }
    lbl_804CC000->m34 = (u8*)heapAllocActive(0x80, lbl_80372C90 + 0x26, 0);
    memset(lbl_804CC000->m34, 0, 0x80);
    lbl_804CC000->m38 = (u8*)heapAllocActive(0x8C, lbl_80372C90 + 0x26, 0);
    memset(lbl_804CC000->m38, 0, 0x8C);
    lbl_804CC004 = (DictState*)lbl_804CC000->m34;
    lbl_804CC008 = (DictState2*)lbl_804CC000->m38;
    return 1;
}

void dictionaryStartListView(void* parent) {
    if (dictCreate(parent)) {
        lbl_804CC000->state = 0;
    }
}

void dictionaryStartChartView(void* parent) {
    if (dictCreate(parent)) {
        lbl_804CC000->state = 1;
    }
}

struct FadeProc {
    u8 pad[0x30];
    s8 t;      /* 0x30 */
    u8 pad31[0x48 - 0x31];
    f32 a;     /* 0x48 */
    f32 b;     /* 0x4C */
};

void procUnitInfoHideStep(FadeProc* p) {
    p->a = easeValue(0.0f, 64.0f, p->t, 4.0f, 5);
    p->b = easeValue(1.0f, 0.0f, p->t, 4.0f, 5);
    if (++p->t > 4) {
        nodeUnblock(p);
    }
}

void procUnitInfoShowStep(FadeProc* p) {
    p->a = easeValue(64.0f, 0.0f, p->t, 4.0f, 5);
    p->b = easeValue(0.0f, 1.0f, p->t, 4.0f, 5);
    if (++p->t > 4) {
        nodeUnblock(p);
    }
}

struct SndProc { u8 pad[0x34]; u8 a[4]; u8 b[4]; };

void procUnitInfoLoad(SndProc* p) {
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    tplLoadAndBind(p->a, lbl_80391A10[lang][widescreenFlagGet()]);
    faceTplLoadForAspect(p->b);
}

void procUnitInfoEnd(SndProc* p) {
    if (*(int*)p->a != 0) {
        tplRelease(p->a);
    }
    if (*(int*)p->b != 0) {
        faceTplRelease(p->b);
    }
}

void divForceSelectSfxStart(void) { soundSfxStart(lbl_80391E28, 0.0f); }

void divForceReturnToSavedStep(u8* p) { procScriptGotoState(p, (u8)*(int*)(p + 0x58)); }

#if TARGET_PC
struct SlotMenu {
    u8 pad[0x40];
    FE10_P32(u8) m40;  FE10_P32(u8) m44;  /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s16 grp;  /* 0x4C */
    s16 idx;  /* 0x4E */
    s16 grp2; /* 0x50 */
    s16 idx2; /* 0x52 */
    s16 m54;  /* 0x54 */
    s16 m56;  /* 0x56 */
    int m58;  /* 0x58 */
};
#else
struct SlotMenu {
    u8 pad[0x40];
    u8* m40;  /* 0x40 */
    u8* m44;  /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s16 grp;  /* 0x4C */
    s16 idx;  /* 0x4E */
    s16 grp2; /* 0x50 */
    s16 idx2; /* 0x52 */
    s16 m54;  /* 0x54 */
    s16 m56;  /* 0x56 */
    int m58;  /* 0x58 */
};
#endif

void divForceSelectUnitAfterUnitList(SlotMenu* m) {
#if TARGET_PC
    void* want = ((void*)fe10_p32(*(u32*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x28)));
#else
    void* want = *(void**)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x28);
#endif
    int i;
    int g;
    Slot* row = lbl_80430740[0];
    for (g = 0; g < 3; g++, row += 20) {
        Slot* e = row;
        for (i = 0; i < 20; e++, i++) {
            if (want == e->unit) {
                m->grp = g;
                m->idx = i;
                goto done;
            }
        }
    }
done:
    m->m54 = -0x8000;
    m->m56 = -0x8000;
    switch (m->m58) {
    case 1:
#if TARGET_PC
        *(u32*)(m->m44 + 0x3C) = fe10_c32((const void*)(lbl_80430740[m->grp][m->idx].unit));
#else
        *(void**)(m->m44 + 0x3C) = lbl_80430740[m->grp][m->idx].unit;
#endif
        break;
    default:
#if TARGET_PC
        *(u32*)(m->m40 + 0x3C) = fe10_c32((const void*)(lbl_80430740[m->grp][m->idx].unit));
#else
        *(void**)(m->m40 + 0x3C) = lbl_80430740[m->grp][m->idx].unit;
#endif
        break;
    }
}

void divForceSelectUnitAfterInfo(SlotMenu* m) {
#if TARGET_PC
    void* want = ((void*)fe10_p32(*(u32*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x24)));
#else
    void* want = *(void**)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x24);
#endif
    int i;
    int g;
    Slot* row = lbl_80430740[0];
    for (g = 0; g < 3; g++, row += 20) {
        Slot* e = row;
        for (i = 0; i < 20; e++, i++) {
            if (want == e->unit) {
                m->grp = g;
                m->idx = i;
                goto done;
            }
        }
    }
done:
    m->m54 = -0x8000;
    m->m56 = -0x8000;
    switch (m->m58) {
    case 1:
#if TARGET_PC
        *(u32*)(m->m44 + 0x3C) = fe10_c32((const void*)(lbl_80430740[m->grp][m->idx].unit));
#else
        *(void**)(m->m44 + 0x3C) = lbl_80430740[m->grp][m->idx].unit;
#endif
        break;
    default:
#if TARGET_PC
        *(u32*)(m->m40 + 0x3C) = fe10_c32((const void*)(lbl_80430740[m->grp][m->idx].unit));
#else
        *(void**)(m->m40 + 0x3C) = lbl_80430740[m->grp][m->idx].unit;
#endif
        break;
    }
}

void divForceOpenUnitList(SlotMenu* m) {
    int i2;
    void* u;
    int i;
    Slot* e2;
    Slot* e;
    Slot* e3;
    int i3;

    for (i = 0, e = lbl_80430740[0]; i < 20 && e->unit != 0; e++, i++) {
        unitMoveToStateList(e->unit, 8);
    }
    for (i2 = 0, e2 = lbl_80430740[1]; i2 < 20 && e2->unit != 0; e2++, i2++) {
        unitMoveToStateList(e2->unit, 9);
    }
    for (i3 = 0, e3 = lbl_80430740[2]; i3 < 20 && e3->unit != 0; e3++, i3++) {
        unitMoveToStateList(e3->unit, 10);
    }
    u = lbl_80430740[m->grp][m->idx].unit;
#if TARGET_PC
    *(u32*)((u8*)spriteCreateActive(lbl_80391AD8, m) + 0x30) = fe10_c32((const void*)(u));
#else
    *(void**)((u8*)spriteCreateActive(lbl_80391AD8, m) + 0x30) = u;
#endif
}

void divForceOpenUnitInfo(SlotMenu* m) {
    int i2;
    void* u;
    int i;
    Slot* e2;
    Slot* e;
    Slot* e3;
    int i3;

    for (i = 0, e = lbl_80430740[0]; i < 20 && e->unit != 0; e++, i++) {
        unitMoveToStateList(e->unit, 8);
    }
    for (i2 = 0, e2 = lbl_80430740[1]; i2 < 20 && e2->unit != 0; e2++, i2++) {
        unitMoveToStateList(e2->unit, 9);
    }
    for (i3 = 0, e3 = lbl_80430740[2]; i3 < 20 && e3->unit != 0; e3++, i3++) {
        unitMoveToStateList(e3->unit, 10);
    }
    u = lbl_80430740[m->grp][m->idx].unit;
#if TARGET_PC
    *(u32*)((u8*)spriteCreateActive(lbl_80391AA8, m) + 0x30) = fe10_c32((const void*)(u));
#else
    *(void**)((u8*)spriteCreateActive(lbl_80391AA8, m) + 0x30) = u;
#endif
}

void divForceMenuClosedCheck(u8* p) {
    if (*(int*)(lbl_803CA870 + 0x18) != 0) {
        procScriptGotoState(p, 4);
    } else {
        p[0x4A] = 1;
    }
}

void divForceSlotClear(void* v) {
    Slot* s = (Slot*)v;
    s->unit = 0;
    s->b = 0;
    s->a = 0;
}

}
