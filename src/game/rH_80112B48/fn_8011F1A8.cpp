#include "game/names.h"
/* Unit pair tables read from a data file, 8011F1A8, 8011F2F0. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {
extern int skillTableHasName(void*, void*);
extern char lbl_80369010[];
extern void* lbl_804CA588;
extern u8 lbl_80380940[];
extern char* strcpy(char*, const char*);
extern char* fn_8029113C(char*, const char*, u32);
extern char* personRecordNameStringPtr(Person*);
extern void* residentSymbolFind(const char*);
extern void gameHeapFree(void*);

struct Rd {
    void* buf;
    u8 pad4[8];
    u8 owned;
    u8 padD[3];
    void* vt;
    u8 pad14[4];
    ~Rd() {
        vt = lbl_80380940;
        if (owned) {
            gameHeapFree(buf);
            buf = 0;
            owned = 0;
        }
    }
};
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Rec {   /* NOBTL_* record: gameDatabaseNoBattleTableResolve resolves the PID in place as a big-endian pointer */
    FE10_BP32(void) p;
    u8 b4;
    u8 pad5[3];
};
#else
struct Rec {
    void* p;
    u8 b4;
    u8 pad5[3];
};
#endif
extern void streamInitRead(Rd*, void*);
extern u32 streamReadU32Be(Rd*);
extern void streamReadBytes(Rd*, u32, Rec*);

#if TARGET_PC
extern "C" int fe10_everyone_hostile; /* fn_8010DB48.cpp */
#endif
BOOL unitPairNotInRelationList(Unit* a, Unit* b) {
#if TARGET_PC
    if (fe10_everyone_hostile && a == b) return 0;
#endif
    char name[0x40];
    void* p;
    if (skillTableHasName(b->skills, lbl_804CA588)) {
        return 0;
    }
    strcpy(name, lbl_80369010 + 0x16);
    fn_8029113C(name, personRecordNameStringPtr(a->person), 0x39);
    name[0x3f] = 0;
    p = residentSymbolFind(name);
    if (p) {
        Rd r;
        Rec rec;
        streamInitRead(&r, p);
        streamReadU32Be(&r);
        streamReadBytes(&r, 8, &rec);
        while (rec.p) {
            if (b->person == rec.p) {
                return 0;
            }
            streamReadBytes(&r, 8, &rec);
        }
    }
    return 1;
}

BOOL unitPairBattleAllowed(Unit* a, Unit* b) {
    char name[0x40];
    void* p;
    strcpy(name, lbl_80369010 + 0x16);
    fn_8029113C(name, personRecordNameStringPtr(a->person), 0x39);
    name[0x3f] = 0;
    p = residentSymbolFind(name);
    if (p) {
        Rd r;
        Rec rec;
        streamInitRead(&r, p);
        streamReadU32Be(&r);
        streamReadBytes(&r, 8, &rec);
        while (rec.p) {
            if (b->person == rec.p) {
                if (rec.b4) {
                    break;
                }
                return 0;
            }
            streamReadBytes(&r, 8, &rec);
        }
    }
    return 1;
}

}
