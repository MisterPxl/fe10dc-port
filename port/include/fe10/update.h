/* fe10/update.h: updates of the game itself (update.cpp, docs/port/UPDATE.md) */
#ifndef FE10_UPDATE_H
#define FE10_UPDATE_H

#ifdef __cplusplus
extern "C" {
#endif
const char* fe10_version(void);        /* port/version.txt (host_main.cpp) */
/* before anything else in main(): a new version that did not get through its first start is
   replaced by the old one (does not return then). Weak defaults: host_main.cpp */
void fe10_update_boot(void);
/* the program ends or restarts because the player wanted it: no failed first start */
void fe10_update_clean_exit(void);
void fe10_update_frame(void);          /* game thread, every frame (mods.cpp) */
#ifdef __cplusplus
}
#include <string>
void fe10_update_menu(void);           /* the Advanced View part */
std::string fe10_update_value(void);   /* mod menu: value of the entry "Updates", "" = nothing new */
std::string fe10_update_note(void);    /* file menu: one line, "" = nothing to say */

#endif
#endif
