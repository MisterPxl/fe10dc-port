#include "ui.hpp"
#include "pack.hpp"
#include "png.hpp"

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

void Studio::save(bool copy) {
    doc.refresh();
    if (!doc.problem.empty()) return fail(doc.problem);
    if (copy || doc.root().empty() || doc.example) requested = Picker::SaveAs;
    else if (auto why = doc.save(); !why.empty()) fail(why);
    else tell("Project saved");
}

// What is on the screen, saved or not. Checked against the disc before anyone chooses a name.
void Studio::package() {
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
    else if (type == Picker::Portrait) {
        if (auto problem = import_portrait(path); !problem.empty()) fail(problem);
    }
    else if (type == Picker::Open) open(path);
    else if (auto problem = doc.save(path); !problem.empty()) fail(problem);
    else tell("Saved a working copy");
}

// The project keeps a copy in art/, under the ID of the character. A file that is there stays: undo may name it again.
string Studio::import_portrait(const fs::path& picture) {
    const int who = find_id(doc.project.characters,sitter);
    if (who < 0 || !doc.army() || doc.example || doc.root().empty()) return "Save the project first.";
    std::error_code ec;
    const auto size = fs::file_size(picture,ec);
    rd::Bytes bytes;
    rd::Picture seen;
    if (ec || size > (4u << 20)) return "Choose a PNG picture of 4 MB at most.";
    const auto file = picture.filename().u8string();
    if (!rd::disc_folder(picture.parent_path())(string(file.begin(),file.end()),bytes)) return "Cannot read this picture.";
    if (auto why = rd::png_read(bytes,seen); !why.empty()) return "Cannot use this picture: "+why+".";
    const auto art = doc.root() / "art";
    fs::create_directories(art,ec);
    for (int i = 1; ; ++i) {
        const string name = sitter+(i > 1 ? "-"+to_string(i) : "")+".png";
        rd::Bytes there;
        if (fs::symlink_status(art / name,ec).type() == fs::file_type::not_found) {
            if (!fs::copy_file(picture,art / name,ec) || ec) return "Cannot write in the art folder of the project.";
        } else if (!rd::disc_folder(art)(name,there) || there != bytes) continue;
        auto& portrait = doc.project.characters[size_t(who)].portrait;
        if (portrait != name) {
            doc.before_change();
            portrait = name;
            doc.recheck();
        }
        return {};
    }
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

void Studio::history(bool redo) {
    if (redo ? !doc.can_redo() : !doc.can_undo()) return;
    auto was = page;
    auto mode = tool;
    auto tile = selected;
    int event = line;
    const auto view_pan = pan;
    const float view_zoom = zoom;
    int index = doc.chapter;
    if (redo) doc.redo(); else doc.undo();
    select_chapter(doc.chapter,index == doc.chapter); // the session reloads, or says it cannot
    if (index == doc.chapter) {
        page = was;
        tool = mode;
        pan = view_pan;
        zoom = view_zoom;
        if (inside(doc.current(),tile)) selected = tile;
        line = std::clamp(event,0,std::max(0,int(doc.current().events.size())-1));
    }
    tell(redo ? "Redid change" : "Undid change");
}

void Studio::toggle_test() {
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
