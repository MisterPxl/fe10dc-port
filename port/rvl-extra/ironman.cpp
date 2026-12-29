/* Ironman (docs/port/MODS.md): a game that was started with settings.ini [rules] ironman = on has no way back.
   Rewind, checkpoints and Restart Chapter are off, and who falls is written down at once in
   <user dir>/ironman/<number of the game>.txt. Whichever save of that game is read later, they are fallen in it too.

   The number is the playthrough ID that every save of a game has (docs/formats/save.md), so the rule belongs to the game
   and not to the setting. The saves themselves stay as the console writes them: elsewhere, without this folder, it is an
   ordinary game. Who may not die in a chapter only retreats, and who ends the game is not written down. */
#include "fe10/mods.h"
#include "fe10/mod_catalog.hpp"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <set>
#include <string>

#include "fe10/endian.h"
#include "../../src/game/rules.h"

extern "C" {
extern uint8_t lbl_80429400[];   /* save header in memory: +0x10 the number, +0x44 kind of game (0 = the story) */
extern uint8_t* lbl_804CB810;    /* unit table, 0x3F0 per unit */
}

namespace {
namespace fs = std::filesystem;
constexpr int kUnits = 254;
std::mutex gMu;
uint64_t gGame;                  /* the game that gFallen belongs to */
bool gActive;
std::set<std::string> gFallen;

uint64_t number() {
    uint64_t n;
    memcpy(&n, lbl_80429400 + 0x10, sizeof n);
    return n;
}
bool story() { return (lbl_80429400[0x44] & 3) == 0; }
fs::path file(uint64_t game) {
    char name[32];
    snprintf(name, sizeof name, "%016llx.txt", (unsigned long long)game);
    return fe10::mods::host_path(fe10_user_dir()) / "ironman" / name;
}
/* reads the list of the game in memory when it is another one than before; gMu is held */
void follow() {
    const uint64_t game = number();
    if (game == gGame) return;
    gGame = game;
    gFallen.clear();
    std::ifstream in(file(game));
    gActive = game && in.good();
    for (std::string line; std::getline(in, line);)
        if (line.rfind("PID_", 0) == 0) gFallen.insert(line);
    if (gActive) fprintf(stderr, "fe10: Ironman game, %zu fallen\n", gFallen.size());
}
}  // namespace

extern "C" {
int fe10_ironman_active(void) {
    std::lock_guard lk{gMu};
    follow();
    return gActive && story();
}
void fe10_ironman_new_game(void) {
    if (!fe10_setting_bool("rules.ironman", 0) || !story()) return;
    std::lock_guard lk{gMu};
    const uint64_t game = number();
    std::error_code ec;
    fs::create_directories(file(game).parent_path(), ec);
    std::ofstream out(file(game), std::ios::app);
    out.flush();
    if (!out) fprintf(stderr, "fe10: Ironman: %s cannot be written, this is an ordinary game\n", fe10::mods::path_text(file(game)).c_str());
    gGame = 0;
}
void fe10_ironman_fell(const void* unit) {
    const char* pid = fe10_unit_pid(unit);
    if (!pid || !fe10_ironman_active()) return;
    std::lock_guard lk{gMu};
    if (!gFallen.insert(pid).second) return;
    std::ofstream out(file(gGame), std::ios::app);
    out << pid << "\n";
    out.flush();
    fprintf(stderr, "fe10: Ironman: %s has fallen%s\n", pid, out ? "" : ", but the file cannot be written");
}
void fe10_ironman_loaded(void) {
    if (!fe10_ironman_active()) return;
    std::lock_guard lk{gMu};
    for (int i = 0; i < kUnits && !gFallen.empty(); i++) {
        uint8_t* u = lbl_804CB810 + i * 0x3F0;
        const uint32_t army = *(const uint32_t*)(u + 0xF4);
        const char* pid = *(const uint32_t*)(u + 0xEC) && army ? fe10_unit_pid(u) : nullptr;
        if (!pid || !gFallen.count(pid)) continue;
        const int side = ((const uint8_t*)fe10_p32(army))[8];   /* the player's, the bench, or a party led by somebody else */
        if (side != 0 && side != 5 && (side < 7 || side > 10)) continue;
        fe10_unit_mark_fallen(u);
        fprintf(stderr, "fe10: Ironman: %s stays fallen\n", pid);
    }
}
}  // extern "C"
