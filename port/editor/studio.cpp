#include "ui.hpp"
#include "music.hpp"
#include "pack.hpp"
#include "png.hpp"

#include <imgui_internal.h> // ClearActiveID
#include <cstdlib>

namespace fe10::editor {
using namespace ui;

void Studio::configure(float density) {
    auto& io = GetIO();
    io.IniFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigWindowsMoveFromTitleBarOnly = true;
    static const ImWchar ranges[] = {0x20,0xff,0x100,0x17f,0x2000,0x206f,0};
    struct Face { const char* file; int number; };
    // The system's interface face, by its number in the collection of macOS.
    auto font = [&](std::initializer_list<Face> faces, float pixels) {
        ImFontConfig cfg;
        cfg.RasterizerDensity = std::clamp(density,1.f,2.f);
        cfg.SizePixels = pixels;
#ifdef _WIN32
        auto* windows = std::getenv("WINDIR");
        const string root = string(windows ? windows : "C:/Windows")+"/Fonts/";
#else
        const string root = "/System/Library/Fonts/";
#endif
        for (auto& face : faces) {
            std::error_code ec;
            cfg.FontNo = face.number;
            if (fs::is_regular_file(root+face.file,ec))
                if (auto* f = io.Fonts->AddFontFromFileTTF((root+face.file).c_str(),pixels,&cfg,ranges)) return f;
        }
        cfg.FontNo = 0;
        return io.Fonts->AddFontDefault(&cfg);
    };
#ifdef _WIN32
    const Face plain_face{"segoeui.ttf",0}, medium{"seguisb.ttf",0}, heavy{"segoeuib.ttf",0};
#else
    const Face plain_face{"HelveticaNeue.ttc",0}, medium{"HelveticaNeue.ttc",10}, heavy{"HelveticaNeue.ttc",1};
#endif
    const Face spare{"Supplemental/Arial.ttf",0}, spare_heavy{"Supplemental/Arial Bold.ttf",0};
    io.FontDefault = font({plain_face,spare},13);
    bold = font({medium,heavy,spare_heavy},13);
    small = font({plain_face,spare},11);
    title = font({heavy,spare_heavy},20);
    brand = font({heavy,spare_heavy},15);
    auto& s = GetStyle();
    s.WindowPadding = {10,8};
    s.ItemSpacing = {6,5};
    s.ItemInnerSpacing = {5,4};
    s.FramePadding = {7,4};
    s.FrameRounding = s.PopupRounding = s.WindowRounding = s.TabRounding = s.GrabRounding = 3;
    s.WindowBorderSize = 0;
    s.PopupBorderSize = s.FrameBorderSize = 1;
    s.ScrollbarSize = 10;
    s.ChildBorderSize = 0;
    s.TabBarBorderSize = 0;
    s.TabBarOverlineSize = 2;
    s.DockingSeparatorSize = 3;
    s.WindowMenuButtonPosition = ImGuiDir_None;
    s.DisabledAlpha = .4f;
    auto color = [&](ImGuiCol role, Color value) { s.Colors[role] = ColorConvertU32ToFloat4(value); };
    color(ImGuiCol_WindowBg,panel); color(ImGuiCol_ChildBg,0); color(ImGuiCol_PopupBg,rgb(0x242424));
    color(ImGuiCol_MenuBarBg,frame); color(ImGuiCol_DockingEmptyBg,ink); color(ImGuiCol_DockingPreview,rgb(0x2f7fe6,130));
    color(ImGuiCol_Text,text); color(ImGuiCol_TextDisabled,faint);
    color(ImGuiCol_TitleBg,frame); color(ImGuiCol_TitleBgActive,frame); color(ImGuiCol_TitleBgCollapsed,frame);
    color(ImGuiCol_Border,border); color(ImGuiCol_Separator,ink);
    color(ImGuiCol_SeparatorHovered,accent); color(ImGuiCol_SeparatorActive,accent);
    color(ImGuiCol_ScrollbarBg,0); color(ImGuiCol_ScrollbarGrab,rgb(0x4a4a4a));
    color(ImGuiCol_FrameBg,ink); color(ImGuiCol_FrameBgHovered,rgb(0x181818)); color(ImGuiCol_FrameBgActive,rgb(0x181818));
    color(ImGuiCol_Header,art::chosen); color(ImGuiCol_HeaderHovered,hover); color(ImGuiCol_HeaderActive,art::chosen);
    color(ImGuiCol_Button,raised); color(ImGuiCol_ButtonHovered,hover); color(ImGuiCol_ButtonActive,accent);
    color(ImGuiCol_SliderGrab,rgb(0x6a6a6a)); color(ImGuiCol_SliderGrabActive,accent);
    color(ImGuiCol_Tab,frame); color(ImGuiCol_TabDimmed,frame); color(ImGuiCol_TabHovered,raised);
    color(ImGuiCol_TabSelected,panel); color(ImGuiCol_TabDimmedSelected,panel);
    color(ImGuiCol_TabSelectedOverline,accent); color(ImGuiCol_TabDimmedSelectedOverline,0);
    color(ImGuiCol_NavCursor,accent); color(ImGuiCol_TextSelectedBg,rgb(0x2f7fe6,130));
    color(ImGuiCol_CheckMark,accent); color(ImGuiCol_DragDropTarget,accent);
    color(ImGuiCol_ModalWindowDimBg,rgb(0x000000,150));
}

Studio::Studio(fs::path example, Preview& game) : sample(std::move(example)), preview(game) {
    if (string why = doc.open(sample,true); !why.empty()) {
        doc.create();
        fail("Could not load The River Post. "+why);
    }
    select_chapter(0);
}

void Studio::select_chapter(int index, bool keep_session) {
    doc.end_group();
    reveal = false;
    doc.chapter = index;
    if (!keep_session) {
        preview.stop();
        steered = false; // another chapter starts from the game's camera
    }
    view_map();
    tool = Tool::Select;
    dragged = held_prop = -1;
    proposed.reset();
    stroke = {-1,-1};
    cursor = {-1,-1};
    pan = {};
    zoom = 1;
    line = 0;
    auto& c = doc.current();
    width = int(c.map.front().size());
    height = int(c.map.size());
    selected = c.units.front().position;
    for (auto& u : c.units)
        if (u.side == "player") { selected = u.position; break; }
    if (find_id(doc.project.terrain,brush) < 0) brush = doc.project.terrain.front().id;
    if (find_id(doc.project.characters,actor) < 0) actor = doc.project.characters.back().id;
}

void Studio::fail(string why) {
    if (why.empty()) return;
    dialog = Dialog::Error;
    error = std::move(why);
}

void Studio::tell(string what) {
    notice = std::move(what);
    notice_until = GetTime()+4;
}

void Studio::request(Action action) {
    if (requested != Picker::None || dialog != Dialog::None) return;
    settle(true);
    pending = action;
    if (doc.dirty()) dialog = Dialog::Discard;
    else apply();
}

void Studio::open(fs::path path) {
    if (requested != Picker::None || dialog != Dialog::None) return;
    pending_path = path.filename() == "campaign.json" ? path.parent_path() : std::move(path);
    if (pending_path.empty()) pending_path = ".";
    request(Action::Open);
}

void Studio::close() { request(Action::Exit); }

void Studio::apply() {
    if (pending == Action::Exit) { exiting = true; return; }
    if (pending == Action::New) doc.create();
    else {
        const auto& path = pending == Action::Open ? pending_path : sample;
        std::error_code ec;
        bool example = fs::equivalent(path,sample,ec) || fs::equivalent(path,"sdk/campaigns/river-post",ec);
        auto why = doc.open(path,example);
        if (!why.empty()) return fail(why);
    }
    test = false;
    tabs.clear();
    folded.clear();
    select_chapter(0);
    notice.clear();
}

// A script, a text editor or another Studio may write the project while it is open here.
void Studio::look_outside() {
    if (GetTime() < next_look) return;
    next_look = GetTime()+1;
    if (test || dialog != Dialog::None || requested != Picker::None || IsAnyMouseDown() || doc.root().empty() || doc.example) return;
    const auto now = doc.stamp();
    if (now == seen) return;
    if (now != fresh) { // it may still be writing: look again
        fresh = now;
        return;
    }
    seen = now;
    if (doc.outside().empty()) return;
    error.clear();
    if (!doc.dirty()) {
        error = reload();
        if (error.empty()) return;
    }
    saving = false;
    dialog = Dialog::Outside;
}

string Studio::reload() {
    string why;
    ClearActiveID(); // a field keeps its own text
    stay([&] { why = doc.reload(); });
    if (why.empty()) tell("The project changed on disk and was reloaded");
    return why;
}

void Studio::save(bool copy) {
    settle(true);
    doc.refresh();
    if (!copy && !doc.root().empty() && !doc.example && !doc.outside().empty()) {
        error.clear();
        saving = true;
        dialog = Dialog::Outside;
        return;
    }
    if (!doc.problem.empty()) return fail(doc.problem);
    if (copy || doc.root().empty() || doc.example) requested = Picker::SaveAs;
    else if (auto why = doc.save(); !why.empty()) fail(why);
    else tell("Project saved");
}

// What is on the screen, saved or not. Checked against the disc before anyone chooses a name.
void Studio::package() {
    settle(true);
    doc.end_group();
    doc.refresh();
    if (doc.project.format != 2)
        return fail("Only a format 2 campaign can be shared as a package, and this one has format 1. New campaign makes format 2.");
    if (!doc.problem.empty() || !doc.limits.empty()) return show_checks();
    if (doc.project.id == blank().id) { // on a player's machine it would take the place of another one
        page = Page::Project;
        return fail("Give the campaign an ID of its own first: Rename, in Project settings. Keep it for all later versions.");
    }
    if (preview.files.empty())
        return fail("A package is checked against your own disc. Use Choose RFEE01 folder in the File menu first.");
    string why;
    parcel = campaign::pack(doc.project,doc.root(),why);
    if (parcel) why = rd::check_package(*parcel,preview.files);
    if (why.empty()) requested = Picker::Package;
    else fail(why);
}

fs::path Studio::package_place() const {
    return (doc.root().empty() ? fs::path{} : fs::absolute(doc.root()).lexically_normal().parent_path()) / (doc.project.id+".zip");
}

void Studio::write_parcel(fs::path out) {
    auto end = out.extension().string();
    for (auto& c : end) c = char(std::tolower(static_cast<unsigned char>(c)));
    const bool named = end == ".zip";
    if (!named) out += ".zip";
    // The system's dialog has asked before it gives the name of an existing file, unless the end is ours.
    std::error_code ec;
    const bool replace = named && fs::is_regular_file(fs::symlink_status(out,ec));
    auto fresh = out;
    if (replace) fresh.replace_extension(".new.zip");
    auto why = campaign::write_package(*parcel,fresh);
    if (why.empty() && replace) {
        fs::rename(fresh,out,ec);
        if (ec) {
            fs::remove(fresh,ec);
            why = "Cannot replace the package. Choose another name.";
        }
    }
    if (!why.empty()) return fail(why);
    const auto name = out.filename().u8string();
    draft.assign(name.begin(),name.end());
    dialog = Dialog::Packed;
}

void Studio::picked(Picker type, const fs::path& path, const string& why) {
    requested = Picker::None;
    if (!why.empty()) return fail(why);
    if (path.empty()) return;
    if (type == Picker::Disc) {
        preview.stop();
        preview.select_disc(path);
        page = Page::Scene;
    } else if (type == Picker::Package) write_parcel(path);
    else if (type == Picker::Picture) {
        if (auto problem = import_picture(path); !problem.empty()) fail(problem);
    }
    else if (type == Picker::Music) {
        if (auto problem = import_music(path); !problem.empty()) fail(problem);
    }
    else if (type == Picker::Open) open(path);
    else if (auto problem = doc.save(path); !problem.empty()) fail(problem);
    else tell("Saved a working copy");
}

namespace {
// The file as it is, up to `most` MB. False when it is larger or cannot be read.
bool read(const fs::path& path, unsigned most, rd::Bytes& out) {
    std::error_code ec;
    const auto size = fs::file_size(path,ec);
    if (ec || size > (uintmax_t(most) << 20)) return false;
    const auto name = path.filename().u8string();
    return rd::disc_folder(path.parent_path())(string(name.begin(),name.end()),out);
}
} // namespace

// A file of that folder is used where it is. A copy leaves the files that are there: undo may name them again.
string Studio::keep(const fs::path& from, const rd::Bytes& bytes, const string& stem, const string& ending, string& name) {
    std::error_code ec;
    const auto art = doc.root() / "art";
    fs::create_directories(art,ec);
    const auto own = fs::relative(from,art,ec).generic_u8string();
    name.assign(own.begin(),own.end());
    if (!ec && campaign::portable_path(name) && name.size() > ending.size() && name.compare(name.size()-ending.size(),ending.size(),ending) == 0) return {};
    for (int i = 1; ; ++i) {
        name = stem+(i > 1 ? "-"+to_string(i) : "")+ending;
        rd::Bytes there;
        if (fs::symlink_status(art / name,ec).type() == fs::file_type::not_found)
            return fs::copy_file(from,art / name,ec) && !ec ? "" : "Cannot write in the art folder of the project.";
        if (rd::disc_folder(art)(name,there) && there == bytes) return {};
    }
}

string Studio::import_music(const fs::path& sound) {
    const int who = find_id(doc.project.chapters,scored);
    if (who < 0 || !doc.army() || doc.example || doc.root().empty()) return "Save the project first.";
    rd::Bytes bytes, stream;
    if (!read(sound,64,bytes)) return "Choose a WAV file of 64 MB at most.";
    if (auto why = rd::wav_stream(bytes,stream); !why.empty()) return "Cannot use this file: "+why+".";
    string name;
    if (auto why = keep(sound,bytes,scored,".wav",name); !why.empty()) return why;
    auto& kept = doc.project.chapters[size_t(who)].music;
    if (kept != name) {
        doc.before_change();
        kept = name;
        doc.recheck();
    }
    return {};
}

// The copy has the ID of the character, item or chapter.
string Studio::import_picture(const fs::path& picture) {
    const auto& [of,id] = sitter;
    const bool item = of == Table::Items, scene = backed >= 0;
    const int who = scene ? find_id(doc.project.chapters,id) : item ? find_id(doc.project.items,id) : find_id(doc.project.characters,id);
    if (scene && who >= 0 && size_t(backed) >= doc.project.chapters[size_t(who)].events.size()) return "This line of the dialogue is gone.";
    if (who < 0 || !doc.army() || doc.example || doc.root().empty()) return "Save the project first.";
    rd::Bytes bytes;
    rd::Picture seen;
    if (!read(picture,4,bytes)) return "Choose a PNG picture of 4 MB at most.";
    if (auto why = rd::png_read(bytes,seen); !why.empty()) return "Cannot use this picture: "+why+".";
    const auto art = rd::disc_folder(doc.root() / "art");
    auto open_art = [&](const string& name, rd::Picture& to) { rd::Bytes file; return !name.empty() && art(name,file) && rd::png_read(file,to).empty(); };
    const bool face = !scene && !item;
    const char* suffix = scene ? backing == &Dialogue::map ? "-map" : backing == &Dialogue::illustration ? "-picture" : "-scene" :
                         item ? "-icon" : !limb ? "" : limb == &Character::mouth ? "-mouth" : "-eyes";
    string name;
    // Parts that move: the first frame that looks like the portrait tells where they belong. A place that was chosen stays.
    Character next;
    if (face) {
        next = doc.project.characters[size_t(who)];
        rd::Picture still;
        rd::Moving part;
        if (limb) {
            if (!open_art(next.portrait,still)) return "The portrait comes first: this one cannot be read.";
            const bool mouth = limb == &Character::mouth;
            auto& now = next.*limb;
            if (auto why = rd::cut(seen,mouth ? 6 : 3,still,{0,0},part); !why.empty()) return "Cannot use this picture: "+why+".";
            rd::Picture old;
            const bool same = open_art(now.picture,old) && old.width == seen.width && old.height == seen.height;
            if (!same || !rd::cut(seen,mouth ? 6 : 3,still,{now.at.x,now.at.y},part).empty()) {
                const auto at = rd::place_of(part.frames,still,mouth);
                now.at = {at.x,at.y};
            }
        } else for (auto each : {&Character::mouth,&Character::eyes}) { // a portrait of another size moves them
            auto& now = next.*each;
            const int count = each == &Character::mouth ? 6 : 3;
            rd::Picture sheet;
            const bool resized = open_art(next.portrait,still) && (still.width != seen.width || still.height != seen.height);
            if (!resized || !open_art(now.picture,sheet) || !rd::cut(sheet,count,seen,{0,0},part).empty()) continue;
            const auto at = rd::place_of(part.frames,seen,each == &Character::mouth);
            now.at = {at.x,at.y};
        }
    }
    if (auto why = keep(picture,bytes,id+suffix,".png",name); !why.empty()) return why;
    auto* told = scene ? &doc.project.chapters[size_t(who)].events[size_t(backed)] : nullptr;
    auto& kept = told ? told->*backing : item ? doc.project.items[size_t(who)].icon : limb ? (doc.project.characters[size_t(who)].*limb).picture : doc.project.characters[size_t(who)].portrait;
    if (kept != name) {
        doc.before_change();
        if (face) doc.project.characters[size_t(who)] = std::move(next);
        kept = name;
        doc.recheck();
    }
    return {};
}

bool Studio::commit(Project next) {
    doc.refresh();
    if (!doc.problem.empty()) { // a project that is broken already is mended one step at a time
        doc.force(std::move(next));
        return true;
    }
    if (doc.unplayable.empty())
        if (auto why = scene_problem(next,doc.chapter); !why.empty()) {
            fail(why);
            return false;
        }
    if (auto why = doc.replace(std::move(next)); !why.empty()) {
        fail(why);
        return false;
    }
    return true;
}

template<class F>
void Studio::stay(F change) {
    auto was = page;
    auto mode = tool;
    auto tile = selected;
    int event = line;
    const auto view_pan = pan;
    const float view_zoom = zoom;
    const int index = doc.chapter;
    const auto id = doc.current().id;
    change();
    const bool same_one = index == doc.chapter || id == doc.current().id;
    select_chapter(doc.chapter,same_one); // the session reloads, or says it cannot
    if (same_one) {
        page = was;
        tool = mode;
        pan = view_pan;
        zoom = view_zoom;
        if (inside(doc.current(),tile)) selected = tile;
        line = std::clamp(event,0,std::max(0,int(doc.current().events.size())-1));
    }
}

void Studio::history(bool redo) {
    if (redo ? !doc.can_redo() : !doc.can_undo()) return;
    stay([&] { if (redo) doc.redo(); else doc.undo(); });
    tell(redo ? "Redid change" : "Undid change");
}

void Studio::toggle_test() {
    settle(true);
    doc.end_group();
    preview.stop();
    test = !test;
    dragged = -1;
    cursor = {-1,-1};
    notice.clear();
}

void Studio::next_test() {
    if (preview.state == Preview::Victory && doc.chapter+1 < int(doc.project.chapters.size()))
        select_chapter(doc.chapter+1);
    else toggle_test();
}

void Studio::shortcuts() {
    if (dialog != Dialog::None || requested != Picker::None ||
        IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopup)) return;
    if (IsKeyPressed(ImGuiKey_F5,false)) return toggle_test();
    if (test) {
        if (IsKeyPressed(ImGuiKey_Escape,false)) return toggle_test();
        if (IsKeyPressed(ImGuiKey_R,false)) return preview.stop();
        if (preview.state == Preview::Victory && IsKeyPressed(ImGuiKey_Enter,false)) return next_test();
        return game_keys();
    }
    if (IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_S)) return save(false);
    if (IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_S)) return save(true);
    if (IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_O)) { requested = Picker::Open; return; }
    if (IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_N)) return request(Action::New);
    // Also while a card is carried.
    if (tool == Tool::Scenery && (page == Page::Map || page == Page::Scene) && !GetIO().WantTextInput && !GetIO().KeyMods) {
        if (IsKeyPressed(ImGuiKey_E,false)) piece.turn = (piece.turn+1)%4;
        if (IsKeyPressed(ImGuiKey_Q,false)) piece.turn = (piece.turn+3)%4;
    }
    if (GetIO().WantTextInput || IsAnyItemActive()) return;
    if (IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Z)) return history(false);
    if (IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Y) ||
        IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z)) return history(true);
    if (IsKeyPressed(ImGuiKey_F1,false)) dialog = Dialog::Help;
    if ((page == Page::Map || page == Page::Scene) && !GetIO().KeyMods) {
        if (IsKeyPressed(ImGuiKey_Escape,false)) change_tool(Tool::Select);
        for (int i=0; i<tool_count; ++i)
            if (IsKeyPressed(ImGuiKey(ImGuiKey_1+i),false)) change_tool(Tool(i));
        if (page == Page::Scene && IsKeyPressed(ImGuiKey_G,false)) beside = !beside;
        if (page == Page::Map || beside) map_keys();
    }
}

} // namespace fe10::editor
