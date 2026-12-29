#include "game/names.h"
/* tutorialMenuLoadFilesStep (load check): one branch differs. The original has "bne next; b end" on the second
   existence check, ours "beq end". Everything else, stack layout included, matches. */
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

#if TARGET_PC
typedef struct Names1 { FE10_P32(const char) a[5][6]; } Names1;
#else
typedef struct Names1 { const char* a[5][6]; } Names1;
#endif
#if TARGET_PC
typedef struct Names2 { FE10_P32(const char) a[6][2]; } Names2;
#else
typedef struct Names2 { const char* a[6][2]; } Names2;
#endif

typedef struct Lang {
    u8 pad[0x1BC8];
    u8 lang;
} Lang;

typedef struct Save {
    u8 pad[0x11];
    u8 x11;
} Save;

extern Names1 lbl_8036DA88;
extern Names2 lbl_8036DC60;
extern u8 lbl_803CAB38[];
extern Lang* saveSystemBlockAddress(void);
extern Save* gameDataSettingsPtr(void* p);
extern void filePreloadByName(const char* path, int a);
extern int widescreenFlagGet(void);
extern int fileTableIsReady(const char* path);
extern void* residentFileLoadLinked(const char* path);
extern void tplLoadAndBind(void* res, const char* path);
extern void nodeUnblock(void* p);

/* picture list and shared state */
struct E { E() {} char c; };

#if TARGET_PC
typedef struct LData {
    FE10_P32(void) res;  FE10_P32(void) x4;   /* 0x04 */
    u8 pad8[0x18 - 8];
    FE10_P32(void) x18;  /* 0x18 */
    int x1C;
    int x20;
    int x24;
    int x28;
    int x2C;
    u8 pad30[0x38 - 0x30];
    int x38;
    int x3C;
    int x40;
    int x44;
    int x48;
    int x4C;
    int x50;
    int x54;
    int x58;
    int x5C;
    int x60;
} LData;
#else
typedef struct LData {
    void* res;  /* 0x00 */
    void* x4;   /* 0x04 */
    u8 pad8[0x18 - 8];
    void* x18;  /* 0x18 */
    int x1C;
    int x20;
    int x24;
    int x28;
    int x2C;
    u8 pad30[0x38 - 0x30];
    int x38;
    int x3C;
    int x40;
    int x44;
    int x48;
    int x4C;
    int x50;
    int x54;
    int x58;
    int x5C;
    int x60;
} LData;
#endif

extern LData* lbl_804CB9BC;
extern void* lbl_804CB9B8;
extern int lbl_804CB9C0;
extern int lbl_804CB9C4;
extern int lbl_804CB9C8;
extern void listSortBySignedId(void* p, E e);
extern void listSortBySlotThenByte3(void* p, E e);
extern void listSortByByteAt3(void* p, E e);
extern void tutorialMenuInit(void);

static inline const char* Name1(void) {
    Names1 t = lbl_8036DA88;
    int lang = (s8)saveSystemBlockAddress()->lang;
    return t.a[gameDataSettingsPtr(lbl_803CAB38)->x11][lang];
}

static inline const char* Name2(void) {
    Names2 t = lbl_8036DC60;
    int w = widescreenFlagGet();
    return t.a[(s8)saveSystemBlockAddress()->lang][w];
}

void tutorialMenuLoadFilesStep(void) {
    if (!fileTableIsReady(Name1())) {
        return;
    }
    if (!fileTableIsReady(Name2())) {
    } else {
        lbl_804CB9BC->x4 = residentFileLoadLinked(Name1());
        tplLoadAndBind(lbl_804CB9BC, Name2());
        nodeUnblock(lbl_804CB9B8);
    }
}


}
