#include "game/names.h"
/* Portrait id chosen by character and transform skills, 801246A4 and 8012486C. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern void* personRecordByName(const char*);
extern int skillTableHasName(void*, void*);
extern char* personFaceImageName(Person*);
extern void* lbl_804CA4E4;
extern void* lbl_804CA4E0;
extern void* lbl_804CA5A8;
#define HAS(u, s) skillTableHasName((u)->skills, s)
#pragma pool_strings on
/* Fills the first pool slot; the original user of "IID_TORCH" is elsewhere. */
const char* dummyS() { return "IID_TORCH"; }
const char* unitGetFaceId(Unit* u) {
    const char* r;
    Person* p;
    r = 0;
    p = u->person;
    if (p == personRecordByName("PID_IKE")) {
        if (HAS(u, lbl_804CA4E4)) {
            r = "FID_IKE2";
        } else if (HAS(u, lbl_804CA4E0)) {
#if TARGET_PC
            r = ((char*)fe10_p32(*(u32*)((u8*)u->person + 0x10)));
#else
            r = *(char**)((u8*)u->person + 0x10);
#endif
        }
    } else {
        p = u->person;
        if (p == personRecordByName("PID_MICAIAH")) {
            if (HAS(u, lbl_804CA4E4)) {
                r = "FID_MICAIAH3";
            } else if (HAS(u, lbl_804CA4E0)) {
                r = "FID_MICAIAH2";
            } else {
#if TARGET_PC
                r = ((char*)fe10_p32(*(u32*)((u8*)u->person + 0x10)));
#else
                r = *(char**)((u8*)u->person + 0x10);
#endif
            }
        } else {
            p = u->person;
            if (p == personRecordByName("PID_SOTHE")) {
                if (HAS(u, lbl_804CA4E4)) {
                    r = "FID_SOTHE2";
                } else if (HAS(u, lbl_804CA4E0)) {
#if TARGET_PC
                    r = ((char*)fe10_p32(*(u32*)((u8*)u->person + 0x10)));
#else
                    r = *(char**)((u8*)u->person + 0x10);
#endif
                }
            } else {
                p = u->person;
                if (p == personRecordByName("PID_LUCHINO")) {
                    if (HAS(u, lbl_804CA5A8)) {
                        r = "FID_LUCHINO2";
                    } else {
#if TARGET_PC
                        r = ((char*)fe10_p32(*(u32*)((u8*)u->person + 0x10)));
#else
                        r = *(char**)((u8*)u->person + 0x10);
#endif
                    }
                } else {
                    p = u->person;
                    if (p == personRecordByName("PID_MEG")) {
                        if (HAS(u, lbl_804CA5A8)) {
                            r = "FID_MEG2";
                        } else {
#if TARGET_PC
                            r = ((char*)fe10_p32(*(u32*)((u8*)u->person + 0x10)));
#else
                            r = *(char**)((u8*)u->person + 0x10);
#endif
                        }
                    } else {
#if TARGET_PC
                        r = ((char*)fe10_p32(*(u32*)((u8*)u->person + 0x10)));
#else
                        r = *(char**)((u8*)u->person + 0x10);
#endif
                    }
                }
            }
        }
    }
    return r;
}
const char* unitPortraitNameByPerson(Unit* u) {
    const char* r;
    Person* p;
    r = 0;
    p = u->person;
    if (p == personRecordByName("PID_IKE")) {
        if (HAS(u, lbl_804CA4E4)) {
            r = "FID_L_IKE2";
        } else if (HAS(u, lbl_804CA4E0)) {
            r = personFaceImageName(u->person);
        }
    } else {
        p = u->person;
        if (p == personRecordByName("PID_MICAIAH")) {
            if (HAS(u, lbl_804CA4E4)) {
                r = "FID_L_MICAIAH3";
            } else if (HAS(u, lbl_804CA4E0)) {
                r = "FID_L_MICAIAH2";
            } else {
                r = personFaceImageName(u->person);
            }
        } else {
            p = u->person;
            if (p == personRecordByName("PID_SOTHE")) {
                if (HAS(u, lbl_804CA4E4)) {
                    r = "FID_L_SOTHE2";
                } else if (HAS(u, lbl_804CA4E0)) {
                    r = personFaceImageName(u->person);
                }
            } else {
                p = u->person;
                if (p == personRecordByName("PID_LUCHINO")) {
                    if (HAS(u, lbl_804CA5A8)) {
                        r = "FID_L_LUCHINO2";
                    } else {
                        r = personFaceImageName(u->person);
                    }
                } else {
                    p = u->person;
                    if (p == personRecordByName("PID_MEG")) {
                        if (HAS(u, lbl_804CA5A8)) {
                            r = "FID_L_MEG2";
                        } else {
                            r = personFaceImageName(u->person);
                        }
                    } else {
                        r = personFaceImageName(u->person);
                    }
                }
            }
        }
    }
    return r;
}
}
