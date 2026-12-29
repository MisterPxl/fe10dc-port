#include "campaign.hpp"

#include <algorithm>
#include <set>
#include <utility>

namespace fe10::campaign {

// Projection checks, separate from the source format. See docs/port/EDITOR_PLAN.md
// for the evidence and limitations of each check.
std::vector<std::string> fe10_limits(const Project& project) {
    std::vector<std::string> issues;
    if (project.format != 2 && project.chapters.size() > 60)
        issues.push_back("campaign.json#/chapters: exceeds 60 chapter history entries");
    const auto numbers = shown_numbers(project); // a save keeps one entry for each chapter that was won
    if (project.format == 2 && !numbers.empty() && size_t(*std::max_element(numbers.begin(), numbers.end())) > most_played)
        issues.push_back("campaign.json#/chapters: exceeds " + std::to_string(most_played) + " chapters in one playthrough");
    if (project.format == 2) {
        // Each chapter takes one of the disc's 54 chapter numbers before CFINAL, then one of the 24 between
        // CFINAL and the tutorials. A new record is a copy of a disc record. Story flags share 128 positions with the game's own
        // 27; with none left, no chapter can be won.
        if (project.chapters.size() > most_chapters)
            issues.push_back("campaign.json#/chapters: exceeds " + std::to_string(most_chapters) + " chapter slots");
        if (project.flags.size() > 96)
            issues.push_back("campaign.json#/flags: exceeds 96 free flag positions");
        auto bases = [&](const auto& records, const std::string& table) {
            for (size_t i = 0; i < records.size(); ++i)
                if (records[i].base.empty())
                    issues.push_back("database.json#/" + table + "/" + std::to_string(i) + ": needs a base record");
        };
        bases(project.classes, "classes");
        bases(project.characters, "characters");
        bases(project.items, "items");
        // PID_, JID_ and IID_ names of the game: no longer than the disc's own.
        auto names = [&](const auto& records, const std::string& table) {
            for (size_t i = 0; i < records.size(); ++i)
                if (records[i].id.size() > 15)
                    issues.push_back("database.json#/" + table + "/" + std::to_string(i) + ": ID exceeds 15 characters");
        };
        names(project.classes, "classes");
        names(project.characters, "characters");
        names(project.items, "items");
        // Bytes of the records. Stats and caps stop at 127, as live HP does.
        auto values = [&](const auto& records, const std::string& table) {
            for (size_t i = 0; i < records.size(); ++i) {
                const auto& own = records[i].own;
                const auto path = "database.json#/" + table + "/" + std::to_string(i) + "/";
                auto most = [&](const auto& numbers, const std::string& where, int limit) {
                    for (const auto& [name, value] : numbers)
                        if (value > limit)
                            issues.push_back(path + where + name + ": exceeds " + std::to_string(limit));
                };
                most(own.stats, "stats/", 127);
                most(own.caps, "caps/", 127);
                most(own.gains, "gains/", 127);
                most(own.growths, "growths/", 255);
                most(own.weapon, "", 255);
                if (own.level > 20) issues.push_back(path + "level: exceeds 20");
                if (own.skills && own.skills->size() > 6)
                    issues.push_back(path + "skills: exceeds the 6 skills a unit shows");
            }
        };
        values(project.classes, "classes");
        values(project.characters, "characters");
        values(project.items, "items");
        // An own terrain takes the place of a variant that no map of the disc uses (own_terrains, port/editor/radiant.hpp).
        size_t changed = 0;
        for (size_t i = 0; i < project.terrain.size(); ++i) {
            changed += project.terrain[i].changed();
            for (const auto& [name, value] : project.terrain[i].own)
                if (value > 100)
                    issues.push_back("database.json#/terrain/" + std::to_string(i) + "/" + name + ": exceeds 100");
            for (const auto& [name, value] : project.terrain[i].costs)
                if (value > 20)
                    issues.push_back("database.json#/terrain/" + std::to_string(i) + "/costs/" + name + ": exceeds 20");
        }
        std::set<std::string> maps;
        for (const auto& chapter : project.chapters) for (const auto& line : chapter.events) if (own_map(line.map)) maps.insert(line.map);
        if (maps.size() > 2) issues.push_back("campaign.json#/chapters: exceeds 2 world maps of its own"); // own_worlds, port/editor/world.hpp
        if (changed > 20) issues.push_back("database.json#/terrain: exceeds 20 terrains with bonuses, costs or fights of their own");
    }
    if (project.terrain.size() > 256)
        issues.push_back("database.json#/terrain: exceeds byte terrain IDs");
    for (size_t i = 0; i < project.classes.size(); ++i)
        if (project.classes[i].move > 255)
            issues.push_back("database.json#/classes/" + std::to_string(i) + "/move: exceeds JobData byte (255)");
    for (size_t i = 0; i < project.characters.size(); ++i)
        if (project.characters[i].hp > 127)
            issues.push_back("database.json#/characters/" + std::to_string(i) + "/hp: exceeds live HP (127)");
    for (size_t i = 0; i < project.items.size(); ++i)
        if (project.items[i].uses > 255)
            issues.push_back("database.json#/items/" + std::to_string(i) + "/uses: exceeds ItemData byte (255)");
    // Each tile that a unit walks to takes over one order of the disc's story: add_walks, port/editor/build.cpp.
    size_t walks = 0;
    for (const auto& chapter : project.chapters) {
        std::set<std::pair<int, int>> tiles;
        for (const auto& unit : chapter.units) if (unit.to) tiles.emplace(unit.to->x, unit.to->y);
        walks += tiles.size();
    }
    if (walks > 40) issues.push_back("campaign.json#/chapters: exceeds 40 different tiles that units walk to");
    for (const auto& chapter : project.chapters) {
        const auto path = "chapters/" + chapter.id + ".json#";
        if (chapter.map.size() > 64 || (!chapter.map.empty() && chapter.map.front().size() > 64))
            issues.push_back(path + "/map: exceeds the 64 x 64 map service grid");
        size_t live = chapter.units.size();
        if (project.format == 2) { // the army keeps its slots, on the map or not
            live = project.army.size();
            for (const auto& unit : chapter.units) live += unit.side != "player";
            // Each place, and each moment but those of a turn, a death or an arrival, has a flag of its own while its chapter lasts.
            size_t own = chapter.places.size();
            if (project.flags.size() <= 96 && project.flags.size() + own > 96)
                issues.push_back(path + "/places: exceeds 96 flag positions, with the flags of the campaign");
            else {
                for (const auto& moment : chapter.moments) own += moment.flagged();
                if (project.flags.size() <= 96 && project.flags.size() + own > 96)
                    issues.push_back(path + "/moments: exceeds 96 flag positions, with the places and the flags of the campaign");
            }
        }
        if (live > 254)
            issues.push_back(path + "/units: exceeds 254 live unit slots");
        for (size_t i = 0; i < chapter.units.size(); ++i)
            if (chapter.units[i].items.size() > 7)
                issues.push_back(path + "/units/" + std::to_string(i) + "/items: exceeds 7 inventory slots");
    }
    return issues;
}

} // namespace fe10::campaign
