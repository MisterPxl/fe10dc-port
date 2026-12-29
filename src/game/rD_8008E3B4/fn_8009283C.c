#include "game/names.h"
#include "game/rD_8008E3B4/types.h"

#pragma use_lmw_stmw on

/* String pool at 0x80363A40: "", "%s_0", "%s_0_2", "%s_1", "%s_2", "%s_3",
 * "Scripts/%s.cmb", "mess/"... Referenced by offset so the addresses match. */
extern char lbl_80363A40[];

int fn_80290DDC(char* buf, const char* fmt, ...); /* sprintf */
char* messageTextResolve(const char* s);

#if TARGET_PC
/* host (compiled as C++, tools/port/host_cxx_c.txt): FE10Data records, big-endian */
typedef struct NamedObj {
    u32 unk0;
    FE10_BP32(char) name;
} NamedObj;
#else
typedef struct NamedObj {
    u32 unk0;
    char* name;
} NamedObj;
#endif

char* nameStringOrBlank(NamedObj* obj)
{
    if (obj->name == NULL) {
        return lbl_80363A40;
    }
    return messageTextResolve(obj->name);
}

#if TARGET_PC
/* varargs get the pointer, not the big-endian slot object */
#define NAME_WITH_SUFFIX(func, off)                 \
char* func(NamedObj* obj)                           \
{                                                   \
    char buf[72];                                   \
    if (obj->name == NULL) {                        \
        return lbl_80363A40;                        \
    }                                               \
    fn_80290DDC(buf, lbl_80363A40 + off, (char*)obj->name); \
    return messageTextResolve(buf);                        \
}

#else
#define NAME_WITH_SUFFIX(func, off)                 \
char* func(NamedObj* obj)                           \
{                                                   \
    char buf[72];                                   \
    if (obj->name == NULL) {                        \
        return lbl_80363A40;                        \
    }                                               \
    fn_80290DDC(buf, lbl_80363A40 + off, obj->name); \
    return messageTextResolve(buf);                        \
}

#endif
NAME_WITH_SUFFIX(nameStringBuildSuffix0, 0x1)  /* "%s_0" */
NAME_WITH_SUFFIX(nameStringBuildSuffix0Alt, 0x6)  /* "%s_0_2" */
NAME_WITH_SUFFIX(nameStringBuildSuffix1, 0xd)  /* "%s_1" */
NAME_WITH_SUFFIX(nameStringBuildSuffix2, 0x12) /* "%s_2" */
NAME_WITH_SUFFIX(nameStringBuildSuffix3, 0x17) /* "%s_3" */

#if TARGET_PC
typedef struct ChapterData {   /* FE10Data record: big-endian */
    u8 pad0[0xc];
    FE10_BP32(char) script;   /* 0x0C: script base name */
    FE10_BP32(char) mess;     /* 0x10: default message file */
    FE10_BP32(char) mess3;    /* 0x14 */
    FE10_BP32(char) mess0;    /* 0x18 */
    FE10_BP32(char) mess1;    /* 0x1C */
    FE10_BP32(char) mess2;    /* 0x20 */
} ChapterData;
#else
typedef struct ChapterData {
    u8 pad0[0xc];
    char* script;   /* 0x0C: script base name */
    char* mess;     /* 0x10: default message file */
    char* mess3;    /* 0x14 */
    char* mess0;    /* 0x18 */
    char* mess1;    /* 0x1C */
    char* mess2;    /* 0x20 */
} ChapterData;
#endif

extern u8 lbl_803CAB38[];
extern char* lbl_8037AB10[]; /* per-language directory names */
extern char lbl_804CA0C0[8]; /* "" (sdata) */
extern void* lbl_804CB610;

void* chapterDataFind(int id);
#if TARGET_PC
#define fn_8010B094(a) (fe10_anyptr{chapterDataFind(a)})   /* FE10_PROTO: C file compiled as C++ */
#endif
int fn_80290D04(char* buf, int n, const char* fmt, ...); /* snprintf */
void scriptCmLoadScript(char* path, int v);
#if TARGET_PC
FE10_PROTO void fe10_scripts_chapter_start(int chapter, const char* script); /* port/mods: chapter script loaded */
FE10_PROTO void fe10_scripts_chapter_end(void); /* port/mods: chapter script and messages about to be unloaded */
#endif
u8* gameDataSettingsPtr(void* p);
void* saveSystemBlockAddress(void);
void* residentFileLoadLinked(char* path);
void fileTableSetFlags(char* path, int v);

