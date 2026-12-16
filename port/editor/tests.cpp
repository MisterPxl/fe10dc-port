#include "document.hpp"
#include "radiant.hpp"
#include "channel.hpp"

#include <chrono>
#include <cstdio>
#include <fstream>

using namespace fe10::editor;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "Editor check failed on line %d: %s\n", __LINE__, #test); \
    return 1; \
} } while (false)

struct Scratch {
    fs::path path;
    ~Scratch() { std::error_code ec; fs::remove_all(path, ec); }
};

static string read(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    return string(std::istreambuf_iterator<char>(in), {});
}

int main() {
    auto root = fs::temp_directory_path() / ("fe10-editor-" +
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    CHECK(fs::create_directory(root));
    Scratch scratch{root};
    const auto copy = root / fs::u8path("River delta \xC3\xA9");
    Document doc;
    CHECK(doc.open(".", true).empty());
    CHECK(doc.example && !doc.dirty() && doc.problem.empty() && doc.limits.empty());
    CHECK(!doc.save().empty());
    auto original = encode(doc.project);
    for (const auto& [name, contents] : original) {
        auto source = read(name);
        source.erase(std::remove(source.begin(), source.end(), '\r'), source.end());
        CHECK(source == contents);
    }
    doc.before_change(5);
    doc.current().map[0][0] = "ford";
    doc.before_change(5);
    doc.current().map[0][1] = "ford";
    doc.end_group();
    CHECK(doc.dirty() && doc.can_undo());
    doc.undo();
    CHECK(!doc.dirty() && !doc.can_undo() && doc.can_redo() && encode(doc.project) == original);
    doc.redo();
    CHECK(doc.current().map[0][1] == "ford");
    CHECK(doc.current().map[0][0] == "ford");
    CHECK(doc.save(copy).empty());
    CHECK(!doc.dirty() && !doc.example);
    CHECK(read(copy / "files/river/sign.txt") == read("files/river/sign.txt"));
    CHECK(read(copy / "res/main.luau") == read("res/main.luau"));
    doc.undo();
    CHECK(doc.dirty());
    doc.redo();
    CHECK(!doc.dirty());
    doc.undo();
    doc.before_change();
    doc.current().events[0].text = "A quote \" and a line\nCaf\xC3\xA9";
    CHECK(!doc.can_redo() && doc.dirty());
    CHECK(!can_resize(doc.current(), 4, 3));
    CHECK(!move_unit(doc.current(), 0, {3, 0}));
    CHECK(!move_unit(doc.current(), 0, {-1, 0}));
    CHECK(move_unit(doc.current(), 0, {1, 0}));
    CHECK(doc.save().empty());
    Document reload;
    CHECK(reload.open(copy).empty() && encode(reload.project) == encode(doc.project));
    CHECK(!reload.open(root / "absent").empty() && reload.root() == copy);
    auto candidate = doc.project;
    candidate.characters[0].id = "messenger";
    CHECK(!doc.replace(candidate).empty());
    rename_refs(candidate, Table::Characters, "nell", "messenger");
    CHECK(doc.replace(candidate).empty());
    CHECK(doc.current().events.front().speaker == "messenger");
    CHECK(doc.project.chapters[1].units[0].character == "messenger");
    doc.before_change();
    doc.current().id = "../escape";
    CHECK(!doc.save().empty() && !fs::exists(copy / "escape.json"));
    doc.undo();
    doc.before_change();
    doc.project.chapters.push_back(blank_chapter(doc.project));
    CHECK(doc.save().empty() && fs::exists(copy / "chapters/chapter_1.json"));
    CHECK(!reload.save().empty()); // changed elsewhere
    doc.undo();
    CHECK(doc.save().empty() && !fs::exists(copy / "chapters/chapter_1.json"));
    std::ofstream(copy / "draft.txt") << "draft";
    CHECK(!doc.save(copy).empty());
    CHECK(doc.save().empty() && read(copy / "draft.txt") == "draft");
    fs::create_directory(copy / ".fe10-save");
    CHECK(!doc.save().empty());
    fs::remove(copy / ".fe10-save");
    std::ofstream(copy / "chapters/chapter_1.json") << "other";
    doc.before_change();
    doc.project.chapters.push_back(blank_chapter(doc.project));
    CHECK(!doc.save().empty() && read(copy / "chapters/chapter_1.json") == "other");
    doc.undo();
    std::ofstream(copy / "database.json", std::ios::app) << " ";
    CHECK(!doc.save().empty());
    CHECK(doc.save(root / "rescue").empty());
    CHECK(!fs::exists(root / "rescue/draft.txt"));

    doc.create();
    CHECK(doc.dirty() && doc.problem.empty() && doc.save(root / "new").empty());
    CHECK(reload.open(root / "new").empty() && encode(reload.project) == encode(doc.project));

    CHECK(doc.open(".", true).empty());
    rd::Plan layout;
    CHECK(rd::plan(doc.project, 0, layout).empty());
    CHECK(layout.units.size() == 2 && layout.units[0].player && !layout.units[1].player);
    CHECK(same(layout.units[0].tile,{15,18}) && same(layout.units[1].tile,{18,17}));
    CHECK(layout.goal && same(*layout.goal,{19,18}));
    CHECK(layout.units[0].inventory.size() == 2 && layout.units[0].uses[0] == 3);
    CHECK(layout.dialogue.size() == 2 && layout.cues.at("start").size() == 1);
    auto files = rd::compile(layout);
    CHECK(files.size() == 3);
    const auto& cmb = files.at("Scripts/C0101.cmb");
    CHECK(cmb[0] == 'c' && cmb[1] == 'm' && cmb[2] == 'b' && cmb[24] == 0x24 && cmb[36] == 44);
    const string program(cmb.begin(),cmb.end());
    CHECK(program.find("UnitGetByPos") != string::npos && program.find("ForceGetCount") == string::npos);
    CHECK(program.find("TalkEvent") != string::npos && program.find("Nell") == string::npos);
    const auto& n = files.at("zmap/bmap0101/dispos_n.bin");
    CHECK(n[32] == 1 && n[32+4+12] == 15 && n[32+4+13] == 18);
    CHECK(n[32+108] == 1 && n[32+108+4+12] == 18 && n[32+108+4+13] == 17);
    CHECK(rd::plan(doc.project, 1, layout).empty());
    CHECK(!layout.goal && layout.units.size() == 3 && layout.common.at("MPID_TUT_1") == "Nell");
    auto second = rd::compile(layout);
    CHECK(second.at("zmap/bmap0101/dispos_h.bin")[32+108] == 2);
    auto& rout = second.at("Scripts/C0101.cmb");
    CHECK(string(rout.begin(),rout.end()).find("ForceGetCount") != string::npos);
    CHECK(encode(doc.project) == original && !doc.dirty());

    auto changed = doc.project;
    changed.chapters[0].radiant->origin.x = 14;
    changed.characters[0].name = "Vale";
    CHECK(rd::plan(changed, 0, layout).empty());
    CHECK(layout.units[0].tile.x == 14 && layout.common.at("MPID_TUT_1") == "Vale");
    CHECK(rd::compile(layout) != files);
    changed.chapters[0].radiant->origin.x = 2147483647;
    CHECK(!rd::plan(changed, 0, layout).empty());
    changed = doc.project;
    changed.chapters[0].events[0].text = "bad#code";
    CHECK(!rd::plan(changed, 0, layout).empty());
    changed = doc.project;
    changed.chapters[0].events[0].text = string(200,'A');
    CHECK(rd::plan(changed, 0, layout).empty() && layout.cues.at("start").size() >= 3);
    changed.classes[0].radiant = "unknown";
    CHECK(!rd::plan(changed, 0, layout).empty());
    changed = doc.project;
    changed.chapters[0].radiant.reset();
    CHECK(validate(changed,".").empty() && !rd::plan(changed, 0, layout).empty());
    changed.chapters[0].radiant = Scene{"../outside",{0,0}};
    CHECK(!validate(changed,".").empty());

    // A tiny original fixture, no disc bytes. Unaligned text corrupts RD's
    // adjacent message lookups. Keep the 4-byte alignment under edits.
    rd::Bytes table(32);
    table[3] = 32;
    CHECK(rd::messages(table,{{"X","word"},{"Y","a"}},true));
    CHECK(table[7] == 12 && table[15] == 2 && table[55] == 8);
    CHECK(rd::messages(table,{{"X","Name"}},false));
    CHECK(table[7] == 20 && table[55] == 12 && table[44] == 'N');
    auto before = table;
    CHECK(!rd::messages(table,{{"missing","foo"}},false) && before == table);
    table[55] = 1;
    CHECK(!rd::messages(table,{},true));
    table = before;
    table[59] = 250;
    CHECK(!rd::messages(table,{},true));
    for (size_t i=0; i<before.size(); ++i) {
        rd::Bytes partial(before.begin(),before.begin()+i);
        if (i >= 4) partial[3] = uint8_t(i);
        CHECK(!rd::messages(partial,{},true));
    }
    rd::Channel producer, consumer;
    CHECK(!consumer.open(root,false));
    CHECK(producer.open(root,true));
    CHECK(!consumer.open(root,true) && consumer.open(root,false));
    producer.get()->frame.turn = 17;
    producer.get()->ready.store(1);
    CHECK(consumer.get()->ready.load() && consumer.get()->frame.turn == 17);
    consumer.get()->buttons.store(rd::Confirm);
    CHECK(producer.get()->buttons.load() == rd::Confirm);
    producer.get()->version = 0;
    CHECK(!consumer.open(root,false));
    std::puts("Editing, persistence, native projection and framebuffer transport passed.");
}
