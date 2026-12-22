// The panel of units beside the scene: the disc's characters and classes, and the project's characters,
// to drag onto the map.
#include "ui.hpp"

#include <fstream>
#include <iterator>
#include <map>

namespace fe10::editor {
using namespace ui;

const rd::Catalog& Studio::disc_units() {
    if (preview.files != catalog_from) {
        catalog_from = preview.files;
        catalog = {};
        catalog_error.clear();
        const rd::Disc disc = [&](const string& path, rd::Bytes& out) {
            std::ifstream in(catalog_from / fs::u8path(path),std::ios::binary);
            out.assign(std::istreambuf_iterator<char>(in),{});
            return !out.empty();
        };
        if (!catalog_from.empty()) catalog_error = rd::read_catalog(disc,catalog);
    }
    return catalog;
}

// Read at once: the end of the target clears a delivery.
string Studio::carried_unit(bool& let_go) {
    string id;
    if (!BeginDragDropTarget()) return id;
    if (const auto* payload = AcceptDragDropPayload("unit",ImGuiDragDropFlags_AcceptBeforeDelivery|
                                                          ImGuiDragDropFlags_AcceptNoDrawDefaultRect)) {
        id = static_cast<const char*>(payload->Data);
        let_go = payload->IsDelivery();
    }
    EndDragDropTarget();
    return id;
}

void Studio::unit_palette() {
    const auto& disc = disc_units();
    caption("Units",text,brand);
    caption("Drag one onto the map.");
    gap();
    caption("New units are");
    const bool army = doc.army();
    std::vector<Record> sides = {{"player","Player"},{"enemy","Enemy"}};
    if (army) sides.insert(sides.end(),{{"ally","Ally"},{"other","Other"}});
    combo("new side",side,sides);
    SetNextItemWidth(-1);
    InputTextWithHint("##find unit","Search by name or ID",&unit_search);

    struct Entry { string id, name, detail; };
    std::vector<Entry> entries;
    auto list = [&](const char* missing) {
        if (entries.empty()) return wrap(unit_search.empty() ? missing : "Nothing matches.",faint);
        BeginChild("units list");
        ImGuiListClipper clipper;
        clipper.Begin(int(entries.size()),44+GetStyle().ItemSpacing.y);
        while (clipper.Step())
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
                const auto& e = entries[i];
                PushID(e.id.c_str());
                const auto top = GetCursorScreenPos();
                const float width = space();
                if (row("unit",44,tool == Tool::Place && actor == e.id) && find_id(doc.project.characters,e.id) >= 0) {
                    actor = e.id; // a click on an empty tile then adds it
                    change_tool(Tool::Place);
                }
                if (BeginDragDropSource()) {
                    SetDragDropPayload("unit",e.id.c_str(),e.id.size()+1);
                    TextUnformatted(e.name.c_str());
                    EndDragDropSource();
                }
                label(top+ImVec2(8,5),e.name,text,bold,width-14);
                label(top+ImVec2(8,24),e.detail,muted,small,width-14);
                PopID();
            }
        EndChild();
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
            if (job && !(army && job->transforms) && matches(unit_search,name+" "+who->id))
                entries.push_back({who->id,name,job->name+"  ·  "+to_string(job->hp+who->hp)+" HP"});
        }
        if (disc.people.empty()) missing();
        else list("No character on this disc.");
        EndTabItem();
    }
    if (BeginTabItem("Classes")) {
        for (auto& job : disc.jobs) {
            if ((army && job.transforms) || !matches(unit_search,job.name+" "+job.id)) continue; // cannot be packaged
            const auto* weapon = disc.item(job.weapon);
            entries.push_back({job.id,job.name,job.id.substr(4)+"  ·  "+
                               (job.natural ? "natural weapon" : weapon ? weapon->name : "no weapon")});
        }
        if (disc.jobs.empty()) missing();
        else list("No class on this disc.");
        EndTabItem();
    }
    if (BeginTabItem("Project")) {
        if (army && matches(unit_search,"Free place"))
            entries.push_back({free_place,"Free place","Whoever is left of the army"});
        for (auto& who : doc.project.characters)
            if (matches(unit_search,who.name+" "+who.id))
                entries.push_back({who.id,who.name,name_of(doc.project.classes,who.class_id)});
        list("No character in this project.");
        EndTabItem();
    }
    EndTabBar();
}
} // namespace fe10::editor
