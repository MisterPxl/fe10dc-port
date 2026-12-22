// The panel of units beside the scene: the disc's characters and classes, and the project's characters,
// to drag onto the map.
#include "ui.hpp"

#include <map>

namespace fe10::editor {
using namespace ui;

// Read at once: the end of the target clears a delivery.
string Studio::carried_unit(bool& let_go, bool& scenery) {
    string id;
    if (!BeginDragDropTarget()) return id;
    constexpr auto flags = ImGuiDragDropFlags_AcceptBeforeDelivery|ImGuiDragDropFlags_AcceptNoDrawDefaultRect;
    if (const auto* unit = AcceptDragDropPayload("unit",flags)) {
        id = static_cast<const char*>(unit->Data);
        let_go = unit->IsDelivery();
    } else if (const auto* card = AcceptDragDropPayload("scenery",flags)) {
        if (const string model = static_cast<const char*>(card->Data); piece.model != model) choose(model);
        scenery = true;
        let_go = card->IsDelivery();
    }
    EndDragDropTarget();
    return id;
}

// The model of a class of the disc, or of the one that a preset stands for.
static Gallery::Subject picture(const rd::Catalog::Look& look) { return {Gallery::Subject::Unit,look.folder,look.texture}; }
static rd::Catalog::Look look_of(const rd::Catalog& disc, const Project& p, const Character& who) {
    if (const auto* person = disc.person(who.base)) return person->look;
    const int i = find_id(p.classes,who.class_id);
    if (i < 0) return {};
    const auto& role = p.classes[size_t(i)];
    const auto* job = disc.job(role.base.empty() ? rd::preset_job(role.radiant) : role.base);
    return job ? job->look : rd::Catalog::Look{};
}

void Studio::unit_palette() {
    const auto& disc = catalog;
    caption("Units",text,brand);
    caption("Drag onto the map, or click, then a tile.");
    gap();
    caption("New units are");
    const bool army = doc.army();
    std::vector<Record> sides = {{"player","Player"},{"enemy","Enemy"}};
    if (army) sides.insert(sides.end(),{{"ally","Ally"},{"other","Other"}});
    combo("new side",side,sides);
    SetNextItemWidth(-1);
    InputTextWithHint("##find unit","Search by name or ID",&unit_search);

    // A card, and what it is sorted and filtered by.
    struct Entry { Card card; int hp = 0, move = 0; string weapon; };
    std::vector<Entry> entries;
    auto add = [&](const string& id, const string& name, const rd::Catalog::Job& job, int hp, const rd::Catalog::Look& look, bool person) {
        const auto* gear = disc.item(job.weapon);
        const string weapon = job.natural ? "natural" : gear ? gear->type : "";
        if (!marked(id) || (!unit_filter.empty() && unit_filter != weapon)) return;
        const string arms = job.natural ? "natural weapon" : gear ? gear->name : "no weapon";
        entries.push_back({{id,name,person ? job.name : arms,
                            job.name+"\n"+to_string(hp)+" HP, moves "+to_string(job.move)+"\n"+arms+"\n"+id,picture(look)},
                           hp,job.move,weapon});
    };
    auto controls = [&] {
        std::vector<Record> weapons = {{"","Any weapon"},{"sword","Swords"},{"lance","Lances"},{"axe","Axes"},{"bow","Bows"},
                                       {"knife","Knives"},{"blow","Strike"},{"flame","Fire"},{"thunder","Thunder"},{"wind","Wind"},
                                       {"light","Light"},{"dark","Dark"},{"rod","Staves"},{"natural","Natural weapon"}};
        const float half = (space()-GetStyle().ItemSpacing.x)/2;
        combo("weapon",unit_filter,weapons,half);
        SameLine();
        combo("order",unit_order,{{"","By name"},{"class","By class"},{"hp","By HP"},{"move","By movement"}},half);
        shelf_controls();
    };
    auto list = [&](const char* missing) {
        auto by = [&](auto value) {
            std::stable_sort(entries.begin(),entries.end(),[&](auto& a, auto& b) { return value(a) < value(b); });
        };
        if (unit_order == "class") by([](auto& e) { return e.card.about; });
        else if (unit_order == "hp") by([](auto& e) { return -e.hp; });
        else if (unit_order == "move") by([](auto& e) { return -e.move; });
        else if (shelf == "recent") by([&](auto& e) { return std::find(recent.begin(),recent.end(),e.card.id)-recent.begin(); });
        std::vector<Card> all;
        for (auto& e : entries) all.push_back(std::move(e.card));
        const bool narrowed = !unit_search.empty() || !unit_filter.empty() || !shelf.empty();
        const auto id = cards("unit",all,tool != Tool::Place ? "" : carried_record.empty() ? actor : carried_record,
                              narrowed ? "Nothing matches." : missing);
        if (id.empty()) return;
        change_tool(Tool::Place); // a click on an empty tile then adds it
        if (find_id(doc.project.characters,id) >= 0) actor = id;
        else carried_record = id;
    };
    auto missing = [&] {
        wrap(catalog_error.empty() ? "Choose your RFEE01 folder to list its units." : catalog_error,gold);
        if (button("units disc","Choose RFEE01 folder",Icon::File,-1)) requested = Picker::Disc;
    };
    if (!BeginTabBar("unit kinds")) return;
    if (BeginTabItem("Characters")) {
        // The story keeps copies of a person for its scenes: the shortest ID of a name is the one.
        std::map<string,const rd::Catalog::Person*> once;
        for (auto& who : disc.people)
            if (auto*& kept = once[who.name]; who.named && (!kept || who.id.size() < kept->id.size())) kept = &who;
        for (auto& [name,who] : once) {
            const auto* job = who ? disc.job(who->job) : nullptr;
            if (job && !(army && job->transforms) && matches(unit_search,name+" "+who->id+" "+job->name))
                add(who->id,name,*job,job->hp+who->hp,who->look,true);
        }
        if (disc.people.empty()) missing();
        else {
            controls();
            list("No character on this disc.");
        }
        EndTabItem();
    }
    if (BeginTabItem("Classes")) {
        for (auto& job : disc.jobs)
            if (!(army && job.transforms) && matches(unit_search,job.name+" "+job.id)) // these cannot be packaged
                add(job.id,job.name,job,job.hp,job.look,false);
        if (disc.jobs.empty()) missing();
        else {
            controls();
            list("No class on this disc.");
        }
        EndTabItem();
    }
    if (BeginTabItem("Project")) {
        if (army && matches(unit_search,"Free place"))
            entries.push_back({{free_place,"Free place","Whoever is left","Whoever is left of the army",{},Icon::Place}});
        for (auto& who : doc.project.characters)
            if (matches(unit_search,who.name+" "+who.id)) {
                const auto role = name_of(doc.project.classes,who.class_id);
                entries.push_back({{who.id,who.name,role,role+"\n"+to_string(who.hp)+" HP\n"+who.id,picture(look_of(disc,doc.project,who))}});
            }
        size_control();
        list("No character in this project.");
        EndTabItem();
    }
    EndTabBar();
}
} // namespace fe10::editor
