#include "fe10/names.h"
// The armories and vendors of a campaign (docs/formats/campaign.md, "Shops"): the shop screens of the base, opened
// from an event on the map. No command of the game's scripts does that, so the host adds these. The builder calls
// them in this order: CampaignShopLoad, CampaignShopReady until it says yes, CampaignShopOpen, CampaignShopClose.
// The game does the same for the preparations: basesShopTablesLoad, shopItemListLoad and prepProcDtor.
#include "build.hpp"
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
extern int (*fe10_campaign_command)(unsigned word, const int* args); // in scriptVmCallNative, which runs the commands of a script
extern int fe10_campaign_shop;                        // in tabScrollListEntryListIndex, which picks the page of an item at a vendor: 1 there, 2 at a secret shop
extern int (*fe10_may_visit)(void* unit);             // in menuIsActiveVisit, whether a unit has Visit in its menu
extern int16_t lbl_804CB6AC, lbl_804CB6AE;            // room in the game's table of commands, and how many there are
extern void* lbl_804CB6B0;                            // the table, once it is there
int scriptRegisterCommand(const char* name, void* function, uint8_t arguments); // adds a command
void residentSymbolAdd(const char* name, void* data);       // adds a name; keeps the pointer to it
void residentSymbolRemove(const char* name);                   // removes it
void* residentSymbolFind(const char* name);                  // null for an unknown one
extern char lbl_803CAB38[];                           // the state of the game
void* gameDataCurrentChapterRecord(void* state);                       // the record of the chapter: its name comes first, big endian
void* eventParentGet(void);                              // the process that runs events
void baseCardSheetsPreload(void);                               // the pictures of the menus: start to load,
int baseCardSheetsAreReady(void);                                // loaded?,
void baseCardLoadSheets(void);                               // use,
void baseCardSheetsRelease(void);                               // release
void* basesRectFileNameByLanguage(void);                              // the path of the texts and frames that go with them
void filePreloadByName(const char* path, int flags);        // starts to load a file
int gameDataMoneyGet(void* state);                         // the gold of the army
int fileTableIsReady(const char* path);                    // loaded?
void* residentFileLoadLinkedFlags(const char* path, int flags);       // adds the names that a file holds
void residentFileReleaseRef(void* file);                         // removes them, and releases it
extern uint8_t* lbl_804CB810;                         // the units
void* procBaseWeaponShopSpawn(void* parent, const char* stock);   // the armory
void* procBaseItemShopSpawn(void* parent, const char* stock);   // the shop for everything else
}