/* Picks the message file by the difficulty-ish mode byte at +0x11. */
static inline char* GetChapterMess(ChapterData* c)
{
    char* mess = NULL;
    switch (gameDataSettingsPtr(lbl_803CAB38)[0x11]) {
    case 3:
        mess = c->mess3;
        mess = mess != NULL ? mess : c->mess;
        break;
    case 0:
        mess = c->mess0;
        mess = mess != NULL ? mess : c->mess;
        break;
    case 1:
        mess = c->mess1;
        mess = mess != NULL ? mess : c->mess;
        break;
    case 2:
        mess = c->mess2;
        mess = mess != NULL ? mess : c->mess;
        break;
    }
    return mess;
}

void chapterScriptAndMessageLoad(int id)
{
    char buf[64];
    ChapterData* c = chapterDataFind(id);
    char* mess;
    s8 lang;
#if TARGET_PC
    fn_80290D04(buf, 0x40, lbl_80363A40 + 0x1c, (char*)c->script);
#else
    fn_80290D04(buf, 0x40, lbl_80363A40 + 0x1c, c->script); /* "Scripts/%s.cmb" */
#endif
    scriptCmLoadScript(buf, 0);
#if TARGET_PC
    fe10_scripts_chapter_start(id, (const char*)c->script);
#endif
    if (GetChapterMess(c) == NULL) {
        lbl_804CB610 = NULL;
        return;
    }
    mess = GetChapterMess(c);
    lang = *(s8*)((u8*)saveSystemBlockAddress() + 0x1bc8);
    fn_80290DDC(buf, lbl_80363A40 + 0x2b, lang >= 0 ? lbl_8037AB10[lang] : lbl_804CA0C0, mess); /* "mess/%s%s.m" */
    lbl_804CB610 = residentFileLoadLinked(buf);
    fileTableSetFlags(buf, 0x20);
}

void residentFileReleaseRef(void* p);
void scriptCmFreeScript(void);

void displayCloseReleaseResources(void)
{
#if TARGET_PC
    fe10_scripts_chapter_end();
#endif
    if (lbl_804CB610 != NULL) {
        residentFileReleaseRef(lbl_804CB610);
    }
    scriptCmFreeScript();
}

#if TARGET_PC
typedef struct ModeFlags {
    u8 pad0[0x85];
    u8 val3;        /* 0x85 */
    u8 val0;        /* 0x86 */
    u8 val1;        /* 0x87 */
    u8 val2;        /* 0x88 */
    u8 pad89[4];
    u8 flag3 : 1;
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 b10 : 1;
    u8 b20 : 1;     /* 0x8D */
    u8 b40 : 1;
    u8 b80 : 1;
} ModeFlags;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct ModeFlags {
    u8 pad0[0x85];
    u8 val3;        /* 0x85 */
    u8 val0;        /* 0x86 */
    u8 val1;        /* 0x87 */
    u8 val2;        /* 0x88 */
    u8 pad89[4];
    u8 b80 : 1;     /* 0x8D */
    u8 b40 : 1;
    u8 b20 : 1;
    u8 b10 : 1;
    u8 flag2 : 1;
    u8 flag1 : 1;
    u8 flag0 : 1;
    u8 flag3 : 1;
} ModeFlags;
#endif

u8 chapterFlagBitByKind(ModeFlags* m, int mode)
{
    switch (mode) {
    case 3:
        return m->flag3;
    case 0:
        return m->flag0;
    case 1:
        return m->flag1;
    case 2:
        return m->flag2;
    }
    return 0;
}

u8 settingsAutoLevelGet(ModeFlags* m)
{
    switch (gameDataSettingsPtr(lbl_803CAB38)[0x11]) {
    case 3:
        return m->val3;
    case 0:
        return m->val0;
    case 1:
        return m->val1;
    case 2:
        return m->val2;
    }
    return 0;
}
