// The frame of the editor: menus, the strip of documents, the tool bar, the docked panels and the outliner.
#include "ui.hpp"

#include <imgui_internal.h> // DockBuilder

namespace fe10::editor {
using namespace ui;
namespace {
constexpr float strip_height = 31, bar_height = 38;
#ifdef __APPLE__
#define FE10_MOD "Cmd+"
#else
#define FE10_MOD "Ctrl+"
#endif

bool menu(const char* name) {
    const auto at = GetCursorScreenPos();
    const bool open = BeginMenu(name);
    note(string("menu/")+name,at+ImVec2(6,5),at+ImVec2(26,20));
    return open;
}
bool item(const char* name, const char* key = nullptr, bool on = false, bool enabled = true) {
    const bool hit = MenuItem(name,key,on,enabled);
    note(string("menu/")+name);
    return hit;
}
const Color kinds[] = {blue,blue,gold,mint}; // of the tables
string goal_name(const Chapter& c) {
    auto kind = victory_kind(c);
    kind[0] = char(std::toupper((unsigned char)kind[0]));
    return kind;
}
} // namespace

// Dear ImGui writes the file by itself.
void Studio::keep_layout(const fs::path& file) {
    static string kept;
    const auto name = file.u8string();
    kept.assign(name.begin(),name.end());
    std::error_code ec;
    if (fs::is_regular_file(file,ec)) LoadIniSettingsFromDisk(kept.c_str());
    GetIO().IniFilename = kept.c_str();
}

void Studio::view_map() { page = doc.current().radiant ? view_of_map : Page::Map; }

void Studio::add_chapter() {
    doc.before_change();
    doc.project.chapters.push_back(blank_chapter(doc.project));
    select_chapter(int(doc.project.chapters.size())-1);
    page = Page::Map; // the size of a new map is set on the grid
    change_tool(Tool::Goal);
}

void Studio::add_record(Table to) {
    auto& p = doc.project;
    doc.before_change();
    switch (to) {
    case Table::Characters:
        p.characters.push_back({{unique_id(p.characters,"person"),"New character"},p.classes.front().id,20});
        break;
    case Table::Classes: p.classes.push_back({{unique_id(p.classes,"class"),"New class"},4}); break;
    case Table::Items: p.items.push_back({{unique_id(p.items,"item"),"New item"},1}); break;
    case Table::Terrain: p.terrain.push_back({unique_id(p.terrain,"tile"),"New terrain"}); break;
    }
    database(to,int(entries(p,to).size())-1);
}

void Studio::add_menu() {
    if (item("New chapter")) add_chapter();
    Separator();
    static const char* const names[] = {"New character","New class","New item","New terrain"};
    for (int i = 0; i < 4; ++i) if (item(names[i])) add_record(Table(i));
}

void Studio::menus(float w) {
    PushStyleVar(ImGuiStyleVar_FramePadding,{8,7});
    if (!BeginMenuBar()) return PopStyleVar();
    PopStyleVar();
    PushStyleVar(ImGuiStyleVar_ItemSpacing,{8,7});
    BeginDisabled(test);
    if (menu("File")) {
        if (item("New campaign",FE10_MOD "N")) request(Action::New);
        if (item("Open folder...",FE10_MOD "O")) requested = Picker::Open;
        if (item("Open The River Post")) request(Action::Example);
        Separator();
        if (item("Save",FE10_MOD "S")) save(false);
        if (item("Save as...",FE10_MOD "Shift+S")) save(true);
        Separator();
        if (item("Choose RFEE01 folder...")) requested = Picker::Disc;
        Separator();
        if (item("Quit")) close();
        EndMenu();
    }
    if (menu("Edit")) {
        if (item("Undo",FE10_MOD "Z",false,doc.can_undo())) history(false);
        if (item("Redo",FE10_MOD "Shift+Z",false,doc.can_redo())) history(true);
        Separator();
        if (item("Project settings")) page = Page::Project;
        EndMenu();
    }
    if (menu("Add")) { add_menu(); EndMenu(); }
    if (menu("Window")) {
        if (item("Outliner",nullptr,outliner_shown)) outliner_shown = !outliner_shown;
        if (item("Details",nullptr,details_shown)) details_shown = !details_shown;
        if (item("Asset browser",nullptr,assets_shown)) assets_shown = !assets_shown;
        if (item("Project checks",nullptr,checks_shown)) {
            if (checks_shown) checks_shown = false;
            else show_checks();
        }
        Separator();
        if (item("Reset layout")) {
            relayout = outliner_shown = details_shown = assets_shown = true;
            checks_shown = false;
        }
        EndMenu();
    }
    if (menu("Build")) {
        if (item("Play in Radiant Dawn","F5")) toggle_test();
        if (item("Make package...")) package();
        EndMenu();
    }
    if (menu("Help")) {
        if (item("Controls","F1")) dialog = Dialog::Help;
        EndMenu();
    }
    EndDisabled();
    PopStyleVar();
    // The format beside the name: the two examples have the same one.
    const string format = "Format "+to_string(doc.project.format);
    const float left = GetCursorScreenPos().x+20, tag = small->CalcTextSizeA(small->FontSize,1000,0,format.c_str()).x+12;
    const float width = std::min(bold->CalcTextSizeA(bold->FontSize,10000,0,doc.project.name.c_str()).x,std::max(0.f,w-left-tag-22));
    const ImVec2 at{w-tag-10,GetCursorScreenPos().y+5};
    GetWindowDrawList()->AddRectFilled(at,at+ImVec2(tag,17),raised,3);
    label(at+ImVec2(6,2),format,text,small);
    label({at.x-width-9,at.y+2},doc.project.name,muted,bold,width);
    EndMenuBar();
}

// The documents follow what is on the screen, whichever button led there.
void Studio::sync_tabs() {
    const bool of_chapter = page == Page::Scene || page == Page::Map || page == Page::Dialogue;
    Tab now{page == Page::Scene ? Page::Map : page,of_chapter ? doc.current().id : string{},
            page == Page::Database ? table : Table::Characters,record};
    auto is_same = [](const Tab& a, const Tab& b) { return a.kind == b.kind && a.chapter == b.chapter && a.table == b.table; };
    auto gone = [&](const Tab& t) { return !t.chapter.empty() && find_id(doc.project.chapters,t.chapter) < 0; };
    auto found = std::find_if(tabs.begin(),tabs.end(),[&](auto& t) { return is_same(t,now); });
    if (found == tabs.end()) {
        if (tab < int(tabs.size()) && gone(tabs[size_t(tab)]) && tabs[size_t(tab)].kind == now.kind) { // it has another ID now
            tabs[size_t(tab)] = now;
            found = tabs.begin()+tab;
        } else found = tabs.insert(tabs.begin()+std::min(int(tabs.size()),tab+1),now);
    }
    found->record = record;
    tabs.erase(std::remove_if(tabs.begin(),tabs.end(),gone),tabs.end());
    tab = int(std::find_if(tabs.begin(),tabs.end(),[&](auto& t) { return is_same(t,now); })-tabs.begin());
}

void Studio::go(const Tab& to) {
    if (to.kind == Page::Database) return database(to.table,to.record);
    if (to.kind == Page::Project) { page = Page::Project; return; }
    const int index = find_id(doc.project.chapters,to.chapter);
    if (index < 0) return;
    if (index != doc.chapter) select_chapter(index);
    if (to.kind == Page::Dialogue) page = Page::Dialogue;
    else view_map();
}

void Studio::tab_strip(float w) {
    sync_tabs();
    auto* d = GetWindowDrawList();
    const auto origin = GetCursorScreenPos();
    d->AddRectFilled(origin,origin+ImVec2(w,strip_height),frame);
    const float most = std::min(230.f,(w-16)/float(tabs.size())-2);
    float x = origin.x+8;
    int close = -1, open = -1;
    for (int i = 0; i < int(tabs.size()); ++i) {
        const auto& t = tabs[size_t(i)];
        const bool on = i == tab;
        const int chapter = find_id(doc.project.chapters,t.chapter);
        string name = chapter >= 0 ? doc.project.chapters[size_t(chapter)].name : "Project settings";
        Icon symbol = Icon::Map;
        Color tint = mint;
        if (t.kind == Page::Dialogue) { symbol = Icon::Bubble; tint = violet; name = "Dialogue: "+name; }
        else if (t.kind == Page::Project) { symbol = Icon::Gear; tint = muted; }
        else if (t.kind == Page::Database) { symbol = symbols[int(t.table)]; tint = kinds[int(t.table)]; name = tables[int(t.table)]; }
        const bool closes = tabs.size() > 1;
        const float words = bold->CalcTextSizeA(bold->FontSize,10000,0,name.c_str()).x;
        const float width = std::max(34.f,std::min(most,words+36+(closes ? 22 : 8)));
        const ImVec2 low{x,origin.y+3}, high{x+width,origin.y+strip_height};
        SetCursorScreenPos(low);
        PushID(i);
        SetNextItemAllowOverlap();
        if (InvisibleButton("tab",high-low,ImGuiButtonFlags_EnableNav)) open = i;
        note("tab/"+name);
        const bool over = IsItemHovered();
        if (over && IsMouseClicked(ImGuiMouseButton_Middle) && closes) close = i;
        tip(name);
        d->AddRectFilled(low,high,GetColorU32(on ? band : over ? raised : rgb(0x191919)),3,ImDrawFlags_RoundCornersTop);
        if (on) d->AddRectFilled(low,{high.x,low.y+2},GetColorU32(accent));
        icon(symbol,{low.x+16,low.y+15},GetColorU32(tint),14);
        label(low+ImVec2(29,7),name,GetColorU32(on ? white : muted),bold,width-29-(closes ? 22 : 4));
        if (closes && (on || over) && width > 60) {
            SetCursorScreenPos({high.x-21,low.y+6});
            if (InvisibleButton("close",{17,17})) close = i;
            note("close/"+name);
            if (IsItemHovered()) d->AddRectFilled(GetItemRectMin(),GetItemRectMax(),hover,3);
            icon(Icon::Cross,(GetItemRectMin()+GetItemRectMax())*.5f,muted,8);
        }
        PopID();
        x += width+2;
    }
    SetCursorScreenPos(origin+ImVec2(0,strip_height));
    if (close >= 0) {
        const bool current = close == tab;
        tabs.erase(tabs.begin()+close);
        if (close < tab || tab >= int(tabs.size())) --tab;
        if (current) { const auto next = tabs[size_t(tab)]; go(next); }
    } else if (open >= 0 && open != tab) { const auto next = tabs[size_t(open)]; go(next); }
}

void Studio::toolbar(float w) {
    static const char* const labels[] = {"Select","Paint","Place","Goal","Height","Scenery"};
    constexpr Icon icons[] = {Icon::Pointer,Icon::Brush,Icon::Place,Icon::Flag,Icon::Terrain,Icon::Box};
    static_assert(std::size(labels) == tool_count && std::size(icons) == tool_count);
    auto* d = GetWindowDrawList();
    const auto origin = GetCursorScreenPos();
    d->AddRectFilled(origin,origin+ImVec2(w,bar_height),band);
    const bool wide = w >= 1120;
    auto divide = [&] {
        SameLine(0,8);
        const auto at = GetCursorScreenPos();
        d->AddLine(at+ImVec2(0,4),at+ImVec2(0,22),rgb(0x454545));
        Dummy({1,26});
        SameLine(0,8);
    };
    SetCursorScreenPos(origin+ImVec2(8,6));
    BeginDisabled(test);
    const bool copy = doc.example || doc.root().empty();
    if (button("save","",Icon::Save,28,Look::Flat,copy ? "Save as: name a new folder for your working copy" : "Save this project")) save(false);
    SameLine(0,2);
    BeginDisabled(!doc.can_undo());
    if (button("undo","",Icon::Undo,28,Look::Flat,"Undo")) history(false);
    EndDisabled(); SameLine(0,2);
    BeginDisabled(!doc.can_redo());
    if (button("redo","",Icon::Redo,28,Look::Flat,"Redo")) history(true);
    EndDisabled();
    divide();
    BeginDisabled(page != Page::Scene && page != Page::Map);
    for (int i = 0; i < tool_count; ++i) {
        if (i) SameLine(0,2);
        if (button(labels[i],wide ? labels[i] : "",icons[i],wide ? 0 : 30,tool == Tool(i) ? Look::Active : Look::Flat,
                   string(labels[i])+"  ·  "+to_string(i+1))) change_tool(Tool(i));
    }
    EndDisabled();
    divide();
    if (button("add menu","Add",Icon::Plus)) OpenPopup("add");
    EndDisabled();
    SetNextWindowPos({GetItemRectMin().x,GetItemRectMax().y+3});
    if (BeginPopup("add")) { add_menu(); EndPopup(); }
    SameLine(0,16);
    const float left = GetCursorScreenPos().x, tail = wide ? 186 : 66;
    const float play = test ? 92 : wide ? 104 : 78;
    SetCursorScreenPos({std::clamp(origin.x+(w-play)/2,left,std::max(left,origin.x+w-tail-play-12)),origin.y+6});
    if (test) {
        if (button("stop","Stop",Icon::Stop,play,Look::Primary,"Return to editing  ·  Esc")) toggle_test();
    } else {
        // Green, as the only thing here that starts something.
        const auto at = GetCursorScreenPos();
        if (button("test",wide ? "    Play in RD" : "    Play",Icon::None,play,Look::Normal,"Play this chapter in Radiant Dawn  ·  F5")) toggle_test();
        icon(Icon::Play,at+ImVec2(17,13),mint,13);
    }
    SetCursorScreenPos({origin.x+w-tail,origin.y+6});
    BeginDisabled(test);
    if (button("package",wide ? "Package" : "",Icon::Box,wide ? 88 : 28,wide ? Look::Normal : Look::Flat,"Make the ZIP to share")) package();
    SameLine(0,2);
    if (button("settings",wide ? "Settings" : "",Icon::Gear,wide ? 88 : 28,Look::Flat,"Project settings")) page = Page::Project;
    EndDisabled();
    SetCursorScreenPos(origin+ImVec2(0,bar_height));
}

void Studio::lay_out(ImGuiID dock, ImVec2 size) {
    relayout = false;
    DockBuilderRemoveNode(dock);
    DockBuilderAddNode(dock,ImGuiDockNodeFlags_DockSpace);
    DockBuilderSetNodeSize(dock,size);
    ImGuiID centre = dock, top = 0;
    top = DockBuilderSplitNode(centre,ImGuiDir_Right,std::clamp(size.x*.25f,300.f,370.f)/size.x,nullptr,&centre);
    const auto low = DockBuilderSplitNode(top,ImGuiDir_Down,.58f,nullptr,&top);
    const auto bottom = DockBuilderSplitNode(centre,ImGuiDir_Down,std::clamp(size.y*.36f,180.f,290.f)/size.y,nullptr,&centre);
    DockBuilderDockWindow("Outliner",top);
    DockBuilderDockWindow("Details",low);
    DockBuilderDockWindow("Asset browser",bottom);
    DockBuilderDockWindow("Project checks",bottom);
    DockBuilderDockWindow("Viewport",centre);
    for (auto id : {top,low,bottom,centre}) // each tab closes by itself
        if (auto* node = DockBuilderGetNode(id))
            node->SetLocalFlags(node->LocalFlags|(id == centre ? ImGuiDockNodeFlags_NoTabBar : ImGuiDockNodeFlags_NoCloseButton));
    DockBuilderFinish(dock);
}

// Everything the campaign holds, as one tree. It is also the way from one chapter or table to another.
void Studio::outliner() {
    const auto& p = doc.project;
    SetNextItemWidth(std::max(1.f,space()-32));
    InputTextWithHint("##outline","Search the campaign",&outline_search);
    note("outline");
    SameLine();
    const bool more = button("add chapter","",Icon::Plus,26,Look::Normal,"Add a chapter",GetFrameHeight());
    BeginChild("tree");
    PushStyleVar(ImGuiStyleVar_ItemSpacing,{0,0});
    const bool narrowed = !outline_search.empty();
    auto hit = [&](const string& name) { return !narrowed || matches(outline_search,name); };
    struct Row { bool clicked, open; };
    enum { leaf, shut, open };
    auto line_of = [&](const string& key, int depth, Icon symbol, Color tint, const string& name, const string& kind, bool picked,
                       int state = leaf, bool strong = false) {
        const bool parent = state != leaf;
        bool opened = parent && (narrowed || (state == open) != (folded.count(key) != 0));
        const auto top = GetCursorScreenPos();
        const float width = std::max(1.f,space()), indent = 4.f+depth*14;
        const bool pressed = InvisibleButton(key.c_str(),{width,22},ImGuiButtonFlags_EnableNav);
        note("tree/"+key);
        const bool over = IsItemHovered(), on_arrow = parent && GetIO().MousePos.x < top.x+indent+14;
        auto* d = GetWindowDrawList();
        if (picked || over) d->AddRectFilled(top,top+ImVec2(width,22),picked ? art::chosen : raised);
        if (parent) icon(opened ? Icon::Down : Icon::Right,top+ImVec2(indent+5,11),picked ? white : muted,10);
        icon(symbol,top+ImVec2(indent+21,11),picked ? white : tint,14);
        const float right = std::min(92.f,width*.32f);
        label(top+ImVec2(indent+33,4),name,picked || strong ? white : text,strong ? bold : nullptr,width-indent-33-right-4);
        label(top+ImVec2(width-right,5),kind,picked ? white : faint,small,right-4);
        if (pressed && on_arrow) {
            if (!folded.erase(key)) folded.insert(key);
            opened = !opened;
        }
        return Row{pressed && !on_arrow,opened};
    };
    int chapter = -1;                // the one to open
    std::optional<Tile> tile;        // what to select there
    std::optional<Tool> with;
    int say = -1;
    bool settings = false;
    std::optional<Table> list;
    if (line_of("project",0,Icon::Folder,gold,p.name,doc.dirty() ? "Unsaved" : doc.example ? "Example" : "Campaign",page == Page::Project,leaf,true).clicked) settings = true;
    const bool on_map = page == Page::Scene || page == Page::Map;
    for (int i = 0; i < int(p.chapters.size()); ++i) {
        const auto& c = p.chapters[size_t(i)];
        const bool here = i == doc.chapter;
        const string key = "chapter/"+c.id;
        const auto head = line_of(key,0,Icon::Map,mint,c.name,"Chapter "+to_string(i+1),false,here ? open : shut,here);
        if (head.clicked) chapter = i;
        if (!head.open) continue;
        for (const auto& u : c.units) {
            const auto name = unit_name(p,u);
            if (!hit(name) && !hit(u.id)) continue;
            string kind = u.side;
            kind[0] = char(std::toupper((unsigned char)kind[0]));
            if (c.bringer(u.id) >= 0) kind += ", by a visit";
            if (c.recruits(u.id)) kind += ", joins";
            if (u.turn) kind += ", "+arrival_name(u);
            if (line_of(key+"/unit/"+u.id,1,Icon::User,side_color(u.side),name,kind,
                        here && on_map && tool == Tool::Select && same(selected,u.position) && c.units[size_t(occupant(c,selected,foremost))].id == u.id).clicked) {
                chapter = i; tile = u.position; with = Tool::Select; foremost = u.id;
            }
        }
        for (size_t k = 0; k < c.places.size(); ++k)
            if (const char* name = kind_name(c.places[k]); hit(name) &&
                line_of(key+"/place/"+to_string(k),1,place_icon(c.places[k].kind),blue,name,coord(c.places[k].position),
                        here && on_map && tool == Tool::Select && same(selected,c.places[k].position)).clicked) {
                chapter = i; tile = c.places[k].position; with = Tool::Select;
            }
        if (hit("Goal") && line_of(key+"/goal",1,Icon::Flag,gold,"Goal",goal_name(c),here && on_map && tool == Tool::Goal).clicked) {
            chapter = i; with = Tool::Goal;
        }
        if (hit("Terrain") && line_of(key+"/terrain",1,Icon::Terrain,muted,"Terrain",dimensions(c),here && on_map && tool == Tool::Paint).clicked) {
            chapter = i; with = Tool::Paint;
        }
        const int piece_on = here && on_map && tool == Tool::Scenery ? prop_at(c,selected) : -1;
        auto piece_name = [](const Prop& prop) { const auto* kind = rd::scenery(prop.model); return kind ? string(kind->label) : prop.model; };
        if (!narrowed || std::any_of(c.props.begin(),c.props.end(),[&](auto& prop) { return hit(piece_name(prop)); })) {
            const auto group = line_of(key+"/scenery",1,Icon::Box,muted,"Scenery",to_string(c.props.size()),
                                       here && on_map && tool == Tool::Scenery && piece_on < 0,c.props.empty() ? leaf : shut);
            if (group.clicked) { chapter = i; with = Tool::Scenery; }
            if (group.open) for (int k = 0; k < int(c.props.size()); ++k)
                if (hit(piece_name(c.props[size_t(k)])) &&
                    line_of(key+"/piece/"+to_string(k),2,Icon::Box,muted,piece_name(c.props[size_t(k)]),coord(c.props[size_t(k)].position),k == piece_on).clicked) {
                    chapter = i; tile = c.props[size_t(k)].position; with = Tool::Scenery;
                }
        }
        auto speaker = [&](const Dialogue& e) { return e.walks.empty() ? name_of(p.characters,e.speaker)+": "+e.text : "Walk: "+walk_text(p,c,e); };
        if (!narrowed || std::any_of(c.events.begin(),c.events.end(),[&](auto& e) { return hit(speaker(e)); })) {
            const auto lines = line_of(key+"/dialogue",1,Icon::Bubble,violet,"Dialogue",to_string(c.events.size())+(c.events.size() == 1 ? " line" : " lines"),
                                       false,c.events.empty() ? leaf : shut);
            if (lines.clicked) { chapter = i; say = here ? line : 0; }
            if (lines.open) for (int k = 0; k < int(c.events.size()); ++k)
                if (hit(speaker(c.events[size_t(k)])) &&
                    line_of(key+"/line/"+to_string(k),2,Icon::Bubble,muted,speaker(c.events[size_t(k)]),
                            moment_of(c,c.events[size_t(k)].trigger) >= 0 ? moment_name(c.moments[size_t(moment_of(c,c.events[size_t(k)].trigger))]) : c.events[size_t(k)].trigger,
                            here && page == Page::Dialogue && line == k).clicked) { chapter = i; say = k; }
        }
    }
    if (line_of("database",0,Icon::Folder,gold,"Database","",false,open).open)
        for (int i = 0; i < 4; ++i)
            if (hit(tables[i]) && line_of(string("database/")+tables[i],1,symbols[i],kinds[i],tables[i],to_string(entries(p,Table(i)).size()),
                                          page == Page::Database && int(table) == i).clicked) list = Table(i);
    PopStyleVar();
    EndChild();
    // The tree is drawn: now the project and the page may change.
    if (more) return add_chapter();
    if (settings) page = Page::Project;
    if (list) database(*list);
    if (chapter < 0) return;
    if (chapter != doc.chapter) select_chapter(chapter);
    if (say >= 0) {
        page = Page::Dialogue;
        line = say;
        reveal = true;
        return;
    }
    if (page != Page::Scene && page != Page::Map) view_map();
    if (with) change_tool(*with);
    if (tile) selected = *tile;
}

void Studio::show_checks() { checks_shown = raise_checks = true; }

void Studio::checks() {
    auto issue_row = [&](const string& issue, Color tint) {
        const auto top = GetCursorScreenPos();
        icon(Icon::Cross,top+ImVec2(8,9),tint,10);
        SetCursorPosX(GetCursorPosX()+22);
        wrap(issue,tint);
        SetCursorPosX(GetCursorPosX()+22);
        PushID(issue.c_str());
        const bool show = button("show","Show in editor",Icon::Right,0,Look::Normal,{},22);
        PopID();
        if (show) { const string path = issue; jump(path); return true; }
        return false;
    };
    if (!doc.problem.empty() && issue_row(doc.problem,red)) return;
    if (const string why = unshown(); !why.empty()) wrap("RD cannot show this chapter. "+why,gold);
    for (auto& issue : doc.limits) if (issue_row(issue,gold)) return;
    if (doc.problem.empty()) {
        const auto top = GetCursorScreenPos();
        icon(Icon::Check,top+ImVec2(8,7),mint,12);
        label(top+ImVec2(22,0),doc.limits.empty() ? "The source is valid and within the known limits of FE10." : "The source is valid.",text,nullptr,space()-22);
        Dummy({1,15});
    }
    gap(4);
    wrap("These checks cannot establish playability or compatibility with the engine: play the chapter with F5.",faint);
}

void Studio::footer(float w) {
    float y = GetIO().DisplaySize.y-foot;
    auto* d = GetWindowDrawList();
    d->AddRectFilled({0,y},{w,y+foot},frame);
    const bool blank = unwritten(); // no mistake yet: somebody is about to write it
    const string why = blank ? string() : unshown();
    const bool ok = blank || (doc.problem.empty() && why.empty());
    Color tint = blank ? muted : !doc.problem.empty() ? red : ok && doc.limits.empty() ? mint : gold;
    string status = blank ? "New line" : !doc.problem.empty() ? doc.problem : !why.empty() ? "RD cannot show this chapter. "+why
                  : !doc.limits.empty() ? "Check FE10 limits" : "Source valid";
    float left = ok ? 150.f : w-330;
    SetCursorScreenPos({6,y+1});
    if (InvisibleButton("checks",{left,foot-2},ImGuiButtonFlags_EnableNav)) show_checks();
    note("checks");
    icon(ok ? Icon::Check : Icon::Cross,{17,y+12},tint,11);
    label({29,y+5},status,tint,nullptr,left-26);
    tip("Show the project checks");
    if (ok) {
        string hint = test ? "Arrows   Move    ·    Enter   Confirm    ·    X   Back    ·    R   Restart    ·    Esc   Stop" : "F1   Controls";
        if (notice_until > GetTime() && !notice.empty()) hint = notice;
        else if ((page == Page::Map || page == Page::Scene) && !test) {
            static const char* hints[] = {"Click to inspect   ·   Drag a unit to move", "Drag to paint   ·   Right-click to sample",
                                          "Click an empty tile to place a unit", "Click the map to set the destination",
                                          "Drag to set the height   ·   Right-click to sample",
                                          "Click to place   ·   Drag a piece to move it   ·   Right-click to sample"};
            static_assert(std::size(hints) == tool_count);
            hint = hints[int(tool)];
            if (page == Page::Scene) hint += "   ·   Right-drag turns the view";
        }
        label({164,y+5},hint,muted,nullptr,w-164-350);
    }
    if (!pointed.empty()) label({w-330,y+5},pointed,text,nullptr,235);
    const char* state = test ? "fe10_host" : doc.dirty() ? "Unsaved" : doc.example ? "Example" : "Saved";
    label({w-12-GetFont()->CalcTextSizeA(GetFont()->FontSize,1000,0,state).x,y+5},state,doc.dirty() ? gold : muted);
}

void Studio::draw() {
    auto [w,h] = GetIO().DisplaySize;
    if (w < 1 || h < 1) return;
    SetNextWindowPos({0,0});
    SetNextWindowSize({w,h});
    PushStyleVar(ImGuiStyleVar_WindowPadding,{0,0});
    PushStyleVar(ImGuiStyleVar_WindowRounding,0);
    PushStyleColor(ImGuiCol_WindowBg,ink);
    Begin("Campaign Studio",nullptr,plain | ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus);
    PopStyleColor();
    PopStyleVar(2);
    held = taps = 0;
    pointed.clear();
    settle(false);
    shortcuts();
    look_outside();
    BeginDisabled(requested != Picker::None);
    menus(w);
    SetCursorPosX(0);
    BeginDisabled(test);
    tab_strip(w);
    EndDisabled();
    toolbar(w);
    const auto body = GetCursorScreenPos();
    const ImVec2 room{w,std::max(1.f,h-body.y-foot)};
    const auto dock = GetID("panels");
    if (relayout || !DockBuilderGetNode(dock)) lay_out(dock,room);
    PushStyleColor(ImGuiCol_Border,ink); // the lines between the panels
    DockSpace(dock,room,ImGuiDockNodeFlags_NoWindowMenuButton);
    PopStyleColor();

    hover_tile = {-1,-1};
    // During play the picture takes the place of the outliner and the assets.
    if (!test && outliner_shown) {
        if (Begin("Outliner",&outliner_shown)) outliner();
        End();
    }
    const bool map = test || page == Page::Scene || page == Page::Map;
    PushStyleVar(ImGuiStyleVar_WindowPadding,map ? ImVec2(0,0) : ImVec2(16,14));
    const bool viewport = Begin("Viewport",nullptr,ImGuiWindowFlags_NoCollapse|(map ? ImGuiWindowFlags_NoScrollWithMouse|ImGuiWindowFlags_NoScrollbar : 0));
    PopStyleVar();
    if (viewport) workspace();
    End();
    take_disc();
    if (dropped) {
        const auto [unit,tile] = *dropped;
        dropped.reset();
        auto next = doc.project;
        const int placed = place_unit(next,doc.chapter,catalog,unit,tile,side,foremost);
        if (placed < 0) tell("Cannot place this unit here");
        else if (commit(std::move(next))) {
            const auto& put = doc.current().units[size_t(placed)];
            const int who = find_id(doc.project.characters,put.character);
            const int role = who < 0 ? -1 : find_id(doc.project.classes,doc.project.characters[size_t(who)].class_id);
            const auto* job = role < 0 ? nullptr : catalog.job(doc.project.classes[size_t(role)].base);
            if (put.items.empty() && put.deploy != "forced" && job && !job->weapon.empty()) tell("Placed without a weapon: the campaign has none for this class");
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
    if (details_shown || test) {
        if (Begin("Details",test ? nullptr : &details_shown)) {
            PushID(test ? -1 : int(page == Page::Scene ? Page::Map : page)*tool_count+int(tool));
            BeginChild("inspector"); // each page and tool scrolls by itself
            inspector();
            EndChild();
            PopID();
        }
        End();
    }
    if (!test && assets_shown && (page == Page::Scene || page == Page::Map)) {
        if (Begin("Asset browser",&assets_shown)) assets();
        End();
    }
    if (!test && checks_shown) {
        if (raise_checks) SetNextWindowFocus();
        raise_checks = false;
        if (Begin("Project checks",&checks_shown)) checks();
        End();
    }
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