namespace fe10::campaign::host {
namespace {
constexpr unsigned first_word = 0xFE110000u; // no address of the game, nor a command of a script mod (0xFE10xxxx)
constexpr const char* stock_name = "CAMPAIGN_SHOP_STOCK";
constexpr int in_background = 0x80;

void* frames = nullptr;     // while a shop is loaded
const char* keeper = nullptr; // the name that we added for the shopkeepers

const char* path() { return static_cast<const char*>(basesRectFileNameByLanguage()); }

void report(const char* what) { std::fprintf(stderr, "fe10: campaign: shop %s, %d G\n", what, gameDataMoneyGet(lbl_803CAB38)); }

int load(const int*) {
    if (frames) return 0;
    baseCardSheetsPreload();
    filePreloadByName(path(), in_background);
    return 1;
}

int ready(const int*) { return fileTableIsReady(path()) && baseCardSheetsAreReady(); }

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
    const auto* chapter = static_cast<const char*>(fe10_p32(fe10_ld32(gameDataCurrentChapterRecord(lbl_803CAB38))));
    std::snprintf(name, 32, "SHOP_PERSON_%s", chapter);
    if (residentSymbolFind(name)) return; // the file of the disc is loaded
    residentSymbolAdd(name, people);
    keeper = name;
}

int open(const int* args) {
    auto* stock = stock_of(static_cast<const char*>(fe10_p32(uint32_t(args[1]))));
    if (!stock || frames) return 0;
    baseCardLoadSheets();
    frames = residentFileLoadLinkedFlags(path(), in_background);
    hire();
    residentSymbolAdd(stock_name, stock);
    report("open");
    fe10_campaign_shop = args[0]; // the disc's vendors have neither tomes nor weapons, so their screen would not show them
    // As a child of the events, so that the script stands still until the player leaves.
    (args[0] ? procBaseItemShopSpawn : procBaseWeaponShopSpawn)(eventParentGet(), stock_name);
    return 1;
}

int close(const int*) {
    if (!frames) return 0;
    fe10_campaign_shop = 0;
    residentSymbolRemove(stock_name);
    if (keeper) residentSymbolRemove(keeper);
    keeper = nullptr;
    residentFileReleaseRef(frames);
    frames = nullptr;
    baseCardSheetsRelease();
    report("closed");
    return 1;
}

// Whether characters who are alive have so many levels, added up, more than others: CampaignLevels(people, least, others, gained).
// With `gained`, only the levels since they joined, 20 for a promotion. Each name then has the first level and class after it.
int levels(const int* args) {
    auto sum = [&](int list) {
        const auto* text = static_cast<const char*>(fe10_p32(uint32_t(list)));
        std::istringstream in(text ? text : "");
        int total = 0;
        for (std::string who; in >> who;) {
            int first = 0;
            std::string role;
            if (args[3]) in >> first >> role;
            for (int i = 0; lbl_804CB810 && i < 254; ++i) {
                const auto* unit = lbl_804CB810 + i*0x3f0;
                const auto follow = [](const void* at) { return fe10_p32(*static_cast<const uint32_t*>(at)); }; // or null
                const auto name = [&](int record) {
                    const void* at = follow(unit + record);
                    return at ? static_cast<const char*>(follow(at)) : nullptr;
                };
                const char* person = name(0xec);
                if (!person || who != person || int8_t(unit[0x114]) <= 0) continue;
                const char* job = name(0xf0);
                total += unit[0xfe] - first + (args[3] && job && role != job ? 20 : 0);
                break;
            }
        }
        return total;
    };
    const int own = sum(args[0]), others = sum(args[2]);
    std::fprintf(stderr, "fe10: campaign: %s levels: %d, against %d\n", args[3] ? "gained" : "all", own, others);
    return own - others >= args[1];
}

std::vector<editor::rd::Members> members;

const uint8_t* follow(const void* at) { return static_cast<const uint8_t*>(fe10_p32(*static_cast<const uint32_t*>(at))); } // or null

// As in the ROM of The Blazing Blade: whoever stands on the tile has to carry the item. Nothing tells the others that there is a shop.
int may_visit(void* visitor) {
    if (const int fights = arena_takes(visitor); fights >= 0) return fights;
    const auto* unit = static_cast<const uint8_t*>(visitor);
    const auto* chapter = static_cast<const char*>(fe10_p32(fe10_ld32(gameDataCurrentChapterRecord(lbl_803CAB38))));
    for (const auto& shop : members) {
        if (shop.x != int8_t(unit[0x102]) || shop.y != int8_t(unit[0x103]) || shop.script != chapter) continue;
        for (int slot = 0; slot < 7; ++slot) {
            const auto* item = follow(unit + 0x1bc + slot*0x28);
            if (item && shop.item == reinterpret_cast<const char*>(follow(item))) return 1;
        }
        return 0;
    }
    return 1;
}

const Command shop_commands[]{{"CampaignShopLoad", 0, load}, {"CampaignShopReady", 0, ready},
                             {"CampaignShopOpen", 2, open}, {"CampaignShopClose", 0, close},
                             {"CampaignLevels", 4, levels}};

const std::vector<Command>& commands() {
    static const std::vector<Command> all = [] {
        std::vector<Command> list(std::begin(shop_commands), std::end(shop_commands));
        list.insert(list.end(), arena_commands().begin(), arena_commands().end());
        return list;
    }();
    return all;
}

int run(unsigned word, const int* args) {
    const unsigned i = word - first_word;
    return i < commands().size() ? commands()[i].run(args) : 0;
}
} // namespace

void share_members(const std::vector<editor::rd::Members>& shops) {
    members = shops;
    fe10_may_visit = may_visit;
}

// The game makes its table of commands as it starts. Chapters come long after.
void serve_shops() {
    if (!lbl_804CB6B0 || residentSymbolFind(commands()[0].name)) return;
    fe10_campaign_command = run;
    for (unsigned i = 0; i < commands().size(); ++i) {
        if (lbl_804CB6AE < lbl_804CB6AC &&
            scriptRegisterCommand(keep(commands()[i].name), reinterpret_cast<void*>(fe10_win + first_word + i), commands()[i].arguments)) continue;
        std::fprintf(stderr, "fe10: campaign: the game has no room for the commands of a campaign\n");
        std::exit(3);
    }
}

} // namespace fe10::campaign::host
