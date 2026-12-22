#include "ui.hpp"
#include "radiant.hpp"

namespace fe10::editor {
using namespace ui;

namespace {
const std::vector<Record> sides = {{"player","Player"},{"enemy","Enemy"},{"ally","Ally"},{"other","Other"}};
const std::vector<Record> triggers = {{"start","Start"},{"victory","Victory"},{"defeat","Defeat"}};
const std::vector<Record> objectives = {{"reach","Reach a tile"},{"rout","Rout all enemies"}};
const std::vector<Record> army_objectives = {{"arrive","Arrive on a tile"},{"seize","Seize a tile"},{"rout","Rout all enemies"}};
const std::vector<Record> behaviours = {{"advance","Goes for the nearest"},{"near","Goes for those nearby"},{"wait","Waits for a target"},
                                        {"hold","Never moves"},{"idle","Does nothing"}};
const std::vector<Record> deployments = {{"join","Joins the army here"},{"forced","Must stand here"},{"free","Free place"}};

bool enlisted(const Project& p, const string& who) { return std::find(p.army.begin(),p.army.end(),who) != p.army.end(); }

void heading(const string& title) { caption(title,text,brand); gap(1); }

void card(const Character& ch, const string& side, const Project& p, int hp = -1) {
    auto top = GetCursorScreenPos();
    auto* d = GetWindowDrawList();
    d->AddRectFilled(top,top+ImVec2(space(),78),raised,8);
    marker(top+ImVec2(38,38),56,side);
    label(top+ImVec2(78,17),ch.name,text,brand,space()-80);
    label(top+ImVec2(78,45),name_of(p.classes,ch.class_id)+"  ·  "+
          (hp < 0 ? "" : to_string(hp)+"/")+to_string(ch.hp)+" HP",side_color(side),nullptr,space()-80);
    Dummy({1,78});
}

void free_card() {
    auto top = GetCursorScreenPos();
    GetWindowDrawList()->AddRectFilled(top,top+ImVec2(space(),78),raised,8);
    marker(top+ImVec2(38,38),56,"player",true);
    label(top+ImVec2(78,17),"Free place",text,brand,space()-80);
    label(top+ImVec2(78,45),"Whoever is left of the army",side_color("player"),nullptr,space()-80);
    Dummy({1,78});
}

bool last_enemy(const Chapter& c, int i) {
    return !c.reach && c.units[i].side == "enemy" && !c.units[i].turn &&
        std::count_if(c.units.begin(),c.units.end(),[](auto& u) {return u.side == "enemy" && !u.turn;}) == 1;
}

// Draw the two ordered lists with one set of reordering controls.
template<class T>
void reorder(Document& doc, std::vector<T>& list, int& at) {
    BeginDisabled(at == 0);
    int delta = button("up","",Icon::Up,32,Look::Normal,"Move earlier",32) ? -1 : 0;
    EndDisabled(); SameLine();
    BeginDisabled(at+1 >= int(list.size()));
    if (button("down","",Icon::Down,32,Look::Normal,"Move later",32)) delta = 1;
    EndDisabled();
    if (delta) {
        doc.before_change();
        std::swap(list[at],list[at+delta]);
        at += delta;
    }
}
} // namespace

void Studio::edit(const char* title, string& field, float multiline) {
    PushID(title);
    caption(title);
    SetNextItemWidth(-1);
    auto value = field;
    if (multiline ? InputTextMultiline("##edit",&value,{-1,multiline}) : InputText("##edit",&value)) {
        doc.before_change(GetItemID());
        field = std::move(value);
    }
    if (IsItemDeactivated()) doc.end_group();
    PopID();
}

void Studio::number(const char* label, int& field, int minimum, int maximum) {
    PushID(label);
    caption(label);
    SetNextItemWidth(-1);
    int value = field;
    if (InputInt("##integer",&value) && value != field) {
        value = std::clamp(value,minimum,maximum);
        if (value != field) doc.before_change(GetID("number"));
        field = value;
    }
    if (IsItemDeactivated()) doc.end_group();
    PopID();
}

void Studio::reference(const char* title, string& id, const std::vector<Record>& choices) {
    caption(title);
    auto value = id;
    if (combo(title,value,choices)) {
        doc.before_change();
        id = std::move(value);
    }
}

void Studio::inspector() {
    if (test) return play_controls();
    if (page == Page::Scene) return scene_controls();
    if (page == Page::Dialogue) return event_properties();
    if (page == Page::Database) return database_properties();
    if (page == Page::Project) {
        heading("Project files");
        section("CHAPTER ORDER");
        int i = 0;
        for (auto& ch : doc.project.chapters) caption(nth(i++)+"   "+ch.id,text);
        rule();
        section("DECLARED FILES");
        auto& p = doc.project;
        if (p.modules.empty() && p.overlays.empty()) wrap("No optional files.");
        for (auto& path : p.overlays) wrap("files/"+path,text);
        for (auto& path : p.modules) wrap("res/"+path,text);
        wrap("Save as includes these files. Scripts stay inactive.",faint);
        return;
    }
    map_properties();
}

void Studio::map_properties() {
    auto& p = doc.project;
    auto& c = doc.current();
    int index = occupant(c,selected);
    if (tool == Tool::Goal) return chapter_properties();
    if (tool == Tool::Select && index >= 0) {
        unit_properties(index);
        if (const int place = place_at(doc.current(),selected); place >= 0) { rule(); place_properties(place); }
        return;
    }
    if (tool == Tool::Scenery) return scenery_properties();
    if (tool == Tool::Height) {
        heading("Height brush");
        wrap("Drag to put tiles at this height. The tiles next to them become slopes. Right-click a tile to pick its height.");
        gap();
        caption("Height, in tenths of a tile");
        SetNextItemWidth(-1);
        InputInt("##level",&level,5,10); // the brush, not the project: no undo
        level = std::clamp(level,0,highest);
        wrap("Level ground is at "+to_string(ground_level)+". Use less for a river bed, up to "+to_string(highest)+" for a cliff.",faint);
        rule();
        if (c.radiant && c.radiant->map != rd::flat_scene)
            wrap("This chapter uses a scene of the disc, which keeps its own heights. Make a flat map in Chapter settings.",gold);
        BeginDisabled(c.heights.empty());
        if (button("level","Level the map",Icon::Grid,-1,Look::Normal,"Remove all heights in this chapter")) {
            doc.before_change();
            c.heights.clear();
        }
        EndDisabled();
        return;
    }
    if (tool == Tool::Place) {
        heading("Place a unit");
        const bool place = doc.army() && vacant && side == "player";
        if (place) free_card();
        else {
            card(p.characters[find_id(p.characters,actor)],side,p);
            caption("Character");
            combo("actor",actor,records(p.characters));
        }
        caption("Allegiance");
        combo("new side",side,sides);
        if (doc.army() && side == "player") Checkbox("Free place",&vacant);
        rule();
        if (doc.army() && side == "player")
            wrap(place ? "The first living member of the army who is not on the map stands here. It may stay empty."
                       : "The character enters the army. It joins in the first chapter where it stands.",faint);
        wrap("Click an empty tile to add this unit. Select it to change its inventory or drag it to another tile.");
        return;
    }
    bool paint = tool == Tool::Paint;
    heading(paint ? "Terrain brush" : "Tile   "+coord(selected));
    if (const int place = paint ? -1 : place_at(c,selected); place >= 0) {
        place_properties(place);
        rule();
    }
    wrap(paint ? "Drag to paint. Right-click a tile to pick its terrain." : "Choose the terrain for this tile.");
    gap();
    for (auto& t : p.terrain) {
        PushID(t.id.c_str());
        auto top = GetCursorScreenPos();
        auto& target = paint ? brush : c.map[selected.y][selected.x];
        bool active = target == t.id;
        if (row("terrain",60,active) && !active) {
            if (!paint) doc.before_change();
            target = t.id;
        }
        ground(top+ImVec2(9,9),42,t.id);
        label(top+ImVec2(64,13),t.name,active ? mint : text,bold,space()-92);
        label(top+ImVec2(64,35),t.id,muted,small,space()-92);
        if (active) icon(Icon::Check,top+ImVec2(space()-18,30),mint);
        PopID();
    }
    rule();
    wrap("RD uses the rules of a terrain's preset. A flat map also takes its look.",faint);
    if (paint) {
        if (button("fill","Fill map",Icon::Grid,-1,Look::Normal,"Replace all terrain in this chapter")) {
            doc.before_change();
            for (auto& row : c.map) std::fill(row.begin(),row.end(),brush);
        }
    } else {
        if (button("place","Place a unit",Icon::Place,-1)) change_tool(Tool::Place);
        if (add_visit()) return;
    }
    if (button("edit tiles","Edit terrain list",Icon::Terrain,-1,Look::Flat)) {
        database(Table::Terrain);
    }
}

// The selected unit of the scene, in a window of its own. A unit of the disc keeps its name and looks;
// its class, HP, movement, side and inventory are the project's.
void Studio::unit_window() {
    if (test || page != Page::Scene || !inspecting) return;
    const int index = occupant(doc.current(),selected);
    if (index < 0) return;
    const auto& disc = catalog;
    bool open = true;
    // Over the sidebar, to leave the map in view.
    SetNextWindowPos({8,head+8},ImGuiCond_FirstUseEver);
    SetNextWindowSize({288,std::max(240.f,GetIO().DisplaySize.y-head-foot-16)},ImGuiCond_FirstUseEver);
    PushStyleVar(ImGuiStyleVar_WindowPadding,{14,12});
    const bool shown = Begin("Unit##window",&open,ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoCollapse);
    PopStyleVar();
    // A change that adds records moves them: it goes through a copy and ends the frame here.
    if (shown) [&] {
        auto& p = doc.project;
        auto& c = doc.current();
        auto& u = c.units[index];
        const bool army = doc.army(), nobody = u.character.empty();
        static const Character missing{};
        const auto& who = nobody ? missing : p.characters[find_id(p.characters,u.character)];
        const auto& role = nobody ? p.classes.front() : p.classes[find_id(p.classes,who.class_id)];
        const bool of_disc = !who.base.empty();
        if (nobody) free_card();
        else card(who,u.side,p);
        id_button(Id::Unit,u.id);
        caption("Tile   "+coord(u.position));
        if (preview.state == Preview::Live && index < 32 && preview.frame.units[index].x < 0 && !nobody && preview.behind.empty())
            wrap("The game cannot put this unit on this tile.",gold);
        rule();
        const bool lead = u.id == c.lose_if_lost || (c.reach && u.id == c.reach->unit);
        const bool locked = lead || last_enemy(c,index);
        if (army) {
            if (deployment(index,lead,locked)) return;
        } else {
            caption("Allegiance");
            auto side_now = u.side;
            BeginDisabled(locked);
            const bool turned = combo("unit side",side_now,{{"player","Player"},{"enemy","Enemy"}});
            EndDisabled();
            if (locked) caption(lead ? "Required by chapter objectives" : "Last enemy for rout",gold,small);
            if (turned) {
                auto next = p;
                next.chapters[doc.chapter].units[index].side = side_now;
                commit(std::move(next));
                return;
            }
        }
        if (of_disc) {
            const auto* job = disc.job(role.base);
            caption("Class");
            SetNextItemWidth(-1);
            string chosen;
            if (BeginCombo("##class",role.name.c_str())) {
                for (auto& other : disc.jobs) {
                    if (army && other.transforms) continue; // cannot be packaged
                    PushID(other.id.c_str());
                    if (Selectable((other.name+"   "+other.id.substr(4)).c_str(),other.id == role.base) && other.id != role.base)
                        chosen = other.id;
                    PopID();
                }
                EndCombo();
            }
            tip("Another class brings its HP and its basic weapon.");
            if (!chosen.empty()) {
                auto next = p;
                if (reclass(next,doc.chapter,index,disc,chosen)) commit(std::move(next));
                return;
            }
            caption("HP");
            SetNextItemWidth(-1);
            int hp = who.hp;
            if (InputInt("##hp",&hp) && hp != who.hp) {
                doc.before_change(GetID("unit hp"));
                const auto own = role.own.caps.find("hp");
                const int cap = own != role.own.caps.end() ? own->second : job ? job->cap : 127;
                own_character(p,doc.chapter,index).hp = std::clamp(hp,1,std::clamp(cap,1,127));
                return;
            }
            if (IsItemDeactivated()) doc.end_group();
            auto& moved = p.classes[find_id(p.classes,who.class_id)];
            number("Movement, for every unit of this class",moved.move);
            moved.move = std::min(moved.move,15);
        } else if (!army) {
            reference("Character",u.character,records(p.characters));
            wrap("A character of the project. Its class, HP and movement are in Database.",faint);
        }
        rule();
        const bool carries = u.deploy != "forced" && u.deploy != "free";
        if (carries) section("WEAPONS AND ITEMS");
        const auto* job = of_disc ? disc.job(role.base) : nullptr;
        if (carries && job && job->natural) wrap("This class fights with its natural weapon.",faint);
        for (int i = 0; i < int(u.items.size()); ++i) {
            PushID(i);
            auto top = GetCursorScreenPos();
            label(top+ImVec2(2,8),name_of(p.items,u.items[i]),text,bold,space()-44);
            SetCursorPosX(GetCursorPosX()+space()-32);
            const bool remove = button("remove","",Icon::Cross,32,Look::Flat,"Remove item",32);
            PopID();
            if (remove) {
                doc.before_change();
                u.items.erase(u.items.begin()+i);
                return;
            }
        }
        BeginDisabled(u.items.size() >= 7 || (disc.gear.empty() && !army));
        SetNextItemWidth(-1);
        string added, own;
        if (carries && BeginCombo("##add item","Add a weapon or item",ImGuiComboFlags_HeightLarge)) {
            if (IsWindowAppearing()) SetKeyboardFocusHere();
            SetNextItemWidth(-1);
            InputTextWithHint("##find item","Search by name, type or ID",&item_search);
            if (army) for (auto& item : p.items) { // the campaign's own first
                if (!matches(item_search,item.name+" "+item.id)) continue;
                PushID(item.id.c_str());
                if (Selectable((item.name+"   project").c_str())) own = item.id;
                PopID();
            }
            for (auto& g : disc.gear) {
                if (!matches(item_search,g.name+" "+g.type+" "+g.id)) continue;
                PushID(g.id.c_str());
                if (Selectable((g.name+"   "+g.type+(g.type == "item" ? "" : " "+g.rank)).c_str())) added = g.id;
                PopID();
            }
            EndCombo();
        }
        EndDisabled();
        if (!own.empty()) {
            doc.before_change();
            u.items.push_back(own);
            return;
        }
        if (!added.empty()) {
            auto next = p;
            if (auto item = adopt_item(next,disc,added); !item.empty()) {
                next.chapters[doc.chapter].units[index].items.push_back(item);
                commit(std::move(next));
            }
            return;
        }
        if (carries) rule();
        BeginDisabled(locked);
        if (button("remove unit","Remove from the map",Icon::Bin,-1,Look::Delete)) {
            doc.before_change();
            c.units.erase(c.units.begin()+index);
        }
        EndDisabled();
    }();
    End();
    if (!open) inspecting = false;
}

void Studio::scenery_properties() {
    auto& c = doc.current();
    const int index = prop_at(c,selected);
    const bool known = index >= 0 && rd::scenery(c.props[index].model);
    if (known) {
        auto& prop = c.props[index];
        heading(rd::scenery(prop.model)->label);
        caption("Tile   "+coord(prop.position));
        auto turned = prop;
        turned.turn = (prop.turn+1)%4;
        const bool room = fits(c,turned,index);
        BeginDisabled(!room);
        if (button("turn","Turn",Icon::Redo,-1)) turn_prop(index);
        EndDisabled();
        if (!room) wrap("There is no room to turn it here.",gold);
        // Its own rule must still let whoever needs the tiles under it stand there.
        const bool shut = *rd::scenery(prop.model)->terrain && !rd::scenery(prop.model)->deck;
        string rule = !prop.closed ? "" : *prop.closed ? "closed" : "open";
        if (combo("on foot",rule,{{"",shut ? "On foot: closed, as on the disc" : "On foot: open, as on the disc"},
                                  {"closed","On foot: closed"},{"open","On foot: can be crossed"}})) {
            auto next = prop;
            next.closed = rule.empty() ? std::optional<bool>{} : rule == "closed";
            if (fits(c,next,index)) {
                doc.before_change();
                doc.current().props[index] = next;
            } else tell("A unit, the goal or a visit is under it");
        }
    }
    if (index >= 0 && button("remove scenery","Remove",Icon::Bin,-1,Look::Delete)) {
        doc.before_change();
        c.props.erase(c.props.begin()+index);
    }
    if (index >= 0) rule();
    if (c.radiant && c.radiant->map != rd::flat_scene)
        wrap("This chapter uses a scene of the disc. Make a flat map in Chapter settings.",gold);
    section("TO PLACE");
    if (button("turn piece",("Quarter turns   "+to_string(piece.turn)).c_str(),Icon::Redo,-1,Look::Normal,"Q and E turn it too")) piece.turn = (piece.turn+1)%4;
    scenery_palette();
}

bool Studio::deployment(int index, bool lead, bool locked) {
    const auto& p = doc.project;
    const auto& u = doc.current().units[index];
    auto change = [&](const string& to, const string& who, const string& deploy) {
        auto next = doc.project;
        next.chapters[doc.chapter].units[index].character = who;
        if (auto why = deploy_unit(next,doc.chapter,index,to,deploy); !why.empty()) fail(why);
        else commit(std::move(next));
        return true;
    };
    caption("Allegiance");
    auto now = u.side;
    BeginDisabled(locked);
    const bool turned = combo("allegiance",now,sides);
    EndDisabled();
    if (locked) caption(lead ? "Required by chapter objectives" : "Last enemy for rout",gold,small);
    if (turned) return change(now,u.character,"");
    const bool player = u.side == "player";
    if (player) {
        caption("Deployment");
        // Whether a member joins or is forced follows from the story. Reordered chapters can leave the other one.
        std::vector<Record> choices;
        if (u.character.empty()) choices.push_back({"","Someone in particular"});
        else choices.push_back(deployments[joined_before(p,doc.chapter,u.character)]);
        if (!lead) choices.push_back(deployments.back()); // an objective needs someone in particular
        if (find_id(choices,u.deploy) < 0) choices.push_back(deployments[u.deploy == "forced"]);
        auto deploy = u.deploy;
        if (combo("deployment",deploy,choices)) return change(u.side,u.character,deploy);
        wrap(deploy == "join" ? "Brings the items below into the army. Once per character." :
             deploy == "forced" ? "Keeps the items it has. The place is free if it died." :
             "The first living member who is not on the map stands here. It may stay empty. Scene shows who it is if nobody died.",faint);
        if (deploy == "free") return false;
    }
    std::vector<Record> choices;
    for (auto& who : p.characters)
        if (player ? !deployed(p,who.id,false) : !enlisted(p,who.id)) choices.push_back(who);
    caption("Character");
    auto who = u.character;
    if (combo("character of unit",who,choices)) return change(u.side,who,"");
    if (!player) {
        behaviour(doc.current().units[index]);
        arrival(doc.current().units[index],locked);
    }
    return false;
}

void Studio::behaviour(Unit& unit) {
    caption("Behaviour");
    auto now = unit.ai.empty() ? behaviours.front().id : unit.ai;
    if (combo("behaviour",now,behaviours)) {
        doc.before_change();
        unit.ai = now == behaviours.front().id ? string{} : now;
    }
    wrap(now == "advance" ? "Attacks who it can reach, or else walks to the nearest opponent." :
         now == "near" ? "Stays until an opponent is two turns away, then goes for it." :
         now == "wait" ? "Stays until it can reach an opponent in one turn, then attacks." :
         now == "hold" ? "Attacks from its tile only." : "Only strikes back.",faint);
}

// The first turn is the start of the chapter: the project has no field for it.
void Studio::arrival(Unit& unit, bool locked) {
    int turn = std::max(1,unit.turn);
    BeginDisabled(locked);
    number("Turn of arrival",turn,1,99);
    EndDisabled();
    unit.turn = turn == 1 ? 0 : turn;
    wrap(!unit.turn ? "On the map from the start." :
         "Comes as this turn starts, and can act in it. On the nearest free tile if someone stands here.",faint);
}

bool Studio::add_visit(float width, float height) {
    const auto& c = doc.current();
    if (!doc.army() || !inside(c,selected) || place_at(c,selected) >= 0 || (c.reach && same(c.reach->target,selected)) ||
        !button("visit","Add a visit",Icon::Bubble,width,Look::Normal,"A player unit on this tile can choose Visit, once",height)) return false;
    auto next = doc.project;
    next.chapters[doc.chapter].places.push_back({"visit",selected,{},"Nobody answers.",{}});
    commit(std::move(next));
    return true;
}

void Studio::place_properties(int index) {
    auto& p = doc.project;
    auto& places = doc.current().places;
    auto& place = places[index];
    section("VISIT");
    edit("Text",place.text,90);
    auto with = [](const char* none, std::vector<Record> all) {
        all.insert(all.begin(),{"",none});
        return all;
    };
    reference("Speaker",place.speaker,with("No name",records(p.characters)));
    reference("Gives",place.item,with("Nothing",records(p.items)));
    wrap("A player unit that ends its move here can choose Visit, once in the chapter. A full pack asks what to drop.",faint);
    if (button("remove visit","Remove the visit",Icon::Bin,-1,Look::Delete)) {
        doc.before_change();
        places.erase(places.begin()+index);
    }
}

void Studio::unit_properties(int index) {
    auto& p = doc.project;
    auto& c = doc.current();
    auto& u = c.units[index];
    const bool army = doc.army();
    auto top = GetCursorScreenPos();
    label(top+ImVec2(space()-71,5),"(" + coord(selected) + ")",faint);
    heading("Unit");
    if (u.character.empty()) free_card();
    else card(p.characters[find_id(p.characters,u.character)],u.side,p);
    id_button(Id::Unit,u.id);
    if (!army) reference("Character",u.character,records(p.characters));
    bool lead = u.id == c.lose_if_lost || (c.reach && u.id == c.reach->unit);
    bool locked = lead || last_enemy(c,index);
    const char* reason = lead ? "Change the goal and defeat condition first." : "Rout needs at least one enemy.";
    if (army) {
        if (deployment(index,lead,locked)) return;
    } else {
        BeginDisabled(locked);
        reference("Allegiance",u.side,sides);
        tip(locked ? reason : "");
        EndDisabled();
        if (locked) caption(lead ? "Required by chapter objectives" : "Last enemy for rout",gold,small);
    }
    rule();
    const bool carries = u.deploy != "forced" && u.deploy != "free";
    if (carries) section("INVENTORY");
    for (int i=0; i<int(u.items.size()); ++i) {
        PushID(i);
        BeginChild("item",{space()-40,34});
        string item = u.items[i];
        if (combo("held",item,records(p.items))) {
            doc.before_change(); u.items[i] = item;
        }
        EndChild();
        SameLine();
        bool remove = button("remove","",Icon::Cross,32,Look::Flat,"Remove item",32);
        PopID();
        if (remove) {
            doc.before_change(); u.items.erase(u.items.begin()+i); break;
        }
    }
    if (!carries) {
        // The inventory is the army's.
    } else if (p.items.empty()) {
        if (button("create","Open items",Icon::Item,-1)) {
            database(Table::Items);
        }
    } else if (button("add","Add item",Icon::Plus,-1,Look::Flat)) {
        doc.before_change();
        u.items.push_back(p.items.front().id);
    }
    if (carries) rule();
    if (!u.character.empty() && button("character","Edit character",Icon::User,-1)) {
        database(Table::Characters,find_id(p.characters,u.character));
    }
    BeginDisabled(locked);
    if (button("remove unit","Remove unit",Icon::Bin,-1,Look::Delete,locked ? reason : "")) {
        doc.before_change();
        c.units.erase(c.units.begin()+index);
    }
    EndDisabled();
}

void Studio::chapter_properties() {
    auto& p = doc.project;
    auto& c = doc.current();
    heading("Chapter");
    edit("Title",c.name);
    id_button(Id::Chapter,c.id);
    rule();
    std::vector<Record> players;
    bool enemies = false;
    for (auto& unit : c.units) {
        if (unit.side == "player" && !unit.character.empty()) players.push_back({unit.id,unit.id});
        if (unit.side == "enemy" && !unit.turn) enemies = true;
    }
    caption("Victory");
    string mode = c.reach ? c.reach->kind : "rout";
    if (combo("victory",mode,doc.army() ? army_objectives : objectives)) {
        if (mode == "rout" && !enemies) fail("Rout needs an enemy who is there from the start.");
        else {
            doc.before_change();
            if (mode == "rout") c.reach.reset();
            else if (c.reach) c.reach->kind = mode;
            else c.reach = Reach{c.lose_if_lost,selected,mode};
        }
    }
    if (c.reach) {
        reference("Unit to move",c.reach->unit,players);
        wrap("Destination   ("+coord(c.reach->target)+")\nClick a tile to move the flag.",gold);
    }
    if (!p.flags.empty()) {
        caption("Flags set by the victory");
        for (auto& id : p.flags) {
            const auto at = std::find(c.sets.begin(),c.sets.end(),id);
            bool set = at != c.sets.end();
            PushID(id.c_str());
            if (Checkbox("##set",&set)) {
                const auto position = at-c.sets.begin();
                doc.before_change();
                if (set) c.sets.push_back(id);
                else c.sets.erase(c.sets.begin()+position);
            }
            SameLine();
            SetCursorPosY(GetCursorPosY()+8);
            caption(id,text);
            PopID();
        }
    }
    reference("Defeat if lost",c.lose_if_lost,players);
    if (doc.army()) wrap("The unit of a goal or a defeat must be alive in every version of the story. Whoever could have died before is refused.",faint);
    rule();
    section("RADIANT DAWN");
    const bool flat = c.radiant && c.radiant->map == rd::flat_scene;
    if (flat) {
        auto& margin = c.radiant->origin;
        caption("Flat map   /   "+to_string(int64_t(c.map.front().size())+2*int64_t(margin.x))+" × "+
                to_string(int64_t(c.map.size())+2*int64_t(margin.y)),text,bold);
        number("Margin X",margin.x,1);
        number("Margin Y",margin.y,1);
    } else if (c.radiant && c.radiant->map == "bmap0101") {
        caption("bmap0101   /   32 × 30",text,bold);
        number("Scene origin X",c.radiant->origin.x,0);
        number("Scene origin Y",c.radiant->origin.y,0);
    }
    if (c.radiant && (flat || c.radiant->map == "bmap0101")) {
        if (button("unbind","Unlink scene",Icon::Cross,-1,Look::Flat)) {
            doc.before_change();
            c.radiant.reset();
        }
    } else {
        if (button("bind","Use bmap0101",Icon::Map,-1)) {
            doc.before_change();
            c.radiant = Scene{"bmap0101",{15,17}};
        }
        if (button("flat","Make a flat map",Icon::Grid,-1)) {
            // The smallest margin of at least 1 that gives 18 x 14 tiles in all.
            auto margin = [](size_t grid, size_t least) { return int(std::max<size_t>(1,(least+1-std::min(grid,least))/2)); };
            doc.before_change();
            c.radiant = Scene{rd::flat_scene,{margin(c.map.front().size(),18),margin(c.map.size(),14)}};
        }
    }
    rule();
    section("MAP SIZE");
    caption("Width and height");
    float field = (space()-8)*.5f;
    SetNextItemWidth(field); InputInt("##width",&width,0);
    SameLine();
    SetNextItemWidth(field); InputInt("##height",&height,0);
    // Even single-letter terrain IDs need four source bytes per tile.
    bool allowed = can_resize(c,width,height) && int64_t(width)*height <= (2<<20)/4;
    BeginDisabled(!allowed || (width == int(c.map.front().size()) && height == int(c.map.size())));
    if (button("resize","Resize map",Icon::Grid,-1)) {
        doc.before_change();
        resize(c,width,height,brush);
        if (!inside(c,selected)) selected = c.units.front().position;
        zoom = 1; pan = {};
    }
    EndDisabled();
    if (!allowed) wrap("Keep units and the flag on the map. The chapter must fit in 2 MiB.",gold);
    else wrap("Grow with "+name_of(p.terrain,brush)+". Shrinking crops the right and bottom edges.",faint);
    rule();
    section("CHAPTER ORDER");
    reorder(doc,p.chapters,doc.chapter);
    SameLine();
    if (button("copy","",Icon::Copy,32,Look::Normal,"Duplicate chapter",32)) {
        int at = doc.chapter+1;
        auto next = doc.current();
        next.name += " (copy)";
        next.id = unique_id(p.chapters,"chapter");
        for (auto& u : next.units) // format 2: who joins in this chapter is in the army by the next one
            if (u.deploy == "join") { u.deploy = "forced"; u.items.clear(); }
        doc.before_change();
        p.chapters.insert(p.chapters.begin()+at,std::move(next));
        select_chapter(at);
        change_tool(Tool::Goal);
    }
    SameLine();
    BeginDisabled(p.chapters.size()==1);
    if (button("delete","",Icon::Bin,32,Look::Delete,"Remove chapter",32)) {
        doc.before_change();
        p.chapters.erase(p.chapters.begin()+doc.chapter);
        select_chapter(std::min(doc.chapter,int(p.chapters.size())-1));
    }
    EndDisabled();
}
} // namespace fe10::editor

