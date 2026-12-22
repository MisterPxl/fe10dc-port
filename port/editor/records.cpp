// New records in FE10Data.cms. Layout and what the game accepts: docs/formats/fe10data.md, "Adding
// records". Independent check: tools/formats/fe10data.py.
#include "build.hpp"
#include "document.hpp"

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
};

class Data {
    Image& image;
    std::set<uint32_t> fields;
public:
    explicit Data(Image& i) : image(i), fields(i.pointers.begin(), i.pointers.end()) {}
    ~Data() { image.pointers.assign(fields.begin(), fields.end()); }

    string text(uint32_t at) const { // of a pointer field, empty for a null one
        if (!fields.count(at)) return {};
        const auto from = image.data.begin() + be(image.data, at);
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
    bool grow(const Table& t, const std::vector<Record>& added) {
        uint32_t begin = 0, end = 0;
        if (!walk(t, begin, end)) return false;
        align(image.data);
        const uint32_t count = be(image.data, begin) + uint32_t(added.size());
        const uint32_t to = put(take(begin, end - begin));
        std::vector<uint32_t> at;
        for (auto& r : added) at.push_back(put(r));
        for (size_t i = 0; i < added.size(); ++i)
            for (auto& [field, s] : added[i].texts) write(at[i] + field, s);
        set_be(image.data, to, count);
        for (auto& l : image.labels) if (l.offset == begin && l.name == t.label) l.offset = to;
        return true;
    }
};
int8_t s8(uint8_t v) { return int8_t(v); }
} // namespace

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
string basic_weapon(const string& natural, const string& ranks, const std::vector<Catalog::Gear>& gear) {
    if (!natural.empty()) return {};
    // The weapon types of a rank string, in the game's order.
    static const char* const types[12] = {"sword", "lance", "axe", "bow", "knife", "blow",
                                          "flame", "thunder", "wind", "light", "dark", "rod"};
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
            if (g.type == types[type] && g.rank == rank && g.price > 0 && (!cheapest || g.price < cheapest->price))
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
                          !data.text(at + 0x18).empty(), look(data.text(at + 0x20))});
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
        const auto own = look(data.text(tail - 16 + 4*tiers[job])); // fn_800F416C: the class's model without one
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
    return slots;
}

int person_level(const Image& image, const string& id) {
    Image copy = image;
    uint32_t begin = 0, end = 0;
    const auto people = Data(copy).walk(persons, begin, end);
    if (!people || !people->count(id)) return 1;
    return std::max<int>(1, image.data[people->at(id).first + 2]);
}

string add_records(Image& image, const Project& p) {
    const char* damaged = "FE10Data.cms has an unknown layout.";
    const auto slots = chapter_slots(image);
    if (slots.size() < p.chapters.size()) return damaged;
    Data data(image);
    uint32_t begin = 0, end = 0;
    const auto people = data.walk(persons, begin, end), classes = data.walk(jobs, begin, end),
               things = data.walk(items, begin, end);
    if (!people || !classes || !things) return damaged;

    std::vector<Record> added;
    for (auto& c : p.classes) {
        auto found = classes->find(c.base);
        if (found == classes->end()) return "Class " + c.id + ": your disc has no " + c.base + ".";
        if (!data.text(found->second.first + 0x18).empty())
            return "Class " + c.id + ": a class that transforms (" + c.base + ") cannot be copied yet.";
        auto r = data.take(found->second.first, found->second.second);
        r.text(0, jid(c.id));
        r.text(4, "M" + jid(c.id));
        r.bytes[0x35] = uint8_t(c.move);
        added.push_back(std::move(r));
    }
    if (!data.grow(jobs, added)) return damaged;

    added.clear();
    for (auto& i : p.items) {
        auto found = things->find(i.base);
        if (found == things->end()) return "Item " + i.id + ": your disc has no " + i.base + ".";
        auto r = data.take(found->second.first, found->second.second);
        r.text(0, iid(i.id));
        r.text(4, "M" + iid(i.id));
        r.bytes[0x2c] = uint8_t(i.uses);
        added.push_back(std::move(r));
    }
    if (!data.grow(items, added)) return damaged;

    added.clear();
    for (auto& c : p.characters) {
        auto found = people->find(c.base);
        if (found == people->end()) return "Character " + c.id + ": your disc has no " + c.base + ".";
        const auto& role = p.classes[size_t(find_id(p.classes, c.class_id))];
        const auto [job, job_size] = classes->at(role.base);
        auto [at, size] = found->second;
        auto r = data.take(at, size);
        uint32_t tail = 0x20 + 4*r.bytes[0]; // extra skill, four battle models, then the numbers

        // Own battle models only exist for the classes of that character.
        bool models = false;
        for (int i = 1; i <= 4; ++i) models |= !data.text(at + tail + 4*i).empty();
        if (models) {
            auto own = data.text(at + 0x14);
            for (int step = 0; step < 4 && own != role.base; ++step) {
                auto next = classes->find(own);
                own = next == classes->end() ? "" : data.text(next->second.first + 0x14);
            }
            if (own != role.base)
                return "Character " + c.id + ": " + c.base + " has no battle model as " + role.base + ".";
        }

        // Seize is for the unit the chapter names: the script gives the skill.
        for (uint32_t i = r.bytes[0]; i-- > 0;)
            if (data.text(at + 0x20 + 4*i) == "SID_HERO") {
                r.drop(0x20 + 4*i);
                --r.bytes[0];
                tail -= 4;
            }
        r.text(4, pid(c.id));
        r.text(8, "M" + pid(c.id));
        r.text(12, "MN" + pid(c.id));
        r.text(0x14, jid(c.class_id));
        const uint32_t stats = job + job_size - 0x20; // caps, then bases
        const int hp = c.hp - s8(image.data[stats + 8]);
        if (c.hp > image.data[stats])
            return "Character " + c.id + ": " + role.base + " allows " + std::to_string(image.data[stats]) + " HP at most.";
        if (hp < -128 || hp > 127) return "Character " + c.id + ": HP too far from those of " + role.base + ".";
        r.bytes[tail + 20 + 9] = uint8_t(int8_t(hp));
        added.push_back(std::move(r));
    }
    if (!data.grow(persons, added)) return damaged;

    // Every chapter is a copy of the first one, so all share its party and rules. Only its place,
    // its files and the goals on screen are its own.
    const uint32_t table = image.find("ChapterData")->offset + 4;
    const auto model = data.take(table + chapter_size, chapter_size);
    for (size_t i = 0; i < p.chapters.size(); ++i) {
        const uint32_t at = table + uint32_t(i + 1)*chapter_size;
        for (uint32_t f = 0x14; f < chapter_size; f += 4) {
            auto pointer = model.pointers.find(f);
            if (pointer != model.pointers.end()) data.point(at + f, pointer->second);
            else {
                data.clear(at + f);
                std::copy_n(model.bytes.begin() + f, 4, image.data.begin() + at + f);
            }
        }
        image.data[at + 0x84] = uint8_t(i + 1);
        data.write(at + 16, slots[i].script);
        for (uint32_t difficulty = 0; difficulty < 3; ++difficulty) {
            const uint32_t goals = at + 0x24 + difficulty*0x20;
            for (uint32_t f = 0; f < 0x20; f += 4) data.clear(goals + f);
            data.write(goals, "MW_" + p.chapters[i].id);
            data.write(goals + 12, "ML_" + p.chapters[i].id);
        }
        for (auto& u : p.chapters[i].units)
            if (u.id == p.chapters[i].lose_if_lost) data.write(at + 0xa4, pid(u.character));
    }
    return {};
}
} // namespace fe10::editor::rd
