#include "ui.hpp"

#include <cstdlib>

namespace fe10::editor {
using namespace ui;

void Studio::configure(float density) {
    auto& io = GetIO();
    io.IniFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImFontConfig cfg;
    cfg.RasterizerDensity = std::clamp(density,1.f,2.f);
    static const ImWchar ranges[] = {0x20,0xff,0x100,0x17f,0x2000,0x206f,0};
    auto font = [&](const char* mac, const char* win, float pixels) {
#ifdef _WIN32
        (void)mac;
        auto* root = std::getenv("WINDIR");
        string path = string(root ? root : "C:/Windows") + "/Fonts/" + win;
#else
        (void)win;
        string path = string("/System/Library/Fonts/Supplemental/") + mac + ".ttf";
#endif
        std::error_code ec;
        cfg.SizePixels = pixels;
        if (fs::is_regular_file(path,ec))
            if (auto* f = io.Fonts->AddFontFromFileTTF(path.c_str(),pixels,&cfg,ranges)) return f;
        return io.Fonts->AddFontDefault(&cfg);
    };
    io.FontDefault = font("Arial","segoeui.ttf",16);
    bold = font("Arial Bold","segoeuib.ttf",16);
    small = font("Arial Bold","segoeuib.ttf",13);
    title = font("Georgia Bold","georgiab.ttf",26);
    brand = font("Georgia Bold","georgiab.ttf",20);
    auto& s = GetStyle();
    s.WindowPadding = {18,18};
    s.ItemSpacing = {7,7};
    s.FramePadding = {9,8};
    s.FrameRounding = s.PopupRounding = s.WindowRounding = 6;
    s.WindowBorderSize = 0;
    s.PopupBorderSize = 1;
    s.ScrollbarSize = 9;
    s.ChildBorderSize = 0;
    s.DisabledAlpha = .4f;
    auto color = [&](ImGuiCol role, Color value) { s.Colors[role] = ColorConvertU32ToFloat4(value); };
    color(ImGuiCol_WindowBg,ink); color(ImGuiCol_ChildBg,panel); color(ImGuiCol_PopupBg,panel);
    color(ImGuiCol_Text,text); color(ImGuiCol_TextDisabled,faint);
    color(ImGuiCol_TitleBg,panel); color(ImGuiCol_TitleBgActive,raised);
    color(ImGuiCol_Border,border); color(ImGuiCol_Separator,border);
    color(ImGuiCol_ScrollbarBg,0); color(ImGuiCol_ScrollbarGrab,border);
    color(ImGuiCol_FrameBg,raised); color(ImGuiCol_FrameBgHovered,hover); color(ImGuiCol_FrameBgActive,hover);
    color(ImGuiCol_Header,pine); color(ImGuiCol_HeaderHovered,hover); color(ImGuiCol_HeaderActive,pine);
    color(ImGuiCol_Button,border); color(ImGuiCol_ButtonHovered,hover); color(ImGuiCol_ButtonActive,pine);
    color(ImGuiCol_NavCursor,mint); color(ImGuiCol_TextSelectedBg,rgb(0x498caa,160));
    color(ImGuiCol_CheckMark,mint); color(ImGuiCol_ModalWindowDimBg,rgb(0x09101a,175));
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
    page = doc.current().radiant ? Page::Scene : Page::Map;
    tool = Tool::Select;
    dragged = held_prop = -1;
    inspecting = false;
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
    if (!doc.problem.empty() || !doc.limits.empty()) { dialog = Dialog::Checks; return; }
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
    else if (type == Picker::Open) open(path);
    else if (auto problem = doc.save(path); !problem.empty()) fail(problem);
    else tell("Saved a working copy");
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
    const bool window = inspecting && occupant(doc.current(),selected) >= 0;
    int index = doc.chapter;
    if (redo) doc.redo(); else doc.undo();
    select_chapter(doc.chapter,index == doc.chapter); // the session reloads, or says it cannot
    if (index == doc.chapter) {
        page = was;
        tool = mode;
        pan = view_pan;
        zoom = view_zoom;
        if (inside(doc.current(),tile)) selected = tile;
        inspecting = window && occupant(doc.current(),selected) >= 0;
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
    if (IsKeyPressed(ImGuiKey_Escape,false)) change_tool(Tool::Select);
    if ((page == Page::Map || page == Page::Scene) && !GetIO().KeyMods) {
        for (int i=0; i<tool_count; ++i)
            if (IsKeyPressed(ImGuiKey(ImGuiKey_1+i),false)) change_tool(Tool(i));
        if (page == Page::Scene && IsKeyPressed(ImGuiKey_G,false)) beside = !beside;
        if (page == Page::Map || beside) map_keys();
    }
}

void Studio::header(float w) {
    auto* d = GetWindowDrawList();
    d->AddRectFilled({0,0},{w,head},panel);
    d->AddLine({0,head-1},{w,head-1},border);
    icon(Icon::Boat,{33,32},mint,29);
    label({57,21},"Campaign Studio",text,brand);
    d->AddLine({222,17},{222,47},border);
    if (test) {
        label({245,24},"RADIANT DAWN",mint,bold);
        label({410,24},doc.project.name,muted,nullptr,w-606);
        absolute(w-176,14);
        if (button("stop","Stop test",Icon::Stop,156,Look::Active,"Return to editing  ·  Esc",36)) toggle_test();
        return;
    }
    absolute(234,15);
    if (button("file","File",Icon::Down,74,Look::Flat)) OpenPopup("file menu");
    SetNextWindowPos({235,54},ImGuiCond_Appearing);
    if (BeginPopup("file menu")) {
        if (MenuItem("New campaign")) request(Action::New);
        if (MenuItem("Open folder...")) requested = Picker::Open;
        if (MenuItem("Open The River Post")) request(Action::Example);
        Separator();
        if (MenuItem("Save")) save(false);
        if (MenuItem("Save as...")) save(true);
        if (MenuItem("Make package...")) package();
        Separator();
        if (MenuItem("Choose RFEE01 folder...")) requested = Picker::Disc;
        if (MenuItem("Project checks")) dialog = Dialog::Checks;
        if (MenuItem("Controls","F1")) dialog = Dialog::Help;
        if (MenuItem("Quit")) close();
        EndPopup();
    }
    // The format beside the name: the two examples have the same one.
    const string format = "FORMAT "+to_string(doc.project.format);
    const float badge = small->CalcTextSizeA(small->FontSize,1000,0,format.c_str()).x;
    const float room = std::max(0.f,w-733-badge-14);
    label({327,24},doc.project.name,doc.dirty() ? gold : text,bold,room);
    const float after = std::min(room,bold->CalcTextSizeA(bold->FontSize,10000,0,doc.project.name.c_str()).x);
    label({327+after+14,26},format,faint,small);
    if (doc.dirty()) d->AddCircleFilled({318,32},3.5f,gold);
    absolute(w-390,14);
    BeginDisabled(!doc.can_undo());
    if (button("undo","",Icon::Undo,36,Look::Flat,"Undo",36)) history(false);
    EndDisabled(); SameLine();
    BeginDisabled(!doc.can_redo());
    if (button("redo","",Icon::Redo,36,Look::Flat,"Redo",36)) history(true);
    EndDisabled(); SameLine(0,14);
    bool copy = doc.example || doc.root().empty();
    if (button("save",copy ? "Save as" : "Save",Icon::Save,121,Look::Normal,
               copy ? "Name a new folder for your working copy" : "Save this project",36)) save(false);
    SameLine(0,12);
    if (button("test","Run in RD",Icon::Play,143,Look::Primary,"Run in fe10_host from this chapter  ·  F5",36)) toggle_test();
}

void Studio::sidebar(float h) {
    auto& p = doc.project;
    auto pos = GetCursorScreenPos();
    label(pos+ImVec2(3,8),"CHAPTERS",faint,small);
    SetCursorPosX(GetCursorPosX()+space()-29);
    if (button("add chapter","",Icon::Plus,29,Look::Flat,"Add a chapter",29)) {
        doc.before_change();
        p.chapters.push_back(blank_chapter(p));
        select_chapter(int(p.chapters.size())-1);
        page = Page::Map; // the size of a new map is set on the grid
        change_tool(Tool::Goal);
    }
    float list_h = std::min(std::max(118.f,h-420),float(p.chapters.size()*62));
    BeginChild("chapter list",{0,list_h});
    for (int i=0; i < int(p.chapters.size()); ++i) {
        if (!IsRectVisible({space(),55})) { Dummy({1,55}); continue; }
        PushID(i);
        auto& c = p.chapters[i];
        auto top = GetCursorScreenPos();
        bool active = (page == Page::Scene || page == Page::Map || page == Page::Dialogue) && doc.chapter == i;
        if (row("chapter",55,active)) select_chapter(i);
        thumbnail(top+ImVec2(10,13),{40,29},c);
        label(top+ImVec2(62,8),"CH. "+nth(i),active ? mint : faint,small);
        label(top+ImVec2(62,26),c.name,active ? text : muted,bold,space()-65);
        tip(c.name);
        PopID();
    }
    EndChild();
    rule();
    section("DATABASE");
    const size_t counts[] = {p.characters.size(),p.classes.size(),p.items.size(),p.terrain.size()};
    for (int i=0; i<4; ++i) {
        pos = GetCursorScreenPos();
        bool active = page == Page::Database && int(table) == i;
        if (row(tables[i],35,active)) database(Table(i));
        icon(symbols[i],pos+ImVec2(19,17),active ? mint : muted);
        label(pos+ImVec2(39,9),tables[i],active ? mint : text);
        label(pos+ImVec2(space()-28,11),to_string(counts[i]),faint,small);
    }
    rule();
    pos = GetCursorScreenPos();
    if (row("settings",35,page == Page::Project)) page = Page::Project;
    icon(Icon::Gear,pos+ImVec2(19,17),muted);
    label(pos+ImVec2(39,9),"Project settings",text);
    if (doc.example && GetCursorPosY() < h-96) {
        SetCursorPosY(h-90);
        section("BUNDLED EXAMPLE");
        wrap("Save as to keep your edits in a new folder.");
    }
}

void Studio::footer(float w) {
    float y = GetIO().DisplaySize.y-foot;
    auto* d = GetWindowDrawList();
    d->AddRectFilled({0,y},{w,y+foot},panel);
    d->AddLine({0,y},{w,y},border);
    const string why = unshown();
    const bool ok = doc.problem.empty() && why.empty();
    Color tint = !doc.problem.empty() ? red : ok && doc.limits.empty() ? mint : gold;
    string status = !doc.problem.empty() ? doc.problem : !why.empty() ? "RD cannot show this chapter. "+why
                  : !doc.limits.empty() ? "Check FE10 limits" : "Source valid";
    float left = ok ? 180.f : w-280;
    absolute(10,y+2);
    if (InvisibleButton("checks",{left,foot-4},ImGuiButtonFlags_EnableNav)) dialog = Dialog::Checks;
    icon(ok ? Icon::Check : Icon::Cross,{26,y+16},tint,15);
    label({41,y+9},status,tint,nullptr,left-33);
    tip("View source and FE10 checks");
    if (ok) {
        string hint = test ? "Arrows   Move    ·    Enter   Confirm    ·    X   Back    ·    Esc   Stop" : "F1   Controls";
        if (notice_until > GetTime() && !notice.empty()) hint = notice;
        else if ((page == Page::Map || page == Page::Scene) && !test) {
            static const char* hints[] = {"Click to inspect   ·   Drag a unit to move", "Drag to paint   ·   Right-click to sample",
                                          "Click an empty tile to place a unit", "Click the map to set the destination",
                                          "Drag to set the height   ·   Right-click to sample",
                                          "Click to place   ·   Drag a piece to move it   ·   Right-click to sample"};
            static_assert(std::size(hints) == tool_count);
            hint = hints[int(tool)];
        }
        label({202,y+9},hint,muted,nullptr,w-458);
    }
    if (hover_tile.x >= 0) label({w-230,y+9},"Tile   "+coord(hover_tile),muted);
    label({w-115,y+9},test ? "fe10_host" : doc.dirty() ? "Unsaved" : doc.example ? "Example" : "Saved",
          doc.dirty() ? gold : faint);
}

void Studio::draw() {
    auto [w,h] = GetIO().DisplaySize;
    if (w < 1 || h < 1) return;
    SetNextWindowPos({0,0});
    SetNextWindowSize({w,h});
    PushStyleVar(ImGuiStyleVar_WindowPadding,{0,0});
    Begin("Campaign Studio",nullptr,plain | ImGuiWindowFlags_NoBringToFrontOnFocus); // the unit window stays above
    PopStyleVar();
    held = taps = 0;
    shortcuts();
    BeginDisabled(requested != Picker::None);
    header(w);
    float left = std::clamp(w*.19f,218.f,260.f), right = std::clamp(w*.24f,266.f,!test && (page == Page::Scene || tool == Tool::Scenery) ? 480.f : 340.f);
    float body = std::max(1.f,h-head-foot);
    auto* d = GetWindowDrawList();
    if (test) left = 0;
    else d->AddLine({left,head},{left,h-foot},border);
    d->AddLine({w-right-1,head},{w-right-1,h-foot},border);
    if (!test) {
        absolute(0,head);
        BeginChild("sidebar",{left,body},padded);
        sidebar(body);
        EndChild();
    }
    hover_tile = {-1,-1};
    absolute(left+1,head);
    PushStyleColor(ImGuiCol_ChildBg,ink);
    const bool map = test || page == Page::Scene || page == Page::Map;
    BeginChild(map ? "map" : "workspace",{std::max(1.f,w-left-right-2),body},padded,
               map ? ImGuiWindowFlags_NoScrollWithMouse : 0);
    PopStyleColor();
    workspace();
    EndChild();
    take_disc();
    if (dropped) {
        const auto [unit,tile] = *dropped;
        dropped.reset();
        auto next = doc.project;
        if (place_unit(next,doc.chapter,catalog,unit,tile,side) < 0) tell("Cannot place this unit here");
        else if (commit(std::move(next))) {
            selected = tile;
            remember(unit);
            if (tool == Tool::Place) change_tool(Tool::Select);
        }
    }
    if (proposed) {
        auto [next,tile] = std::move(*proposed);
        proposed.reset();
        if (commit(std::move(next))) {
            selected = tile;
            if (tool == Tool::Place) change_tool(Tool::Select);
        }
    }
    absolute(w-right,head);
    PushID(test ? -1 : int(page)*tool_count+int(tool));
    BeginChild("inspector",{right,body},padded);
    inspector();
    EndChild();
    PopID();
    unit_window();
    gallery.update(upload);
    doc.refresh();
    sync_scene();
    footer(w);
    EndDisabled();
    popup();
    // Arrow keys and Enter belong to the tactical cursor during play.
    if ((test || page == Page::Scene) && dialog == Dialog::None) GetIO().ConfigFlags &= ~ImGuiConfigFlags_NavEnableKeyboard;
    else GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    End();
}
} // namespace fe10::editor