namespace fe10::editor {
void Studio::event_list() {
    auto& events = doc.current().events;
    auto p = GetCursorScreenPos();
    label(p+ImVec2(0,10),"DIALOGUE   /   "+to_string(events.size())+" LINES",faint,small);
    SetCursorPosX(GetCursorPosX()+space()-126);
    if (button("add","Add line",Icon::Plus,126,Look::Active)) {
        doc.before_change();
        events.push_back({"start",doc.project.characters.front().id,"New dialogue"});
        line = int(events.size())-1;
    }
    gap(4);
    if (events.empty()) wrap("Add a line to the opening, victory or defeat sequence.");
    for (int i=0; i<int(events.size()); ++i) {
        auto& e = events[i];
        PushID(i);
        auto top = GetCursorScreenPos();
        if (row("event",80,i == line)) line = i;
        if (reveal && i == line) { SetScrollHereY(); reveal = false; }
        label(top+ImVec2(12,15),nth(i),faint,small);
        label(top+ImVec2(50,13),name_of(doc.project.characters,e.speaker),text,bold,space()-153);
        label(top+ImVec2(space()-83,14),name_of(triggers,e.trigger),
              e.trigger == "victory" ? mint : e.trigger == "defeat" ? red : blue,bold);
        label(top+ImVec2(50,42),e.text,muted,nullptr,space()-64);
        PopID();
    }
}

void Studio::event_properties() {
    auto& c = doc.current();
    heading("Dialogue");
    if (c.events.empty()) return wrap("Select Add line to write a dialogue.");
    line = std::clamp(line,0,int(c.events.size())-1);
    auto& event = c.events[line];
    reference("Trigger",event.trigger,triggers);
    reference("Speaker",event.speaker,records(doc.project.characters));
    edit("Text",event.text,145);
    if (!doc.project.flags.empty()) {
        std::vector<Record> when = {{"","Always"}};
        for (auto& id : doc.project.flags) when.push_back({id,"If "+id});
        reference("Shown",event.flag,when);
    }
    rule();
    reorder(doc,c.events,line);
    SameLine();
    if (button("remove","",Icon::Bin,32,Look::Delete,"Remove this line",32)) {
        doc.before_change();
        c.events.erase(c.events.begin()+line);
        line = std::max(0,line-1);
    }
    gap();
    wrap("Lines with the same trigger play from top to bottom. Speakers can be off the map.",faint);
}

void Studio::database(Table target, int index) {
    page = Page::Database;
    table = target;
    record = index;
    filter.clear();
    reveal = true;
}

void Studio::jump(const string& path) {
    auto location = locate(doc.project,path);
    if (location.kind == Location::Database) return database(location.table,location.index);
    if (location.kind == Location::Campaign) { page = Page::Project; return; }
    select_chapter(location.chapter);
    page = Page::Map;
    if (location.kind == Location::Settings) change_tool(Tool::Goal);
    else if (location.kind == Location::Cell) selected = location.tile;
    else {
        page = Page::Dialogue;
        line = location.index;
        reveal = true;
    }
}

void Studio::database_list() {
    auto& p = doc.project;
    int tab = int(table);
    caption("DATABASE",faint,small);
    auto top = GetCursorScreenPos();
    label(top+ImVec2(0,4),tables[tab],text,title);
    SetCursorPosX(GetCursorPosX()+space()-120);
    if (button("add","Add entry",Icon::Plus,120,Look::Active)) {
        doc.before_change();
        switch (table) {
        case Table::Characters:
            p.characters.push_back({{unique_id(p.characters,"person"),"New character"},p.classes.front().id,20});
            break;
        case Table::Classes: p.classes.push_back({{unique_id(p.classes,"class"),"New class"},4}); break;
        case Table::Items: p.items.push_back({{unique_id(p.items,"item"),"New item"},1}); break;
        case Table::Terrain: p.terrain.push_back({unique_id(p.terrain,"tile"),"New terrain"}); break;
        }
        database(table,int(entries(p,table).size())-1);
    }
    rule();
    auto list = entries(p,table);
    if (list.empty()) return wrap("The item list is empty. Add an entry to make it available in unit inventories.");
    record = std::clamp(record,0,int(list.size())-1);
    SetNextItemWidth(space()-41);
    InputTextWithHint("##find","Filter by name or ID",&filter);
    SameLine();
    if (button("clear","",Icon::Cross,32,Look::Flat,"Clear filter",32)) filter.clear();
    auto matches = [&](const string& value) {
        auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? c-'A'+'a' : int(c); };
        return filter.empty() || std::search(value.begin(),value.end(),filter.begin(),filter.end(),
            [&](char a, char b){ return lower(a) == lower(b); }) != value.end();
    };
    bool any = false;
    PushStyleColor(ImGuiCol_ChildBg,ink);
    BeginChild("records");
    PopStyleColor();
    for (int i=0; i<int(list.size()); ++i) {
        const auto& entry = list[i];
        if (!matches(entry.name) && !matches(entry.id)) continue;
        any = true;
        PushID(i);
        top = GetCursorScreenPos();
        if (row("entry",64,record == i)) record = i;
        if (reveal && i == record) { SetScrollHereY(); reveal = false; }
        string meta;
        if (table == Table::Terrain) ground(top+ImVec2(12,12),40,entry.id);
        else icon(symbols[tab],top+ImVec2(31,32),record == i ? mint : muted,24);
        switch (table) {
        case Table::Characters:
            meta = name_of(p.classes,p.characters[i].class_id)+"   ·   "+to_string(p.characters[i].hp)+" HP";
            break;
        case Table::Classes: meta = to_string(p.classes[i].move)+" move"; break;
        case Table::Items: meta = to_string(p.items[i].uses)+" uses"; break;
        case Table::Terrain: break;
        }
        label(top+ImVec2(68,13),entry.name,text,bold,space()*.48f);
        label(top+ImVec2(68,35),entry.id,muted,small,space()*.48f);
        label(top+ImVec2(space()*.65f,23),meta,muted,nullptr,space()*.34f);
        PopID();
    }
    if (!any) wrap("No matching entries.");
    EndChild();
}

