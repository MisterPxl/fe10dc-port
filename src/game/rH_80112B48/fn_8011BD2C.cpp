#include "game/names.h"
/* Skill list sort (library quicksort over 8-byte slots), 8011BD2C, 8011C014. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off

extern "C" {

#if TARGET_PC
struct SkillSlot {
    FE10_P32(u8) item;
    u8 kind; /* 0x5 */
    u8 on : 1;
    u8 hide : 1;     /* 0x4 */
    u8 pad : 6;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct SkillSlot {
    u8* item;
    u8 kind;     /* 0x4 */
    u8 pad : 6;
    u8 hide : 1; /* 0x5 */
    u8 on : 1;
};
#endif

struct SlotLess {
    char c;
};

BOOL skillEntryLess(SlotLess*, SkillSlot*, SkillSlot*);
extern int lbl_804CA6FC;
extern int lbl_804CA700;
extern void skillEntrySelectionSort(SkillSlot*, SkillSlot*, SlotLess*);
extern void skillEntryOrderThree(SkillSlot*, SkillSlot*, SkillSlot*, SlotLess*);
extern void skillEntrySwap(SkillSlot*, SkillSlot*);
void skillEntryQuickSortRange(SkillSlot*, SkillSlot*, SlotLess*);


static inline void Step(SkillSlot*& first, SkillSlot*& last, SkillSlot* p, SlotLess* c) {
    SkillSlot* j;
    SkillSlot* i;
    i = first;
    j = p;
    while (skillEntryLess(c, i, p)) {
        i++;
    }
    for (;;) {
        j--;
        if (i == j || skillEntryLess(c, j, p)) {
            break;
        }
    }
    if (i < j) {
        skillEntrySwap(i, j);
        i++;
        for (;;) {
            while (skillEntryLess(c, i, p)) {
                i++;
            }
            do {
                j--;
            } while (!skillEntryLess(c, j, p));
            if (i >= j) {
                break;
            }
            skillEntrySwap(i, j);
            i++;
        }
    }
    if (i == first) {
        skillEntrySwap(i, p);
        j = last - 1;
        i++;
        if (!skillEntryLess(c, first, j)) {
            while (i != last && !skillEntryLess(c, first, i)) {
                i++;
            }
            if (i < j) {
                skillEntrySwap(i, j);
            }
        }
        if (i < j) {
            for (;;) {
                while (!skillEntryLess(c, first, i)) {
                    i++;
                }
                do {
                    j--;
                } while (skillEntryLess(c, first, j));
                if (i >= j) {
                    break;
                }
                skillEntrySwap(i, j);
                i++;
            }
        }
        first = i;
    } else if (i - first < last - i) {
        skillEntryQuickSortRange(first, i, c);
        first = i;
    } else {
        skillEntryQuickSortRange(i, last, c);
        last = i;
    }
}

#define QSORT(name, off)                                                \
void name(SkillSlot* first, SkillSlot* last, SlotLess* c) {             \
    for (;;) {                                                          \
        int n = last - first;                                           \
        SkillSlot* a;                                                   \
        SkillSlot* b;                                                   \
        SkillSlot* p;                                                   \
        if (n <= 1) {                                                   \
            return;                                                     \
        }                                                               \
        if (n <= 20) {                                                  \
            skillEntrySelectionSort(first, last, c);                                \
            return;                                                     \
        }                                                               \
        a = first + (n / 4 + off % 5);                                  \
        if (++off >= 5) {                                               \
            off = -4;                                                   \
        }                                                               \
        {                                                               \
            int z = n * 3 / 4;                                          \
            b = first + (z + off % 5);                                  \
        }                                                               \
        if (++off >= 5) {                                               \
            off = -4;                                                   \
        }                                                               \
        p = last - 1;                                                   \
        skillEntryOrderThree(a, b, p, c);                                        \
        Step(first, last, p, c);                                        \
    }                                                                   \
}

#pragma push
#pragma use_lmw_stmw on
QSORT(skillEntrySort, lbl_804CA6FC)
QSORT(skillEntryQuickSortRange, lbl_804CA700)
#pragma pop

}
