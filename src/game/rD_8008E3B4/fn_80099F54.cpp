#include "game/names.h"
/* scriptIntr: was a near miss. The local fixes the lbz destination register. */
#include "game/rD_8008E3B4/script.h"

extern "C" {

u8* saveSystemBlockAddress(void);
int saveSystemHeaderIsValid(void* sys);
void saveStartWriteSuspend(int v, void* p);

int scriptIntr(void)
{
    u8* sys = saveSystemBlockAddress();
    if (saveSystemHeaderIsValid(sys) != 0) {
        s8 v = sys[0x1bc9];
        saveStartWriteSuspend(v, eventParentGet());
    }
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

}
