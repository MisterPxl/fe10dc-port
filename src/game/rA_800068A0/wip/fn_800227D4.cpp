#include "game/names.h"
/* main: 29 of 224 words differ, registers only: a pure rotation of the four saved registers (statics r28, string base r29, language table r30, zero and 0x1000000 r31; this draft gives r30, r31, r28, r29). Declaration order, explicit pointer locals, real pooled string literals, a mainInit inline and sharing the zero/k variable all had no effect. */
#include "game/rA_800068A0/types.h"
/* Program entry. */
extern "C" {
struct C4 { u8 r, g, b, a; };
struct OSThr { u8 x0[0x318]; };
static OSThr sThread0;
static OSThr sThread1;
static OSThr sThread2;
static u8 sStack0[0x1800];
static u8 sStack1[0x4000];
static u8 sStack2[0x2000];
extern u8 lbl_803C7DA0[];
extern char lbl_80361098[];
extern u8 lbl_803C7D40[0x40];
extern char lbl_803C7D80[];
extern const char* lbl_80378918[];
extern void* lbl_804CB0F4;
extern u8 lbl_804CB0F0;
extern u8 lbl_804CB0F8;
extern volatile u32 lbl_804CB5F4;
extern u32 lbl_804CCC90;
struct Lang { u8 x0[0x1BC8]; s8 lang; };
#if TARGET_PC
/* pad object in the Wii layout: 32-bit vtable word (fe10/vcall.h); reached with the Home button only */
class Vm { public: uint32_t fe10_vt; u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
class Vm {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual u32 v48();
};
#endif
extern void* fn_8031F69C(void);
extern u32 SCCheckStatus(void);
extern void fn_80318A80(void);
extern void displayInit(void);
extern void gameControllerTimeStampStore(const char*);
extern u8 fn_803257F0(void);
extern void widescreenFlagSet(int);
extern void fn_8033161C(int);
extern void fn_80331670(int);
extern void inputSystemInit(void);
extern void systemButtonCallbacksInstall(void);
extern void fn_8031FC48(OSThr*, void*, int, void*, int, int, int);
extern void fn_803202B0(OSThr*);
extern void inputIdleThreadEntry(void);
extern void soundUpdateThreadMain(void);
extern void discErrorMonitorThread(void);
extern void taskRootIdleFunction(void);
extern void bootGlyphTableBuildOnce(void);
extern void DVDSetAutoFatalMessaging(int);
extern void sineTableBuild(void);
extern void gSceneDeferredCallsClear(void);
extern void residentSymbolTableInit(void);
extern void fileTableInit(u32);
extern void decompressThreadInit(void);
extern void systemFontPreloadBootCall(void);
extern Lang* saveSystemBlockAddress(void);
extern void soundFilePreloadThunk(const char*);
extern void homeButtonFilesPreload(void);
extern void startupFilesPreload(void);
extern char* strcpy(char*, const char*);
extern u32 OSGetTick(void);
extern void randomSeedFromTick(u32);
extern void randSeedSet(u32);
extern void saveGlobalsInit(void);
extern void procPoolInit(void);
extern void bootScriptOpcodesInstall(void);
extern void mapScriptOpTableInstall(void);
extern void fn_803208BC(void*, int, void*, int);
extern void screenFadeNodesCreate(void);
extern void fontDefaultLoadOnce(void);
extern void renderSystemAlloc(int);
extern void gfxSetDepthRanges(f32, f32, f32, f32);
extern void matrixStackInit(void);
extern void soundSystemInit(const char*, const char*);
extern void soundRequestAddByName(const char*, int);
extern void homeButtonMenuSetup(void);
extern void gameControllerTimeStampStoreAlt(const char*);
extern void procGameControllerSpawn(void);
extern void renderSystemReset(void);
extern void fn_80320548(void*);
extern Vm* homeButtonFindPressedController(void);
#if TARGET_PC
extern FE10_PROTO void homeButtonMenuOpen(int, p32arg);
extern FE10_PROTO void gCameraRenderCommandsClear(p32arg);
#else
extern void homeButtonMenuOpen(int, int);
extern void gCameraRenderCommandsClear(int);
#endif
extern void taskRootUpdate(int);
extern void displayFrameBegin(void);
extern void gfxStateCachesReset(void);
extern C4 gfxClearColourGet(void);
extern void fn_80304C74(C4, u32);
extern void gfxSetAlphaUpdateThunk(int);
#if TARGET_PC
extern FE10_PROTO void gCameraActivate(p32arg);
extern FE10_PROTO void gCameraSetScreenSpace(p32arg);
#else
extern void gCameraActivate(int);
extern void gCameraSetScreenSpace(int);
#endif
extern void renderDrawListFlush(void);
#if TARGET_PC
extern FE10_PROTO void gCameraFrameCountIncrement(p32arg);
extern FE10_PROTO void gCameraSetPerspective(p32arg);
#else
extern void gCameraFrameCountIncrement(int);
extern void gCameraSetPerspective(int);
#endif
extern void inputSlotsUpdate(void);
extern void displayFrameEnd(void);
extern void gSceneDeferredCallsRun(void);
extern void frameTimeStamp(void);
extern void resetSequencePollAndRun(void);
#if TARGET_PC
extern void fe10_leave_tick(void);   /* port/rvl-extra/leave.cpp */
#endif
int main(void) {
    lbl_804CB0F4 = fn_8031F69C();
    while (SCCheckStatus() == 1) {
    }
    fn_80318A80();
    displayInit();
    gameControllerTimeStampStore(lbl_80361098 + 0x11);
    widescreenFlagSet(fn_803257F0() == 1);
    fn_8033161C(1);
    fn_80331670(2);
    inputSystemInit();
    systemButtonCallbacksInstall();
    fn_8031FC48(&sThread0, (void*)inputIdleThreadEntry, 0, sStack0 + sizeof(sStack0), 0x1800, 3, 1);
    fn_803202B0(&sThread0);
    bootGlyphTableBuildOnce();
    DVDSetAutoFatalMessaging(0);
    fn_8031FC48(&sThread2, (void*)discErrorMonitorThread, 0, lbl_803C7DA0 + 0x1000, 0x1000, 0x10, 1);
    fn_803202B0(&sThread2);
    sineTableBuild();
    gSceneDeferredCallsClear();
    residentSymbolTableInit();
    fileTableInit(lbl_804CCC90);
    decompressThreadInit();
    systemFontPreloadBootCall();
    soundFilePreloadThunk(lbl_80378918[saveSystemBlockAddress()->lang]);
    homeButtonFilesPreload();
    startupFilesPreload();
    lbl_803C7D40[0] = 0;
    strcpy(lbl_803C7D80, lbl_80361098 + 0x22);
    randomSeedFromTick(OSGetTick());
    randSeedSet(OSGetTick());
    saveGlobalsInit();
    procPoolInit();
    bootScriptOpcodesInstall();
    mapScriptOpTableInstall();
    fn_803208BC((void*)taskRootIdleFunction, 0, sStack2 + sizeof(sStack2), 0x2000);
    screenFadeNodesCreate();
    fontDefaultLoadOnce();
    renderSystemAlloc(0);
    gfxSetDepthRanges(1.0f, 0.99f, 0.01f, 0.0f);
    matrixStackInit();
    lbl_804CB0F8 = 0;
    soundSystemInit(lbl_80378918[saveSystemBlockAddress()->lang], lbl_80361098 + 0x29);
    soundRequestAddByName(lbl_80361098, 0x10000);
    fn_8031FC48(&sThread1, (void*)soundUpdateThreadMain, 0, sStack1 + sizeof(sStack1), 0x4000, 0x10, 1);
    fn_803202B0(&sThread1);
    homeButtonMenuSetup();
    gameControllerTimeStampStoreAlt(lbl_80361098 + 0x3E);
    procGameControllerSpawn();
    renderSystemReset();
    while (1) {
#if TARGET_PC
        fe10_leave_tick();
#endif
        while (lbl_804CB0F0 != 0) {
            fn_80320548(fn_8031F69C());
        }
        {
            Vm* v = homeButtonFindPressedController();
            if (v != 0) {
                homeButtonMenuOpen((v->v48() >> 17) & 1, 1);
            }
        }
        if (lbl_804CB5F4 & 2) {
            lbl_804CB5F4 &= ~2;
            gCameraRenderCommandsClear(0);
        } else {
            int k = 0x1000000;
            taskRootUpdate(1);
            displayFrameBegin();
            taskRootUpdate(5);
            gfxStateCachesReset();
            fn_80304C74(gfxClearColourGet(), k - 1);
            gfxSetAlphaUpdateThunk(0);
            gCameraActivate(0);
            gCameraSetScreenSpace(0);
            renderDrawListFlush();
            gCameraFrameCountIncrement(0);
            gCameraSetPerspective(0);
            taskRootUpdate(6);
            taskRootUpdate(8);
            taskRootUpdate(7);
            if (lbl_804CB5F4 & 4) {
                lbl_804CB5F4 &= ~4;
                lbl_804CB5F4 |= 2;
            }
        }
        inputSlotsUpdate();
        renderSystemReset();
        taskRootUpdate(2);
        taskRootUpdate(3);
        taskRootUpdate(4);
        gfxSetAlphaUpdateThunk(1);
        if (!(lbl_804CB5F4 & 2)) {
            displayFrameEnd();
            gSceneDeferredCallsRun();
        }
        frameTimeStamp();
        resetSequencePollAndRun();
    }
}
}
