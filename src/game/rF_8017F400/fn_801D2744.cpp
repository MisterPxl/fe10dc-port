#include "game/names.h"
/* baseScreenBuild: base (camp) screen setup. Copies the background name of the current chapter data into
   lbl_8041EEE0 (with the "-wide" suffix in widescreen), loads it, builds the help bar (0x68 widget,
   id -0x1000) and the 0x40 widget kept at +0x54, and starts the BGM unless bit 4 of the global flags is set.
   Exact (check_func.py --symbol-map baseScreenBuild.symbols.json --strict-references). */
#include "game/rF_8017F400/types.h"
#include "game/helpbar.h"

/* Plain 0x40 widget with its own vtable (lbl_8038BD90) directly over HbWidget. */
#if TARGET_PC
extern "C" char fe10_vt_panel[] FE10_ASM_SYM("lbl_8038BD90");
#endif
#if TARGET_PC   /* Wii layout (helpbar.h): no C++ virtuals, the game vtable label */
class HbPanel : public HbWidget {
public:
    HbPanel() : HbWidget(0x1ae, 0x24, 0x260, 0x38, 0xb2, 0x14, 0x320, 0x10) { FE10_HB_VT(fe10_vt_panel); }
};
#else
class HbPanel : public HbWidget {
public:
    virtual void v0();
    HbPanel() : HbWidget(0x1ae, 0x24, 0x260, 0x38, 0xb2, 0x14, 0x320, 0x10) {}
};
#endif

#if TARGET_PC
struct Scn { u8 pad0[0x40]; FE10_P32(const char) bg; u8 pad44[0x10]; FE10_P32(HbWidget) x54; };
#else
struct Scn { u8 pad0[0x40]; const char* bg; u8 pad44[0x10]; HbWidget* x54; };
#endif
#if TARGET_PC
struct Chap { u8 pad0[0x94]; FE10_BP32(const char) bgName; };   /* FE10Data chapter record: big-endian */
#else
struct Chap { u8 pad0[0x94]; const char* bgName; };
#endif
extern "C" {
extern u32 lbl_804CB700;
extern u8 lbl_8038C10C[], lbl_8038C100[];
extern u8 lbl_803CAB38[];
extern char lbl_8041EEE0[0x80];
extern char lbl_804CA928[8]; /* "-wide" in Shift-JIS */
extern char lbl_804CA920[8]; /* "" */
extern char lbl_8036EA88[];
Chap* gameDataCurrentChapterRecord(void*);
#if TARGET_PC
FE10_PROTO ptr32<void> soundMapBgmBaseFind(Chap*);
#else
void* soundMapBgmBaseFind(Chap*);
#endif
char* fn_802910CC(char*, const char*, u32); /* strncpy */
char* fn_80291110(char*, const char*);      /* strcat */
int widescreenFlagGet(void);
void rectNodeUnlinkNamed(const char*);
void* menuObjectSpawn(const char*, void*);
void rectFloatSet(f32, void*, int);
HbHelpBar* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void nodeTableDestroyByName(void*);
void soundEnvVolumeRamp(f32, f32, int);
s8 soundBgmFindByName(void* bgm);
void soundBgmStartInSlot(f32, int, void*);
void baseScreenBuild(Scn* s);
}
static inline void LoadBg(Scn* s, const char* name) {
    if (name != 0) {
        s->bg = name;
        void* r = menuObjectSpawn(name, s);
        rectFloatSet(90.0f, r, 2);
        rectFloatSet(89.9f, menuObjectSpawn(lbl_8036EA88, r), 2);
    }
}

void baseScreenBuild(Scn* s) {
    fn_802910CC(lbl_8041EEE0, gameDataCurrentChapterRecord(lbl_803CAB38)->bgName, 0x7f);
    lbl_8041EEE0[0x7f] = 0;
    if (widescreenFlagGet()) {
        fn_80291110(lbl_8041EEE0, lbl_804CA928);
    }
    if (s->bg != 0) {
        rectNodeUnlinkNamed(s->bg);
    }
    LoadBg(s, lbl_8041EEE0);
    HbHelpBar* b = new HbHelpBar;
    b->id = -0x1000;
    b->s.w[3] = 1;
    b->a64 = lbl_804CA920;
    b->flags |= 0x10;
    b->a60 = 0;
    b->a28 = 8;
    uiSlideTaskInsertEntry(s, b);
    HbHelpBar* h = uiTaskWindowFindById(s, -0x1000, 0);
    if (h != 0) {
        h->a64 = (const char*)lbl_8038C10C;
    }
    lbl_804CB700 &= ~1;
    nodeTableDestroyByName(lbl_8038C100);
    HbPanel* p = new HbPanel;
    s->x54 = p;
    if (p != 0) {
        p->rc++;
    }
    s->x54->id = 0;
    s->x54->a28 = 0;
    uiSlideTaskInsertEntry(s, s->x54);
    if (!(lbl_804CB700 & 0x10)) {
        soundEnvVolumeRamp(0.0f, 0.0f, 6);
        void* m = soundMapBgmBaseFind(gameDataCurrentChapterRecord(lbl_803CAB38));
        if (soundBgmFindByName(m)) {
            soundBgmStartInSlot(0.0f, 0, m);
        }
    }
    lbl_804CB700 |= 0xF0000;
}
