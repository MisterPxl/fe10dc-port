// The checker must return a usable model, including the distinction between
// a character template and multiple placements of that character.
#include "campaign.hpp"

#include <cstdio>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "Campaign model test failed on line %d: %s\n", __LINE__, #condition); \
    return 1; \
} } while (false)

int main() {
    std::string error = "previous error";
    auto project = fe10::campaign::load(".", error);
    CHECK(project && error.empty());
    CHECK(project->id == "river-post" && project->name == "The River Post" && project->revision == 1);
    CHECK(project->classes.size() == 2 && project->classes[0].move == 5);
    CHECK(project->classes[0].radiant == "myrmidon" && project->classes[1].radiant == "bandit");
    CHECK(project->characters.size() == 2 && project->characters[0].class_id == "runner");
    CHECK(project->items.size() == 1 && project->items[0].uses == 3);
    CHECK(project->items[0].radiant == "herb");
    CHECK(project->terrain.size() == 3 && project->terrain[1].id == "ford");
    CHECK(project->overlays.size() == 1 && project->overlays[0] == "river/sign.txt");
    CHECK(project->modules.size() == 1 && project->modules[0] == "main.luau");
    CHECK(project->chapters.size() == 2);
    const auto& first = project->chapters[0];
    CHECK(first.id == "crossing" && first.name == "Across the ford");
    CHECK(first.radiant && first.radiant->map == "bmap0101");
    CHECK(first.radiant->origin.x == 15 && first.radiant->origin.y == 17);
    CHECK(first.map.size() == 3 && first.map[1].size() == 5 && first.map[1][2] == "ford");
    CHECK(first.units.size() == 2 && first.units[0].character == "nell");
    CHECK(first.units[0].items.size() == 1 && first.units[0].items[0] == "lamp");
    CHECK(first.reach && first.reach->unit == first.units[0].id);
    CHECK(first.reach->target.x == 4 && first.reach->target.y == 1);
    CHECK(first.lose_if_lost == "courier");
    CHECK(first.events.size() == 2 && first.events[1].trigger == "victory");
    CHECK(first.events[1].speaker == "nell" && first.events[1].text.find("One light") == 0);
    const auto& last = project->chapters[1];
    CHECK(last.id == "beacon" && !last.reach && last.units.size() == 3);
    CHECK(last.units[1].character == last.units[2].character && last.units[1].id != last.units[2].id);
    CHECK(last.units[1].position.x == 2 && last.units[2].position.x == 0);
    CHECK(fe10::campaign::fe10_limits(*project).empty());
    return 0;
}
