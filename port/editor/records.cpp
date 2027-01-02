// New records in FE10Data.cms. Layout and what the game accepts: docs/formats/fe10data.md, "Adding
// records". Independent check: tools/formats/fe10data.py.
#include "build.hpp"
#include "document.hpp"
#include "music.hpp"

#include <algorithm>
#include <cstring>
#include <set>
#include <tuple>

namespace fe10::editor::rd {
namespace {
constexpr uint32_t chapter_size = 0xb4;

struct Table {
    const char* label;
    uint32_t id;                                  // offset of the ID pointer in a record
    uint32_t (*length)(const Bytes&, uint32_t);   // 0 when the record runs past the data
};

bool room(const Bytes& b, uint64_t at, uint64_t n) { return at + n <= b.size(); }

uint32_t person_length(const Bytes& b, uint32_t at) {
    return room(b, at, 4) ? 0x20 + 4*b[at] + 20 + 0x1c : 0;
}
uint32_t job_length(const Bytes& b, uint32_t at) {
    return room(b, at, 0x34) ? 0x3c + 4*b[at+0x31] + 4 + 4*b[at+0x32] + 0x20 : 0;
}
uint32_t item_length(const Bytes& b, uint32_t at) {
    if (!room(b, at, 0x38)) return 0;
    const uint32_t n = 0x38 + 4*(b[at+0x35] + b[at+0x36]) + (b[at+0x37] & 1 ? 10 : 0) + (b[at+0x37] & 2 ? 8 : 0);
    return (n + 3) & ~3u;
}
constexpr Table persons{"PersonData", 4, person_length}, jobs{"JobData", 0, job_length}, items{"ItemData", 0, item_length};

// A record taken out of the file: its bytes, and where its pointers lead (data offsets).
struct Record {
    Bytes bytes;
    std::map<uint32_t, uint32_t> pointers;
    std::map<uint32_t, string> texts; // pointers to new strings

    void text(uint32_t at, string s) {
        pointers.erase(at);
        texts[at] = std::move(s);
    }
    void drop(uint32_t at) { // one word, everything after it moves up
        bytes.erase(bytes.begin() + at, bytes.begin() + at + 4);
        std::map<uint32_t, uint32_t> moved;
        for (auto& [field, target] : pointers) if (field != at) moved[field > at ? field - 4 : field] = target;
        pointers.swap(moved);
    }
    void insert(uint32_t at, string s) { // one word before that offset, a pointer to a new string
        bytes.insert(bytes.begin() + at, 4, uint8_t(0));
        std::map<uint32_t, uint32_t> moved;
        for (auto& [field, target] : pointers) moved[field >= at ? field + 4 : field] = target;
        pointers.swap(moved);
        std::map<uint32_t, string> kept;
        for (auto& [field, value] : texts) kept[field >= at ? field + 4 : field] = std::move(value);
        texts.swap(kept);
        texts[at] = std::move(s);
    }
};

class Data {
    Image& image;
    std::set<uint32_t> fields;
public:
    explicit Data(Image& i) : image(i), fields(i.pointers.begin(), i.pointers.end()) {}
    ~Data() { image.pointers.assign(fields.begin(), fields.end()); }

    string text(uint32_t at) const { // of a pointer field, empty for a null one
        return fields.count(at) ? target(be(image.data, at)) : string{};
    }
    string target(uint32_t at) const { // where a pointer leads
        const auto from = image.data.begin() + std::min<size_t>(at, image.data.size());
        return {from, std::find(from, image.data.end(), uint8_t(0))};
    }
    void point(uint32_t at, uint32_t target) {
        set_be(image.data, at, target);
        fields.insert(at);
    }
    void clear(uint32_t at) {
        set_be(image.data, at, 0);
        fields.erase(at);
    }
    void write(uint32_t at, const string& s) {
        const auto target = uint32_t(push(image.data, s));
        point(at, target);
    }
    Record take(uint32_t at, uint32_t size) const {
        Record r{Bytes(image.data.begin() + at, image.data.begin() + at + size), {}, {}};
        for (auto f = fields.lower_bound(at); f != fields.end() && *f < at + size; ++f)
            r.pointers[*f - at] = be(image.data, *f);
        return r;
    }
    // At the end of the data, which must be aligned. New strings come later: records stay together.
    uint32_t put(const Record& r) {
        const auto at = uint32_t(image.data.size());
        image.data.insert(image.data.end(), r.bytes.begin(), r.bytes.end());
        for (auto& [field, target] : r.pointers) point(at + field, target);
        return at;
    }
    std::optional<std::map<string, std::pair<uint32_t, uint32_t>>> walk(const Table& t, uint32_t& begin, uint32_t& end) const {
        auto label = image.find(t.label);
        if (!label || !room(image.data, label->offset, 4)) return {};
        begin = label->offset;
        end = begin + 4;
        std::map<string, std::pair<uint32_t, uint32_t>> found;
        for (uint32_t n = be(image.data, begin); n; --n) {
            const uint32_t size = t.length(image.data, end);
            if (!size || !room(image.data, end, size)) return {};
            found.emplace(text(end + t.id), std::pair{end, size});
            end += size;
        }
        return found;
    }
    // Moves the table to the end of the data and adds the records to it. The old bytes stay unused.
    // `instead` takes the place of records that are there, by ID.
    bool grow(const Table& t, const std::vector<Record>& added, const std::map<string, Record>& instead = {}) {
        uint32_t begin = 0, end = 0;
        const auto known = walk(t, begin, end);
        if (!known) return false;
        align(image.data);
        const uint32_t count = be(image.data, begin) + uint32_t(added.size());
        std::vector<std::pair<uint32_t, const Record*>> made;
        std::map<uint32_t, std::pair<uint32_t, const Record*>> gaps; // where the replaced ones start and end
        for (auto& [id, r] : instead) {
            const auto [at, size] = known->at(id);
            gaps[at] = {at + size, &r};
        }
        uint32_t from = begin;
        const auto to = uint32_t(image.data.size());
        for (auto& [at, gap] : gaps) {
            put(take(from, at - from));
            made.push_back({put(*gap.second), gap.second});
            from = gap.first;
        }
        put(take(from, end - from));
        for (auto& r : added) made.push_back({put(r), &r});
        for (auto& [at, r] : made)
            for (auto& [field, s] : r->texts) write(at + field, s);
        set_be(image.data, to, count);
        for (auto& l : image.labels) if (l.offset == begin && l.name == t.label) l.offset = to;
        return true;
    }
};
int8_t s8(uint8_t v) { return int8_t(v); }

// Offsets in a record of ItemData, in the order of weapon_numbers, and in the numbers at the end of the others.
// The game's words for weapon_types, in the order of a rank string.
constexpr const char* disc_types[]{"sword", "lance", "axe", "bow", "knife", "blow", "flame", "thunder", "wind", "light", "dark", "rod"};
constexpr const char* disc_kinds[]{"SFXC_ARMOR", "SFXC_KNIGHT", "SFXC_FLY", "SFXC_BEAST", "SFXC_DRAGON"}; // as effective_kinds
constexpr uint32_t weapon_offset = 0x28, item_rank = 0x14, item_icon = 0x24, item_price = 0x26;
constexpr uint32_t job_ranks = 0x24, job_best = 0x28, job_con = 0x2c, job_movement = 0x34, job_sight = 0x37, job_skills = 0x3c, person_ranks = 0x1c, person_skills = 0x20;

// TerrainData: a fixed number of records of 16 bytes. The third word points at a block that variants share, with
// terrain_numbers at these places. Units that fly have a set of their own, in 3 to 5.
constexpr uint32_t terrain_records = 199, terrain_block = 0x2c, terrain_place[]{0, 1, 2, 6}, terrain_flags = 7;
// Then a cost for each kind of movement, 0xff for none. The kinds of terrain_walkers, from the classes of the disc that have them;
// 14 and more are laguz, dragons and the people of the villages.
constexpr struct { uint32_t first, last; } terrain_cost[]{{20, 23}, {24, 25}, {26, 27}, {28, 29}, {30, 30}, {31, 32}, {33, 33}};
static_assert(std::size(terrain_cost) == std::size(terrain_walkers));
uint32_t terrain_record(const Image& image, uint32_t index) { return image.find("TerrainData")->offset + 4 + 16*index; }
// Index by name; the first one counts, as in the game. Nothing when the table is not as expected.
std::optional<std::map<string, uint32_t>> find_terrains(const Image& image, const Data& data) {
    auto label = image.find("TerrainData");
    if (!label || !room(image.data, label->offset, 4 + terrain_records*16)) return {};
    std::map<string, uint32_t> found;
    for (uint32_t i = 0; i < terrain_records; ++i) {
        const uint32_t at = terrain_record(image, i);
        if (!room(image.data, be(image.data, at + 8), terrain_block)) return {};
        found.emplace(data.text(at), i);
    }
    return found;
}

// Skills of the disc. The game keeps some to itself, such as SID_FLY or SID_HIGHER: no name on screen, no cost.
// A copy keeps those, and a project cannot name them, except the one that opens chests and doors without a key.
constexpr char keyless[] = "SID_KEYFREE";
std::map<string, bool> read_skills(const Image& image, const Data& data) { // ID, true for one players see
    std::map<string, bool> found;
    auto label = image.find("SkillData");
    if (!label || !room(image.data, label->offset, 4)) return found;
    const uint32_t count = be(image.data, label->offset);
    if (!room(image.data, label->offset + 4, uint64_t(count)*0x2c)) return found;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t at = label->offset + 4 + i*0x2c;
        found[data.text(at)] = image.data[at + 0x1d] != 3 || image.data[at + 0x1e] != 0;
    }
    return found;
}

// The game's letter for a rank. SS is a star there.
char letter(const string& rank) { return rank == "SS" ? '*' : rank[0]; }
size_t rank_order(char c) { return string("-EDCBAS*").find(c); }
string rank_name(char c) { return c == '*' ? "SS" : string(1, c); }
std::map<string, string> read_ranks(const string& letters) {
    std::map<string, string> ranks;
    for (size_t i = 0; i < std::min(letters.size(), std::size(weapon_types)); ++i)
        if (rank_order(letters[i]) - 1 < std::size(weapon_ranks)) ranks[weapon_types[i]] = rank_name(letters[i]);
    return ranks;
}
} // namespace

