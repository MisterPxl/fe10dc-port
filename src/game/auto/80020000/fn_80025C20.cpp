#include "game/names.h"
/* String command wrappers and log-entry replacement. */
extern "C" {
#if TARGET_PC
struct Result { unsigned char pad[0x18]; FE10_P32(void) value; };
#else
struct Result { unsigned char pad[0x18]; void* value; };
#endif
#if TARGET_PC
FE10_PROTO Result* menuNodeChainLastSameKind(p32arg);
#else
Result* menuNodeChainLastSameKind(int);
#endif
void procConfigModeSpawn(void*);
void unitListSpawnKind(int,void*);
extern unsigned char lbl_803CAB38[];
int menuSelectMapEnv(void*,int id) { procConfigModeSpawn(menuNodeChainLastSameKind(id)->value); return 5; }
int menuSelectMapUnits(void*,int id) { Result* r=menuNodeChainLastSameKind(id); unitListSpawnKind(lbl_803CAB38[0x11],r->value); return 5; }
struct Entry { unsigned char code, pad; short value; };
struct Log { int unk; Entry entries[1]; };
int eventReplaceType(Log* log, unsigned int code, int replacement, int value) {
 Entry* p=log->entries; int result=-1; int i=0;
 for (;;p++,i++) { if (!p->code) return result; if(code==p->code) {p->code=replacement;result=i;p->value=value;} }
 return result;
}
}
