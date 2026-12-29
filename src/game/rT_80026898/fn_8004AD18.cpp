#include "game/names.h"
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
struct Cmd;
#if TARGET_PC
class CmdObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void vC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    u8 test(int a0) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x24, a0); }
};
#else
class CmdObj {
public:
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual u8 test(int);
};
#endif
extern "C" {
extern GameState lbl_803CAB38;
extern u8 lbl_803E9000[];
extern u8 lbl_8041EB20[];
extern Unit* lbl_804CB3D8;
extern Unit* lbl_804CB3E0;
#if TARGET_PC
extern FE10_P32(void) lbl_804CB3E8; /* 32-bit slot; the item bytes b4/b5 follow at +4 */
#else
extern void* lbl_804CB3E8;
#endif
extern u8 lbl_804CB3EC;
extern u8 lbl_804CB3ED;
extern Slot lbl_803CAAE0;
extern char lbl_803CAA20[];
extern char lbl_803CAA2C[];
extern CmdObj* lbl_8037B2FC[];
extern char lbl_8037B428[];
extern char lbl_8037B490[];
extern char lbl_8037D268[];
extern char lbl_8037D274[];
extern char lbl_8037D294[];
extern char lbl_8037D2A0[];
extern void* lbl_804CA4D8;
extern void* lbl_804CA4EC;
u32 stringHash(const char*);
int fn_80291188(const char*, const char*);
void actionStateSet(CmdState*, int);
void menuNodeCreate(void*, void*, int);
int skillTableHasName(void*, void*);
void moveSessionStartForUnitView(CmdState*, Unit*);
int unitHoldsTransformItem(Unit*);
void unitResetTransformGauge(Unit*);
void nodeDestroy(void*);
void muTransformSpawn(Unit*, void*);
void unitSwapToAlternateClass(Unit*);
s8 unitEffectiveMovement(Unit*);
void cursorPathShiftEntriesThunk(int);
void getItemPlayerNotice(Slot*, void*, Unit*);
void getItemEnemyNotice(Slot*, void*, Unit*);
int gameDataHasConvoy(void*);
void* convoyListForCurrentArmy(void);
void itemListStoreDiscardingCheapest(void*, Slot*);
void itemSlotClear(Slot*);
void unitCompactItems(Unit*);
s8 unitEquippedWeaponIndex(Unit*);
void unitEquipWeapon(Unit*, int);
int unitAddItemAndEquip(Unit*, Slot*);
void itemSlotAssign(Slot*, Slot*);
void* spriteCreateActive(void*, void*);
void skillTableRemoveKey(void*, void*);
void* skillGetItem(void*);
void itemSlotClearReturnSelf(Item*);
void itemSlotInit(Item*, void*);
void itemSlotCopyFull(Item*, Item*);
struct Slot;
void itemSlotDtor(Item*, int);
void skillTableStoreEntry(void*, void*);
u8 skillTableCountRestricted(void*);
int unitSkillCapacityMax(Unit*);
int skillTableCapacityUsed(void*);
void getSkillNotice(void*, void*, Unit*);
void skillTableCompact(void*);
void procScriptGotoState(void*, int);
int helpWindowIsOpen(void*);
#if TARGET_PC
FE10_PROTO char * skillGetName(void*);
#else
int skillGetName(void*);
#endif
int fn_80290D04(char*, int, const char*, ...);
void messageArgSetString(int, const char*);
void messageTextResolve(const char*);
#if TARGET_PC
FE10_PROTO char * itemSlotNameText(Slot*);
#else
int itemSlotNameText(Slot*);
#endif

static inline int flagFind(GameState* t, const char* name) {
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline bool flagTestBit(GameState* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}
static inline bool flagGetBit(GameState* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}
static inline bool flagGet(GameState* t, const char* name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}
static inline bool flagExists(GameState* t, const char* name) {
    if (flagFind(t, name) >= 0 && flagGet(t, name)) {
        return true;
    }
    return false;
}

static inline Slot* getSlot(int i) {
    if (i == 7) {
        return &lbl_803CAAE0;
    }
    return &lbl_804CB3D8->items[i];
}

#define LOCKED(p) ((p)->data && (p)->f40)


#if TARGET_PC
struct ItemRef {
    FE10_P32(void) a;
    u8 b;
    u8 c;
};
#else
struct ItemRef {
    void* a;
    u8 b;
    u8 c;
};
#endif


void unitItemAddWithFlags(Unit* u, Slot* s, void* proc) {
    Slot* p;
    s->f80 = 0;
    s->f40 = 0;
    s->f08 = 0;
    s->f04 = 0;
    if (u->f4[8] == 1) {
        int i; p = u->items;
        for (i = 0; i < 7; i++, p++) if (LOCKED(p)) goto skip;
        s->f40 = 1;
    }

skip:
    if (unitAddItemAndEquip(u, s)) {
        if (u->f4[8] != 1) {
            getItemPlayerNotice(s, proc, u);
        } else {
            getItemEnemyNotice(s, proc, u);
        }
    } else {
        switch (u->f4[8]) {
        case 0:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
            lbl_804CB3D8 = u;
            itemSlotAssign(&lbl_803CAAE0, s);
            spriteCreateActive(lbl_8037B428, proc);
            break;
        }
    }
}



static inline SkillEnt* At(Unit* u, int i) { return &u->skills[i]; }
static inline SkillEnt* At2(Unit* u, int i) { return (SkillEnt*)(u->x12c + i * 8); }
void skillTableLearnWithPopup(Unit* u, void* proc) {
    SkillEnt* e;
    u8* d;
    int f;
    int i;
    if (u == 0) return;
    if (skillTableCountRestricted(u->x12c) <= 6 && unitSkillCapacityMax(u) - skillTableCapacityUsed(u->x12c) >= 0) {
        skillTableCompact(u->x12c);
        return;
    }
    f = 0;
for (i = 0; i < 18; i++) { e = At2(u, i); if (e && (d = e->d) && d[0x1f] && !(e->b5 & 1)) { f = 1; break; } }

    if (f) {
        lbl_804CB3E0 = u;
        lbl_804CB3E8 = 0;
        procScriptGotoState(spriteCreateActive(lbl_8037B490, proc), 10);
    } else {
        skillTableCompact(u->x12c);
    }
}
}
