// The checker must return a usable model, including the distinction between
// a character template and multiple placements of that character.
#include "campaign.hpp"
#include "project_io.hpp"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>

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
    CHECK(project->terrain[0].radiant.empty() && project->terrain[1].radiant.empty());

    // The preset survives encode and load; terrain without one writes no field.
    namespace fs = std::filesystem;
    const auto copy = fs::temp_directory_path() / "fe10_campaign_terrain_preset";
    fs::remove_all(copy);
    fs::copy(".", copy, fs::copy_options::recursive);
    project->terrain[1].radiant = "deep_water";
    const auto docs = fe10::campaign::encode(*project);
    CHECK(docs.at("database.json").find("\"radiant\": \"deep_water\"") != std::string::npos);
    for (const auto& [name, text] : docs) std::ofstream(copy / name, std::ios::binary) << text;
    auto reread = fe10::campaign::load(copy, error);
    CHECK(reread && error.empty());
    CHECK(reread->terrain[1].radiant == "deep_water" && reread->terrain[0].radiant.empty());
    reread->terrain[1].radiant.clear();
    CHECK(fe10::campaign::encode(*reread).at("database.json").find("deep_water") == std::string::npos);
    fs::remove_all(copy);

    // Format 2. The example is in the writer's own layout, so every field must come back.
    fe10::campaign::ProjectFiles files;
    auto next = files.open("../river-post-2", error);
    CHECK(next && error.empty() && next->format == 2);
    CHECK(next->army == std::vector<std::string>({"nell", "ivo"}) && next->flags.size() == 1);
    CHECK(next->classes[0].base == "JID_BLADE" && next->characters[2].base == "PID_GOON");
    CHECK(next->items[2].base == "IID_HERB" && next->classes[0].radiant.empty());
    const auto& ford = next->chapters[0];
    CHECK(ford.reach && ford.reach->kind == "arrive" && ford.sets == next->flags);
    CHECK(ford.units[0].deploy == "join" && ford.units[0].items.size() == 2 && ford.units[2].deploy.empty());
    {
        auto calm = *next;
        calm.chapters[0].units[2].ai = "hold";
        calm.chapters[0].units[2].turn = 3;
        calm.chapters[0].units.push_back(calm.chapters[0].units[2]);
        calm.chapters[0].units[3].ai = "walk";
        calm.chapters[0].units[3].enemy_phase = true;
        calm.chapters[0].units[3].flag = "dusk", calm.chapters[0].units[3].unless = "dawn";
        calm.chapters[0].units[3].to = fe10::campaign::Tile{2, 1};
        calm.chapters[0].units[3].counted = {{"dusk", "dawn"}, 1, 0};
        calm.chapters[0].places = {{"visit", {1, 0}, "watch", "Go.", "lamp"}, {"chest", {2, 0}, {}, {}, "lamp"},
                                    {"door", {3, 0}, {}, {}, {}, 0, 0, {}, {}, true}, {"door", {0, 1}, {}, {}, {}, 1}, {"wall", {4, 0}, {}, {}, {}, 1, 20},
                                    {"visit", {0, 2}, {}, "Wait for me.", {}, 0, 0, "guide", {}, false, true, true},
                                    {"armory", {1, 2}, {}, {}, {}, 0, 0, {}, {"hatchet", "lamp"}}, {"secret", {2, 2}, {}, {}, {}, 0, 0, {}, {"lamp"}}};
        calm.chapters[0].places.back().needs = "hatchet";
        calm.chapters[0].places[0].gold = 2000;
        calm.chapters[0].places.push_back({"arena", {3, 2}, {}, {}, {}, 0, 0, {}, {"hatchet"}});
        calm.chapters[0].places.back().opponents = {"watch"};
        calm.gold = 1200;
        calm.items[0].price = calm.items[0].uses*10;
        CHECK(calm.chapters[0].bringer("guide") == 5 && calm.chapters[0].bringer("courier") < 0 && calm.chapters[0].bringer("") < 0);
        calm.chapters[0].units[2].drop = "hatchet";
        calm.chapters[0].prize = "lamp";
        calm.items[0].only = "nell";
        calm.items[0].effective = {"armor", "horse"};
        calm.items[0].reaver = calm.items[0].magic = true;
        calm.items[0].effect = "drains";
        calm.chapters[0].moments = {{"dusk", "turn", 2}, {"gate", "area", 0, {1, 2}, 3, 4, {}, {}, false, {}, {{3, 0}, {0, 1}}}, {"duel", "battle", 0, {}, 1, 1, "sentry", "courier"},
                                     {"sway", "talk", 0, {}, 1, 1, "courier", "sentry", true, {"beacon_warned"}, {}, {}, 0, {"guide"}}};
        CHECK(calm.chapters[0].recruits("sentry") && calm.chapters[0].recruits("guide") && !calm.chapters[0].recruits("courier"));
        calm.chapters[0].events.push_back({"dusk", "nell", "Late.", {}, "left"});
        calm.chapters[0].next = {{"beacon", "beacon_warned", {}, {"beacon_warned"}, 0, 15, {"nell"}, 9, {"nell"}, {"ivo"}, "Go on?", "Yes", "Later"}, {"beacon", {}, "beacon_warned"}, {"beacon"}};
        calm.chapters[1].next = {{}};
        calm.chapters[1].departs = {"ivo"};
        CHECK(!calm.chapters[0].goes_on() && !calm.chapters[1].goes_on());
        const auto text = fe10::campaign::encode(calm);
        CHECK(text.at("chapters/crossing.json").find("\"next\": [\n    {\"to\": \"beacon\", \"if\": \"beacon_warned\", \"flags\": {\"of\": [\"beacon_warned\"], \"most\": 0}, \"turns\": 15, \"levels\": {\"of\": [\"nell\"], \"least\": 9}, "
              "\"gained\": {\"of\": [\"nell\"], \"above\": [\"ivo\"]}, \"ask\": {\"text\": \"Go on?\", \"no\": \"Later\"}},\n    "
              "{\"to\": \"beacon\", \"unless\": \"beacon_warned\"},\n    {\"to\": \"beacon\"}\n  ]") != std::string::npos);
        CHECK(text.at("chapters/beacon.json").find("\"next\": [\n    {\"end\": true}\n  ],\n  \"depart\": [\"ivo\"]\n}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"id\": \"dusk\", \"on\": \"turn\", \"turn\": 2}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"id\": \"gate\", \"on\": \"area\", \"x\": 1, \"y\": 2, \"width\": 3, \"height\": 4, \"opens\": [{\"x\": 3, \"y\": 0}, {\"x\": 0, \"y\": 1}]}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"id\": \"duel\", \"on\": \"battle\", \"unit\": \"sentry\", \"with\": \"courier\"}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"id\": \"sway\", \"on\": \"talk\", \"unit\": \"courier\", \"with\": \"sentry\", \"joins\": true, \"also\": [\"guide\"], \"set\": [\"beacon_warned\"]}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("\"text\": \"Late.\", \"side\": \"left\"}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("\"items\": [\"hatchet\"], \"drop\": \"hatchet\", \"ai\": \"hold\", \"turn\": 3}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("\"ai\": \"walk\", \"to\": {\"x\": 2, \"y\": 1}, \"turn\": 3, \"phase\": \"enemy\", \"if\": \"dusk\", \"unless\": \"dawn\", \"flags\": {\"of\": [\"dusk\", \"dawn\"], \"most\": 1}}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"kind\": \"visit\", \"x\": 1, \"y\": 0, \"speaker\": \"watch\", \"text\": \"Go.\", \"item\": \"lamp\", \"gold\": 2000}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("\"text\": \"Wait for me.\", \"unit\": \"guide\", \"destroyable\": true, \"later\": true}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"kind\": \"chest\", \"x\": 2, \"y\": 0, \"item\": \"lamp\"}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"kind\": \"door\", \"x\": 3, \"y\": 0, \"sealed\": true}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"kind\": \"door\", \"x\": 0, \"y\": 1, \"turn\": 1}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"kind\": \"wall\", \"x\": 4, \"y\": 0, \"hp\": 20, \"turn\": 1}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"kind\": \"armory\", \"x\": 1, \"y\": 2, \"items\": [\"hatchet\", \"lamp\"]}") != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("{\"kind\": \"arena\", \"x\": 3, \"y\": 2, \"items\": [\"hatchet\"], \"opponents\": [\"watch\"]}") != std::string::npos);
        CHECK(text.at("campaign.json").find("\"gold\": 1200") != std::string::npos);
        CHECK(text.at("database.json").find("\"price\": " + std::to_string(*calm.items[0].price)) != std::string::npos);
        CHECK(text.at("chapters/crossing.json").find("\"item\": \"lamp\"},\n  \"defeat\"") != std::string::npos);
        CHECK(text.at("database.json").find("\"only\": \"nell\", \"effective\": [\"armor\", \"horse\"], \"reaver\": true, \"magic\": true, \"effect\": \"drains\"}") != std::string::npos);
        CHECK(fe10::campaign::encode(*next).at("chapters/crossing.json").find("\"ai\"") == std::string::npos);
        // Scenes: a line may be only a picture, somebody who comes in, or somebody who leaves.
        auto& lines = calm.chapters[0].events;
        const auto had = lines.size();
        lines.resize(had + 4);
        for (auto i = had; i < lines.size(); ++i) lines[i].trigger = "outro";
        lines[had].background = "views/hall.png", lines[had].music = "BGM_EVT_NORMAL1";
        lines[had + 1].speaker = "nell", lines[had + 1].side = "far-left";
        lines[had + 2].speaker = "nell", lines[had + 2].text = "Hm.", lines[had + 2].mood = "smile", lines[had + 2].eyes = "closed";
        lines[had + 3].speaker = "nell", lines[had + 3].leave = true;
        lines.emplace_back(), lines.back().trigger = "start";
        lines.back().walks = {{"courier", {1, 1}}, {"guide", {4, 2}, true}}, lines.back().flag = "beacon_warned";
        lines.emplace_back(), lines.back().trigger = "intro", lines.back().map = "tellius";
        lines.back().view = fe10::campaign::View{{5, 6}, 70};
        lines.back().marks = {{{1, 2}, "red"}, {{3, 4}, "yellow"}};
        lines.back().route = fe10::campaign::Route{{{1, 2}, {3, 4}}, "blue"};
        lines.emplace_back(), lines.back().trigger = "intro", lines.back().marks.emplace(); // puts them out
        lines.emplace_back(), lines.back().trigger = "intro", lines.back().illustration = "views/hall.png";
        calm.characters[0].portrait = "nell.png";
        calm.characters[0].mouth = {"mouth.png", {8, 40}};
        const auto scene = fe10::campaign::encode(calm);
        auto has = [&](const char* file, const char* part) { return scene.at(file).find(part) != std::string::npos; };
        CHECK(has("chapters/crossing.json", "{\"on\": \"outro\", \"background\": \"views/hall.png\", \"music\": \"BGM_EVT_NORMAL1\"}"));
        CHECK(has("chapters/crossing.json", "{\"on\": \"outro\", \"speaker\": \"nell\", \"side\": \"far-left\"}"));
        CHECK(has("chapters/crossing.json", "\"mood\": \"smile\", \"eyes\": \"closed\""));
        CHECK(has("chapters/crossing.json", "{\"on\": \"outro\", \"speaker\": \"nell\", \"leave\": true}"));
        CHECK(has("chapters/crossing.json", "\"if\": \"beacon_warned\", \"walk\": [{\"unit\": \"courier\", \"x\": 1, \"y\": 1}, {\"unit\": \"guide\", \"x\": 4, \"y\": 2, \"leave\": true}]}"));
        CHECK(has("chapters/crossing.json", "\"map\": \"tellius\"") && has("chapters/crossing.json", "\"view\": {\"x\": 5, \"y\": 6, \"height\": 70}"));
        CHECK(has("chapters/crossing.json", "\"marks\": [{\"x\": 1, \"y\": 2, \"color\": \"red\"}, {\"x\": 3, \"y\": 4, \"color\": \"yellow\"}]"));
        CHECK(has("chapters/crossing.json", "\"route\": {\"points\": [{\"x\": 1, \"y\": 2}, {\"x\": 3, \"y\": 4}], \"color\": \"blue\"}"));
        CHECK(has("chapters/crossing.json", "{\"on\": \"intro\", \"marks\": []}"));
        CHECK(has("chapters/crossing.json", "{\"on\": \"intro\", \"illustration\": \"views/hall.png\"}"));
        CHECK(has("database.json", "\"mouth\": {\"picture\": \"mouth.png\", \"x\": 8, \"y\": 40}") && !has("database.json", "\"eyes\""));
    }
    const auto& hill = next->chapters[1];
    CHECK(!hill.rout() && hill.keeps(hill.lose_if_lost) && !hill.limit && hill.also_lost.empty());
    CHECK(hill.reach && hill.reach->kind == "seize" && hill.units[0].deploy == "forced");
    CHECK(hill.units[1].deploy == "free" && hill.units[1].character.empty());
    CHECK(hill.events[0].flag == "beacon_warned" && hill.events[1].flag.empty());
    for (const auto& [name, text] : fe10::campaign::encode(*next)) {
        std::ifstream in(fs::path("../river-post-2") / name, std::ios::binary);
        std::string source((std::istreambuf_iterator<char>(in)), {});
        source.erase(std::remove(source.begin(), source.end(), '\r'), source.end()); // a Windows checkout
        CHECK(source == text);
    }
    CHECK(files.save_as(*next, copy).empty());
    {
        // Pictures go along with a copy, and only those the project names.
        const auto own = fs::path(copy).concat("-own");
        fs::create_directories(copy / "art/army");
        std::ofstream(copy / "art/army/nell.png") << "a picture";
        std::ofstream(copy / "art/knife.png") << "an icon";
        std::ofstream(copy / "art/spare.png") << "another";
        auto drawn = *next;
        drawn.characters[0].portrait = drawn.characters[1].portrait = "army/nell.png";
        drawn.characters[0].eyes = {"army/eyes.png", {4, 5}};
        drawn.characters[1].models = {"army/nell.model", "army/lance.model"};
        std::ofstream(copy / "art/army/nell.model") << "a recipe";
        std::ofstream(copy / "art/army/lance.model") << "another one";
        drawn.chapters[0].events[0].background = "views/hall.png";
        drawn.chapters[0].events[0].side = "center";
        drawn.chapters[1].events[0].background = "s/f94"; // of the disc
        fs::create_directories(copy / "art/views");
        std::ofstream(copy / "art/army/eyes.png") << "eyes";
        std::ofstream(copy / "art/views/hall.png") << "a hall";
        drawn.chapters[0].events[1].map = "views/sea.png", drawn.chapters[0].events[1].trigger = "outro";
        std::ofstream(copy / "art/views/sea.png") << "a sea";
        const auto trigger = drawn.chapters[1].events[1].trigger;
        drawn.chapters[1].events.push_back({trigger, "", ""}), drawn.chapters[1].events.back().illustration = "views/dusk.png";
        drawn.chapters[1].events.push_back({trigger, "", ""}), drawn.chapters[1].events.back().background = fe10::campaign::dark; // no file
        std::ofstream(copy / "art/views/dusk.png") << "dusk";
        drawn.items[0].icon = "knife.png";
        drawn.chapters[0].music = "ford.wav"; // it goes with the pictures
        drawn.chapters[1].music = "BGM_MAP04";
        drawn.chapters[1].preparations = true;
        drawn.chapters[1].fog = 3;
        drawn.classes[0].own.sight = 8;
        std::ofstream(copy / "art/ford.wav") << "a song";
        const std::vector<std::string> named{"army/eyes.png", "army/lance.model", "army/nell.model", "army/nell.png", "ford.wav", "knife.png", "views/dusk.png", "views/hall.png", "views/sea.png"};
        CHECK(fe10::campaign::art_files(drawn) == named && fe10::campaign::art_files(*next).empty());
        fe10::campaign::ProjectFiles pictured;
        CHECK(pictured.open(copy, error) && pictured.save(drawn).empty() && pictured.save_as(drawn, own).empty());
        CHECK(fs::file_size(own / "art/army/nell.png") == 9 && fs::file_size(own / "art/knife.png") == 7 && !fs::exists(own / "art/spare.png"));
        auto again = pictured.open(own, error);
        CHECK(again && again->characters[0].portrait == "army/nell.png" && again->characters[2].portrait.empty() &&
              (again->characters[1].models == std::vector<std::string>{"army/nell.model", "army/lance.model"}) && fs::file_size(own / "art/army/nell.model") == 8 &&
              again->characters[0].eyes.picture == "army/eyes.png" && again->characters[0].eyes.at.y == 5 && again->characters[0].mouth.picture.empty() &&
              fs::file_size(own / "art/views/hall.png") == 6 && again->chapters[0].events[0].background == "views/hall.png" &&
              again->chapters[0].events[0].side == "center" && again->chapters[1].events[0].background == "s/f94" &&
              again->items[0].icon == "knife.png" && again->items[1].icon.empty() &&
              again->chapters[0].music == "ford.wav" && again->chapters[1].music == "BGM_MAP04" &&
              !again->chapters[0].preparations && again->chapters[1].preparations &&
              !again->chapters[0].fog && again->chapters[1].fog == 3 && again->classes[0].own.sight == 8 && !again->classes[1].own.sight);
        fs::remove_all(own);
        CHECK(pictured.open(copy, error) && pictured.save(*next).empty() && files.open(copy, error));
    }
    next->army.push_back("watch"); // also an enemy
    CHECK(!files.save(*next).empty());
    next->army.pop_back();
    next->chapters[1].units[1].items.push_back("lamp"); // never drop a field silently
    CHECK(!files.save(*next).empty());
    next->chapters[1].units[1].items.pop_back();
    // What a record changes in its base comes back, and an empty skill list is not an absent one.
    {
        auto& role = next->classes[0].own;
        auto& person = next->characters[0].own;
        auto& weapon = next->items[0].own;
        role.caps = {{"hp", 60}, {"res", 20}};
        role.ranks = {{"sword", "SS"}, {"staff", "E"}};
        role.gains = {{"hp", 5}, {"def", 1}};
        role.skills.emplace();
        CHECK(!fe10::campaign::own_promotions(*next));
        next->classes[0].promotes = next->classes[1].id;
        next->promotion_by_item = true;
        const auto weapon_base = next->items[1].base;
        next->items[1].base = "IID_MASTERPROOF";
        next->items[1].classes = {next->classes[0].id};
        next->classes[0].looks = {{"sword", "JID_BLADE"}, {"staff", "JID_PRIEST"}};
        person.level = 5;
        person.stats = {{"str", 9}, {"con", 8}};
        person.growths = {{"hp", 80}, {"res", 0}};
        person.ranks = {{"sword", "B"}};
        person.skills = std::vector<std::string>{"SID_WRATH", "SID_A/B"};
        weapon.weapon = {{"might", 9}, {"hit", 0}, {"crit", 5}, {"weight", 7}};
        weapon.rank = "C";
        next->terrain[0].own = {{"avoid", 20}, {"heal", 0}};
        next->terrain[0].costs = {{"foot", 4}, {"rider", 0}};
        next->terrain[0].fight = "hall";
        next->terrain[0].look = "snow-patches";
        const auto docs = fe10::campaign::encode(*next);
        for (const auto& [name, text] : docs) std::ofstream(copy / name, std::ios::binary) << text;
        auto again = fe10::campaign::load(copy, error);
        CHECK(again && error.empty());
        const auto same = [](const fe10::campaign::Values& a, const fe10::campaign::Values& b) {
            return a.level == b.level && a.stats == b.stats && a.growths == b.growths && a.caps == b.caps && a.gains == b.gains &&
                   a.ranks == b.ranks && a.skills == b.skills && a.weapon == b.weapon && a.rank == b.rank;
        };
        CHECK(same(again->classes[0].own, role));
        CHECK(again->classes[0].looks == next->classes[0].looks && again->classes[1].looks.empty());
        CHECK(same(again->characters[0].own, person));
        CHECK(same(again->items[0].own, weapon));
        CHECK(again->terrain[0].own == next->terrain[0].own && !again->terrain[1].changed() && again->terrain[0].costs == next->terrain[0].costs &&
              again->terrain[0].fight == "hall" && again->terrain[0].look == "snow-patches");
        CHECK(again->classes[0].own.skills && again->classes[0].own.skills->empty());
        CHECK(!again->classes[1].own.skills && !again->items[0].own.skills);
        CHECK(fe10::campaign::own_promotions(*again) && again->promotion_by_item && again->classes[0].promotes == next->classes[1].id &&
              again->classes[1].promotes.empty() && again->items[1].classes == next->items[1].classes && again->items[0].classes.empty());
        CHECK(fe10::campaign::encode(*again) == docs);
        role = {};
        next->classes[0].promotes.clear();
        next->promotion_by_item = false;
        next->items[1].base = weapon_base;
        next->items[1].classes.clear();
        next->classes[0].looks.clear();
        person = {};
        weapon = {};
        next->terrain[0].own.clear();
        next->terrain[0].costs.clear();
        next->terrain[0].fight.clear();
        next->terrain[0].look.clear();
    }
    // Heights come back exactly in both formats, and a grid of the wrong size is refused.
    for (auto* source : {&*project, &*next}) {
        auto& chapter = source->chapters[0];
        const auto before = fe10::campaign::encode(*source).at("chapters/" + chapter.id + ".json");
        CHECK(before.find("heights") == std::string::npos);
        chapter.heights.assign(chapter.map.size() + 1, std::vector<int>(chapter.map[0].size() + 1));
        chapter.heights[1][2] = 100;
        chapter.props = {{"house", {1, 0}, 0}, {"fence", {2, 2}, 3, false}, {"bmap0104/tree_day01", {0, 1}, 0, true}};
        const auto docs = fe10::campaign::encode(*source);
        CHECK(docs.at("chapters/" + chapter.id + ".json").find("\"heights\": [\n    [0, 0") != std::string::npos);
        fs::remove_all(copy);
        fs::copy(source == &*project ? "." : "../river-post-2", copy, fs::copy_options::recursive);
        for (const auto& [name, text] : docs) std::ofstream(copy / name, std::ios::binary) << text;
        auto again = fe10::campaign::load(copy, error);
        CHECK(again && error.empty() && again->chapters[0].heights == chapter.heights);
        CHECK(again->chapters[0].props.size() == 3 && again->chapters[0].props[1].model == "fence" && again->chapters[0].props[1].turn == 3);
        CHECK(!again->chapters[0].props[0].closed && again->chapters[0].props[1].closed == false);
        CHECK(again->chapters[0].props[2].model == "bmap0104/tree_day01" && again->chapters[0].props[2].closed == true);
        CHECK(fe10::campaign::encode(*again) == docs);
        CHECK(fe10::campaign::validate(*source, copy).empty());
        chapter.heights[0].pop_back();
        CHECK(!fe10::campaign::validate(*source, copy).empty());
        chapter.heights[0].push_back(101);
        CHECK(!fe10::campaign::validate(*source, copy).empty());
        chapter.heights.clear();
        chapter.props.clear();
    }
    fs::remove_all(copy);
    return 0;
}
