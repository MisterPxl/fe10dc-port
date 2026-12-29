#include "game/names.h"
#include "game/rD_8008E3B4/types.h"

#pragma use_lmw_stmw on

void scriptRegisterCommand(const char* name, void* func, int nargs);
extern char lbl_803649D4[];
#if TARGET_PC
FE10_PROTO int scriptScriptMovieStart(void);
FE10_PROTO int scriptScriptMovieReference(char *);
FE10_PROTO int scriptScriptMoviePlay(char *);
FE10_PROTO int scriptScriptMoviePreLoad(char *);
FE10_PROTO int scriptScriptMovieWait(void);
FE10_PROTO int scriptScriptMovieEnd(void);
FE10_PROTO int scriptSetTalkTick(int);
#else
void scriptScriptMovieStart();
void scriptScriptMovieReference();
void scriptScriptMoviePlay();
void scriptScriptMoviePreLoad();
void scriptScriptMovieWait();
void scriptScriptMovieEnd();
void scriptSetTalkTick();
#endif

void scriptApiRegisterMovie(void)
{
    scriptRegisterCommand(lbl_803649D4 + 0x22, scriptScriptMovieStart, 0);
    scriptRegisterCommand(lbl_803649D4 + 0x33, scriptScriptMovieReference, 1);
    scriptRegisterCommand(lbl_803649D4 + 0x48, scriptScriptMoviePlay, 1);
    scriptRegisterCommand(lbl_803649D4 + 0x58, scriptScriptMoviePreLoad, 1);
    scriptRegisterCommand(lbl_803649D4 + 0x6b, scriptScriptMovieWait, 0);
    scriptRegisterCommand(lbl_803649D4 + 0x7b, scriptScriptMovieEnd, 0);
    scriptRegisterCommand(lbl_803649D4 + 0x8a, scriptSetTalkTick, 1);
}