size_t weapon_type(const string& type) {
    return size_t(std::find(std::begin(weapon_types), std::end(weapon_types), type) - std::begin(weapon_types));
}

string weapon_kind(const string& word) {
    const auto at = std::find(std::begin(disc_types), std::end(disc_types), word) - std::begin(disc_types);
    return size_t(at) < std::size(weapon_types) ? weapon_types[at] : string{};
}
bool in_triangle(const string& kind) { // 3SukumiData has no row for the others
    for (const char* none : {"", "bow", "knife", "strike", "staff"}) if (kind == none) return false;
    return true;
}
// The pages of the two shops of the game. What is on neither stays invisible there: claws and the like. The page of the
// staves has the tomes too, while a campaign's vendor is open (campaign_shop.cpp).
bool sells(const string& shop, const string& type) {
    if (shop == "secret") return sells("armory", type) || sells("vendor", type); // all on the page of the bargains
    for (const char* tome : {"flame", "thunder", "wind", "light", "dark"}) if (type == tome) return true;
    if (shop == "vendor") return type == "rod" || type == "item" || type == "card";
    for (const char* arm : {"sword", "lance", "axe", "bow", "ballista", "knife"}) if (type == arm) return true;
    return false;
}

namespace {
template<class T>
const T* by_id(const std::vector<T>& list, const string& id) {
    for (auto& entry : list) if (entry.id == id) return &entry;
    return nullptr;
}
// An ID a project may name: the prefix, then capitals, digits, _ and /.
bool portable(const string& id, const char* prefix) {
    return id.size() > 4 && id.size() <= 64 && id.rfind(prefix, 0) == 0 &&
           id.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_/") == string::npos;
}
// The game's own name, or the ID without its prefix when the disc has no plain text for it.
string shown(const Messages& names, const string& label, const string& id) {
    auto found = names.find(label);
    if (found != names.end() && !found->second.empty() &&
        std::all_of(found->second.begin(), found->second.end(), [](char c) { return c >= 32 && c < 127; }))
        return found->second;
    return id.substr(4);
}
// The weapon to give a unit of a class when nothing says otherwise: the cheapest of the lowest rank of
// its best type. A staff only for a class with nothing to attack with. Nothing for a class with a natural
// weapon: the game arms its units itself.
// Those who transform have two classes, each with the ID of the other.
enum class Form { One, Person, Beast };
Form other_form(const Data& data, const Image& image, uint32_t job) {
    if (data.text(job + 0x18).empty()) return Form::One;
    for (uint32_t i = 0; i < image.data[job + 0x31]; ++i) if (data.text(job + job_skills + 4*i) == "SID_LYCANTHROPE") return Form::Beast;
    return Form::Person;
}

string basic_weapon(const string& natural, const string& ranks, const std::vector<Catalog::Gear>& gear) {
    if (!natural.empty()) return {};
    const string order = "EDCBAS";
    size_t best = 0;
    int type = -1;
    for (size_t i = 0; i < std::min<size_t>(ranks.size(), 12); ++i) {
        const auto rank = order.find(ranks[i]);
        if (rank == string::npos || (i == 11 && type >= 0)) continue;
        if (rank + 1 > best) best = rank + 1, type = int(i);
    }
    if (type < 0) return {};
    for (const char* rank : {"E", "D", "C"}) { // no dark tome is below C
        const Catalog::Gear* cheapest = nullptr;
        for (auto& g : gear)
            if (g.type == disc_types[type] && g.rank == rank && g.price > 0 && (!cheapest || g.price < cheapest->price))
                cheapest = &g;
        if (cheapest) return cheapest->id;
    }
    return {};
}
// The folder of a map model may have full-width letters: the disc's list is Shift-JIS, its files are Unicode.
string file_name(const string& s) {
    string out;
    for (size_t i = 0; i < s.size(); ++i) {
        const auto lead = uint8_t(s[i]), trail = i + 1 < s.size() ? uint8_t(s[i+1]) : uint8_t(0);
        if (lead == 0x82 && trail >= 0x81 && trail <= 0x9a) { // a to z, U+FF41 on
            out += "\xef\xbd";
            out += char(trail);
            ++i;
        } else out += s[i];
    }
    return out;
}
// FE10Anim.cms by animation ID (AID): docs/formats/graphics.md 5.9.
std::map<string, Catalog::Look> map_models(const Disc& disc) {
    Bytes packed, plain;
    Image image;
    std::map<string, Catalog::Look> looks;
    if (!disc("FE10Anim.cms", packed) || !lz10_read(packed, plain) || !image.read(plain)) return looks;
    const auto& b = image.data;
    auto text = [&](uint64_t at) -> string {
        if (at >= b.size()) return {};
        return {b.begin() + at, std::find(b.begin() + at, b.end(), uint8_t(0))};
    };
    const auto* list = image.find("FE10AnimHeader");
    if (!list || !room(b, list->offset, 4)) return looks;
    const size_t count = size_t(b[list->offset]) << 8 | b[list->offset+1];
    if (!room(b, list->offset, 4 + 0x14*uint64_t(count))) return looks;
    for (size_t i = 0; i < count; ++i) {
        const size_t at = list->offset + 4 + 0x14*i, record = be(b, at + 0x10);
        if (room(b, record, 4)) looks[text(be(b, at))] = {file_name(text(be(b, record))), file_name(text(be(b, at + 0xc)))};
    }
    return looks;
}
} // namespace