void Studio::base_record(string& base, const char* prefix) {
    edit("Record of the disc to copy",base);
    const auto& disc = catalog;
    std::vector<Record> known;
    if (prefix[0] == 'J') for (auto& job : disc.jobs) known.push_back({job.id,job.name});
    else if (prefix[0] == 'P') for (auto& who : disc.people) known.push_back({who.id,who.name});
    else for (auto& item : disc.gear) known.push_back({item.id,item.name});
    if (known.empty()) wrap(string("A name such as ")+prefix+"NAME. Choose your RFEE01 folder in the File menu to pick from a list.",faint);
    else {
        SetNextItemWidth(-1);
        string chosen;
        if (BeginCombo("##base list","Choose from the disc",ImGuiComboFlags_HeightLarge)) {
            if (IsWindowAppearing()) { item_search.clear(); SetKeyboardFocusHere(); }
            SetNextItemWidth(-1);
            InputTextWithHint("##find base","Search by name or ID",&item_search);
            for (auto& r : known) {
                if (!matches(item_search,r.name+" "+r.id)) continue;
                PushID(r.id.c_str());
                if (Selectable((r.name+"   "+r.id.substr(4)).c_str(),r.id == base)) chosen = r.id;
                PopID();
            }
            EndCombo();
        }
        if (!chosen.empty() && chosen != base) {
            doc.before_change();
            base = chosen;
        }
        if (!base.empty() && find_id(known,base) < 0) wrap("Your disc has no "+base+".",gold);
    }
    if (base.empty()) wrap("The campaign cannot be packaged without it.",gold);
}

