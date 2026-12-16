#include "campaign.hpp"

namespace fe10::campaign {

// Projection checks, separate from the source format. See docs/port/EDITOR_PLAN.md
// for the evidence and limitations of each check.
std::vector<std::string> fe10_limits(const Project& project) {
    std::vector<std::string> issues;
    if (project.chapters.size() > 60)
        issues.push_back("campaign.json#/chapters: exceeds 60 chapter history entries");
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
    for (const auto& chapter : project.chapters) {
        const auto path = "chapters/" + chapter.id + ".json#";
        if (chapter.map.size() > 64 || (!chapter.map.empty() && chapter.map.front().size() > 64))
            issues.push_back(path + "/map: exceeds the 64 x 64 map service grid");
        if (chapter.units.size() > 254)
            issues.push_back(path + "/units: exceeds 254 live unit slots");
        for (size_t i = 0; i < chapter.units.size(); ++i)
            if (chapter.units[i].items.size() > 7)
                issues.push_back(path + "/units/" + std::to_string(i) + "/items: exceeds 7 inventory slots");
    }
    return issues;
}

} // namespace fe10::campaign