const Catalog::Job* Catalog::job(const string& id) const { return by_id(jobs, id); }
const Catalog::Person* Catalog::person(const string& id) const { return by_id(people, id); }
const Catalog::Gear* Catalog::item(const string& id) const { return by_id(gear, id); }

string read_catalog(const Disc& disc, Catalog& out) {
    Bytes packed, plain_data, text;
    Image image, messages_image;
    if (!disc("FE10Data.cms", packed) || !lz10_read(packed, plain_data) || !image.read(plain_data))
        return "Cannot read FE10Data.cms on your disc.";
    if (!disc("Mess/e_common.m", text) || !messages_image.read(text))
        return "Cannot read the names of your disc.";
    Messages names;
    for (auto& label : messages_image.labels) {
        const auto from = messages_image.data.begin() + label.offset;
        names[label.name] = string(from, std::find(from, messages_image.data.end(), uint8_t(0)));
    }
    const Data data(image);
    uint32_t begin = 0, end = 0;
    const auto people = data.walk(persons, begin, end), classes = data.walk(jobs, begin, end),
               things = data.walk(items, begin, end);
    if (!people || !classes || !things) return "FE10Data.cms has an unknown layout.";

    const auto looks = map_models(disc);
    auto look = [&](const string& aid) {
        const auto found = looks.find(aid);
        return found == looks.end() ? Catalog::Look{} : found->second;
    };
    std::map<string, uint32_t> tiers; // which of a person's four models a class shows
    Catalog c;
    for (auto& [id, where] : *things) {
        const uint32_t at = where.first;
        if (!portable(id, "IID_")) continue;
        c.gear.push_back({id, shown(names, data.text(at + 4), id), data.text(at + 0x0c), data.text(at + 0x14),
                          image.data[at + 0x2c], int(image.data[at + 0x26] << 8 | image.data[at + 0x27])});
    }
    for (auto& [id, where] : *classes) {
        const auto [at, size] = where;
        if (!portable(id, "JID_")) continue;
        const uint32_t stats = at + size - 0x20; // caps, then bases
        auto natural = data.text(at + 0x1c);
        c.jobs.push_back({id, shown(names, data.text(at + 4), id),
                          basic_weapon(natural, data.text(at + 0x24), c.gear), image.data[at + 0x35],
                          s8(image.data[stats + 8]), image.data[stats], !natural.empty(),
                          other_form(data, image, at) == Form::Person, look(data.text(at + 0x20)), read_ranks(data.text(at + job_ranks)),
                          other_form(data, image, at) == Form::Beast ? natural : string{}});
        for (uint32_t i = 0; i < image.data[at + 0x31]; ++i) {
            const auto skill = data.text(at + 0x3c + 4*i);
            if (skill == "SID_HIGHER") tiers[id] = 1;
            else if (skill == "SID_HIGHEST") tiers[id] = 2;
        }
    }
    std::map<string, int> faces; // a face many persons wear is that of an army
    for (auto& [id, where] : *people) ++faces[data.text(where.first + 0x10)];
    for (auto& [id, where] : *people) {
        const uint32_t at = where.first;
        if (!portable(id, "PID_")) continue;
        const uint32_t tail = at + 0x20 + 4*image.data[at] + 20; // past the skills and battle models
        const auto job = data.text(at + 0x14);
        const auto* role = c.job(job);
        if (!role) continue;
        const auto own = look(data.text(tail - 16 + 4*tiers[job])); // unitAnimSetName: the class's model without one
        c.people.push_back({id, shown(names, data.text(at + 8), id), job, s8(image.data[tail + 9]),
                            image.data[tail + 1] == 0xff,
                            image.data[tail + 1] != 0xff && data.text(at + 8) == "M" + id && faces[data.text(at + 0x10)] < 10,
                            own.folder.empty() ? role->look : own});
    }
    auto order = [](auto& list) {
        std::sort(list.begin(), list.end(), [](auto& a, auto& b) { return std::tie(a.name, a.id) < std::tie(b.name, b.id); });
    };
    order(c.jobs);
    order(c.people);
    order(c.gear);

    c.music = pieces(disc, names);

    const auto skills = read_skills(image, data);
    for (auto& [id, seen] : skills) if (seen && portable(id, "SID_")) c.skills.push_back({id, shown(names, "M" + id, id)});
    if (skills.count(keyless)) c.skills.push_back({keyless, "Opens locks"});
    order(c.skills);
    auto known = [&](uint32_t count, uint32_t list) {
        std::vector<string> found;
        for (uint32_t i = 0; i < image.data[count]; ++i) {
            const auto id = data.text(list + 4*i);
            if (auto skill = skills.find(id); skill != skills.end() && skill->second) found.push_back(id);
        }
        return found;
    };
    for (auto& [id, where] : *classes) {
        const auto [at, size] = where;
        auto& v = c.values[id];
        const uint32_t caps = at + size - 0x20; // then bases
        for (uint32_t i = 0; i < grown_stats; ++i) {
            v.caps[stat_names[i]] = image.data[caps + i];
            v.stats[stat_names[i]] = i == 5 ? 0 : s8(image.data[caps + 8 + i]); // the game ignores this luck
        }
        v.stats["con"] = image.data[at + job_con];
        v.sight = image.data[at + job_sight];
        v.ranks = read_ranks(data.text(at + job_best));
        v.skills = known(at + 0x31, at + job_skills);
    }
    for (auto& [id, where] : *people) {
        const uint32_t at = where.first, numbers = at + 0x20 + 4*image.data[at] + 20;
        auto& v = c.values[id];
        v.level = image.data[at + 2];
        for (uint32_t i = 0; i < grown_stats; ++i) {
            v.stats[stat_names[i]] = s8(image.data[numbers + 9 + i]);
            v.growths[stat_names[i]] = image.data[numbers + 19 + i];
        }
        v.stats["con"] = s8(image.data[numbers + 17]);
        v.ranks = read_ranks(data.text(at + person_ranks));
        v.skills = known(at, at + person_skills);
    }
    for (auto& [id, where] : *things) {
        const uint32_t at = where.first;
        if (std::find(std::begin(disc_types), std::end(disc_types), data.text(at + 0x0c)) == std::end(disc_types)) continue;
        auto& v = c.values[id];
        for (uint32_t i = 0; i < std::size(weapon_numbers); ++i) v.weapon[weapon_numbers[i]] = image.data[at + weapon_offset + i];
        if (const auto rank = data.text(at + item_rank); !rank.empty()) v.rank = rank_name(rank[0]);
    }
    if (auto found = find_terrains(image, data))
        for (auto& ground : grounds)
            if (auto at = found->find(ground.name); *ground.key && at != found->end()) {
                const auto* rules = &image.data[be(image.data, terrain_record(image, at->second) + 8)];
                auto& known = c.terrain[ground.key];
                for (size_t n = 0; n < std::size(terrain_numbers); ++n) known[terrain_numbers[n]] = rules[terrain_place[n]];
                for (size_t n = 0; n < std::size(terrain_walkers); ++n)
                    known[terrain_walkers[n]] = rules[terrain_cost[n].first] == 0xff ? 0 : rules[terrain_cost[n].first];
            }
    out = std::move(c);
    return {};
}