void Studio::database_properties() {
    auto& p = doc.project;
    auto list = entries(p,table);
    heading("Entry");
    if (list.empty()) return;
    auto& entry = list[record];
    id_button(Id::Database,entry.id);
    switch (table) {
    case Table::Characters:
        edit("Display name",p.characters[record].name);
        reference("Class",p.characters[record].class_id,records(p.classes));
        number("Starting HP",p.characters[record].hp);
        if (doc.army()) {
            const auto& id = p.characters[record].id;
            bool lasts = enlisted(p,id);
            const bool stands = deployed(p,id,true), against = deployed(p,id,false);
            BeginDisabled(lasts ? stands || p.army.size() == 1 : against);
            if (Checkbox("Member of the army",&lasts)) {
                doc.before_change();
                if (lasts) p.army.push_back(id);
                else p.army.erase(std::remove(p.army.begin(),p.army.end(),id),p.army.end());
            }
            EndDisabled();
            wrap(stands ? "A player unit needs this member." : against ? "Another side uses this character." :
                 "The level, items and death of a member last through the campaign.",faint);
            base_record(p.characters[record].base,"PID_");
            character_values(p.characters[record]);
        }
        break;
    case Table::Classes:
        edit("Display name",p.classes[record].name);
        number("Movement",p.classes[record].move,0);
        if (doc.army()) { base_record(p.classes[record].base,"JID_"); class_values(p.classes[record]); break; }
        reference("RD model and equipment",p.classes[record].radiant,
                  {{"","Unbound"},{"myrmidon","Myrmidon · Iron Sword"},{"bandit","Bandit · Bronze Axe"}});
        wrap("The preset supplies the native model, animations and equipment. Your class sets its name and movement.",faint);
        break;
    case Table::Items:
        edit("Display name",p.items[record].name);
        number("Initial uses",p.items[record].uses);
        if (doc.army()) { base_record(p.items[record].base,"IID_"); item_values(p.items[record]); break; }
        reference("RD effect",p.items[record].radiant,{{"","Unbound"},{"herb","Herb · healing"}});
        wrap("The game uses the native Herb effect, with your item name and use count.",faint);
        break;
    case Table::Terrain:
        edit("Display name",p.terrain[record].name);
        reference("RD terrain",p.terrain[record].radiant,
                  {{"","Keep the scene's"},{"plain","Plain"},{"paved","Paved ground"},{"shallows","Shallows"},
                   {"sand","Sand"},{"bushes","Bushes"},{"marsh","Marsh"},
                   {"deep","Deep water · closed on foot"},{"cliff","Cliff · closed on foot"}});
        wrap("The preset supplies the native movement costs and bonuses. A flat map also takes its look.",faint);
        break;
    }
    rule();
    section("USED BY");
    auto uses = references(p,table,entry.id);
    if (uses.empty()) wrap("Unused");
    for (auto& link : uses) {
        auto pos = GetCursorScreenPos();
        if (row(link.path.c_str(),31,false)) return jump(link.path);
        label(pos+ImVec2(2,7),link.label,muted,nullptr,space()-24);
        icon(Icon::Right,pos+ImVec2(space()-10,15),mint,14);
        tip(link.path);
    }
    rule();
    bool only = !uses.empty() && list.size() == 1;
    BeginDisabled(only);
    if (button("remove","Delete entry",Icon::Bin,-1,Look::Delete)) {
        dialog = Dialog::Remove;
        replacement.clear();
    }
    EndDisabled();
    if (only) wrap("Add a replacement before deleting the last referenced entry.",faint);
}

