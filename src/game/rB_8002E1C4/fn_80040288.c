#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

extern char lbl_80379ECC[0x17];
extern char lbl_804CA098[5];
void pathBuildLanguage(const char* a, const char* b, void* out);
void fileEntryRelease(void* p);

void battleForecastFileRelease(void)
{
    u8 buf[0x68];
    pathBuildLanguage(lbl_80379ECC, lbl_804CA098, buf);
    fileEntryRelease(buf);
}
