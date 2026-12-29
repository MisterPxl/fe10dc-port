#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * mapObjFindAt(void *, char, char, unsigned int);
FE10_PROTO int kind5NodeExists(int, int, int);
FE10_PROTO void * recordListAppendInit(void *, char, char, unsigned char, void *);
FE10_PROTO void * sceneryFindEntryByFlags(void *, int, int, unsigned int, unsigned int);
FE10_PROTO void * sceneryRootGet(void);
#else
s32 mapObjFindAt();
s32 kind5NodeExists();
M2C_UNK recordListAppendInit();
s8 * sceneryFindEntryByFlags();
s32 sceneryRootGet();
#endif
extern u8 lbl_803CB770[0x10];
extern u8 lbl_803E7320[0x1208];

#if TARGET_PC
/* host: the functor is clang layout (8-byte vptr at 0); builder aiFindNearestTorchTile Ar {void* vt; bool k}: k at +8 */
#define C10_K(a) M2C_FIELD(a, u8 *, 8)
#else
#define C10_K(a) M2C_FIELD(a, u8 *, 4)
#endif
void aiTileCallbackAddSceneryEntry(s8 *arg0, s8 arg1, s8 arg2) {
    M2C_UNK var_r30;
    s8 var_r28;
    s8 var_r29;
    s8 *temp_r3;
    s32 t;

    var_r30 = 0x3B;
    var_r29 = arg2;
    var_r28 = arg1;
    if ((s32) C10_K(arg0) != 0) {
        var_r30 = 0x37;
    }
    if (kind5NodeExists(var_r30, arg1, arg2) != 0) {
        t = sceneryRootGet();
        if (t != 0) {
#if TARGET_PC
            temp_r3 = sceneryFindEntryByFlags(fe10_i2p(t), var_r28, var_r29, 0x10000000, 0);
#else
            temp_r3 = sceneryFindEntryByFlags(t, var_r28, var_r29, 0x10000000, 0);
#endif
            if (temp_r3 != NULL) {
                var_r28 = (s8) M2C_FIELD(temp_r3, u8 *, 1);
                var_r29 = (s8) M2C_FIELD(temp_r3, u8 *, 2);
            }
        }
        if ((s32) C10_K(arg0) != 0) {
            if ((mapObjFindAt(lbl_803CB770, var_r28, var_r29, 6) == 0) && (mapObjFindAt(lbl_803CB770, var_r28, var_r29, 0xF) == 0)) {
#if TARGET_PC
                recordListAppendInit(lbl_803E7320, var_r28, var_r29, 0, fe10_i2p(var_r30));
#else
                recordListAppendInit(lbl_803E7320, var_r28, var_r29, 0, var_r30);
#endif
            }
        } else if ((mapObjFindAt(lbl_803CB770, var_r28, var_r29, 6) != 0) || (mapObjFindAt(lbl_803CB770, var_r28, var_r29, 0xF) != 0)) {
#if TARGET_PC
            recordListAppendInit(lbl_803E7320, var_r28, var_r29, 0, fe10_i2p(var_r30));
#else
            recordListAppendInit(lbl_803E7320, var_r28, var_r29, 0, var_r30);
#endif
        }
    }
}

