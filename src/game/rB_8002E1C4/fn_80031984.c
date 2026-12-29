#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

#pragma use_lmw_stmw on

/* string pool: "SFX_FF_ITEM_GET1", "MNT_GETI_P", "%s%s#P%03X", "#P%03X%s",
 * "SFX_FF_ITEM_LOST1", "MNT_GETI_E", "MNT_STLI_P", "MNT_STLI_E", "MNT_SENDI", ... */
extern const char lbl_80361390[0x200];
extern void* lbl_804CA4DC;

typedef struct SysInfo { u8 pad[0x1bc8]; s8 lang; } SysInfo;
SysInfo* saveSystemBlockAddress(void);
const char* itemSlotNameText(Item* it);          /* item name */
const char* itemSlotNameArticle(Item* it, int a);   /* item article/prefix */
int fn_80290D04(char* buf, int n, const char* fmt, ...); /* snprintf */
void messageArgSetString(int idx, const char* s);    /* set message argument */
int skillTableHasName(void* skills, void* sid);
const char* messageTextResolveFormatted(const char* key, int a);
const char* messageTextResolve(const char* key);
#if TARGET_PC
FE10_PROTO void procReportSpawn(const char* msg, unsigned int, void* a, int b);
#define fn_801ABBA8(m, s, a, b) procReportSpawn(m, fe10_c32(s), a, b)   /* C++: the sound-name pointer goes in a u32 */
#else
void procReportSpawn(const char* msg, const char* sfx, void* a, int b);
#endif

static inline u16 item_index(Item* it)
{
    return it->data ? it->data->x16 : 0;
}

void getGoldNotice(int n, void* a)
{
    char buf[0x80];
    fn_80290D04(buf, 0x80, lbl_80361390 + 0x77, n);
    messageArgSetString(0, buf);
    procReportSpawn(messageTextResolve(lbl_80361390 + 0x7a), lbl_80361390, a, 0);
}


typedef struct LevelUp {
    u8 pad[0x22];
    s8 hp, str, mag, skl, spd, lck, def, res, x2a, con;
} LevelUp;

/* single stat-up message */
void statUpNoticeShow(LevelUp* l, void* a)
{
    const char* key;
    if (l->hp) key = lbl_80361390 + 0xb4;
    else if (l->str) key = lbl_80361390 + 0xbb;
    else if (l->mag) key = lbl_80361390 + 0xc3;
    else if (l->skl) key = lbl_80361390 + 0xcc;
    else if (l->spd) key = lbl_80361390 + 0xd5;
    else if (l->lck) key = lbl_80361390 + 0xdf;
    else if (l->def) key = lbl_80361390 + 0xe8;
    else if (l->res) key = lbl_80361390 + 0xf0;
    else if (l->con) key = lbl_80361390 + 0xf9;
    else if (l->x2a) key = lbl_80361390 + 0x103;
    procReportSpawn(messageTextResolve(key), lbl_80361390, a, 2);
}

u16 buttonKindToGlyphIndex(u8 type);
int fn_80290DDC(char* buf, const char* fmt, ...); /* sprintf */
char* fn_80291110(char* d, const char* s);         /* strcat */

static inline void add_wtype_icon(char* out, u8 type)
{
    char tmp[16];
    fn_80290DDC(tmp, lbl_80361390 + 0x10b, buttonKindToGlyphIndex(type) - 1);
    fn_80291110(out, tmp);
}

/* weapon level up message */
void weaponLevelUpNotice(s8 t1, void* a, s8 t2, s8 t3, s8 t4)
{
    char out[0x40];
    out[0] = 0;
    add_wtype_icon(out, t1);
    if (t2 >= 0) add_wtype_icon(out, t2);
    if (t3 >= 0) add_wtype_icon(out, t3);
    if (t4 >= 0) add_wtype_icon(out, t4);
    messageArgSetString(0, out);
    procReportSpawn(messageTextResolve(lbl_80361390 + 0x112), lbl_80361390, a, 2);
}
