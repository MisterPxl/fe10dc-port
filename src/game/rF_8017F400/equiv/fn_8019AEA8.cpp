#include "game/names.h"
/* functionally equal (check_regs: regs, 168 of 4243 words differ, registers only). File menu main state machine.
   Round 18: lbl_804CB944 (current slot) is a function-local static here: the original treats it as not aliasing
   G->st / G->x16 (load hoisted over the state store, lbz shared across the store), which only a local static reproduces.
   Strict check needs --symbol-map fileMenuUpdate.symbols.json. In a port make it one shared variable again. */
/* symcheck: (a) clean. The 8 flagged blocks were the local static lbl_804CB944$20 against the original's lbl_804CB944 (name map in fileMenuUpdate.symbols.json, now read by symcheck). All 8 uses of lbl_804CB944 in the original are inside this function, so a function-local static is probably what the original has. */
#include "game/rF_8017F400/types.h"
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "FM_SELECT"; p[1] = "FM_DECIDE"; p[2] = "FM_CANCEL"; p[3] = "FM_CHECK"; p[4] = "FM_REMAIN"; p[5] = "FM_SUSPEND"; p[6] = "FM_WIIMENU";
    p[7] = "%s%s  %s%s  %s%s"; p[8] = "%s%s  %s%s"; p[9] = "SFX_SYS_MISS1"; p[10] = "SFX_SYS_SELECT1"; p[11] = "SFX_SYS_CANCEL1"; p[12] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    p[13] = "FM_Q_INHERIT"; p[14] = "FM_Q_INHERIT2"; p[15] = "FM_EXP_INHERIT"; p[16] = "FM_ERR_COMPLETE_ZERO"; p[17] = "FM_Q_SURE_INHERIT"; p[18] = "FM_Q_SURE_INHERIT_SUSPEND"; p[19] = "FE8Data.bin"; p[20] = "FM_ERR_INHERIT"; p[21] = "FM_ERR_WRONG"; p[22] = "FM_ERR_N8192"; p[23] = "FM_ERR_BROKEN"; p[24] = "FM_ERR_IO"; p[25] = "FM_ERR_NOCARD"; p[26] = "FM_ERR_NOFILE_FE8";
    p[27] = "FM_ERR_CORRUPT"; p[28] = "FM_ERR_ECC_CRIT"; p[29] = "FM_Q_FEFILE_CREATE"; p[30] = "FM_CREATING"; p[31] = "FM_CREATE_END"; p[32] = "FM_ERR_CREATE"; p[33] = "FM_ERR_OVER_DATASIZE"; p[34] = "FM_ERR_OVER_FILENUM"; p[35] = "FM_Q_START_NO_SAVE"; p[36] = "FM_EXP_START"; p[37] = "FM_INTR_DELETING"; p[38] = "SFX_SYS_SAVE_ERROR1"; p[39] = "FM_ERR_SELETE_INTR"; p[40] = "FM_SAVING"; p[41] = "SFX_SYS_SAVE_OK1"; p[42] = "FM_ERR_SAVE"; p[43] = "FM_ERR_START"; p[44] = "FM_EXP_LOAD"; p[45] = "FM_Q_SURE_INTR_DELETE"; p[46] = "FM_ERR_DELETE_INTR"; p[47] = "FM_ERR_LOAD"; p[48] = "FM_EXP_INTR"; p[49] = "FM_INTRING"; p[50] = "FM_ERR_CONTINUE"; p[51] = "FM_EXP_SAVE"; p[52] = "FM_SAVE_COMP"; p[53] = "FM_Q_SURE_SAVE"; p[54] = "FM_Q_END_SAVE_COMP"; p[55] = "FM_EXP_COPY_SRC"; p[56] = "FM_EXP_COPY_DST"; p[57] = "FM_ERR_COPY"; p[58] = "FM_EXP_DELETE"; p[59] = "FM_Q_SURE_DELETE"; p[60] = "FM_DELETING"; p[61] = "SFX_SYS_SAVE_DELETE1"; p[62] = "FM_ERR_DELETE";
}
#if TARGET_PC
typedef struct FMG { u32 flags; int st; int x8; u8 padc[0x14-0xC]; u8 x14; s8 x15; s8 x16; s8 x17; s8 x18; u8 pad19[0x80-0x19]; FE10_P32(const char) msg; int x84; int x88; } FMG;
#else
typedef struct FMG { u32 flags; int st; int x8; u8 padc[0x14-0xC]; u8 x14; s8 x15; s8 x16; s8 x17; s8 x18; u8 pad19[0x80-0x19]; const char* msg; int x84; int x88; } FMG;
#endif
#if TARGET_PC
class Pad { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern Pad* lbl_804CB5B8;
extern FMG* lbl_804CB934;
extern void* lbl_804CB930;
extern int lbl_804CB928;
extern char lbl_804CB700[8];
#if TARGET_PC
FE10_PROTO extern u8 lbl_804CB778[];   /* the bank object; rP reads its first word as a host pointer */
#else
extern char lbl_804CB778[8];
#endif
extern u8 lbl_803CAB38[];
#define G lbl_804CB934
#define P lbl_804CB930
#define UP 0x800008
#define DN 0x400004
extern void fileMenuWorkReset(void);
extern void saveStartCheckSystemFile(void*);
extern int scriptFadeIsBlackHolding(void);
extern void fadeOverlayStartMapped(int, int);
extern int saveJobResultGet(void);
#if TARGET_PC
extern FE10_PROTO p32ret saveSystemGetIfValid(void);
#else
extern int saveSystemGetIfValid(void);
#endif
extern void saveStartLoadSystemFile(void*);
extern void* fileMenuTitleRecord(void);
extern void fileMenuTitleSetKind(void*, int);
extern void fileMenuTitleSlideIn(void*, int);
extern void fileMenuSetHelpMode(int);
extern void nodeUnblock(void*);
#if TARGET_PC
extern FE10_PROTO void sysMessWinOpenConfirm(const char*, int, const char*, int, void*, int);
#else
extern void sysMessWinOpenConfirm(const char*, int, const char*, int, void*, int);
#endif
extern void flagWordSet(void*, u32);
extern void saveStartEraseAll(void*);
extern void saveStartCheckFree(int, void*);
extern int fileMenuConfirmAnswerGet(void);
extern void saveStartFormat(void*);
extern int saveBlockCountConst(void);
extern void messageArgSetInt(int, int);
extern void soundSfxStart(const char*, f32);
extern void soundBgmStopAll(f32);
extern void fileMenuWaitSpawn(int, void*);
extern void systemButtonRequestSet(int);
extern void gameControllerSetWord60(int);
extern void procRankSeleWinSpawn(void*);
extern s16 fileMenuRankChoiceGet(void);
extern void newGameStateInit(void*, int, int, u8);
extern void* saveSystemBlockAddress(void);
extern void saveSystemDataInit(void*);
extern void* fileMenuCardRecord(int);
extern void* fileMenuSlotRecord(int);
extern void* fileMenuArrowRecord(int);
extern void fileMenuCardClearFlags(void*);
extern void fileMenuSlotFlagsClear(void*);
extern int saveCountSlotsWithFileA(void);
extern int saveCountSlotsWithFileB(void);
extern void fileMenuEntryInit(void*, int, int);
extern void fileMenuCardSlideSet(void*, s16, s16, int, int);
extern void fileMenuCardFadeIn(void*, int);
extern void fileMenuCardSetHighlight(void*, int);
extern void fileMenuArrowMoveBesideCard(void*, void*, int);
extern s16 fileMenuEntryKindGet(void*);
extern void fileMenuTitleSlideAway(void*, int);
extern s16 fileMenuEntryXGet(void*);
extern s16 fileMenuEntryYGet(void*);
extern void fileMenuCardFadeOut(void*, int);
extern void fileMenuBoxSlideSet(void*, int, int, int);
#if TARGET_PC
extern FE10_PROTO int saveFlagsAnyOfLow4(p32arg);
extern FE10_PROTO int saveFlagsATestBit(p32arg, int);
#else
extern int saveFlagsAnyOfLow4(int);
extern int saveFlagsATestBit(int, int);
#endif
extern void fileMenuSlotRecordFill(void*, int, int);
extern void fileMenuSlotSlideStart(void*, s16, s16, int, int);
extern void fileMenuSlotFadeIn(void*, int);
extern int fileMenuSlotHasData(void*);
extern void fileMenuBoxSetHighlight(void*, int);
extern void fileMenuBoxMoveBesideBox(void*, void*, int);
extern int saveSlotFileBLookupNone(void);
extern void saveStartEraseSuspend(int, void*);
extern void sysMessWinRequestClose(void);
extern void fileMenuSlotRecordRefresh(void*);
extern void procFmInheritSpawn(void*);
extern s16 fileMenuInheritResultGet(void);
extern void saveBufferFree(void*);
extern void saveStartWriteSlot(int, int, int, void*);
extern void fileMenuSlotStartFlash(void*, const char*);
extern void saveStartLoadSlotA(int, void*);
extern void gameControllerSetStartChapter(int);
#if TARGET_PC
extern FE10_PROTO int saveSystemLastSlotGet(p32arg);
extern FE10_PROTO void * saveSlotReadFileB(int);
#else
extern int saveSystemLastSlotGet(int);
extern int saveSlotReadFileB(int);
#endif
extern void* saveSlotReadFileA(int);
extern int saveFlagsBTestBit(void*, int);
extern int saveSlotPlaythroughCountGet(void*);
extern void* saveSlotBlockAt44(void*);
extern u8 saveSlotChapterGet(void*);
extern int saveCheckAlwaysFalse(u8);
extern int fileMenuSlotHasFileB(void*);
extern int saveFindFirstSlotWithFileB(void);
extern void saveStartLoadSuspend(int, void*);
extern void* saveGameBlockAddress(void);
extern int saveHeaderIsValid(void*);
#if TARGET_PC
extern FE10_PROTO p32ret gameDataSettingsPtr(void*);
#else
extern int gameDataSettingsPtr(void*);
#endif
extern int saveSlotGetByte11(int);
extern void saveHeaderInit(void*, int, u8, u8);
extern void saveStartWriteSlotA(int, void*);
extern void saveFlagsBSetBit(void*, int);
extern u8 gameStatePlaythroughCountGet(void*);
extern void gameStatePlaythroughCountSet(void*, u8);
extern void saveSystemSetAllUnlockBits(void*);
extern void fileMenuBuildPresetLabel(void*, int);
extern void saveStartCopySlotA(int, int, void*);
extern void saveStartEraseSlotA(int, void*);
extern s16 fileMenuBoxGetX(void*);
extern s16 fileMenuBoxGetY(void*);
extern void fileMenuSlotFadeOut(void*, int);

#define SND(s) soundSfxStart(s, 0.0f)
#define EXIT() nodeUnblock(P)
/* simple cursor over windows */
#define NAVW(F, LAST, old) \
    { old = G->F; \
    if ((trig & UP) || (held & UP)) { G->F--; if (G->F < 0) { if (held & UP) G->F = LAST; else G->F = 0; } } \
    if ((trig & DN) || (held & DN)) { G->F++; if (G->F > LAST) { if (held & DN) G->F = 0; else G->F = LAST; } } }
#define NAVL(F, PRED, old) \
    { old = G->F; \
    if ((trig & UP) || (held & UP)) { do { G->F--; if (G->F < 0) { if (held & UP) G->F = 5; else { G->F = old; break; } } } while (PRED(fileMenuSlotRecord(G->F))); } \
    if (trig & DN) { do { G->F++; if (G->F > 5) { if (held & DN) G->F = 0; else { G->F = old; break; } } } while (PRED(fileMenuSlotRecord(G->F))); } }
#define NAVL39(F, old) \
    { old = G->F; \
    if ((trig & UP) || (held & UP)) { do { G->F--; if (G->F < 0) { if (held & UP) G->F = 5; else { G->F = old; break; } } } while (fileMenuSlotHasFileB(fileMenuSlotRecord(G->F)) == 0); } \
    if (trig & DN) { do { G->F++; if (G->F > 5) { if (held & DN) G->F = 0; else { G->F = old; break; } } } while (fileMenuSlotHasFileB(fileMenuSlotRecord(G->F)) == 0); } }
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the slot under the mouse, rows of 0x38 from y 0x3e */
extern "C" int fe10_mouse_rows(int x0, int y0, int w, int rh, int vis, const float* m60);
extern "C" void fe10_mouse_menu_miss(void);
#define MSLOT(F, OK) \
    { int r_ = fe10_mouse_rows(0x38, 0x3e - 2, 0x205, 0x38, 6, 0); \
      if (r_ >= 0) { if (OK) G->F = r_; else fe10_mouse_menu_miss(); } }
#undef NAVW
#undef NAVL
#undef NAVL39
#define NAVW(F, LAST, old) \
    { old = G->F; \
    if ((trig & UP) || (held & UP)) { G->F--; if (G->F < 0) { if (held & UP) G->F = LAST; else G->F = 0; } } \
    if ((trig & DN) || (held & DN)) { G->F++; if (G->F > LAST) { if (held & DN) G->F = 0; else G->F = LAST; } } }
#define NAVWS(F, LAST, old) NAVW(F, LAST, old) MSLOT(F, 1)
/* the menu windows (Start Chapter, Copy File, ..., Extras): G->x18 of them, 0x38 apart from y 0xe6 - x18 * 0x1c */
#define NAVWW(F, LAST, old) NAVW(F, LAST, old) \
    { int r_ = fe10_mouse_rows(0x98, 0xe6 - G->x18 * 0x1c - 4, 300, 0x38, G->x18, 0); if (r_ >= 0) G->F = r_; }
#define NAVL(F, PRED, old) \
    { old = G->F; \
    if ((trig & UP) || (held & UP)) { do { G->F--; if (G->F < 0) { if (held & UP) G->F = 5; else { G->F = old; break; } } } while (PRED(fileMenuSlotRecord(G->F))); } \
    if (trig & DN) { do { G->F++; if (G->F > 5) { if (held & DN) G->F = 0; else { G->F = old; break; } } } while (PRED(fileMenuSlotRecord(G->F))); } \
    MSLOT(F, !PRED(fileMenuSlotRecord(r_))) }
#define NAVL39(F, old) \
    { old = G->F; \
    if ((trig & UP) || (held & UP)) { do { G->F--; if (G->F < 0) { if (held & UP) G->F = 5; else { G->F = old; break; } } } while (fileMenuSlotHasFileB(fileMenuSlotRecord(G->F)) == 0); } \
    if (trig & DN) { do { G->F++; if (G->F > 5) { if (held & DN) G->F = 0; else { G->F = old; break; } } } while (fileMenuSlotHasFileB(fileMenuSlotRecord(G->F)) == 0); } \
    MSLOT(F, fileMenuSlotHasFileB(fileMenuSlotRecord(r_)) != 0) }
#else
#define NAVWS NAVW
#define NAVWW NAVW
#endif
#define MOVEE(F, e, old) \
    if (old != G->F) { \
        e = fileMenuSlotRecord(G->F); fileMenuBoxMoveBesideBox(fileMenuArrowRecord(0), e, 4); \
        fileMenuBoxSetHighlight(fileMenuSlotRecord(old), 0); \
        fileMenuBoxSetHighlight(fileMenuSlotRecord(G->F), 1); \
        SND("SFX_SYS_CURSOR_WINDOW_MOVE1"); }
#define SELE(F, e) \
    fileMenuBoxSetHighlight(fileMenuSlotRecord(G->F), 1); \
    e = fileMenuSlotRecord(G->F); fileMenuBoxMoveBesideBox(fileMenuArrowRecord(0), e, 0);
#define NZ(x) (fileMenuSlotHasData(x) != 0)
#define EZ(x) (fileMenuSlotHasData(x) == 0)
#define SLIDEIN(i, k, y) \
    for (i = 0, k = 0x3e; i < 6; i++, k += 0x38) { \
        y = k; \
        if (i % 2 == 0) fileMenuSlotSlideStart(fileMenuSlotRecord(i), -0x3b0, y, 0, -1); else fileMenuSlotSlideStart(fileMenuSlotRecord(i), 0x420, y, 0, -1); \
        fileMenuSlotSlideStart(fileMenuSlotRecord(i), 0x38, y, 0x19, 4); \
        fileMenuSlotFadeIn(fileMenuSlotRecord(i), 0x24); \
    }

#define ErrSt(g,s,i) do { G->st = (s); fileMenuSlotRecordRefresh(fileMenuSlotRecord(lbl_804CB944)); } while (0)
void fileMenuUpdate(void) {
static int lbl_804CB944;
    u32 held = lbl_804CB5B8->v48();
    u32 trig = lbl_804CB5B8->v3C();
    int A29;
int A27;
s16 S26;
int A28;
    switch (G->st) {
    case 0: {

        fileMenuWorkReset();
        saveStartCheckSystemFile(P);
        G->st = 0xa;
        G->msg = 0;
        break;
    }
    case 0xa: {

        if (scriptFadeIsBlackHolding()) fadeOverlayStartMapped(2, 0xfa);
        switch (saveJobResultGet()) {
        case 0:
            if (!saveSystemGetIfValid()) { saveStartLoadSystemFile(P); break; }
            switch (G->x14) {
            case 0: G->st = 0x7d0; break;
            case 1: case 2: G->st = 0x1b58; break;
            case 3: G->st = 0x1f40; break;
            case 4: G->st = 0x1388; break;
            case 5: G->st = 0xbb8; fileMenuTitleSetKind(fileMenuTitleRecord(), 1); break;
            }
            fileMenuSetHelpMode(1);
            break;
        case -0xc:
            switch (G->x14) {
            case 0: fadeOverlayStartMapped(2, 0xfa); G->st = 0x3e8; break;
            case 1: case 4: case 5: EXIT(); break;
            }
            break;
        case -3: saveStartCheckSystemFile(P); break;
        case -4: G->st = 0x64; break;
        case -5: case -0xf: case -0x100: G->st = 0xc8; break;
        }
        break;
    }
    case 0x64: {

        G->st = 0x6e;
        sysMessWinOpenConfirm("FM_ERR_CORRUPT", 0, 0, 1, P, 1);
        fileMenuSetHelpMode(0);
        flagWordSet(lbl_804CB700, 0x200100);
        break;
    }
    case 0x6e: {
 break;
    }
    case 0xc8: {
 G->st = 0xd2; saveStartEraseAll(P); break;
    }
    case 0xd2: {

        G->st = 0xdc;
        fileMenuSetHelpMode(0);
        sysMessWinOpenConfirm("FM_ERR_ECC_CRIT", 0, 0, 1, P, 0);
        break;
    }
    case 0xdc: {
 G->st = 0; break;
    }
    case 0x3e8: {
 fileMenuSetHelpMode(2); saveStartCheckFree(0, P); G->st = 0x3f2; break;
    }
    case 0x3f2: {int r_3f2;

        { r_3f2 = saveJobResultGet();
        if (r_3f2 & 5) { G->st = 0x4b0; break; }
        if (r_3f2 & 0xa) { G->st = 0x4e2; break; }
        G->st = 0x44c; }
        break;
    }
    case 0x44c: {
 sysMessWinOpenConfirm("FM_Q_FEFILE_CREATE", 0, "SFX_SYS_SELECT1", 0, P, 2); G->st = 0x456; break;
    }
    case 0x456: {

        if (fileMenuConfirmAnswerGet() == 1) {
            fileMenuSetHelpMode(0);
            sysMessWinOpenConfirm("FM_CREATING", 0, 0, 0, P, 1);
            saveStartFormat(P);
            G->st = 0x460;
        } else G->st = 0x578;
        break;
    }
    case 0x460: {

        if (saveJobResultGet() == 0) { sysMessWinOpenConfirm("FM_CREATE_END", 0, 0, 0, P, 0); G->st = 0; }
        else { sysMessWinOpenConfirm("FM_ERR_CREATE", 0, 0, 1, P, 1); G->st = 0x514; }
        break;
    }
    case 0x4b0: {

        messageArgSetInt(0, saveBlockCountConst());
        sysMessWinOpenConfirm("FM_ERR_OVER_DATASIZE", 0, 0, 1, P, 1);
        G->st = 0x514;
        break;
    }
    case 0x4e2: {
 sysMessWinOpenConfirm("FM_ERR_OVER_FILENUM", 0, 0, 1, P, 1); G->st = 0x514; break;
    }
    case 0x514: {
 G->st = 0x51e; fileMenuSetHelpMode(5); break;
    }
    case 0x51e: {

        if (held & 0x400) { G->st = 0x578; SND("SFX_SYS_SELECT1"); break; }
        if (held & 0x800) { G->st = 0x528; fadeOverlayStartMapped(3, 0xfa); soundBgmStopAll(250.0f); fileMenuWaitSpawn(0xf, P); }
        break;
    }
    case 0x528: {
 systemButtonRequestSet(0xfe); break;
    }
    case 0x578: {

        G->st = 0x582;
        fileMenuSetHelpMode(2);
        sysMessWinOpenConfirm("FM_Q_START_NO_SAVE", 1, "SFX_SYS_SELECT1", 0, P, 2);
        break;
    }
    case 0x582: {

        if (fileMenuConfirmAnswerGet() == 1) { G->st = 0x5dc; break; }
        fadeOverlayStartMapped(3, 0xfa); gameControllerSetWord60(0x1e); EXIT();
        break;
    }
    case 0x5dc: {
 procRankSeleWinSpawn(P); G->st = 0x5e6; break;
    }
    case 0x5e6: {

        if (fileMenuRankChoiceGet() == 3) G->st = 0x5fa; else G->st = 0x5f0;
        break;
    }
    case 0x5f0: {int d_5f0;

        { d_5f0 = 0;
        switch (fileMenuRankChoiceGet()) { case 0: d_5f0 = 0; break; case 1: d_5f0 = 1; break; case 2: d_5f0 = 2; break; }
        saveSystemGetIfValid();
        newGameStateInit(lbl_803CAB38, 1, d_5f0, 1);
        saveSystemDataInit(saveSystemBlockAddress());
        fadeOverlayStartMapped(3, 0xfa); gameControllerSetWord60(0x1d); EXIT(); }
        break;
    }
    case 0x5fa: {
 fadeOverlayStartMapped(3, 0xfa); gameControllerSetWord60(0x1e); EXIT(); break;
    }
    case 0x7d0: {int c_7d0;

        { A29; c_7d0;
        saveSystemGetIfValid();
        G->msg = 0;
        for (A29 = 0; A29 < 6; A29++) fileMenuCardClearFlags(fileMenuCardRecord(A29));
        for (A29 = 0; A29 < 6; A29++) fileMenuSlotFlagsClear(fileMenuSlotRecord(A29));
        A29 = 0;
        c_7d0 = saveCountSlotsWithFileA();
        if (saveCountSlotsWithFileB() > 0) { fileMenuEntryInit(fileMenuCardRecord(0), 0, 2); A29 = 1; }
        if (c_7d0 >= 1) { fileMenuEntryInit(fileMenuCardRecord(A29), A29, 1); A29++; }
        if (c_7d0 >= 1 && c_7d0 < 6) { fileMenuEntryInit(fileMenuCardRecord(A29), A29, 3); A29++; }
        if (c_7d0 >= 1) { fileMenuEntryInit(fileMenuCardRecord(A29), A29, 4); A29++; }
        if (c_7d0 < 6) { fileMenuEntryInit(fileMenuCardRecord(A29), A29, 0); A29++; }
        fileMenuEntryInit(fileMenuCardRecord(A29), A29, 5);
        G->x18 = A29 + 1;
        fileMenuTitleSetKind(fileMenuTitleRecord(), 0);
        fileMenuTitleSlideIn(fileMenuTitleRecord(), 0xf);
        for (A29 = 0, A27 = 0; A29 < G->x18; A27 += 0x38, A29++) {
            S26 = 0xe6 - G->x18 * 0x1c + A27;
            if (A29 % 2 == 0) fileMenuCardSlideSet(fileMenuCardRecord(A29), -0x15c, S26, 0, -1); else fileMenuCardSlideSet(fileMenuCardRecord(A29), 0x28c, S26, 0, -1);
            fileMenuCardSlideSet(fileMenuCardRecord(A29), 0x98, S26, 0xf, 4);
            fileMenuCardFadeIn(fileMenuCardRecord(A29), 0x18);
        }
        if (G->x15 < 0 || G->x15 >= G->x18) G->x15 = 0;
        G->st = 0x7da;
        G->x8 = 0;
        fileMenuWaitSpawn(0xf, P); }
        break;
    }
    case 0x7da: {void* w_7da;

        fileMenuCardSetHighlight(fileMenuCardRecord(G->x15), 1);
        { w_7da = fileMenuCardRecord(G->x15); fileMenuArrowMoveBesideCard(fileMenuArrowRecord(0), w_7da, 0); }
        fileMenuSetHelpMode(1);
        G->st = 0x7e4;
        break;
    }
    case 0x7e4: {u32 a_7e4; s16 x_7e4; s16 y_7e4; int old_7e4; void* w_7e4;

        { a_7e4 = held & 0x400;
        if (a_7e4 || (held & 0x800)) {
            if (fileMenuEntryKindGet(fileMenuCardRecord(G->x15)) == 5) fileMenuTitleSlideAway(fileMenuTitleRecord(), 0xf);
            for (A29 = 0; A29 < G->x18; A29++) {
                x_7e4 = fileMenuEntryXGet(fileMenuCardRecord(A29));
                y_7e4 = fileMenuEntryYGet(fileMenuCardRecord(A29));
                if (A29 % 2 == 0) fileMenuCardSlideSet(fileMenuCardRecord(A29), x_7e4 - 0x1f4, y_7e4, 0xf, 4); else fileMenuCardSlideSet(fileMenuCardRecord(A29), x_7e4 + 0x1f4, y_7e4, 0xf, 4);
                fileMenuCardFadeOut(fileMenuCardRecord(A29), 4);
            }
            fileMenuBoxSlideSet(fileMenuArrowRecord(0), -0x3e8, -0x3e8, 0);
        }
        if (a_7e4) { G->st = 0x7ee; SND("SFX_SYS_SELECT1"); fileMenuWaitSpawn(0xf, P); break; }
        }
        if (held & 0x800) { G->st = 0x7f8; SND("SFX_SYS_CANCEL1"); fileMenuWaitSpawn(0xf, P); fadeOverlayStartMapped(3, 0xfa); break; }
        NAVWW(x15, G->x18 - 1, old_7e4)
        if (old_7e4 != G->x15) {
            { w_7e4 = fileMenuCardRecord(G->x15); fileMenuArrowMoveBesideCard(fileMenuArrowRecord(0), w_7e4, 4); }
            fileMenuCardSetHighlight(fileMenuCardRecord(old_7e4), 0);
            fileMenuCardSetHighlight(fileMenuCardRecord(G->x15), 1);
            SND("SFX_SYS_CURSOR_WINDOW_MOVE1");
        }
        break;
    }
    case 0x7ee: {

        switch (fileMenuEntryKindGet(fileMenuCardRecord(G->x15))) {
        case 0: G->st = 0xfa0; break;
        case 1: G->st = 0x1388; break;
        case 2: G->st = 0x1770; break;
        case 3: G->st = 0x2328; break;
        case 4: G->st = 0x2710; break;
        case 5: G->st = 0xbb8; break;
        }
        break;
    }
    case 0x7f8: {
 gameControllerSetWord60(0x1e); EXIT(); break;
    }
    case 0xbb8: {int n_bb8; int c_bb8; int j_bb8; int k_bb8;

        { n_bb8;
        c_bb8 = saveSystemGetIfValid();
        G->msg = 0;
        for (j_bb8 = 0; j_bb8 < 6; j_bb8++) fileMenuCardClearFlags(fileMenuCardRecord(j_bb8));
        for (j_bb8 = 0; j_bb8 < 6; j_bb8++) fileMenuSlotFlagsClear(fileMenuSlotRecord(j_bb8));
        n_bb8 = 0;
        if (saveFlagsAnyOfLow4(c_bb8)) { fileMenuEntryInit(fileMenuCardRecord(0), 0, 0xb); n_bb8 = 1; }
        if (saveFlagsAnyOfLow4(c_bb8)) { fileMenuEntryInit(fileMenuCardRecord(n_bb8), n_bb8, 7); n_bb8++; }
        fileMenuEntryInit(fileMenuCardRecord(n_bb8), n_bb8, 6); n_bb8++;
        if (saveFlagsAnyOfLow4(c_bb8)) { fileMenuEntryInit(fileMenuCardRecord(n_bb8), n_bb8, 8); n_bb8++; }
        if (saveFlagsAnyOfLow4(c_bb8)) { fileMenuEntryInit(fileMenuCardRecord(n_bb8), n_bb8, 9); n_bb8++; }
        if (saveFlagsATestBit(c_bb8, 4)) { fileMenuEntryInit(fileMenuCardRecord(n_bb8), n_bb8, 0xa); n_bb8++; }
        G->x18 = n_bb8;
        fileMenuTitleSetKind(fileMenuTitleRecord(), 1);
        fileMenuTitleSlideIn(fileMenuTitleRecord(), 0xf);
        for (A29 = 0, k_bb8 = 0; A29 < G->x18; k_bb8 += 0x38, A29++) {
            S26 = 0xe6 - G->x18 * 0x1c + k_bb8;
            if (A29 % 2 == 0) fileMenuCardSlideSet(fileMenuCardRecord(A29), -0x15c, S26, 0, -1); else fileMenuCardSlideSet(fileMenuCardRecord(A29), 0x28c, S26, 0, -1);
            fileMenuCardSlideSet(fileMenuCardRecord(A29), 0x98, S26, 0xf, 4);
            fileMenuCardFadeIn(fileMenuCardRecord(A29), 0x18);
        }
        if (lbl_804CB928 < 0) lbl_804CB928 = 0;
        if (lbl_804CB928 >= G->x18) lbl_804CB928 = G->x18 - 1;
        G->x16 = lbl_804CB928;
        G->st = 0xbc2;
        G->x8 = 0;
        fileMenuWaitSpawn(0xf, P); }
        break;
    }
    case 0xbc2: {void* w_bc2;

        fileMenuCardSetHighlight(fileMenuCardRecord(G->x16), 1);
        { w_bc2 = fileMenuCardRecord(G->x16); fileMenuArrowMoveBesideCard(fileMenuArrowRecord(0), w_bc2, 0); }
        fileMenuSetHelpMode(1);
        G->st = 0xbcc;
        break;
    }
    case 0xbcc: {s16 x_bcc; s16 y_bcc; int old_bcc; void* w_bcc;

        if (held & 0x400) {
            switch (fileMenuEntryKindGet(fileMenuCardRecord(G->x16))) {
            case 0xb: gameControllerSetWord60(0x29); break;
            case 6: gameControllerSetWord60(0x2a); break;
            case 7: gameControllerSetWord60(0x25); break;
            case 8: gameControllerSetWord60(0x26); break;
            case 9: gameControllerSetWord60(0x27); break;
            case 0xa: gameControllerSetWord60(0x28); break;
            default: SND("SFX_SYS_MISS1"); return;
            }
            fadeOverlayStartMapped(3, 0xfa);
            EXIT();
            SND("SFX_SYS_SELECT1");
            fileMenuWaitSpawn(0xf, P);
            break;
        }
        if (held & 0x800) {
            fileMenuTitleSlideAway(fileMenuTitleRecord(), 0xf);
            for (A29 = 0; A29 < G->x18; A29++) {
                x_bcc = fileMenuEntryXGet(fileMenuCardRecord(A29));
                y_bcc = fileMenuEntryYGet(fileMenuCardRecord(A29));
                if (A29 % 2 == 0) fileMenuCardSlideSet(fileMenuCardRecord(A29), x_bcc - 0x1f4, y_bcc, 0xf, 4); else fileMenuCardSlideSet(fileMenuCardRecord(A29), x_bcc + 0x1f4, y_bcc, 0xf, 4);
                fileMenuCardFadeOut(fileMenuCardRecord(A29), 4);
            }
            fileMenuBoxSlideSet(fileMenuArrowRecord(0), -0x3e8, -0x3e8, 0);
            G->st = 0xbd6;
            SND("SFX_SYS_CANCEL1");
            fileMenuWaitSpawn(0xf, P);
            break;
        }
        NAVWW(x16, G->x18 - 1, old_bcc)
        if (old_bcc != G->x16) {
            { w_bcc = fileMenuCardRecord(G->x16); fileMenuArrowMoveBesideCard(fileMenuArrowRecord(0), w_bcc, 4); }
            fileMenuCardSetHighlight(fileMenuCardRecord(old_bcc), 0);
            fileMenuCardSetHighlight(fileMenuCardRecord(G->x16), 1);
            SND("SFX_SYS_CURSOR_WINDOW_MOVE1");
        }
        lbl_804CB928 = G->x16;
        break;
    }
    case 0xbd6: {
 G->st = 0x7d0; break;
    }
    case 0xfa0: {int k_fa0;

        for (A29 = 0; A29 < 6; A29++) fileMenuSlotRecordFill(fileMenuSlotRecord(A29), A29, 0);
        G->x16 = -1;
        for (A29 = 0, k_fa0 = 0x3e; A29 < 6; A29++, k_fa0 += 0x38) {
            S26 = k_fa0;
            if (A29 % 2 == 0) fileMenuSlotSlideStart(fileMenuSlotRecord(A29), -0x3b0, S26, 0, -1); else fileMenuSlotSlideStart(fileMenuSlotRecord(A29), 0x420, S26, 0, -1);
            fileMenuSlotSlideStart(fileMenuSlotRecord(A29), 0x38, S26, 0x19, 4);
            fileMenuSlotFadeIn(fileMenuSlotRecord(A29), 0x24);
            if (fileMenuSlotHasData(fileMenuSlotRecord(A29)) == 0 && G->x16 == -1) G->x16 = A29;
        }
        G->st = 0xfaa;
        G->msg = "FM_EXP_START";
        fileMenuWaitSpawn(0x19, P);
        break;
    }
    case 0xfaa: {void* e_faa;

        G->flags &= ~8;
        SELE(x16, e_faa)
        fileMenuSetHelpMode(1);
        G->st = 0xfb4;
        break;
    }
    case 0xfb4: {int old_fb4; void* e_fb4;

        if (held & 0x400) { G->st = 0xfd2; SND("SFX_SYS_SELECT1"); }
        if (held & 0x800) { G->st = 0x2ee0; SND("SFX_SYS_CANCEL1"); break; }
        NAVL(x16, NZ, old_fb4)
        MOVEE(x16, e_fb4, old_fb4)
        break;
    }
    case 0xfbe: {

        lbl_804CB944 = saveSlotFileBLookupNone();
        if (fileMenuConfirmAnswerGet() == 1) {
            sysMessWinOpenConfirm("FM_INTR_DELETING", 0, 0, 0, P, 1);
            saveStartEraseSuspend(0, P);
            saveStartEraseSuspend(G->x16, P);
            G->st = 0xfc8;
        } else G->st = 0xfaa;
        break;
    }
    case 0xfc8: {

        if (saveJobResultGet() == 0) { G->st = 0xfd2; sysMessWinRequestClose(); fileMenuWaitSpawn(5, P); }
        else {
            SND("SFX_SYS_SAVE_ERROR1");
            sysMessWinOpenConfirm("FM_ERR_SELETE_INTR", 0, 0, 1, P, 0);
            G->st = 0xfaa;
        }
        fileMenuSlotRecordRefresh(fileMenuSlotRecord(lbl_804CB944));
        break;
    }
    case 0xfd2: {
 procFmInheritSpawn(P); G->st = 0xfdc; break;
    }
    case 0xfdc: {

        switch (fileMenuInheritResultGet()) {
        case 0: G->st = 0xfe6; break;
        case 1: G->st = 0xff0; break;
        case 2: G->st = 0xfaa; break;
        }
        break;
    }
    case 0xfe6: {int i_fe6; int k_fe6; void* e_fe6;

        G->st = 0xff0;
        for (i_fe6 = 0, k_fe6 = 0x3e; i_fe6 < 6; i_fe6++, k_fe6 += 0x38) {
            fileMenuSlotRecordFill(fileMenuSlotRecord(i_fe6), i_fe6, 0);
            fileMenuSlotSlideStart(fileMenuSlotRecord(i_fe6), 0x38, k_fe6, 0, -1);
        }
        SELE(x16, e_fe6)
        G->flags &= ~2;
        G->msg = "FM_EXP_START";
        fileMenuWaitSpawn(0x1e, P);
        break;
    }
    case 0xff0: {
 saveBufferFree(lbl_804CB778); procRankSeleWinSpawn(P); G->st = 0xffa; break;
    }
    case 0xffa: {

        if (fileMenuRankChoiceGet() == 3) G->st = 0xfaa; else G->st = 0x1004;
        break;
    }
    case 0x1004: {

        { A29 = 0;
        switch (fileMenuRankChoiceGet()) { case 0: A29 = 0; break; case 1: A29 = 1; break; case 2: A29 = 2; break; }
        saveSystemGetIfValid();
        newGameStateInit(lbl_803CAB38, 1, A29, 1);
        if (G->flags & 8) saveStartWriteSlot(G->x16, A29, G->x88, P); else saveStartWriteSlot(G->x16, A29, 0, P);
        sysMessWinOpenConfirm("FM_SAVING", 0, 0, 0, P, 1);
        G->st = 0x100e; }
        break;
    }
    case 0x100e: {

        if (saveJobResultGet() == 0) {
            sysMessWinRequestClose();
            fileMenuSlotStartFlash(fileMenuSlotRecord(G->x16), "SFX_SYS_SAVE_OK1");
            fileMenuWaitSpawn(0x64, P);
            G->st = 0x1018;
        } else {
            SND("SFX_SYS_SAVE_ERROR1");
            sysMessWinOpenConfirm("FM_ERR_SAVE", 0, 0, 1, P, 0);
            G->st = 0xfaa;
        }
        break;
    }
    case 0x1018: {
 saveStartLoadSlotA(G->x16, P); G->st = 0x1022; break;
    }
    case 0x1022: {

        if (saveJobResultGet() == 0) {
            fadeOverlayStartMapped(3, 0xfa); gameControllerSetWord60(0x1f); gameControllerSetStartChapter(G->x16); EXIT();
        } else {
            SND("SFX_SYS_SAVE_ERROR1");
            sysMessWinOpenConfirm("FM_ERR_START", 0, 0, 1, P, 0);
            G->st = 0xfaa;
        }
        break;
    }
    case 0x1388: {int j_1388; int i_1388;

        { A29 = saveSystemGetIfValid();
        for (j_1388 = 0; j_1388 < 6; j_1388++) fileMenuSlotRecordFill(fileMenuSlotRecord(j_1388), j_1388, 0);
        G->x16 = saveSystemLastSlotGet(A29);
        if (G->x16 >= 0 && G->x16 < 6) { if (fileMenuSlotHasData(fileMenuSlotRecord(G->x16)) == 0) G->x16 = -1; }
        else G->x16 = -1;
        for (i_1388 = 0, A29 = 0x3e; i_1388 < 6; i_1388++, A29 += 0x38) {
            S26 = A29;
            if (i_1388 % 2 == 0) fileMenuSlotSlideStart(fileMenuSlotRecord(i_1388), -0x3b0, S26, 0, -1); else fileMenuSlotSlideStart(fileMenuSlotRecord(i_1388), 0x420, S26, 0, -1);
            fileMenuSlotSlideStart(fileMenuSlotRecord(i_1388), 0x38, S26, 0x19, 4);
            fileMenuSlotFadeIn(fileMenuSlotRecord(i_1388), 0x24);
            if (fileMenuSlotHasData(fileMenuSlotRecord(i_1388)) && G->x16 == -1) G->x16 = i_1388;
        } }
        G->st = 0x1392;
        G->msg = "FM_EXP_LOAD";
        fileMenuWaitSpawn(0x19, P);
        break;
    }
    case 0x1392: {void* e_1392;

        SELE(x16, e_1392)
        fileMenuSetHelpMode(1);
        G->st = 0x139c;
        break;
    }
    case 0x139c: {int old_139c; void* e_139c;

        if (held & 0x400) {
            if (saveSlotReadFileB(G->x16) && *(s16*)((u8*)fileMenuSlotRecord(G->x16) + 0x34) == 2) {
                fileMenuSetHelpMode(2);
                sysMessWinOpenConfirm("FM_Q_SURE_INTR_DELETE", 1, "SFX_SYS_SELECT1", 0, P, 2);
                G->st = 0x13a6;
                SND("SFX_SYS_SELECT1");
                break;
            }
            G->st = 0x13ba;
            SND("SFX_SYS_SELECT1");
            break;
        }
        if (held & 0x800) { G->st = 0x2ee0; SND("SFX_SYS_CANCEL1"); break; }
        NAVL(x16, EZ, old_139c)
        MOVEE(x16, e_139c, old_139c)
        break;
    }
    case 0x13a6: {

        lbl_804CB944 = G->x16;
        if (fileMenuConfirmAnswerGet() == 1) {
            sysMessWinOpenConfirm("FM_INTR_DELETING", 0, 0, 0, P, 1);
            saveStartEraseSuspend(G->x16, P);
            G->st = 0x13b0;
        } else G->st = 0x1392;
        break;
    }
    case 0x13b0: {

        if (saveJobResultGet() == 0) { sysMessWinRequestClose(); G->st = 0x13ba; break; }
        sysMessWinOpenConfirm("FM_ERR_DELETE_INTR", 0, 0, 1, P, 0);
        ErrSt(G, 0x1392, lbl_804CB944);
        break;
    }
    case 0x13ba: {

        if (saveFlagsBTestBit(saveSlotReadFileA(G->x16), 2)) { procFmInheritSpawn(P); G->st = 0x13bf; }
        else G->st = 0x13d8;
        break;
    }
    case 0x13bf: {

        switch (fileMenuInheritResultGet()) {
        case 0: G->st = 0x13c4; break;
        case 1: G->st = 0x13c9; break;
        case 2: G->st = 0x1392; break;
        }
        break;
    }
    case 0x13c4: {int i_13c4; int k_13c4; void* e_13c4;

        G->st = 0x13c9;
        for (i_13c4 = 0, k_13c4 = 0x3e; i_13c4 < 6; i_13c4++, k_13c4 += 0x38) {
            fileMenuSlotRecordFill(fileMenuSlotRecord(i_13c4), i_13c4, 0);
            fileMenuSlotSlideStart(fileMenuSlotRecord(i_13c4), 0x38, k_13c4, 0, -1);
        }
        SELE(x16, e_13c4)
        G->flags &= ~2;
        G->msg = "FM_EXP_LOAD";
        fileMenuWaitSpawn(0x1e, P);
        break;
    }
    case 0x13c9: {
 procRankSeleWinSpawn(P); G->st = 0x13ce; break;
    }
    case 0x13ce: {int d_13ce;

        { d_13ce;
        switch (fileMenuRankChoiceGet()) { case 0: d_13ce = 0; break; case 1: d_13ce = 1; break; case 2: d_13ce = 2; break; case 3: G->st = 0x1392; return; }
        { int t = saveSlotPlaythroughCountGet(saveSlotReadFileA(G->x16)); newGameStateInit(lbl_803CAB38, 1, d_13ce, t); }
        if (G->flags & 8) saveStartWriteSlot(G->x16, d_13ce, G->x88, P); else saveStartWriteSlot(G->x16, d_13ce, 0, P);
        sysMessWinOpenConfirm("FM_SAVING", 0, 0, 0, P, 1);
        G->st = 0x13d3; }
        break;
    }
    case 0x13d3: {

        if (saveJobResultGet() == 0) {
            sysMessWinRequestClose();
            fileMenuSlotStartFlash(fileMenuSlotRecord(G->x16), "SFX_SYS_SAVE_OK1");
            fileMenuWaitSpawn(0x64, P);
            G->st = 0x13d8;
        } else {
            sysMessWinOpenConfirm("FM_ERR_LOAD", 0, 0, 1, P, 0);
            G->st = 0x1392;
        }
        break;
    }
    case 0x13d8: {
 saveStartLoadSlotA(G->x16, P); G->st = 0x13e2; break;
    }
    case 0x13e2: {void* s_13e2;

        if (saveJobResultGet() == 0) {
            s_13e2 = saveSlotReadFileA(G->x16);
            if (((*(u32*)((u8*)saveSlotBlockAt44(s_13e2) + 0) >> 20) & 1) == 1 || saveCheckAlwaysFalse(saveSlotChapterGet(s_13e2)) == 0) G->flags |= 1;
            fadeOverlayStartMapped(3, 0xfa); gameControllerSetWord60(0x20); gameControllerSetStartChapter(G->x16); EXIT();
        } else {
            sysMessWinOpenConfirm("FM_ERR_LOAD", 0, 0, 1, P, 0);
            ErrSt(G, 0x1392, lbl_804CB944);
        }
        break;
    }
    case 0x1770: {int j_1770; int i_1770;

        { A29 = saveSystemGetIfValid();
        for (j_1770 = 0; j_1770 < 6; j_1770++) fileMenuSlotRecordFill(fileMenuSlotRecord(j_1770), j_1770, 0);
        G->x16 = saveSystemLastSlotGet(A29);
        if (fileMenuSlotHasFileB(fileMenuSlotRecord(G->x16)) == 0) G->x16 = saveFindFirstSlotWithFileB(); }
        SLIDEIN(i_1770, A29, S26)
        G->st = 0x177a;
        G->msg = "FM_EXP_INTR";
        fileMenuWaitSpawn(0x19, P);
        break;
    }
    case 0x177a: {void* e_177a;

        SELE(x16, e_177a)
        G->st = 0x1784;
        break;
    }
    case 0x1784: {int old_1784; void* e_1784;

        if (held & 0x400) {
            SND("SFX_SYS_SELECT1");
            if (*(s16*)((u8*)fileMenuSlotRecord(G->x16) + 0x34) == 0 || *(s16*)((u8*)fileMenuSlotRecord(G->x16) + 0x34) == 1) {
                saveStartLoadSuspend(G->x16, P);
                G->st = 0x1798;
                break;
            }
            sysMessWinOpenConfirm("FM_INTRING", 0, 0, 0, P, 1);
            saveStartLoadSuspend(G->x16, P);
            G->st = 0x178e;
            break;
        }
        if (held & 0x800) { G->st = 0x2ee0; SND("SFX_SYS_CANCEL1"); break; }
        NAVL39(x16, old_1784)
        MOVEE(x16, e_1784, old_1784)
        break;
    }
    case 0x178e: {

        if (saveJobResultGet() == 0) { saveStartEraseSuspend(G->x16, P); G->st = 0x1798; break; }
        sysMessWinOpenConfirm("FM_ERR_CONTINUE", 0, 0, 1, P, 0);
        G->st = 0x2ee0;
        break;
    }
    case 0x1798: {

        sysMessWinRequestClose();
        if (saveJobResultGet() == 0) { fadeOverlayStartMapped(3, 0xfa); gameControllerSetWord60(0x21); gameControllerSetStartChapter(G->x16); EXIT(); break; }
        sysMessWinOpenConfirm("FM_ERR_DELETE_INTR", 0, 0, 1, P, 0);
        G->st = 0x2ee0;
        break;
    }
    case 0x1b58: {int j_1b58;

        { A29 = saveSystemGetIfValid();
        for (j_1b58 = 0; j_1b58 < 6; j_1b58++) fileMenuSlotRecordFill(fileMenuSlotRecord(j_1b58), j_1b58, 0);
        G->x16 = saveSystemLastSlotGet(A29);
        if (G->x16 < 0 || G->x16 >= 6) G->x16 = 0; }
        SLIDEIN(A28, A29, S26)
        if (G->x14 == 1) G->st = 0x1b62; else G->st = 0x1b5d;
        G->msg = "FM_EXP_SAVE";
        fileMenuSetHelpMode(1);
        fileMenuWaitSpawn(0x19, P);
        break;
    }
    case 0x1b5d: {
 G->st = 0x1b62; sysMessWinOpenConfirm("FM_SAVE_COMP", 0, 0, 0, P, 0); break;
    }
    case 0x1b62: {void* e_1b62;

        SELE(x16, e_1b62)
        fileMenuSetHelpMode(1);
        G->st = 0x1b6c;
        break;
    }
    case 0x1b6c: {int old_1b6c; void* e_1b6c;

        if (held & 0x400) {
            fileMenuSetHelpMode(2);
            sysMessWinOpenConfirm("FM_Q_SURE_SAVE", 1, "SFX_SYS_SELECT1", 0, P, 2);
            G->st = 0x1b71;
            SND("SFX_SYS_SELECT1");
            break;
        }
        if (held & 0x800) { G->st = 0x1b9e; SND("SFX_SYS_CANCEL1"); break; }
        NAVWS(x16, 5, old_1b6c)
        MOVEE(x16, e_1b6c, old_1b6c)
        break;
    }
    case 0x1b71: {int v_1b71;

        if (saveHeaderIsValid(saveGameBlockAddress()) == 0) {
            v_1b71 = saveSlotGetByte11(gameDataSettingsPtr(lbl_803CAB38));
            saveHeaderInit(saveGameBlockAddress(), 0, v_1b71, (u8)G->x16);
        }
        if (fileMenuConfirmAnswerGet() == 1) { sysMessWinOpenConfirm("FM_SAVING", 0, 0, 0, P, 1); G->st = 0x1b76; }
        else G->st = 0x1b62;
        break;
    }
    case 0x1b76: {s8 b_1b76;

        if (fileMenuSlotHasFileB(fileMenuSlotRecord(G->x16))) {
            lbl_804CB944 = G->x16; saveStartEraseSuspend(G->x16, P);
            G->st = 0x1b80;
        } else G->st = 0x1b8a;
        break;
    }
    case 0x1b80: {

        if (saveJobResultGet() == 0) { G->st = 0x1b8a; break; }
        sysMessWinOpenConfirm("FM_ERR_DELETE_INTR", 0, 0, 1, P, 0);
        ErrSt(G, 0x1b62, lbl_804CB944);
        break;
    }
    case 0x1b8a: {

        if (G->x14 != 2) { saveStartWriteSlotA(G->x16, P); }
        else {
            saveFlagsBSetBit(saveGameBlockAddress(), 2);
            if (gameStatePlaythroughCountGet(lbl_803CAB38) >= 3) saveSystemSetAllUnlockBits(saveSystemBlockAddress());
            gameStatePlaythroughCountSet(lbl_803CAB38, gameStatePlaythroughCountGet(lbl_803CAB38) + 1);
            saveStartWriteSlotA(G->x16, P);
        }
        G->st = 0x1b94;
        break;
    }
    case 0x1b94: {

        if (saveJobResultGet() == 0) {
            sysMessWinRequestClose();
            fileMenuSlotStartFlash(fileMenuSlotRecord(G->x16), "SFX_SYS_SAVE_OK1");
            G->st = 0x1bb2;
            fileMenuWaitSpawn(0x64, P);
            break;
        }
        sysMessWinOpenConfirm("FM_ERR_SAVE", 0, 0, 1, P, 0);
        ErrSt(G, 0x1b62, lbl_804CB944);
        break;
    }
    case 0x1b9e: {

        if (G->x14 != 2) { G->st = 0x1bb2; break; }
        G->st = 0x1ba8;
        fileMenuSetHelpMode(2);
        sysMessWinOpenConfirm("FM_Q_END_SAVE_COMP", 1, "SFX_SYS_SELECT1", 0, P, 2);
        break;
    }
    case 0x1ba8: {

        if (fileMenuConfirmAnswerGet() == 1) G->st = 0x1bb2; else G->st = 0x1b62;
        break;
    }
    case 0x1bb2: {
 fadeOverlayStartMapped(3, 0xfa); EXIT(); break;
    }
    case 0x1f40: {int j_1f40; int k_1f40;

        for (j_1f40 = 0; j_1f40 < 6; j_1f40++) fileMenuBuildPresetLabel(fileMenuSlotRecord(j_1f40), j_1f40);
        G->x16 = 0;
        if (G->x16 < 0 || G->x16 >= 6) G->x16 = 0;
        SLIDEIN(A29, k_1f40, S26)
        G->st = 0x1f4a;
        G->msg = "FM_EXP_SAVE";
        fileMenuSetHelpMode(1);
        fileMenuWaitSpawn(0x19, P);
        break;
    }
    case 0x1f4a: {void* e_1f4a;

        SELE(x16, e_1f4a)
        fileMenuSetHelpMode(1);
        G->st = 0x1f54;
        break;
    }
    case 0x1f54: {int old_1f54; void* e_1f54;

        if (held & 0x800) { G->st = 0x1f5e; SND("SFX_SYS_CANCEL1"); break; }
        NAVWS(x16, 5, old_1f54)
        MOVEE(x16, e_1f54, old_1f54)
        break;
    }
    case 0x1f5e: {
 fadeOverlayStartMapped(3, 0xfa); EXIT(); break;
    }
    case 0x2328: {int i_2328;

        G->x16 = -1;
        for (A29 = 0; A29 < 6; A29++) {
            fileMenuSlotRecordFill(fileMenuSlotRecord(A29), A29, 0);
            if (fileMenuSlotHasData(fileMenuSlotRecord(A29)) && G->x16 == -1) G->x16 = A29;
        }
        SLIDEIN(i_2328, A29, S26)
        G->st = 0x2332;
        G->msg = "FM_EXP_COPY_SRC";
        fileMenuWaitSpawn(0x19, P);
        break;
    }
    case 0x2332: {void* e_2332;

        SELE(x16, e_2332)
        fileMenuSetHelpMode(1);
        G->st = 0x233c;
        break;
    }
    case 0x233c: {void* e_233c; int old_233c;

        if (held & 0x400) {
            G->x17 = -1;
            for (A29 = 0; A29 < 6; A29++) if (fileMenuSlotHasData(fileMenuSlotRecord(A29)) == 0 && G->x17 == -1) G->x17 = A29;
            SELE(x17, e_233c)
            G->st = 0x2346;
            SND("SFX_SYS_SELECT1");
            G->msg = "FM_EXP_COPY_DST";
            break;
        }
        if (held & 0x800) { G->st = 0x2ee0; SND("SFX_SYS_CANCEL1"); break; }
        NAVL(x16, EZ, old_233c)
        MOVEE(x16, e_233c, old_233c)
        break;
    }
    case 0x2346: {int old_2346; void* e_2346;

        if (held & 0x400) {
            sysMessWinOpenConfirm("FM_SAVING", 0, 0, 0, P, 1);
            saveStartCopySlotA(G->x16, G->x17, P);
            G->st = 0x2350;
            SND("SFX_SYS_SELECT1");
            break;
        }
        if (held & 0x800) {
            G->st = 0x2332;
            fileMenuBoxSetHighlight(fileMenuSlotRecord(G->x17), 0);
            G->msg = "FM_EXP_COPY_SRC";
            SND("SFX_SYS_CANCEL1");
            break;
        }
        NAVL(x17, NZ, old_2346)
        MOVEE(x17, e_2346, old_2346)
        break;
    }
    case 0x2350: {

        if (saveJobResultGet() == 0) {
            sysMessWinRequestClose();
            fileMenuSlotStartFlash(fileMenuSlotRecord(G->x17), "SFX_SYS_SAVE_OK1");
            G->st = 0x235a;
            fileMenuWaitSpawn(0x64, P);
            break;
        }
        sysMessWinOpenConfirm("FM_ERR_COPY", 0, 0, 1, P, 0);
        G->st = 0x235a;
        break;
    }
    case 0x235a: {int c_235a; void* e_235a;

        fileMenuBoxSetHighlight(fileMenuSlotRecord(G->x17), 0);
        { c_235a = saveCountSlotsWithFileA();
        if (c_235a >= 1 && c_235a < 6) {
            G->msg = "FM_EXP_COPY_SRC";
            G->st = 0x233c;
            { e_235a = fileMenuSlotRecord(G->x16); fileMenuBoxMoveBesideBox(fileMenuArrowRecord(0), e_235a, 4); }
            break;
        } }
        G->st = 0x2ee0;
        break;
    }
    case 0x2710: {int j_2710; int k_2710;

        G->x16 = -1;
        for (j_2710 = 0; j_2710 < 6; j_2710++) {
            fileMenuSlotRecordFill(fileMenuSlotRecord(j_2710), j_2710, 0);
            if (fileMenuSlotHasData(fileMenuSlotRecord(j_2710)) && G->x16 == -1) G->x16 = j_2710;
        }
        SLIDEIN(A29, k_2710, S26)
        G->st = 0x271a;
        G->msg = "FM_EXP_DELETE";
        fileMenuWaitSpawn(0x19, P);
        break;
    }
    case 0x271a: {void* e_271a;

        SELE(x16, e_271a)
        fileMenuSetHelpMode(1);
        G->st = 0x2724;
        break;
    }
    case 0x2724: {int old_2724; void* e_2724;

        if (held & 0x400) {
            fileMenuSetHelpMode(2);
            sysMessWinOpenConfirm("FM_Q_SURE_DELETE", 1, "SFX_SYS_SELECT1", 0, P, 2);
            G->st = 0x272e;
            SND("SFX_SYS_SELECT1");
            break;
        }
        if (held & 0x800) { G->st = 0x2ee0; SND("SFX_SYS_CANCEL1"); break; }
        NAVL(x16, EZ, old_2724)
        MOVEE(x16, e_2724, old_2724)
        break;
    }
    case 0x272e: {

        if (fileMenuConfirmAnswerGet() == 1) {
            sysMessWinOpenConfirm("FM_DELETING", 0, 0, 0, P, 1);
            if (fileMenuSlotHasFileB(fileMenuSlotRecord(G->x16))) { G->st = 0x2738; saveStartEraseSuspend(G->x16, P); break; }
            G->st = 0x2742;
            break;
        }
        G->st = 0x271a;
        break;
    }
    case 0x2738: {

        if (saveJobResultGet() == 0) { G->st = 0x2742; break; }
        sysMessWinOpenConfirm("FM_ERR_DELETE_INTR", 0, 0, 1, P, 0);
        G->st = 0x271a;
        fileMenuSlotRecordRefresh(fileMenuSlotRecord(G->x16));
        break;
    }
    case 0x2742: {
 saveStartEraseSlotA(G->x16, P); G->st = 0x274c; break;
    }
    case 0x274c: {

        if (saveJobResultGet() == 0) {
            sysMessWinRequestClose();
            fileMenuSlotStartFlash(fileMenuSlotRecord(G->x16), "SFX_SYS_SAVE_DELETE1");
            G->st = 0x2756;
            fileMenuWaitSpawn(0x64, P);
            break;
        }
        sysMessWinOpenConfirm("FM_ERR_DELETE", 0, 0, 1, P, 0);
        G->st = 0x2756;
        fileMenuSlotRecordRefresh(fileMenuSlotRecord(G->x16));
        break;
    }
    case 0x2756: {void* e_2756;

        if (saveCountSlotsWithFileA() >= 1) {
            fileMenuBoxSetHighlight(fileMenuSlotRecord(G->x16), 0);
            G->x16 = -1;
            for (A29 = 0; A29 < 6; A29++) if (fileMenuSlotHasData(fileMenuSlotRecord(A29)) && G->x16 == -1) G->x16 = A29;
            { e_2756 = fileMenuSlotRecord(G->x16); fileMenuBoxMoveBesideBox(fileMenuArrowRecord(0), e_2756, 4); }
            fileMenuBoxSetHighlight(fileMenuSlotRecord(G->x16), 1);
            G->st = 0x271a;
            break;
        }
        G->st = 0x2ee0;
        break;
    }
    case 0x2ee0: {s16 x_2ee0; s16 y_2ee0;

        for (A29 = 0; A29 < 6; A29++) {
            x_2ee0 = fileMenuBoxGetX(fileMenuSlotRecord(A29));
            y_2ee0 = fileMenuBoxGetY(fileMenuSlotRecord(A29));
            if (A29 % 2 == 0) fileMenuSlotSlideStart(fileMenuSlotRecord(A29), x_2ee0 - 0x3e8, y_2ee0, 0x1e, 4); else fileMenuSlotSlideStart(fileMenuSlotRecord(A29), x_2ee0 + 0x3e8, y_2ee0, 0x1e, 4);
            fileMenuSlotFadeOut(fileMenuSlotRecord(A29), 4);
        }
        fileMenuBoxSlideSet(fileMenuArrowRecord(0), -0x3e8, -0x3e8, 0);
        G->st = 0x7d0;
        G->msg = 0;
        fileMenuWaitSpawn(0x1e, P);
        break;
    }
    }
}
}
