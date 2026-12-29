#include "game/names.h"
// Load the language-specific resource and remove the process once it is ready.
extern "C" {
extern const char* lbl_80392AE0[7][2];
unsigned char* saveSystemBlockAddress(void);
int widescreenFlagGet(void);
void filePreloadByName(const char*, int);
int fileTableIsReady(const char*);
void nodeUnblock(void*);

void clearRecordSheetPreloadWait(void* process) {
    const char* (*table)[2];
    signed char language;
    language = (signed char)saveSystemBlockAddress()[0x1BC8];
    table = lbl_80392AE0;
    filePreloadByName(table[language][widescreenFlagGet()], 0);
    language = (signed char)saveSystemBlockAddress()[0x1BC8];
    if (fileTableIsReady(table[language][widescreenFlagGet()])) {
        nodeUnblock(process);
    }
}
}