void Studio::project_properties() {
    caption("PROJECT",faint,small);
    caption("Campaign settings",text,title);
    rule();
    edit("Display name",doc.project.name);
    id_button(Id::Project,doc.project.id);
    number("Revision",doc.project.revision);
    wrap("Keep the ID stable after release. Increase the revision when publishing new content.",faint);
    if (doc.army()) {
        auto& p = doc.project;
        rule();
        section("ARMY");
        for (auto& id : p.army) caption(name_of(p.characters,id)+"   ·   "+id,text);
        wrap("Add or remove a member in Database, under Characters.",faint);
        rule();
        section("STORY FLAGS");
        for (int i=0; i<int(p.flags.size()); ++i) {
            PushID(i);
            const auto top = GetCursorScreenPos();
            label(top+ImVec2(0,8),nth(i)+"   "+p.flags[i],text,nullptr,space()-130);
            SetCursorPosX(GetCursorPosX()+space()-120);
            if (button("rename","Rename",Icon::None,81,Look::Flat,"Rename this flag and all its uses",30)) {
                draft = p.flags[i]; id_kind = Id::Flag; flag_row = i; error.clear(); dialog = Dialog::Rename;
            }
            SameLine();
            const bool used = flag_used(p,p.flags[i]);
            BeginDisabled(used);
            const bool gone = button("remove","",Icon::Bin,32,Look::Delete,used ? "A chapter uses this flag" : "Remove this flag",32);
            EndDisabled();
            PopID();
            if (gone) {
                doc.before_change();
                p.flags.erase(p.flags.begin()+i);
                break;
            }
        }
        if (button("add flag","Add flag",Icon::Plus)) {
            string id;
            for (int n=1; id.empty() || std::find(p.flags.begin(),p.flags.end(),id) != p.flags.end(); ++n) id = "flag_"+to_string(n);
            doc.before_change();
            p.flags.push_back(id);
        }
        wrap("A saved game knows a flag by its position. Once the campaign is published, add flags but never remove one.",faint);
    }
    rule();
    section("WORKING FOLDER");
    if (doc.example) wrap("The bundled example stays unchanged. Save a copy under a new name to work on your own version.");
    else if (doc.root().empty()) wrap("This campaign has not been saved yet.");
    else {
        const auto path = doc.root().u8string();
        wrap(string(path.begin(),path.end()),text);
    }
    if (button("copy","Save as",Icon::Save)) save(true);
    SameLine();
    if (button("check","Project checks",Icon::Check)) dialog = Dialog::Checks;
    if (!doc.army()) return;
    rule();
    section("PACKAGE");
    wrap("One ZIP to share. Players install it from the launcher and play it with their own disc.",faint);
    if (button("package","Make package",Icon::File)) package();
}

