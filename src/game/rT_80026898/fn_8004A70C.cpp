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
FE10_PROTO p32ret skillGetName(void*);
#else
int skillGetName(void*);
#endif
int fn_80290D04(char*, int, const char*, ...);
void messageArgSetString(int, const char*);
#if TARGET_PC
const char* messageTextResolve(const char*);
#else
void messageTextResolve(const char*);
#endif
#if TARGET_PC
FE10_PROTO p32ret itemSlotNameText(Slot*);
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

int gameFlagNameIsSet(const char* name) {
    return flagExists(&lbl_803CAB38, name);
}

void commandMenuOpenByUnitFlag(void* proc) {
    actionStateSet(&lbl_803CA870, 0);
    if (lbl_803CA870.unit->f10c & 1) {
        menuNodeCreate(lbl_803CAA2C, proc, 0);
    } else {
        menuNodeCreate(lbl_803CAA20, proc, 0);
    }
}

int commandMenuAvailabilityCheck(void) {
    Unit* u = lbl_803CA870.unit;
    int r;
    CmdObj** c;
    if (u == 0) return 0;
    if (!(u->f10c & 1)) return 0;
    if (skillTableHasName(u->x12c, lbl_804CA4D8) == 0) return 0;
    moveSessionStartForUnitView(&lbl_803CA870, u);
    r = 0;
#if TARGET_PC   /* lbl_8037B2FC: Wii-layout item table (wii_data.txt), 32-bit slots */
    (void)c;
    for (u32* w = (u32*)lbl_8037B2FC; *w; w++) {
        if (((CmdObj*)fe10_p32(*w))->test(0) == 0) {
            r = 1;
            break;
        }
    }
#else
    for (c = lbl_8037B2FC; *c; c++) {
        if ((*c)->test(0) == 0) {
            r = 1;
            break;
        }
    }
#endif
    return r;
}

void unitTransformStartOrResetGauge(void* proc) {
    u8 m = 0;
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4EC)) m |= 1;
    if (unitHoldsTransformItem(lbl_803CA870.unit)) m |= 2;
    switch (m) {
    case 3:
        unitResetTransformGauge(lbl_803CA870.unit);
        nodeDestroy(proc);
        break;
    case 0:
    case 1:
    case 2:
    default:
        muTransformSpawn(lbl_803CA870.unit, proc);
        break;
    }
}

void unitSwapClassAndRefreshMovement(void) {
    unitSwapToAlternateClass(lbl_803CA870.unit);
    cursorPathShiftEntriesThunk(unitEffectiveMovement(lbl_803CA870.unit));
}

void getItemNoticeOpen(void* proc) {
    getItemPlayerNotice(&lbl_803CAAE0, proc, lbl_804CB3D8);
}

static inline Slot* getSlot(int i) {
    if (i == 7) {
        return &lbl_803CAAE0;
    }
    return &lbl_804CB3D8->items[i];
}

void itemSendToConvoyFromSlot(void) {
    if ((s8)lbl_803CA870.item == 7) {
        if (gameDataHasConvoy(&lbl_803CAB38)) {
            itemListStoreDiscardingCheapest(convoyListForCurrentArmy(), &lbl_803CAAE0);
        }
    } else {
        Slot* s = getSlot((s8)lbl_803CA870.item);
        if (gameDataHasConvoy(&lbl_803CAB38)) {
            itemListStoreDiscardingCheapest(convoyListForCurrentArmy(), s);
        }
        itemSlotClear(s);
        unitCompactItems(lbl_804CB3D8);
        if (unitEquippedWeaponIndex(lbl_804CB3D8) < 0) {
            unitEquipWeapon(lbl_804CB3D8, -1);
        }
        unitAddItemAndEquip(lbl_804CB3D8, &lbl_803CAAE0);
    }
}

#define LOCKED(p) ((p)->data && (p)->f40)


void itemListStoreDiscardingCheapestFlagged(Slot* s) {
    s->f80 = 0;
    s->f40 = 0;
    s->f08 = 0;
    s->f04 = 0;
    itemListStoreDiscardingCheapest(lbl_803E9000, s);
}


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

void skillTableStoreIfRoom(
#if TARGET_PC
Unit* u, ItemRef sv, void* proc
#else
Unit* u, ItemRef* s, void* proc
#endif
) {
#if TARGET_PC
    ItemRef* s = &sv;
#endif
    if (u == 0 || s->a == 0) return;
    skillTableStoreEntry(u->x12c, s);
    if (skillTableCountRestricted(u->x12c) <= 6 && unitSkillCapacityMax(u) - skillTableCapacityUsed(u->x12c) >= 0) {
        getSkillNotice(s, proc, u);
        skillTableCompact(u->x12c);
    } else {
        lbl_804CB3E0 = u;
        ((ItemRef*)&lbl_804CB3E8)->a = s->a;
        ((ItemRef*)&lbl_804CB3E8)->b = s->b;
        ((ItemRef*)&lbl_804CB3E8)->c = s->c;
        spriteCreateActive(lbl_8037B490, proc);
    }
}


int dropSkillMenuSlot20BackCode(void) {
    return helpWindowIsOpen(lbl_8041EB20) ? 0x40 : 0x10;
}

#if TARGET_PC   /* a window title: the text is read from the returned pointer */
const char* dropSkillConfirmSlot08CaptionBuild(void) {
#else
void dropSkillConfirmSlot08CaptionBuild(void) {
#endif
    char buf[0x40];
    int n = skillGetName(lbl_804CB3E8);
#if TARGET_PC
    fn_80290D04(buf, 0x40, lbl_8037D274, ((u8*)lbl_804CB3E8)[0x1f] - 1, (const char*)fe10_p32((u32)(n)));
#else
    fn_80290D04(buf, 0x40, lbl_8037D274, ((u8*)lbl_804CB3E8)[0x1f] - 1, n);
#endif
    buf[0x3f] = 0;
    messageArgSetString(0, buf);
#if TARGET_PC
    return messageTextResolve(lbl_8037D268);
#else
    messageTextResolve(lbl_8037D268);
#endif
}

int inventoryFullMenuSlot20BackCode(void) {
    return helpWindowIsOpen(lbl_8041EB20) ? 0x40 : 0x10;
}

#if TARGET_PC
const char* inventoryFullConfirmSlot08CaptionBuild(void) {
#else
void inventoryFullConfirmSlot08CaptionBuild(void) {
#endif
    char buf[0x40];
    Slot* s = getSlot((s8)lbl_803CA870.item);
    u16 m = s->data ? *(u16*)(s->data + 0x16) : 0;
    int n = itemSlotNameText(s);
#if TARGET_PC
    fn_80290D04(buf, 0x40, lbl_8037D2A0, (u8)m + 0x80, (const char*)fe10_p32((u32)(n)));
#else
    fn_80290D04(buf, 0x40, lbl_8037D2A0, (u8)m + 0x80, n);
#endif
    buf[0x3f] = 0;
    messageArgSetString(0, buf);
#if TARGET_PC
    return messageTextResolve(lbl_8037D294);
#else
    messageTextResolve(lbl_8037D294);
#endif
}
}
