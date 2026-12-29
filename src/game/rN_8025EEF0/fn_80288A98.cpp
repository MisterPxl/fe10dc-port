#include "game/names.h"
/* Staff roll: setup */
#include "game/rN_8025EEF0/calls.h"

extern "C" {

extern char* lbl_80392DC8[][2];
extern char lbl_80392E98[];
extern char lbl_80392EBC[];
extern char lbl_80392EA4[];
extern char lbl_80373ECC[];
void* sheetLoad(const char* s);
u8* saveGameBlockAddress(void);
u8* unitFindByPersonName(const char* s);
const char* messageFilePathBuild(const char* s);
int fn_8029191C(const char* s);
int* residentDataFindByName(const char* s);
#if TARGET_PC
static inline int LDSYM(const char* s) { return (int)fe10_ld32_fd(residentDataFindByName(s)); }
static inline f32 LDSYMF(const char* s) { u32 v = fe10_ld32_fd(residentDataFindByName(s)); f32 f; __builtin_memcpy(&f, &v, 4); return f; }
#endif

#if TARGET_PC
struct Roll {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[7];
    u8 m38;
    u8 pad39;
    s16 m3A;
    int m3C, m40, m44, m48, m4C, m50;
    FE10_P32(void) m54;
    s16 m58;
    u8 pad5A[6];
    s16 m60;
    u8 pad62[2];
    f32 m64;
    s16 m68;
    u8 pad6A[6];
    u64 m70;
    u8 pad78[0xC];
    FE10_P32(void) m84;
    FE10_P32(void) m88;
    u8 pad8C[0xC];
    u16 m98;
    u8 pad9A[2];
    FE10_P32(int) m9C;
};
#else
struct Roll {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[7];
    u8 m38;
    u8 pad39;
    s16 m3A;
    int m3C, m40, m44, m48, m4C, m50;
    void* m54;
    s16 m58;
    u8 pad5A[6];
    s16 m60;
    u8 pad62[2];
    f32 m64;
    s16 m68;
    u8 pad6A[6];
    s64 m70;
    u8 pad78[0xC];
    void* m84;
    void* m88;
    u8 pad8C[0xC];
    u16 m98;
    u8 pad9A[2];
    int* m9C;
};
#endif

static inline BOOL hasNl(const char* s) {
    int i;
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '\n') {
            return 1;
        }
    }
    return 0;
}

void staffRollLoad(Roll* r) {
/*P*/
    int i;
    s64 total;
    s8 lang;
/*E*/
    lang = saveSystemBlockAddress()[0x1BC8];
    r->m54 = sheetLoad(lbl_80392DC8[lang][widescreenFlagGet()]);
    {
        u8* sv = saveGameBlockAddress();
        if (sv[0x34] >= 2) {
            r->m38 = 1;
        } else {
            r->m38 = 0;
        }
        if (sv[0x34] >= 2) {
            u8* u = unitFindByPersonName(lbl_80392E98);
            BOOL b = 0;
#if TARGET_PC
            if (u != 0 && (((u8*)fe10_p32(*(u32*)(u + 0xF4))))[8] != 6)
#else
            if (u != 0 && (*(u8**)(u + 0xF4))[8] != 6)
#endif
            {
                b = 1;
            }
            if (b) {
                r->m30 = 1;
                if ((s8)saveSystemBlockAddress()[0x1BC8] == 0) {
                    r->m58 = -20;
                } else {
                    r->m58 = 0;
                }
                goto done;
            }
        }
        r->m30 = 0;
    }
done:
#if TARGET_PC   /* StaffRollData.bin symbols: game file data, big-endian words */
    {
        r->m84 = residentFileLoadLinked(messageFilePathBuild(lbl_80373ECC));
        r->m88 = residentFileLoadLinked(lbl_80373ECC + 0x9);
        if (r->m30 == 0) {
            r->m98 = fn_8029191C(messageTextResolve(lbl_80373ECC + 0x1B));
            r->m3C = LDSYM(lbl_80373ECC + 0x2F);
            r->m40 = LDSYM(lbl_80373ECC + 0x45);
            r->m44 = LDSYM(lbl_80373ECC + 0x5B);
            r->m48 = LDSYM(lbl_80373ECC + 0x74);
            r->m4C = LDSYM(lbl_80373ECC + 0x90);
            r->m50 = LDSYM(lbl_80373ECC + 0xAB);
        } else {
            r->m98 = fn_8029191C(messageTextResolve(lbl_80373ECC + 0x1B));
            r->m3C = LDSYM(lbl_80373ECC + 0xC2);
            r->m40 = LDSYM(lbl_80373ECC + 0xD8);
            r->m44 = LDSYM(lbl_80373ECC + 0xEE);
            r->m48 = LDSYM(lbl_80373ECC + 0x107);
            r->m4C = LDSYM(lbl_80373ECC + 0x123);
            r->m50 = LDSYM(lbl_80373ECC + 0x13E);
        }
        r->m3A = 0;
        r->m64 = LDSYMF(lbl_80373ECC + 0x155);
        r->m60 = LDSYM(lbl_80373ECC + 0x16F);
        r->m68 = LDSYM(lbl_80373ECC + 0x18E);
        r->m9C = residentDataFindByName(lbl_80373ECC + 0x1AB);
    }
#else
    {
        r->m84 = residentFileLoadLinked(messageFilePathBuild(lbl_80373ECC));
        r->m88 = residentFileLoadLinked(lbl_80373ECC + 0x9);
        if (r->m30 == 0) {
            r->m98 = fn_8029191C(messageTextResolve(lbl_80373ECC + 0x1B));
            r->m3C = *residentDataFindByName(lbl_80373ECC + 0x2F);
            r->m40 = *residentDataFindByName(lbl_80373ECC + 0x45);
            r->m44 = *residentDataFindByName(lbl_80373ECC + 0x5B);
            r->m48 = *residentDataFindByName(lbl_80373ECC + 0x74);
            r->m4C = *residentDataFindByName(lbl_80373ECC + 0x90);
            r->m50 = *residentDataFindByName(lbl_80373ECC + 0xAB);
        } else {
            r->m98 = fn_8029191C(messageTextResolve(lbl_80373ECC + 0x1B));
            r->m3C = *residentDataFindByName(lbl_80373ECC + 0xC2);
            r->m40 = *residentDataFindByName(lbl_80373ECC + 0xD8);
            r->m44 = *residentDataFindByName(lbl_80373ECC + 0xEE);
            r->m48 = *residentDataFindByName(lbl_80373ECC + 0x107);
            r->m4C = *residentDataFindByName(lbl_80373ECC + 0x123);
            r->m50 = *residentDataFindByName(lbl_80373ECC + 0x13E);
        }
        r->m3A = 0;
        r->m64 = *(f32*)residentDataFindByName(lbl_80373ECC + 0x155);
        r->m60 = *residentDataFindByName(lbl_80373ECC + 0x16F);
        r->m68 = *residentDataFindByName(lbl_80373ECC + 0x18E);
        r->m9C = residentDataFindByName(lbl_80373ECC + 0x1AB);
    }
#endif
    {
        total = (s64)((f32)(r->m98 * 0x20 + 0x1C0) / r->m64);
        for (i = 0; i < r->m98; i++) {
            fn_80290DDC(lbl_80392EBC, lbl_80392EA4, i);
            if (hasNl(messageTextResolve(lbl_80392EBC))) {
                total = (s64)((f32)total + 10.0f / r->m64);
            }
        }
        r->m70 = total;
    }
}

}