void Studio::id_button(Id kind, const string& current) {
    auto top = GetCursorScreenPos();
    label(top+ImVec2(0,8),"ID   "+current,muted,nullptr,space()-86);
    SetCursorPosX(GetCursorPosX()+space()-81);
    if (button("rename","Rename",Icon::None,81,Look::Flat,"Rename this ID and all its references",30)) {
        draft = current; id_kind = kind; error.clear(); dialog = Dialog::Rename;
    }
}

void Studio::rename() {
    auto next = doc.project;
    auto& c = next.chapters[doc.chapter];
    if (id_kind == Id::Chapter) c.id = draft;
    if (id_kind == Id::Project) next.id = draft;
    if (id_kind == Id::Flag) {
        if (draft != next.flags[flag_row] && std::find(next.flags.begin(),next.flags.end(),draft) != next.flags.end()) {
            error = "Another flag has this ID.";
            return;
        }
        rename_flag(next,next.flags[flag_row],draft);
    }
    if (id_kind == Id::Unit) {
        auto& id = c.units[occupant(c,selected)].id;
        if (c.lose_if_lost == id) c.lose_if_lost = draft;
        if (c.reach && c.reach->unit == id) c.reach->unit = draft;
        id = draft;
    }
    if (id_kind == Id::Database) {
        string prior = entries(next,table)[record].id;
        rename_refs(next,table,prior,draft);
        switch (table) {
        case Table::Characters: next.characters[record].id = draft; break;
        case Table::Classes: next.classes[record].id = draft; break;
        case Table::Items: next.items[record].id = draft; break;
        case Table::Terrain: next.terrain[record].id = draft; break;
        }
    }
    error = doc.replace(std::move(next));
    if (error.empty()) {
        if (find_id(doc.project.terrain,brush) < 0) brush = draft;
        if (find_id(doc.project.characters,actor) < 0) actor = draft;
        dialog = Dialog::None;
    }
}