std::vector<Slot> chapter_slots(const Image& image) {
    Image copy = image;
    const Data data(copy);
    auto label = image.find("ChapterData");
    if (!label || !room(image.data, label->offset, 4 + uint64_t(ending_slot + 1)*chapter_size) ||
        be(image.data, label->offset) <= uint32_t(ending_slot)) return {};
    std::vector<Slot> slots;
    for (uint32_t i = 1; i <= uint32_t(ending_slot); ++i) {
        const uint32_t at = label->offset + 4 + i*chapter_size;
        if (image.data[at + 0x84] != i || data.text(at) != data.text(at + 12)) return {};
        slots.push_back({data.text(at), data.text(at + 8)});
    }
    if (slots.back().script != "CFINAL") return {};
    slots.pop_back();
    for (size_t i = slots.size(); i < campaign::most_chapters; ++i) { // no part of the disc has these names
        const string name = "05" + std::to_string(slot_number(i));
        slots.push_back({"C" + name, "bmap" + name});
    }
    return slots;
}

int person_level(const Image& image, const string& id) {
    Image copy = image;
    uint32_t begin = 0, end = 0;
    const auto people = Data(copy).walk(persons, begin, end);
    if (!people || !people->count(id)) return 1;
    return std::max<int>(1, image.data[people->at(id).first + 2]);
}

int movement_of(const Image& image, const string& id) {
    Image copy = image;
    uint32_t begin = 0, end = 0;
    const auto classes = Data(copy).walk(jobs, begin, end);
    return classes && classes->count(id) ? image.data[classes->at(id).first + job_movement] : -1;
}

bool enters(const Image& image, const string& terrain, int movement) {
    Image copy = image;
    const auto known = find_terrains(image, Data(copy));
    if (movement < 0 || !known || !known->count(terrain)) return true;
    return image.data[be(image.data, terrain_record(image, known->at(terrain)) + 8) + terrain_cost[0].first + uint32_t(movement)] != 0xff;
}

string person_face(const Image& image, const string& id) {
    Image copy = image;
    uint32_t begin = 0, end = 0;
    const Data data(copy);
    const auto people = data.walk(persons, begin, end);
    return people && people->count(id) ? data.text(people->at(id).first + 0x10) : string{};
}

std::map<string, int> icon_numbers(const Image& image) {
    Image copy = image;
    const Data data(copy);
    uint32_t begin = 0, end = 0;
    std::map<string, int> out;
    if (const auto known = data.walk(items, begin, end))
        for (auto& [id, where] : *known) out[id] = image.data[where.first + item_icon] << 8 | image.data[where.first + item_icon + 1];
    return out;
}

string terrain_label(const Terrain& t) { return "MT_own_" + t.id; }

string add_terrains(Image& image, const Project& p) {
    const bool shooting = std::any_of(p.chapters.begin(), p.chapters.end(), [](auto& c) {
        return std::any_of(c.places.begin(), c.places.end(), [](auto& place) { return place.shoots(); });
    });
    if (!shooting && std::all_of(p.terrain.begin(), p.terrain.end(), [](auto& t) { return !t.changed(); })) return {};
    const char* damaged = "FE10Data.cms has an unknown terrain table.";
    Data data(image);
    const auto known = find_terrains(image, data);
    if (!known) return damaged;
    for (size_t i = 0; i < p.terrain.size(); ++i) {
        const auto& t = p.terrain[i];
        const char* taken = own_terrain(p, i);
        if (!taken) continue;
        const auto look = std::find_if(std::begin(grounds), std::end(grounds), [&](auto& g) { return t.radiant == g.key; });
        if (look == std::end(grounds)) return "Choose an RD preset for " + t.name + " in Terrain.";
        const auto from = known->find(look->name), to = known->find(taken);
        if (from == known->end() || to == known->end()) return damaged;
        const uint32_t source = be(image.data, terrain_record(image, from->second) + 8), record = terrain_record(image, to->second);
        align(image.data);
        auto rules = data.take(source, terrain_block); // costs, sounds and flags of the preset
        for (size_t n = 0; n < std::size(terrain_numbers); ++n)
            if (auto own = t.own.find(terrain_numbers[n]); own != t.own.end()) rules.bytes[terrain_place[n]] = uint8_t(own->second);
        for (size_t n = 0; n < std::size(terrain_walkers); ++n)
            if (auto own = t.costs.find(terrain_walkers[n]); own != t.costs.end())
                for (auto at = terrain_cost[n].first; at <= terrain_cost[n].last; ++at) rules.bytes[at] = own->second ? uint8_t(own->second) : 0xff;
        if (std::any_of(t.costs.begin(), t.costs.end(), [](auto& cost) { return cost.second > 0 && cost.first != "flier"; }))
            rules.bytes[terrain_flags] &= uint8_t(~1u); // or the game puts nobody there when a map starts (spawnTileCheck)
        data.point(record + 8, data.put(rules));
        data.write(record + 4, terrain_label(t));
    }
    if (shooting) { // the ground of a ballista takes the rules of the plain: its archer stands on it
        const auto from = known->find(grounds[0].name), to = known->find(ballista_ground);
        if (from == known->end() || to == known->end()) return damaged;
        data.point(terrain_record(image, to->second) + 8, be(image.data, terrain_record(image, from->second) + 8));
    }
    return {};
}

