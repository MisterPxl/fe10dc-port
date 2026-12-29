#include "game/names.h"
/* Four words differ: compiler folds the final branch into arithmetic. */
extern "C" {
extern char lbl_8037930C[];
extern unsigned int lbl_804CB700;
int gameFlagNameIsSet(const char*);
void* saveSystemBlockAddress();
int saveSystemHeaderIsValid(void*);
int menuIsActiveMapIntr() {
 int r;
 if(gameFlagNameIsSet(lbl_8037930C)) r=3;
 else if(lbl_804CB700 & 0x10) r=0;
 else { if(saveSystemHeaderIsValid(saveSystemBlockAddress()) == 0) r=2; else r=0; }
 return r;
}
}