void Studio::remove_record() {
    auto next = doc.project;
    string id = entries(next,table)[record].id;
    if (!replacement.empty()) rename_refs(next,table,id,replacement);
    auto remove = [&](auto& list) { list.erase(list.begin()+record); };
    switch (table) {
    case Table::Characters: remove(next.characters); break;
    case Table::Classes: remove(next.classes); break;
    case Table::Items: remove(next.items); break;
    case Table::Terrain: remove(next.terrain); break;
    }
    dialog = Dialog::None;
    if (auto why = doc.replace(std::move(next)); !why.empty()) return fail(why);
    if (find_id(doc.project.terrain,brush) < 0) brush = doc.project.terrain.front().id;
    if (find_id(doc.project.characters,actor) < 0) actor = doc.project.characters.front().id;
    record = std::max(0,record-1);
}

void Studio::popup() {
    if (dialog == Dialog::None) return;
    constexpr auto name = "##studio dialog";
    if (!IsPopupOpen(name)) OpenPopup(name);
    SetNextWindowPos(GetIO().DisplaySize*.5f,ImGuiCond_Appearing,{.5f,.5f});
    SetNextWindowSize({468,0});
    SetNextWindowSizeConstraints({320,80},{500,GetIO().DisplaySize.y-64});
    if (!BeginPopupModal(name,nullptr,ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar)) return;
    const auto cancel = [&] {
        if (button("cancel","Cancel",Icon::None,96,Look::Flat)) dialog = Dialog::None;
    };
    if (dialog == Dialog::Discard) {
        heading("Discard unsaved changes?");
        wrap("Your changes to "+doc.project.name+" have not been saved. Cancel to keep working or save first.");
        gap(9);
        if (button("discard","Discard changes",Icon::Bin,0,Look::Delete)) {
            dialog = Dialog::None;
            apply();
        }
        SameLine(); cancel();
    } else if (dialog == Dialog::Rename) {
        heading("Rename ID");
        wrap("Start with a lowercase letter. Use up to 64 lowercase letters, digits, hyphens or underscores. References in the project update together.");
        if (IsWindowAppearing()) SetKeyboardFocusHere();
        SetNextItemWidth(-1);
        bool enter = InputText("##id",&draft,ImGuiInputTextFlags_EnterReturnsTrue);
        if (!error.empty()) wrap(error,red);
        if (button("apply","Rename",Icon::Check,0,Look::Primary) || enter) rename();
        SameLine(); cancel();
    } else if (dialog == Dialog::Remove) {
        auto list = entries(doc.project,table);
        auto entry = list[record];
        heading("Delete entry?");
        wrap(entry.name+" ("+entry.id+")",text);
        auto uses = references(doc.project,table,entry.id);
        if (!uses.empty()) {
            wrap("This entry is used by");
            for (auto& link : uses) wrap(link.label,gold);
            list.erase(list.begin()+record);
            caption("Replace all references with");
            combo("replacement",replacement,list);
        }
        gap(6);
        BeginDisabled(!uses.empty() && replacement.empty());
        if (button("remove","Delete",Icon::Bin,0,Look::Delete)) remove_record();
        EndDisabled(); SameLine(); cancel();
    } else {
        if (dialog == Dialog::Checks) {
            heading("Project checks");
            auto issue_button = [&](const string& issue, Color tint) {
                wrap(issue,tint);
                if (!test && button(issue.c_str(),"Show in editor",Icon::Right,0,Look::Flat)) {
                    jump(issue);
                    dialog = Dialog::None;
                }
            };
            if (doc.problem.empty()) wrap("Campaign source is valid.",mint);
            else issue_button(doc.problem,red);
            if (const string why = unshown(); !why.empty()) wrap("RD cannot show this chapter. "+why,gold);
            rule();
            section("FE10 PROJECTION");
            if (doc.limits.empty()) wrap("Within the known representation limits.",mint);
            for (auto& issue : doc.limits) issue_button(issue,gold);
            wrap("These checks cannot establish playability or compatibility with the engine.");
        } else if (dialog == Dialog::Packed) {
            heading("Package ready");
            wrap(draft,mint);
            wrap(parcel->project.name+", revision "+to_string(parcel->project.revision)+". It holds the files of your project only, no data of your disc.");
            if (doc.dirty()) wrap("It has your latest changes, which the project itself has not saved yet.",gold);
            wrap("To play it, install the ZIP from the launcher. Increase the revision in Project settings before you share a changed version.");
        } else if (dialog == Dialog::Help) {
            heading("Controls");
            wrap("Select a chapter to edit its map or dialogue. Use Goal for title, size, objectives, order and duplication.");
            rule();
            wrap("1   Select      2   Paint      3   Place      4   Goal",text);
            wrap("Drag a unit to move it. Right-click a tile to sample it. Scroll to zoom and drag with the middle button to pan.");
            wrap("WASD moves the map cursor. F applies the current tool. In Select, target an empty tile to move the selected unit.");
            wrap("Ctrl or Cmd with N, O or S creates, opens or saves. Shift + S with that modifier saves a copy. Z undoes, Shift + Z redoes.");
            wrap("F5 starts or stops Radiant Dawn. Arrows move the cursor, Enter confirms, X goes back and R restarts the chapter. In Scene and Layout the same tools edit the map; 1 to 6 choose one. In Scene, G shows the grid under the picture.");
        } else {
            heading("Could not complete the action");
            wrap(error,red);
        }
        gap(9);
        if (button("close","Close",Icon::None,104,Look::Primary)) dialog = Dialog::None;
    }
    if (IsKeyPressed(ImGuiKey_Escape,false)) dialog = Dialog::None;
    if (dialog == Dialog::None) CloseCurrentPopup();
    EndPopup();
}
} // namespace fe10::editor