// Both tables are written again, with a row for each chapter: the disc has none for some of the maps that a long campaign
// uses, and no name for some of the scenes.
string add_fights(Image& image, const Project& p, const std::vector<Slot>& slots) {
    const char* damaged = "FE10Data.cms has an unknown terrain table.";
    auto label = [&](const char* name) {
        return std::find_if(image.labels.begin(), image.labels.end(), [&](auto& l) { return l.name == name; });
    };
    const auto rows = label("BattleTerrIndex"), names = label("BattleTerrName");
    if (rows == image.labels.end() || names == image.labels.end() || slots.size() < p.chapters.size()) return damaged;
    Data data(image);
    const auto known = find_terrains(image, data);
    if (!known) return damaged;

    std::vector<string> scenes;
    auto number = [&](const string& scene) {
        auto at = std::find(scenes.begin(), scenes.end(), scene);
        if (at == scenes.end()) at = scenes.insert(at, scene);
        return uint16_t(at - scenes.begin());
    };
    auto usual = [&](const char* key) {
        return number(std::find_if(std::begin(fights), std::end(fights), [&](auto& f) { return string(key) == f.key; })->scene);
    };
    Record index;
    auto half = [&](uint16_t v) { index.bytes.push_back(uint8_t(v >> 8)), index.bytes.push_back(uint8_t(v)); };
    half(terrain_records);
    half(uint16_t(p.chapters.size()));
    for (size_t n = 0; n < p.chapters.size(); ++n) {
        const auto& map = p.chapters[n].radiant;
        const bool flat = map && map->map == flat_scene;
        std::vector<uint16_t> row(terrain_records + 1, 0xffff); // the game then takes the first one, and rows are aligned
        row[0] = usual(flat ? "plain" : "town"); // the only map of the disc is the town of the prologue
        if (auto deck = known->find(bridge_deck); flat && deck != known->end()) row[deck->second] = usual("bridge");
        for (size_t i = 0; i < p.terrain.size(); ++i) {
            const auto& t = p.terrain[i];
            const char* scene = flat || !t.fight.empty() ? fight_scene(t) : nullptr;
            if (!scene) continue;
            const char* rules = own_terrain(p, i);
            for (auto& g : grounds) if (!rules && t.radiant == g.key) rules = g.name;
            const auto at = known->find(rules ? rules : "");
            if (at == known->end()) return damaged;
            row[at->second] = number(scene);
        }
        index.texts[uint32_t(index.bytes.size())] = slots[n].map;
        index.bytes.insert(index.bytes.end(), 4, uint8_t(0));
        for (auto v : row) half(v);
    }
    Record list;
    for (auto& scene : scenes) {
        list.texts[uint32_t(list.bytes.size())] = scene;
        list.bytes.insert(list.bytes.end(), 4, uint8_t(0));
    }
    align(image.data);
    rows->offset = data.put(index);
    names->offset = data.put(list);
    for (auto& [at, s] : index.texts) data.write(rows->offset + at, s);
    for (auto& [at, s] : list.texts) data.write(names->offset + at, s);
    return {};
}

