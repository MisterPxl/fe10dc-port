#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* Writes the id tables of the save header: persons, jobs, items, skills, then named data tables. */
extern "C" {
extern int lbl_804CB790;
extern int lbl_804CB798;
extern int lbl_804CB7A0;
extern int lbl_804CB7A8;
extern char lbl_80372B4C[];
void streamWriteU32Be(void*, int);
void streamWriteString(void*, const char*);
void* personRecordById(int);
void* jobRecordById(int);
void* itemRecordById(int);
void* skillRecordAt(int);
const char* personRecordNameStringPtr(void*);
const char* recordIdSuffix(void*);
#if TARGET_PC
FE10_PROTO const char* nameAfterUnderscore(void*);
#else
const char* nameAfterUnderscore(void*);
#endif
const char* stringPastFirstUnderscore(void*);
const char** residentDataFindByName(const char*);

#if TARGET_PC
/* host: the name tables are FE10Data blocks: big-endian pointer words */
#define TBL(ofs, skip) { \
    int n = 0; \
    const u8* p = (const u8*)residentDataFindByName(lbl_80372B4C + ofs); \
    const u8* q = p; \
    while (fe10_ld32(q) != 0) { q += 4; n++; } \
    streamWriteU32Be(s, n); \
    while (fe10_ld32(p) != 0) { streamWriteString(s, (const char*)fe10_p32(fe10_ld32(p)) + skip); p += 4; } \
}
#else
#define TBL(ofs, skip) { \
    int n = 0; \
    const char** p = residentDataFindByName(lbl_80372B4C + ofs); \
    const char** q = p; \
    while (*q != 0) { q++; n++; } \
    streamWriteU32Be(s, n); \
    while (*p != 0) { streamWriteString(s, *p + skip); p++; } \
}
#endif
void nameRegistrySave(void* s) {
    int i;
    int n;
    n = lbl_804CB790;
    streamWriteU32Be(s, n);
    for (i = 1; i <= n; i++) {
        streamWriteString(s, personRecordNameStringPtr(personRecordById(i)));
    }
    n = lbl_804CB798;
    streamWriteU32Be(s, n);
    for (i = 1; i <= n; i++) {
        streamWriteString(s, recordIdSuffix(jobRecordById(i)));
    }
    n = lbl_804CB7A0;
    streamWriteU32Be(s, n);
    for (i = 1; i <= n; i++) {
        streamWriteString(s, nameAfterUnderscore(itemRecordById(i)));
    }
    n = lbl_804CB7A8;
    streamWriteU32Be(s, n);
    for (i = 0; i < n; i++) {
        streamWriteString(s, stringPastFirstUnderscore(skillRecordAt(i)));
    }
    TBL(0, 4)
    TBL(0xF, 4)
    TBL(0x1E, 4)
    TBL(0x2E, 6)
}
}
