// The armories and vendors of a campaign (docs/formats/campaign.md, "Shops"): the shop screens of the base, opened
// from an event on the map. No command of the game's scripts does that, so the host adds these. The builder calls
// them in this order: CampaignShopLoad, CampaignShopReady until it says yes, CampaignShopOpen, CampaignShopClose.
// The game does the same for the preparations: fn_80058798, fn_80058848 and fn_80059704.
#include "campaign_host.hpp"

#include "fe10/endian.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

extern "C" {
void* fe10_alloc(size_t size, size_t align);
extern int (*fe10_campaign_command)(unsigned word, const int* args); // in fn_801D20D4, which runs the commands of a script
extern int16_t lbl_804CB6AC, lbl_804CB6AE;            // room in the game's table of commands, and how many there are
extern void* lbl_804CB6B0;                            // the table, once it is there
int fn_800C3C3C(const char* name, void* function, uint8_t arguments); // adds a command
void fn_80076D48(const char* name, void* data);       // adds a name; keeps the pointer to it
void fn_80077174(const char* name);                   // removes it
void* fn_80076F54(const char* name);                  // null for an unknown one
extern char lbl_803CAB38[];                           // the state of the game
void* fn_8006074C(void* state);                       // the record of the chapter: its name comes first, big endian
void* fn_8009E898(void);                              // the process that runs events
void fn_801D5EC8(void);                               // the pictures of the menus: start to load,
int fn_801D5F7C(void);                                // loaded?,
void fn_801D5DFC(void);                               // use,
void fn_801D607C(void);                               // release
void* fn_801D5DC4(void);                              // the path of the texts and frames that go with them
void fn_8023F1A0(const char* path, int flags);        // starts to load a file
int fn_800626E0(void* state);                         // the gold of the army
int fn_8023F880(const char* path);                    // loaded?
void* fn_80075FB4(const char* path, int flags);       // adds the names that a file holds
void fn_800761F0(void* file);                         // removes them, and releases it
void* fn_80205778(void* parent, const char* stock);   // the armory
void* fn_80205AE4(void* parent, const char* stock);   // the shop for everything else
}

namespace fe10::campaign::host {
namespace {
constexpr unsigned first_word = 0xFE110000u; // no address of the game, nor a command of a script mod (0xFE10xxxx)
constexpr const char* stock_name = "CAMPAIGN_SHOP_STOCK";
constexpr int in_background = 0x80;

void* frames = nullptr;     // while a shop is loaded
const char* keeper = nullptr; // the name that we added for the shopkeepers

const char* path() { return static_cast<const char*>(fn_801D5DC4()); }

void report(const char* what) { std::fprintf(stderr, "fe10: campaign: shop %s, %d G\n", what, fn_800626E0(lbl_803CAB38)); }

int load(const int*) {
    if (frames) return 0;
    fn_801D5EC8();
    fn_8023F1A0(path(), in_background);
    return 1;
}

int ready(const int*) { return fn_8023F880(path()) && fn_801D5F7C(); }

// Lists of a shop: the address of an item ID and four bytes that limit how many there are, here none. In memory
// of the host the game reads them in our byte order (EntName in fn_80205778.cpp), not as in a file of the disc. Each
// list stays: a chapter has few, and they are small.
void* stock_of(const std::string& ids) {
    static std::vector<std::pair<std::string, void*>> known;
    for (auto& [text, list] : known) if (text == ids) return list;
    std::vector<uint32_t> words;
    std::istringstream in(ids);
    for (std::string id; in >> id;) {
        const char* name = keep(id);
        if (!name) return nullptr;
        words.insert(words.end(), {fe10_c32(name), 0});
    }
    words.insert(words.end(), {0, 0});
    auto* list = fe10_alloc(4 * words.size(), 4);
    if (!list) return nullptr;
    std::memcpy(list, words.data(), 4 * words.size());
    known.push_back({ids, list});
    return list;
}

// The screens ask who keeps the shops of this chapter. Muston has the armory and Aimee the rest, as in the base.
void hire() {
    static uint8_t* people = nullptr;
    static char* name = nullptr;
    if (!people) {
        people = static_cast<uint8_t*>(fe10_alloc(4, 4));
        name = static_cast<char*>(fe10_alloc(32, 4));
        if (!people || !name) return;
        for (uint8_t i = 0; i < 4; ++i) people[i] = uint8_t(i + 1);
    }
    const auto* chapter = static_cast<const char*>(fe10_p32(fe10_ld32(fn_8006074C(lbl_803CAB38))));
    std::snprintf(name, 32, "SHOP_PERSON_%s", chapter);
    if (fn_80076F54(name)) return; // the file of the disc is loaded
    fn_80076D48(name, people);
    keeper = name;
}

int open(const int* args) {
    auto* stock = stock_of(static_cast<const char*>(fe10_p32(uint32_t(args[1]))));
    if (!stock || frames) return 0;
    fn_801D5DFC();
    frames = fn_80075FB4(path(), in_background);
    hire();
    fn_80076D48(stock_name, stock);
    report("open");
    // As a child of the events, so that the script stands still until the player leaves.
    (args[0] ? fn_80205AE4 : fn_80205778)(fn_8009E898(), stock_name);
    return 1;
}

int close(const int*) {
    if (!frames) return 0;
    fn_80077174(stock_name);
    if (keeper) fn_80077174(keeper);
    keeper = nullptr;
    fn_800761F0(frames);
    frames = nullptr;
    fn_801D607C();
    report("closed");
    return 1;
}

struct Command { const char* name; uint8_t arguments; int (*run)(const int*); };
constexpr Command commands[]{{"CampaignShopLoad", 0, load}, {"CampaignShopReady", 0, ready},
                             {"CampaignShopOpen", 2, open}, {"CampaignShopClose", 0, close}};

int run(unsigned word, const int* args) {
    const unsigned i = word - first_word;
    return i < std::size(commands) ? commands[i].run(args) : 0;
}
} // namespace

// The game makes its table of commands as it starts. Chapters come long after.
void serve_shops() {
    if (!lbl_804CB6B0 || fn_80076F54(commands[0].name)) return;
    fe10_campaign_command = run;
    for (unsigned i = 0; i < std::size(commands); ++i) {
        if (lbl_804CB6AE < lbl_804CB6AC &&
            fn_800C3C3C(keep(commands[i].name), reinterpret_cast<void*>(fe10_win + first_word + i), commands[i].arguments)) continue;
        std::fprintf(stderr, "fe10: campaign: the game has no room for the commands of the shops\n");
        std::exit(3);
    }
}

} // namespace fe10::campaign::host