string add_records(Image& image, const Project& p, const std::map<string, int>& icons) {
    const char* damaged = "FE10Data.cms has an unknown layout.";
    const auto slots = chapter_slots(image);
    if (slots.size() < p.chapters.size()) return damaged;
    Data data(image);
    uint32_t begin = 0, end = 0;
    const auto people = data.walk(persons, begin, end), classes = data.walk(jobs, begin, end),
               things = data.walk(items, begin, end);
    const auto skills = read_skills(image, data);
    if (!people || !classes || !things || skills.empty()) return damaged;

    // The skills players see, at `list` in a record; `count` is the byte that counts them.
    auto visible = [&](const Record& r, uint32_t count, uint32_t list) {
        std::vector<uint32_t> where;
        for (uint32_t i = 0; i < r.bytes[count]; ++i) {
            const uint32_t field = list + 4*i;
            auto text = r.texts.find(field);
            auto pointer = r.pointers.find(field);
            auto known = skills.find(text != r.texts.end() ? text->second :
                                     pointer != r.pointers.end() ? data.target(pointer->second) : "");
            if (known != skills.end() && known->second) where.push_back(field);
        }
        return where;
    };
    // Puts the project's skills in place of them.
    auto teach = [&](Record& r, uint32_t count, uint32_t list, const Values& own, const string& who) -> string {
        if (!own.skills) return {};
        const auto old = visible(r, count, list);
        for (size_t i = old.size(); i-- > 0;) {
            r.drop(old[i]);
            --r.bytes[count];
        }
        for (auto& id : *own.skills) {
            auto known = skills.find(id);
            if (known == skills.end()) return who + ": your disc has no " + id + ".";
            if (id == keyless) { // not on screen, and the copy may have it already
                const auto has = [&](auto& all, auto name) { return std::any_of(all.begin(), all.end(), [&](auto& f) { return f.first >= list && f.first < list + 4*r.bytes[count] && name(f.second) == id; }); };
                if (has(r.texts, [](auto& t) { return t; }) || has(r.pointers, [&](auto p) { return data.target(p); })) continue;
            } else if (!known->second) return who + ": the game keeps " + id + " to itself.";
            r.insert(list + 4*r.bytes[count], id);
            ++r.bytes[count];
        }
        return {};
    };
    const bool lines = campaign::own_promotions(p);
    struct Role { string best; Bytes caps, bases; int con; size_t skills; }; // of a class of the project
    std::map<string, Role> roles;

    std::vector<Record> added;
    for (auto& c : p.classes) {
        auto found = classes->find(c.base);
        if (found == classes->end()) return "Class " + c.id + ": your disc has no " + c.base + ".";
        const auto turns = other_form(data, image, found->second.first);
        if (turns == Form::Person) return "Class " + c.id + ": a class that transforms (" + c.base + ") cannot be copied, only the one it turns into.";
        auto r = data.take(found->second.first, found->second.second);
        if (turns == Form::Beast) { // the copy is one for good: no other form, no gauge, and its statistics are not doubled
            for (uint32_t field : {0x18, 0x1c}) r.pointers.erase(field), set_be(r.bytes, field, 0); // the other form and its claws
            for (uint32_t i = r.bytes[0x31]; i-- > 0;) {
                const uint32_t field = job_skills + 4*i;
                auto kept = r.pointers.find(field);
                if (const auto skill = kept == r.pointers.end() ? string{} : data.target(kept->second); skill != "SID_ANIMALIZE" && skill != "SID_LYCANTHROPE") continue;
                r.drop(field);
                --r.bytes[0x31];
            }
        }
        r.text(0, jid(c.id));
        r.text(4, "M" + jid(c.id));
        r.bytes[0x35] = uint8_t(c.move);
        if (c.own.sight) r.bytes[job_sight] = uint8_t(*c.own.sight);
        Role role;
        role.best = data.text(found->second.first + job_best);
        if (!c.own.ranks.empty()) {
            // Only weapons the copied class knows, or a class it looks like then: it has no motion for the others.
            string first = data.text(found->second.first + job_ranks), known = role.best, best(role.best.size(), '-');
            for (auto& [type, base] : c.looks) {
                auto other = classes->find(base);
                if (other == classes->end()) return "Class " + c.id + ": your disc has no " + base + ".";
                if (!data.text(other->second.first + 0x18).empty())
                    return "Class " + c.id + ": it cannot look like a class that transforms (" + base + ").";
                const auto i = weapon_type(type);
                const auto theirs = data.text(other->second.first + job_best), start = data.text(other->second.first + job_ranks);
                if (i >= known.size() || i >= first.size() || i >= theirs.size() || i >= start.size() || theirs[i] == '-')
                    return "Class " + c.id + ": " + base + " does not fight with the weapon type " + type + ".";
                if (known[i] == '-') known[i] = theirs[i], first[i] = start[i];
            }
            for (auto& [type, rank] : c.own.ranks) {
                const auto i = weapon_type(type);
                if (i >= known.size() || i >= first.size() || known[i] == '-')
                    return "Class " + c.id + ": " + c.base + " does not fight with the weapon type " + type + ".";
                best[i] = letter(rank);
            }
            for (size_t i = 0; i < std::min(first.size(), best.size()); ++i)
                if (rank_order(first[i]) > rank_order(best[i])) first[i] = best[i];
            r.text(job_ranks, first);
            r.text(job_best, best);
            role.best = best;
        }
        if (auto why = teach(r, 0x31, job_skills, c.own, "Class " + c.id); !why.empty()) return why;
        if (lines && !c.promotes.empty()) {
            r.text(0x14, jid(c.promotes));
            // The disc's heroes are only promoted by their story. A class that names its next one is not.
            for (uint32_t i = r.bytes[0x31]; i-- > 0;) {
                const uint32_t field = job_skills + 4*i;
                auto kept = r.pointers.find(field);
                if (kept == r.pointers.end() || data.target(kept->second) != "SID_EVENT_CC") continue;
                r.drop(field);
                --r.bytes[0x31];
            }
        } else if (lines) r.pointers.erase(0x14), set_be(r.bytes, 0x14, 0); // the last of its line
        const auto stats = r.bytes.begin() + int(r.bytes.size()) - 0x20; // caps, then bases
        for (size_t i = 0; i < grown_stats; ++i)
            if (auto cap = c.own.caps.find(stat_names[i]); cap != c.own.caps.end()) stats[int(i)] = uint8_t(cap->second);
        for (size_t i = 0; i < grown_stats; ++i)
            if (auto gain = c.own.gains.find(stat_names[i]); gain != c.own.gains.end()) stats[int(i) + 0x18] = uint8_t(gain->second); // after bases and growths
        role.caps.assign(stats, stats + 8);
        role.bases.assign(stats + 8, stats + 16);
        role.bases[5] = 0; // the game ignores the luck of a class
        role.con = r.bytes[job_con];
        role.skills = visible(r, 0x31, job_skills).size();
        roles[c.id] = std::move(role);
        added.push_back(std::move(r));
    }
    if (!data.grow(jobs, added)) return damaged;

    // The game ties a weapon to a person with a letter: the attribute eqA goes with the skill SID_EQ_A. Those of the
    // records that the project copies stay theirs.
    string letters = "ABCDEFGHI";
    auto keeps = [&](const string& text, const string& start) {
        if (text.size() == start.size() + 1 && text.rfind(start, 0) == 0) letters.erase(std::remove(letters.begin(), letters.end(), text.back()), letters.end());
    };
    for (auto& c : p.characters)
        if (auto found = people->find(c.base); found != people->end())
            for (uint32_t i = 0; i < image.data[found->second.first]; ++i) keeps(data.text(found->second.first + person_skills + 4*i), "SID_EQ_");
    for (auto& i : p.items)
        if (auto found = things->find(i.base); found != things->end())
            for (uint32_t n = 0; n < image.data[found->second.first + 0x35]; ++n) keeps(data.text(found->second.first + 0x38 + 4*n), "eq");
    std::map<string, char> owners; // by character
    for (auto& i : p.items) {
        if (i.only.empty() || owners.count(i.only)) continue;
        if (letters.empty()) return "Item " + i.id + ": the game has no room for one more character with weapons of their own.";
        owners[i.only] = letters.front();
        letters.erase(letters.begin());
    }

    added.clear();
    for (auto& i : p.items) {
        auto found = things->find(i.base);
        if (found == things->end()) return "Item " + i.id + ": your disc has no " + i.base + ".";
        auto r = data.take(found->second.first, found->second.second);
        r.text(0, iid(i.id));
        r.text(4, "M" + iid(i.id));
        r.bytes[0x2c] = uint8_t(i.uses);
        for (uint32_t n = r.bytes[0x35]; n-- > 0;) { // claws and breaths ask for somebody who has transformed: a copied beast has not
            const uint32_t field = 0x38 + 4*n;
            if (auto kept = r.pointers.find(field); kept == r.pointers.end() || data.target(kept->second) != "blow") continue;
            r.drop(field);
            r.insert(field, "valuable"); // the word also says this, and that it is never used up
            const auto has = [&](const string& word) {
                for (uint32_t k = 0; k < r.bytes[0x35]; ++k) if (auto own = r.pointers.find(0x38 + 4*k); own != r.pointers.end() && data.target(own->second) == word) return true;
                return false;
            };
            if (!has("infinity")) r.insert(field, "infinity"), ++r.bytes[0x35];
        }
        if (i.price) { // the record has that of one use
            const int each = *i.price / i.uses;
            r.bytes[item_price] = uint8_t(each >> 8);
            r.bytes[item_price + 1] = uint8_t(each);
        }
        if (auto own = icons.find(i.id); own != icons.end()) {
            r.bytes[item_icon] = 0;
            r.bytes[item_icon + 1] = uint8_t(own->second);
        }
        if (!i.own.weapon.empty() || !i.own.rank.empty() || !i.only.empty() || !i.effective.empty() || i.reaver || i.magic || !i.effect.empty()) {
            const auto type = data.text(found->second.first + 0x0c);
            if (std::find(std::begin(disc_types), std::end(disc_types), type) == std::end(disc_types))
                return "Item " + i.id + ": " + i.base + " is not a weapon.";
            for (uint32_t n = 0; n < std::size(weapon_numbers); ++n)
                if (auto own = i.own.weapon.find(weapon_numbers[n]); own != i.own.weapon.end())
                    r.bytes[weapon_offset + n] = uint8_t(own->second);
            if (!i.own.rank.empty()) r.text(item_rank, string(1, letter(i.own.rank)));
            if (!i.only.empty()) {
                for (uint32_t n = r.bytes[0x35]; n-- > 0;) // whoever the copied one was for
                    if (const auto text = data.text(found->second.first + 0x38 + 4*n); text.size() == 3 && text.rfind("eq", 0) == 0) {
                        r.drop(0x38 + 4*n);
                        --r.bytes[0x35];
                    }
                r.insert(0x38 + 4*r.bytes[0x35], string("eq") + owners.at(i.only));
                ++r.bytes[0x35];
            }
            if (i.reaver) { // no item of the disc has this attribute, but the game's fights know it (weaponTriangleBonus)
                if (!in_triangle(weapon_kind(type))) return "Item " + i.id + ": " + i.base + " has no part in the weapon triangle, so nothing can be turned around.";
                r.insert(0x38 + 4*r.bytes[0x35], "revatr");
                ++r.bytes[0x35];
            }
            if (i.magic) { // the host does it
                static const string plain[] = {"sword", "lance", "axe", "bow", "knife"};
                if (std::find(std::begin(plain), std::end(plain), weapon_kind(type)) == std::end(plain))
                    return "Item " + i.id + ": " + i.base + " cannot be magic. Only a sword, a lance, an axe, a bow or a knife can.";
            }
            if (!i.effect.empty()) {
                if (for_staff(i.effect)) {
                    const string base = raises(i.effect) ? "IID_MSHIELD" : i.effect == "enrages" ? "IID_SLEEP" : "IID_RESCUE";
                    if (i.base != base) return "Item " + i.id + ": a staff with the effect " + i.effect + " has to copy " + base + ".";
                    if (raises(i.effect)) {
                        r.text(8, "MH_" + iid(i.id)); // the help of the copied one speaks of resistance
                        if (const uint32_t bonus = 0x38 + 4*(r.bytes[0x35] + r.bytes[0x36]); r.bytes[0x37] & 1) std::fill_n(r.bytes.begin() + bonus, 10, uint8_t(0)); // for who holds it
                    }
                } else if (type == "rod") return "Item " + i.id + ": " + i.base + " is a staff, and a staff does not strike.";
                for (uint32_t n = for_staff(i.effect) ? 0 : r.bytes[0x35]; n-- > 0;) { // that of the copied one
                    auto kept = r.pointers.find(0x38 + 4*n);
                    if (kept == r.pointers.end() || data.target(kept->second) != "resire") continue;
                    r.drop(0x38 + 4*n);
                    --r.bytes[0x35];
                }
                if (i.effect == "drains") { // the game's own Nosferatu; the host does the others
                    r.insert(0x38 + 4*r.bytes[0x35], "resire");
                    ++r.bytes[0x35];
                }
            }
            if (!i.effective.empty()) {
                const uint32_t list = 0x38 + 4*r.bytes[0x35];
                for (; r.bytes[0x36]; --r.bytes[0x36]) r.drop(list);
                for (size_t n = 0; n < std::size(effective_kinds); ++n) {
                    if (std::find(i.effective.begin(), i.effective.end(), effective_kinds[n]) == i.effective.end()) continue;
                    r.insert(list + 4*r.bytes[0x36], disc_kinds[n]);
                    ++r.bytes[0x36];
                }
            }
        }
        added.push_back(std::move(r));
    }
    for (auto& c : p.chapters)
        for (auto& place : c.places)
            if (place.arena()) { // each opponent needs a weapon that its class knows
                const string what = c.name + ": the arena at " + std::to_string(place.position.x) + ", " + std::to_string(place.position.y);
                string types; // that it lends, by the place of their rank
                for (auto& id : place.stock) {
                    const auto& lent = *by_id(p.items, id);
                    const string type = data.text(things->find(lent.base)->second.first + 0x0c);
                    const auto i = weapon_type(weapon_kind(type));
                    if (i >= std::size(weapon_types) || type == "rod") return what + " cannot lend " + lent.name + ": it is no weapon.";
                    types += char(i);
                }
                for (auto& id : place.opponents) {
                    const auto& who = *by_id(p.characters, id);
                    const auto& best = roles.at(who.class_id).best;
                    if (std::none_of(types.begin(), types.end(), [&](char i) { return size_t(i) < best.size() && best[size_t(i)] != '-'; }))
                        return what + " lends no weapon that " + who.name + " can use.";
                }
            } else for (auto& id : place.stock) {
                const auto& sold = *by_id(p.items, id);
                const uint32_t at = things->find(sold.base)->second.first;
                const string what = c.name + ": the " + place.kind + " at " + std::to_string(place.position.x) + ", " +
                                    std::to_string(place.position.y) + " cannot sell " + sold.name;
                if (const string type = data.text(at + 0x0c); !sells(place.kind, type))
                    return what + (sells("armory", type) ? ". Only an armory can." : sells("vendor", type) ? ". Only a vendor can." : ". No shop of the game can.");
                if (!sold.price.value_or(image.data[at + item_price] << 8 | image.data[at + item_price + 1])) return what + ": it has no price.";
            }
    std::map<string, Record> instead;
    for (auto& c : p.chapters)
        for (auto& place : c.places) {
            if (!place.shoots()) continue;
            const auto n = size_t(find_id(p.items, place.item));
            const auto& item = p.items[n];
            const string what = c.name + ": the ballista at " + std::to_string(place.position.x) + ", " + std::to_string(place.position.y);
            if (!arch(item.base)) return what + " cannot shoot with " + item.name + ". Choose an item that copies IID_LONGARCH, IID_IRONARCH or IID_KILLERARCH.";
            const auto other = std::find_if(p.items.begin(), p.items.end(), [&](auto& i) {
                return i.base == item.base && i.id != item.id && std::any_of(p.chapters.begin(), p.chapters.end(), [&](auto& c) {
                    return std::any_of(c.places.begin(), c.places.end(), [&](auto& p) { return p.shoots() && p.item == i.id; });
                });
            });
            if (other != p.items.end()) return what + ": " + item.name + " and " + other->name + " copy the same " + item.base + ". A campaign can have one ballista of each.";
            auto r = added[n];
            r.text(0, item.base);
            instead.insert_or_assign(item.base, std::move(r));
        }
    if (!data.grow(items, added, instead)) return damaged;

    added.clear();
    for (auto& c : p.characters) {
        auto found = people->find(c.base);
        if (found == people->end()) return "Character " + c.id + ": your disc has no " + c.base + ".";
        const auto& role = p.classes[size_t(find_id(p.classes, c.class_id))];
        const auto& stand = roles.at(role.id);
        auto [at, size] = found->second;
        auto r = data.take(at, size);
        uint32_t tail = 0x20 + 4*r.bytes[0]; // extra skill, four battle models, then the numbers

        // Own battle models only exist for the classes of that character.
        bool models = false;
        for (int i = 1; i <= 4; ++i) models |= !data.text(at + tail + 4*i).empty();
        if (models) {
            // Also as what a member of the army can become. A line can end where it began.
            const bool rises = std::find(p.army.begin(), p.army.end(), c.id) != p.army.end();
            const auto* now = &role;
            for (size_t rank = 0; now && rank < p.classes.size(); ++rank) {
                auto own = data.text(at + 0x14);
                for (int step = 0; step < 4 && own != now->base; ++step) {
                    auto next = classes->find(own);
                    if (next != classes->end() && data.text(next->second.first + 0x18) == now->base) { own = now->base; break; } // what it turns into
                    own = next == classes->end() ? "" : data.text(next->second.first + 0x14);
                }
                if (own != now->base)
                    return "Character " + c.id + ": " + c.base + " has no battle model as " + now->base + (rank ? ", the copy of " + now->name + ", its class after a promotion." : ".");
                now = rises && !now->promotes.empty() ? &p.classes[size_t(find_id(p.classes, now->promotes))] : nullptr;
            }
        }

        // Seize is for the unit the chapter names: the script gives the skill.
        for (uint32_t i = r.bytes[0]; i-- > 0;)
            if (data.text(at + 0x20 + 4*i) == "SID_HERO") {
                r.drop(0x20 + 4*i);
                --r.bytes[0];
            }
        const string name = "Character " + c.id;
        if (auto why = teach(r, 0, person_skills, c.own, name); !why.empty()) return why;
        if (auto own = owners.find(c.id); own != owners.end()) {
            r.insert(person_skills + 4*r.bytes[0], string("SID_EQ_") + own->second);
            ++r.bytes[0];
        }
        tail = 0x20 + 4*r.bytes[0];
        if ((c.own.skills || role.own.skills) && stand.skills + visible(r, 0, person_skills).size() > 6)
            return name + ": more than the 6 skills a unit shows, those of " + role.id + " included.";
        r.text(4, pid(c.id));
        r.text(8, "M" + pid(c.id));
        r.text(12, "MN" + pid(c.id));
        if (!c.portrait.empty()) r.text(0x10, fid(c.id));
        r.text(0x14, jid(c.class_id));
        // The game adds the numbers of the person to those of the class.
        const uint32_t numbers = tail + 20;
        auto start = c.own.stats;
        start["hp"] = c.hp;
        for (size_t i = 0; i < std::size(stat_names); ++i) {
            auto value = start.find(stat_names[i]);
            if (value == start.end()) continue;
            const bool con = i == grown_stats;
            const string stat = i ? stat_names[i] : "HP";
            if (!con && value->second > stand.caps[i])
                return name + ": " + (role.own.caps.count(stat_names[i]) ? role.id : role.base) + " allows " + std::to_string(stand.caps[i]) + " " + stat + " at most.";
            const int more = value->second - (con ? stand.con : s8(stand.bases[i]));
            if (more < -128 || more > 127) return name + ": " + stat + " too far from that of " + role.base + ".";
            r.bytes[numbers + (con ? 17 : 9 + uint32_t(i))] = uint8_t(int8_t(more));
        }
        for (size_t i = 0; i < grown_stats; ++i)
            if (auto rate = c.own.growths.find(stat_names[i]); rate != c.own.growths.end())
                r.bytes[numbers + 19 + uint32_t(i)] = uint8_t(rate->second);
        if (c.own.level) r.bytes[2] = uint8_t(c.own.level);
        if (!c.own.ranks.empty()) {
            string ranks(std::size(weapon_types), '-');
            for (auto& [type, rank] : c.own.ranks) {
                const auto i = weapon_type(type);
                if (i >= stand.best.size() || rank_order(letter(rank)) > rank_order(stand.best[i]))
                    return name + ": " + role.id + " allows " +
                           (i >= stand.best.size() || stand.best[i] == '-' ? "no " + type : type + " up to " + rank_name(stand.best[i])) + ".";
                ranks[i] = letter(rank);
            }
            r.text(person_ranks, ranks);
        }
        added.push_back(std::move(r));
    }
    if (!data.grow(persons, added)) return damaged;

    // Every chapter is a copy of the first one, so all share its party and rules. Only its place,
    // its files and the goals on screen are its own.
    uint32_t table = image.find("ChapterData")->offset + 4;
    const uint32_t known = be(image.data, table - 4);
    if (p.chapters.size() > campaign::disc_chapters) {
        // At the end, without a gap in their numbers: the game asks for the one before the next chapter too.
        std::vector<Record> more;
        for (size_t i = campaign::disc_chapters; i < p.chapters.size(); ++i) {
            auto& r = more.emplace_back(data.take(table + chapter_size, chapter_size));
            r.bytes[0x84] = uint8_t(slot_number(i));
            for (uint32_t f : {0, 4, 8, 12, 16}) r.pointers.erase(f);
            r.texts = {{0, slots[i].script}, {4, "MCT" + slots[i].script.substr(1)}, {8, slots[i].map}, {12, slots[i].script}, {16, slots[i].script}};
        }
        if (!data.grow({"ChapterData", 0, [](const Bytes&, uint32_t) { return chapter_size; }}, more)) return damaged;
        table = image.find("ChapterData")->offset + 4;
    }
    const auto model = data.take(table + chapter_size, chapter_size);
    for (size_t i = 0; i < p.chapters.size(); ++i) {
        const uint32_t at = table + uint32_t(i < campaign::disc_chapters ? i + 1 : known + i - campaign::disc_chapters)*chapter_size;
        for (uint32_t f = 0x14; f < chapter_size; f += 4) {
            auto pointer = model.pointers.find(f);
            if (pointer != model.pointers.end()) data.point(at + f, pointer->second);
            else {
                data.clear(at + f);
                std::copy_n(model.bytes.begin() + f, 4, image.data.begin() + at + f);
            }
        }
        image.data[at + 0x84] = uint8_t(slot_number(i));
        image.data[at + 0x8c] = p.chapters[i].preparations; // 1: the usual ones. sallyProcStart opens none for 0
        data.write(at + 16, slots[i].script);
        for (uint32_t difficulty = 0; difficulty < 3; ++difficulty) {
            const uint32_t goals = at + 0x24 + difficulty*0x20;
            for (uint32_t f = 0; f < 0x20; f += 4) data.clear(goals + f);
            data.write(goals, win_label(i));
            const auto defeats = defeat_labels(p.chapters[i], i);
            for (size_t n = 0; n < defeats.size(); ++n) data.write(goals + 12 + 4*uint32_t(n), defeats[n]);
        }
        for (auto& u : p.chapters[i].units)
            if (u.id == p.chapters[i].lose_if_lost) data.write(at + 0xa4, pid(u.character));
    }
    return {};
}
} // namespace fe10::editor::rd
