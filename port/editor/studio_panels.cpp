#include "ui.hpp"
#include "prose.hpp"
#include <imgui_internal.h> // ClearActiveID
#include "radiant.hpp"

namespace fe10::editor {
using namespace ui;

namespace {
const std::vector<Record> sides = {{"player","Player"},{"enemy","Enemy"},{"ally","Ally"},{"other","Other"}};
const std::vector<Record> triggers = {{"start","Start"},{"victory","Victory"},{"defeat","Defeat"}};
const std::vector<Record> moments = {{"turn","A turn starts"},{"area","A unit enters an area"},{"talk","Two units talk"},{"battle","A fight with an enemy"},{"death","A unit falls"},{"arrival","A unit arrives"}};
const std::vector<Record> portraits = {{"","None"},{"left","Left"},{"right","Right"}};
const std::vector<Record> scene_portraits = {{"","As before"},{"far-left","Far left"},{"mid-left","Middle left"},{"left","Left"},
    {"center","Center"},{"right","Right"},{"mid-right","Middle right"},{"far-right","Far right"}};
std::vector<Record> with(const char* none, std::vector<Record> all) {
    all.insert(all.begin(),{"",none});
    return all;
}
// What stands behind the line, its own or that of a line before.
enum class Behind { Nothing, Background, Illustration, Map };
Behind behind(const Chapter& c, int line) {
    for (int i = line; i >= 0; --i) {
        auto& e = c.events[size_t(i)];
        if (e.trigger == c.events[size_t(line)].trigger && e.opens())
            return !e.map.empty() ? Behind::Map : !e.illustration.empty() ? Behind::Illustration : Behind::Background;
    }
    return Behind::Nothing;
}
// A line without a word, in the list.
string silent(const Dialogue& e) {
    return !e.side.empty() ? "Comes in" : !e.map.empty() ? "World map "+e.map : e.background == campaign::dark ? "Black screen" :
           !e.background.empty() ? "Background "+e.background : !e.illustration.empty() ? "Illustration "+e.illustration :
           e.route ? "Route" : e.view ? "View" : e.marks ? "Marks" : "...";
}
std::vector<Record> tints(int count) {
    std::vector<Record> out;
    for (int i = 0; i < count; ++i) {
        string name = campaign::map_colors[i];
        out.push_back({name,char(name[0]-'a'+'A')+name.substr(1)});
    }
    return out;
}
const std::vector<Record> objectives = {{"reach","Reach a tile"},{"rout","Rout all enemies"}};
const std::vector<Record> army_objectives = {{"arrive","Arrive on a tile"},{"seize","Seize a tile"},{"escape","Escape by a tile"},
                                              {"rout","Rout all enemies"},{"boss","Defeat a boss"},{"survive","Survive"}};
const std::vector<Record> behaviours = {{"advance","Goes for the nearest"},{"near","Goes for those nearby"},{"wait","Waits for a target"},
                                        {"hold","Never moves"},{"idle","Does nothing"},{"walk","Goes to a tile"},{"raid","Destroys visits"}};
const std::vector<Record> deployments = {{"join","Joins the army here"},{"forced","Must stand here"},{"free","Free place"}};

bool enlisted(const Project& p, const string& who) { return std::find(p.army.begin(),p.army.end(),who) != p.army.end(); }

void heading(const string& title) { caption(title,white,brand); gap(1); }

void card(const string& name, const string& about, const string& side, bool faded = false) {
    const auto top = GetCursorScreenPos();
    marker(top+ImVec2(19,19),42,side,faded);
    label(top+ImVec2(46,3),name,white,brand,space()-48);
    label(top+ImVec2(46,22),about,side_color(side),nullptr,space()-48);
    Dummy({1,40});
}
void card(const Character& ch, const string& side, const Project& p) {
    card(ch.name,name_of(p.classes,ch.class_id)+"   ·   "+to_string(ch.hp)+" HP",side);
}
void free_card() { card("Free place","Whoever is left of the army","player",true); }

bool last_enemy(const Chapter& c, int i) {
    return c.rout() && c.units[i].side == "enemy" && !c.units[i].turn &&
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
    if (multiline) caption(title,text);
    else prop(title);
    SetNextItemWidth(-1);
    auto value = field;
    if (multiline ? prose("##edit",value,multiline).changed : InputText("##edit",&value)) {
        doc.before_change(GetItemID());
        field = std::move(value);
    }
    note(string("field/")+title);
    if (IsItemDeactivated()) doc.end_group();
    PopID();
}

void Studio::number(const char* label, int& field, int minimum, int maximum) {
    PushID(label);
    prop(label);
    SetNextItemWidth(-1);
    int value = field;
    if (InputInt("##integer",&value) && value != field) {
        value = std::clamp(value,minimum,maximum);
        if (value != field) doc.before_change(GetID("number"));
        field = value;
    }
    note(string("field/")+label);
    if (IsItemDeactivated()) doc.end_group();
    PopID();
}

void Studio::reference(const char* title, string& id, const std::vector<Record>& choices) {
    prop(title);
    auto value = id;
    if (combo(title,value,choices)) {
        doc.before_change();
        id = std::move(value);
    }
}

void Studio::inspector() {
    if (test) return play_controls();
    if (page == Page::Dialogue) return event_properties();
    if (page == Page::Database) return database_properties();
    if (page == Page::Project) {
        heading("Project files");
        section("Chapter order");
        int i = 0;
        for (auto& ch : doc.project.chapters) caption(nth(i++)+"   "+ch.id,text);
        rule();
        section("Declared files");
        auto& p = doc.project;
        if (p.modules.empty() && p.overlays.empty()) wrap("No optional files.");
        for (auto& path : p.overlays) wrap("files/"+path,text);
        for (auto& path : p.modules) wrap("res/"+path,text);
        wrap(p.format == 2 ? "Save as includes these files. F5 and the package run the modules." : "Save as includes these files. Scripts stay inactive.",faint);
        return;
    }
    map_properties();
}

void Studio::map_properties() {
    auto& p = doc.project;
    auto& c = doc.current();
    int index = occupant(c,selected,foremost);
    if (tool == Tool::Goal) return chapter_properties();
    if (tool == Tool::Select && index >= 0) {
        unit_details(index);
        if (const int place = place_at(doc.current(),selected); place >= 0) { rule(); place_properties(place); }
        return;
    }
    if (tool == Tool::Scenery) return scenery_properties();
    if (tool == Tool::Height) {
        heading("Height brush");
        wrap("Drag to put tiles at this height. The tiles next to them become slopes. Right-click a tile to pick its height.");
        gap();
        prop("Tenths of a tile");
        SetNextItemWidth(-1);
        InputInt("##level",&level,5,10); // the brush, not the project: no undo
        note("level");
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
        const bool of_disc = !carried_record.empty() && carried_record != free_place;
        const bool place = doc.army() && (carried_record == free_place || (!of_disc && vacant && side == "player"));
        if (place) free_card();
        else if (of_disc) {
            const auto* person = catalog.person(carried_record);
            const auto* job = catalog.job(person ? person->job : carried_record);
            card(person ? person->name : job ? job->name : carried_record,person && job ? job->name : "A class of your disc",side);
        } else {
            card(p.characters[find_id(p.characters,actor)],side,p);
            prop("Character");
            combo("actor",actor,records(p.characters));
        }
        if (carried_record != free_place) {
            prop("Allegiance");
            combo("new side of unit",side,sides);
        }
        if (doc.army() && side == "player" && carried_record.empty()) {
            Checkbox("Free place",&vacant);
            note("vacant");
        }
        rule();
        if (doc.army() && (place || side == "player"))
            wrap(place ? "The first living member of the army who is not on the map stands here. It may stay empty."
                       : "The character enters the army. It joins in the first chapter where it stands.",faint);
        wrap("Click an empty tile to add this unit. The asset browser has every character and class of your disc.");
        return;
    }
    bool paint = tool == Tool::Paint;
    heading(paint ? "Terrain brush" : "Tile   "+coord(selected));
    if (const int place = paint ? -1 : place_at(c,selected); place >= 0) {
        if (place_properties(place)) return;
        rule();
    }
    wrap(paint ? "Drag to paint. Right-click a tile to pick its terrain." : "Nobody stands here. Choose the terrain of the tile.");
    gap(1);
    for (auto& t : p.terrain) {
        PushID(t.id.c_str());
        auto top = GetCursorScreenPos();
        auto& target = paint ? brush : c.map[selected.y][selected.x];
        bool active = target == t.id;
        if (row("terrain",26,active) && !active) {
            if (!paint) doc.before_change();
            target = t.id;
        }
        note("terrain/"+t.id);
        ground(top+ImVec2(4,4),18,t.id);
        const float half = space()*.55f;
        label(top+ImVec2(30,6),t.name,active ? white : text,nullptr,half-34);
        label(top+ImVec2(half,7),t.id,active ? white : faint,small,space()-half-20);
        if (active) icon(Icon::Check,top+ImVec2(space()-11,13),white,11);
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
        if (add_place()) return;
    }
    if (button("edit tiles","Edit terrain list",Icon::Terrain,-1,Look::Flat)) {
        database(Table::Terrain);
    }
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
    if (index < 0) heading("Scenery");
    if (category("To place")) {
        const auto* next = rd::scenery(piece.model);
        prop("Model");
        label(GetCursorScreenPos()+ImVec2(2,GetStyle().FramePadding.y),next ? next->label : piece.model,text,nullptr,space()-2);
        Dummy({1,GetFrameHeight()});
    }
    if (button("turn piece",("Quarter turns   "+to_string(piece.turn)).c_str(),Icon::Redo,-1,Look::Normal,"Q and E turn it too")) piece.turn = (piece.turn+1)%4;
    wrap("Choose a model in the asset browser, then click a tile, or drag it onto the map.",faint);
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
    prop("Allegiance");
    auto now = u.side;
    BeginDisabled(locked);
    const bool turned = combo("allegiance",now,sides);
    EndDisabled();
    if (locked) caption(lead ? "Required by chapter objectives" : "Last enemy for rout",gold,small);
    if (turned) return change(now,u.character,"");
    const bool player = u.side == "player";
    if (player) {
        prop("Deployment");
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
             doc.current().preparations && !doc.current().units[index].turn ? "The player chooses who stands here in the battle preparations. Until then it is the first living member who is not on the map." :
             "The first living member who is not on the map stands here. It may stay empty. Scene shows who it is if nobody died.",faint);
        if (deploy == "free") {
            arrival(doc.current().units[index],false);
            return false;
        }
    }
    std::vector<Record> choices;
    for (auto& who : p.characters)
        if (player ? !deployed(p,who.id,false) : !enlisted(p,who.id) || who.id == u.character) choices.push_back(who);
    prop("Character");
    auto who = u.character;
    if (combo("character of unit",who,choices)) return change(u.side,who,"");
    if (!player && doc.current().recruits(u.id)) wrap("Joins the army in a talk of this chapter.",faint);
    if (!player) behaviour(doc.current().units[index]);
    // The unit of a goal may come later, the first one of the defeat and that of an escape may not.
    const auto& c = doc.current();
    arrival(doc.current().units[index],!player ? locked : c.units[index].id == c.lose_if_lost ||
            (c.reach && c.reach->kind == "escape" && c.reach->unit == c.units[index].id));
    return false;
}

void Studio::behaviour(Unit& unit) {
    prop("Behaviour");
    auto now = unit.ai.empty() ? behaviours.front().id : unit.ai;
    if (combo("behaviour",now,behaviours)) {
        doc.before_change();
        unit.ai = now == behaviours.front().id ? string{} : now;
        unit.to.reset();
        if (now == "walk") unit.to = unit.position;
    }
    if (unit.to) {
        const auto& map = doc.current().map;
        number("Goes to X",unit.to->x,0,int(map.front().size())-1);
        number("Goes to Y",unit.to->y,0,int(map.size())-1);
    }
    wrap(now == "advance" ? "Attacks who it can reach, or else walks to the nearest opponent." :
         now == "near" ? "Stays until an opponent is two turns away, then goes for it." :
         now == "wait" ? "Stays until it can reach an opponent in one turn, then attacks." :
         now == "walk" ? "Attacks who it can reach, or else walks to that tile and stays there. The picture and the map mark it." :
         now == "raid" ? "Attacks who it can reach, or else goes to the nearest visit that can be destroyed. Without one it walks to the nearest opponent." :
         now == "hold" ? "Attacks from its tile only." : "Only strikes back.",faint);
}

// The first turn is the start of the chapter: the project has no field for it.
void Studio::arrival(Unit& unit, bool locked) {
    int turn = std::max(1,unit.turn);
    BeginDisabled(locked);
    number("Turn of arrival",turn,1,99);
    EndDisabled();
    unit.turn = turn == 1 && !unit.enemy_phase ? 0 : turn;
    if (unit.side != "player") {
        bool foes = unit.enemy_phase;
        BeginDisabled(locked);
        const bool ticked = Checkbox("In the enemies' phase",&foes);
        note("enemies' phase");
        EndDisabled();
        if (ticked) {
            doc.before_change();
            if (foes) unit.enemy_phase = true, unit.turn = turn;
            else if (unit.enemy_phase = false; unit.turn == 1) unit.turn = 0; // the first turn is the start
        }
    }
    if (unit.side != "player" || unit.deploy == "join") {
        if (!unit.turn) unit.flag.clear(), unit.unless.clear(), unit.counted = {};
        else if (!doc.project.flags.empty()) {
            std::vector<Record> flags = {{"","Always"}};
            for (auto& id : doc.project.flags) flags.push_back({id,"If "+id});
            BeginDisabled(locked);
            reference("Comes",unit.flag,flags);
            flags.front().name = "Never";
            reference("Stays away",unit.unless,flags);
            auto& tally = unit.counted;
            flag_boxes("Flags counted",tally.of,"arrival/flags");
            if (tally.of.empty()) tally = {};
            else {
                bool most = tally.most >= 0;
                if (!most && !tally.least) tally.least = 1;
                const bool ticked = Checkbox("No more than so many",&most);
                note("arrival/most");
                if (ticked) {
                    doc.before_change();
                    tally.most = most ? 0 : -1, tally.least = most ? 0 : 1;
                }
                const int all = int(tally.of.size());
                if (tally.most >= 0) number("So many of them set at most",tally.most,0,all-1);
                else number("So many of them set at least",tally.least,1,all);
            }
            EndDisabled();
            if (unit.sometimes()) wrap("The flags count as this turn starts, and only then. A line can set one after the fall of a boss, for example.",faint);
        }
    }
    const bool visit = doc.current().bringer(unit.id) >= 0;
    wrap(visit && !unit.turn ? (doc.current().places[size_t(doc.current().bringer(unit.id))].later ? "Comes with the visit that brings it, or joins at the victory. With a turn here, it comes then at the latest." :
         "Comes with the visit that brings it, and never without. With a turn here, it comes then at the latest.") :
         visit ? "Comes with the visit that brings it, or by itself as this turn starts. The visit is over then." :
         !unit.turn ? "On the map from the start." :
         unit.enemy_phase ? "Comes after the player's phase of this turn, as that of the enemies starts. On the nearest free tile if someone stands here." :
         "Comes as this turn starts, and can act in it. On the nearest free tile if someone stands here.",faint);
    if (unit.turn) wrap("Units that arrive at different times can share a tile: drag one onto the other.",faint);
    if (unit.turn && unit.deploy == "join") wrap("If the chapter is won before, it joins the army then.",faint);
}

bool Studio::add_place() {
    const auto& c = doc.current();
    if (!doc.army() || !inside(c,selected) || place_at(c,selected) >= 0 || (c.reach && same(c.reach->target,selected))) return false;
    Place place{{},selected,{},{},{}};
    if (button("visit","Add a visit",Icon::Bubble,-1,Look::Normal,"A player unit on this tile can choose Visit, once")) {
        place.kind = "visit";
        place.text = "Nobody answers.";
    }
    const bool room = c.radiant && c.radiant->map == rd::flat_scene && prop_at(c,selected) < 0 && occupant(c,selected) < 0;
    if (room && !doc.project.items.empty() &&
        button("chest","Add a chest",Icon::Box,-1,Look::Normal,"A player unit next to this tile can open it, once, with a key")) {
        place.kind = "chest";
        place.item = doc.project.items.front().id;
    }
    if (room && button("door","Add a door",Icon::Door,-1,Look::Normal,"Closes this tile until a player unit next to it opens it with a key")) place.kind = "door";
    if (room && button("wall","Add a cracked wall",Icon::Door,-1,Look::Normal,"Closes this tile until attacks take its HP")) {
        place.kind = "wall";
        place.hp = 20;
    }
    if (room && button("tree","Add a dead tree",Icon::Terrain,-1,Look::Normal,"Closes this tile until attacks take its HP. It falls on the next tile, over a river for example")) {
        place.kind = "tree";
        place.hp = 20;
        place.terrain = crossing(doc.project);
        if (!turn_tree(doc.current(),place)) {
            fail("A dead tree needs a free tile beside it.");
            return false;
        }
    }
    string fresh; // of the disc, for a shop when the project has nothing that it could sell, or a ballista
    if (c.radiant && c.radiant->map == rd::flat_scene && prop_at(c,selected) < 0) {
        const auto& items = doc.project.items;
        const auto shoots = std::find_if(items.begin(),items.end(),[](auto& i) { return rd::arch(i.base); });
        if ((shoots != items.end() || catalog.item(rd::arches[0].item)) &&
            button("ballista","Add a ballista",Icon::Item,-1,Look::Normal,"An archer on this tile can shoot far with it, on any side")) {
            place.kind = "ballista";
            if (shoots == items.end()) fresh = rd::arches[0].item;
            else place.item = shoots->id;
        }
    }
    for (const string kind : {"armory","vendor","secret"}) {
        const bool arms = kind == "armory", secret = kind == "secret";
        string first;
        for (auto& item : doc.project.items) {
            const auto* copied = catalog.item(item.base);
            if (first.empty() && suits(item,kind) && (item.price ? *item.price > 0 : !copied || copied->price)) first = item.id;
        }
        const char* usual = arms ? "IID_IRONSWORD" : "IID_HERB";
        if (first.empty() && !catalog.item(usual)) continue;
        if (!button(kind.c_str(),arms ? "Add an armory" : secret ? "Add a secret shop" : "Add a vendor",Icon::Item,-1,Look::Normal,
                    secret ? "A shop that sells weapons and other things together, and can ask for an item that its visitor carries" : arms ? "A player unit on this tile can choose Visit to buy weapons" : "A player unit on this tile can choose Visit to buy staves, tomes and items")) continue;
        place.kind = kind;
        if (first.empty()) fresh = usual;
        else place.stock = {first};
    }
    const auto& cast = doc.project.characters;
    const auto stranger = std::find_if(cast.begin(),cast.end(),[&](auto& who) { return !campaign::has(doc.project.army,who.id); });
    const auto lent = std::find_if(doc.project.items.begin(),doc.project.items.end(),[&](auto& i) { return suits(i,"arena"); });
    if (doc.army() && stranger != cast.end() && lent != doc.project.items.end() &&
        button("arena","Add an arena",Icon::Item,-1,Look::Normal,"A player unit on this tile can choose Visit to bet gold on a fight")) {
        place.kind = "arena";
        place.stock = {lent->id};
        place.opponents = {stranger->id};
    }
    if (place.kind.empty()) return false;
    auto next = doc.project;
    if (!fresh.empty()) {
        const auto id = adopt_item(next,catalog,fresh);
        if (place.shoots()) place.item = id;
        else place.stock = {id};
    }
    next.chapters[doc.chapter].places.push_back(std::move(place));
    commit(std::move(next));
    return true;
}

bool Studio::place_properties(int index) {
    auto& p = doc.project;
    auto& places = doc.current().places;
    auto& place = places[index];
    if (!category(kind_name(place))) return false;
    if (place.fells()) {
        if (auto turned = place; turn_tree(doc.current(),turned) && button("turn tree","Turn",Icon::Redo,-1)) {
            doc.before_change();
            place.to = turned.to;
        }
        const auto [dx,dy] = std::pair{place.to.x-place.position.x,place.to.y-place.position.y};
        wrap(string("Falls ")+(dx > 0 ? "to the right" : dx < 0 ? "to the left" : dy < 0 ? "up" : "down")+", on "+coord(place.to));
        number("HP",place.hp,1,campaign::strongest_wall);
        reference("Leaves",place.terrain,records(p.terrain));
        wrap("Nobody on foot passes until player units next to it, or in range, have attacked it down. It then lies on the next tile, which gets the terrain chosen here: "
             "a way over a river, for example.",faint);
    } else if (place.turns()) {
        if (button("turn door","Turn",Icon::Redo,-1)) {
            doc.before_change();
            place.turn = (place.turn+1)%4;
        }
        if (place.kind == "wall") {
            number("HP",place.hp,1,campaign::strongest_wall);
            wrap("Nobody passes until player units next to it, or in range, have attacked it down: the command is Break Wall.",faint);
        } else {
            bool sealed = place.sealed;
            const bool toggled = Checkbox("Only the dialogue opens it",&sealed);
            note("sealed");
            if (toggled) {
                doc.before_change();
                place.sealed = sealed;
            }
        }
        if (place.kind == "door" && !place.sealed) flag_boxes("Flags set as it opens",place.sets);
        else place.sets.clear();
        if (place.sealed) wrap("Nobody passes until lines that play during the chapter open it: choose it there, under Doors opened after the lines.",faint);
        else if (place.kind == "door") wrap("Nobody passes until a player unit next to it opens it: with a key (an item that copies the disc's Door Key), or without "
             "one if its character copies Sothe or Heather, or has the skill Opens locks. Close the way around it with walls.",faint);
    } else if (place.kind == "chest") {
        reference("Holds",place.item,records(p.items));
        wrap("A player unit next to it can open it, once: with a key (an item that copies the disc's Chest Key), or without one if "
             "its character copies Sothe or Heather, or has the skill Opens locks. A full pack asks what to drop.",faint);
    } else if (place.shoots()) {
        if (button("turn ballista","Turn",Icon::Redo,-1)) {
            doc.before_change();
            place.turn = (place.turn+1)%4;
        }
        std::vector<Record> weapons;
        for (auto& i : p.items) if (i.id == place.item || rd::arch(i.base)) weapons.push_back({i.id,i.name});
        reference("Shoots with",place.item,weapons);
        wrap("An Archer, a Sniper or a Marksman on this tile has Ballista in its menu while an opponent is in range. Enemies and allies of these classes walk to it. "
             "The item says how strong it is and how often it shoots: one that copies the disc's Ballista, Iron Ballista or Killer Ballista, and a campaign can have one of each.",faint);
    } else if (place.arena()) {
        if (stock(place)) return true;
        caption("Opponents");
        for (int i = 0; i < int(place.opponents.size()); ++i) {
            PushID(i);
            label(GetCursorScreenPos()+ImVec2(2,8),name_of(p.characters,place.opponents[size_t(i)]),text,nullptr,space()-44);
            SetCursorPosX(GetCursorPosX()+space()-32);
            const bool last = place.opponents.size() == 1;
            BeginDisabled(last);
            const bool remove = button("remove","",Icon::Cross,32,Look::Flat,last ? "An arena has at least one opponent" : "Leave it out",32);
            EndDisabled();
            note("met/"+place.opponents[size_t(i)]+"/remove");
            PopID();
            if (!remove) continue;
            doc.before_change();
            place.opponents.erase(place.opponents.begin()+i);
            break;
        }
        std::vector<Record> others;
        for (auto& who : p.characters)
            if (!campaign::has(p.army,who.id) && !campaign::has(place.opponents,who.id)) others.push_back({who.id,who.name});
        string added;
        if (!others.empty() && combo("add opponent",added,others)) {
            doc.before_change();
            place.opponents.push_back(added);
        }
        wrap("A player unit that ends its move here can choose Visit, in any turn, and bet gold on a fight with one of them. Both use a weapon of the arena. "
             "The game makes the opponent about as strong as the visitor. Whoever loses is dead.",faint);
    } else if (place.shop()) {
        if (stock(place)) return true;
        reference("Only for who carries",place.needs,with("Everybody",records(p.items)));
        if (!place.needs.empty()) wrap("Whoever does not carry it has no Visit in the menu, and nothing on the map tells of the shop.",faint);
        wrap("A player unit that ends its move here can choose Visit, in any turn. The whole army can receive what it buys. "
             "The gold at the start is in Campaign settings, the prices in the database, under Items.",faint);
    } else {
        edit("Text",place.text,90);
        reference("Speaker",place.speaker,with("No name",records(p.characters)));
        reference("Gives",place.item,with("Nothing",records(p.items)));
        number("Gold given",place.gold,0,campaign::most_gold);
        auto& c = doc.current();
        std::vector<Record> recruits;
        for (auto& u : c.units)
            if (u.deploy == "join" && u.id != c.lose_if_lost && (u.id == place.unit || (c.bringer(u.id) < 0 && (u.turn || !c.reach || c.reach->unit != u.id))))
                recruits.push_back({u.id,unit_label(p,c,u)});
        reference("Brings",place.unit,with("Nobody",recruits));
        const bool sure = std::any_of(c.units.begin(),c.units.end(),[&](auto& u) { return !place.unit.empty() && u.id == place.unit && u.turn; });
        bool falls = place.destroyable;
        BeginDisabled(sure && !falls);
        const bool toggled = Checkbox("Can be destroyed",&falls);
        note("destroyable");
        EndDisabled();
        if (toggled) {
            doc.before_change();
            place.destroyable = falls;
        }
        flag_boxes("Flags set by the visit",place.sets);
        if (falls) wrap("Units of the other sides that destroy visits come for it. The visit is lost then. Beside it, the scenery Cottage, brown roof 1 or 2, or Timber barn, falls down.",faint);
        if (!place.unit.empty() && !sure) {
            bool later = place.later;
            const bool changed = Checkbox("Joins at the victory otherwise",&later);
            note("later");
            if (changed) {
                doc.before_change();
                place.later = later;
            }
            wrap(later ? "Without the visit, this unit joins the army once the chapter is won." : "Without the visit, this unit never joins.",faint);
        }
        if (!place.unit.empty()) wrap("This unit joins with the visit. It is not on the map before, and appears where it is placed.",faint);
        wrap("A player unit that ends its move here can choose Visit, once in the chapter. A full pack asks what to drop.",faint);
    }
    if (button("remove place",place.kind == "chest" ? "Remove the chest" : place.kind == "door" ? "Remove the door" : place.kind == "wall" ? "Remove the wall" : place.fells() ? "Remove the tree" :
               place.shoots() ? "Remove the ballista" : place.shop() ? "Remove the shop" : "Remove the visit",Icon::Bin,-1,Look::Delete)) {
        doc.before_change();
        for (auto& m : doc.current().moments)
            m.opens.erase(std::remove_if(m.opens.begin(),m.opens.end(),[&](Tile t) { return same(t,place.position); }),m.opens.end());
        places.erase(places.begin()+index);
    }
    return false;
}

bool Studio::suits(const Item& item, const string& shop) const {
    const auto* copied = catalog.item(item.base);
    return !copied || rd::sells(shop,copied->type);
}

void Studio::item_list(const char* name, const char* hint, const string& shop, const std::vector<string>& there, string& own, string& added) {
    PushID(name);
    SetNextItemWidth(-1);
    const bool open = BeginCombo("##add",hint,ImGuiComboFlags_HeightLarge);
    if (!open) note(name);
    if (open) {
        if (IsWindowAppearing()) SetKeyboardFocusHere();
        SetNextItemWidth(-1);
        InputTextWithHint("##find item","Search by name, type or ID",&item_search);
        for (auto& item : doc.project.items) { // the campaign's own first
            if (!matches(item_search,item.name+" "+item.id)) continue;
            if (!shop.empty() && (!suits(item,shop) || std::find(there.begin(),there.end(),item.id) != there.end())) continue;
            PushID(item.id.c_str());
            if (Selectable((item.name+"   project").c_str())) own = item.id;
            note(string(name)+"/"+item.id);
            PopID();
        }
        for (auto& g : catalog.gear) {
            if (!matches(item_search,g.name+" "+g.type+" "+g.id)) continue;
            if (!shop.empty() && (!rd::sells(shop,g.type) || !g.price)) continue;
            PushID(g.id.c_str());
            if (Selectable((g.name+"   "+g.type+(g.type == "item" ? "" : " "+g.rank)+(shop.empty() ? "" : "   "+to_string(g.price*g.uses)+" G")).c_str())) added = g.id;
            note(string(name)+"/"+g.id);
            PopID();
        }
        EndCombo();
    }
    PopID();
}

bool Studio::stock(Place& place) {
    auto& p = doc.project;
    caption(place.arena() ? "Lends" : "Sells");
    for (int i = 0; i < int(place.stock.size()); ++i) {
        PushID(i);
        const auto& item = p.items[size_t(find_id(p.items,place.stock[size_t(i)]))];
        const auto* copied = catalog.item(item.base);
        const auto top = GetCursorScreenPos();
        const auto price = item.price ? *item.price : copied ? price_of(copied->price,item.uses) : -1;
        label(top+ImVec2(2,8),item.name+(price < 0 || place.arena() ? string{} : "   "+to_string(price)+" G"),suits(item,place.kind) && (price || place.arena()) ? text : gold,nullptr,space()-44);
        SetCursorPosX(GetCursorPosX()+space()-32);
        const bool last = place.stock.size() == 1;
        BeginDisabled(last);
        const bool remove = button("remove","",Icon::Cross,32,Look::Flat,place.arena() ? last ? "An arena lends at least one weapon" : "Stop lending it" : last ? "A shop sells at least one item" : "Stop selling it",32);
        EndDisabled();
        note("sold/"+item.id+"/remove");
        PopID();
        if (!suits(item,place.kind)) wrap(place.arena() ? "It is no weapon." : place.kind == "secret" ? "No shop of the game can sell it." : place.kind == "armory" ? "An armory sells only weapons and tomes." : "A vendor sells only staves, tomes and items.",gold);
        else if (!price && !place.arena()) wrap("It has no price. Give it one in the database, under Items.",gold);
        if (remove) {
            doc.before_change();
            place.stock.erase(place.stock.begin()+i);
            return false;
        }
    }
    string own, added;
    item_list("sell",place.arena() ? "Lend another weapon" : "Sell another item",place.kind,place.stock,own,added);
    if (own.empty() && added.empty()) return false;
    auto next = p;
    auto& shop = next.chapters[size_t(doc.chapter)].places[size_t(&place-doc.current().places.data())];
    if (!added.empty()) own = adopt_item(next,catalog,added);
    if (own.empty() || std::find(shop.stock.begin(),shop.stock.end(),own) != shop.stock.end()) return false;
    shop.stock.push_back(own);
    commit(std::move(next));
    return true;
}

// The selected unit, whichever view it was chosen in. A unit of the disc keeps its name and looks; its class,
// HP, movement, side and inventory are the project's. A change that adds records moves every reference held
// here: it goes through a copy and ends the frame.
void Studio::unit_details(int index) {
    auto& p = doc.project;
    auto& c = doc.current();
    auto& u = c.units[index];
    const auto& disc = catalog;
    const bool army = doc.army(), nobody = u.character.empty();
    static const Character missing{};
    const auto& who = nobody ? missing : p.characters[find_id(p.characters,u.character)];
    const auto& role = nobody ? p.classes.front() : p.classes[find_id(p.classes,who.class_id)];
    const bool of_disc = !who.base.empty();
    if (nobody) free_card();
    else card(who,u.side,p);
    if (page == Page::Scene && preview.state == Preview::Live && index < 32 && preview.frame.units[index].x < 0 && !nobody && preview.behind.empty())
        wrap(occupant(c,u.position) == index ? "The game cannot put this unit on this tile." : "Not in the scene, which has everybody at once: another unit comes to this tile first.",gold);
    const bool lead = c.names(u.id);
    const bool locked = lead || last_enemy(c,index);
    const char* reason = lead ? "Change the goal and defeat condition first." : "Rout needs at least one enemy.";
    if (category("Placement")) {
        id_button(Id::Unit,u.id);
        prop("Tile");
        label(GetCursorScreenPos()+ImVec2(2,GetStyle().FramePadding.y),coord(u.position),text);
        Dummy({1,GetFrameHeight()});
        std::vector<Record> here;
        for (auto& other : c.units) if (same(other.position,u.position)) here.push_back({other.id,unit_name(p,other)+"  ·  "+arrival_name(other)});
        if (here.size() > 1) {
            prop("Units on this tile");
            auto shown = u.id;
            if (combo("unit of the tile",shown,here)) {
                foremost = shown;
                return;
            }
        }
        if (army) {
            if (deployment(index,lead,locked)) return;
        } else {
            prop("Allegiance");
            auto now = u.side;
            BeginDisabled(locked);
            const bool turned = combo("unit side",now,page == Page::Scene ? std::vector<Record>{sides[0],sides[1]} : sides);
            tip(locked ? reason : "");
            EndDisabled();
            if (locked) caption(lead ? "Required by chapter objectives" : "Last enemy for rout",gold,small);
            if (turned) {
                auto next = p;
                next.chapters[doc.chapter].units[index].side = now;
                commit(std::move(next));
                return;
            }
        }
    }
    if ((!nobody || !army) && category("Character")) {
        if (!army) {
            const auto was = u.character;
            reference("Character",u.character,records(p.characters));
            if (u.character != was) return;
        }
        if (of_disc) {
            const auto* job = disc.job(role.base);
            prop("Class");
            SetNextItemWidth(-1);
            string chosen;
            const bool open = BeginCombo("##class",role.name.c_str());
            if (!open) note("class");
            if (open) {
                for (auto& other : disc.jobs) {
                    if (army && other.transforms) continue; // cannot be packaged
                    PushID(other.id.c_str());
                    if (Selectable((other.name+"   "+other.id.substr(4)).c_str(),other.id == role.base) && other.id != role.base)
                        chosen = other.id;
                    note("class/"+other.id);
                    PopID();
                }
                EndCombo();
            } else tip("Another class brings its HP, and a weapon of the campaign that it can use.");
            if (!chosen.empty()) {
                auto next = p;
                if (reclass(next,doc.chapter,index,disc,chosen)) commit(std::move(next));
                return;
            }
            prop("HP");
            SetNextItemWidth(-1);
            int hp = who.hp;
            const bool typed = InputInt("##hp",&hp) && hp != who.hp;
            note("field/HP");
            if (typed) {
                doc.before_change(GetID("unit hp"));
                const auto own = role.own.caps.find("hp");
                const int cap = own != role.own.caps.end() ? own->second : job ? job->cap : 127;
                own_character(p,doc.chapter,index).hp = std::clamp(hp,1,std::clamp(cap,1,127));
                return;
            }
            if (IsItemDeactivated()) doc.end_group();
            auto& moved = p.classes[find_id(p.classes,who.class_id)];
            number("Movement",moved.move);
            moved.move = std::min(moved.move,15);
            // The movement is the class's: say whom else it changes.
            int others = 0;
            for (auto& chapter : p.chapters)
                for (auto& unit : chapter.units) {
                    const int i = find_id(p.characters,unit.character);
                    if (&unit != &u && i >= 0 && p.characters[size_t(i)].class_id == moved.id) ++others;
                }
            if (others) wrap("Movement belongs to "+role.name+": "+to_string(others)+(others == 1 ? " other unit has" : " other units have")+" this class.",gold);
        } else if (!nobody) wrap("The class, HP and movement of a character of the project are in the database.",faint);
        if (!nobody && button("character","Edit in the database",Icon::User,-1)) {
            database(Table::Characters,find_id(p.characters,u.character));
            return;
        }
    }
    const bool carries = u.deploy != "forced" && u.deploy != "free"; // else the inventory is the army's
    if (carries && category("Inventory")) {
        const auto* job = of_disc ? disc.job(role.base) : nullptr;
        if (job && job->natural) wrap(doc.army() ? "A copied beast has to carry its claws or its breath." : "This class fights with its natural weapon.",faint);
        for (int i = 0; i < int(u.items.size()); ++i) {
            PushID(i);
            auto item = u.items[i];
            if (combo("held",item,records(p.items),space()-GetFrameHeight()-GetStyle().ItemSpacing.x)) {
                doc.before_change();
                u.items[i] = item;
                if (std::find(u.items.begin(),u.items.end(),u.drop) == u.items.end()) u.drop.clear();
            }
            SameLine();
            const bool remove = button("remove","",Icon::Cross,GetFrameHeight(),Look::Flat,"Remove item",GetFrameHeight());
            note("item/"+to_string(i)+"/remove");
            PopID();
            if (remove) {
                doc.before_change();
                u.items.erase(u.items.begin()+i);
                if (std::find(u.items.begin(),u.items.end(),u.drop) == u.items.end()) u.drop.clear();
                return;
            }
        }
        if (p.items.empty() && disc.gear.empty()) {
            if (button("create","Open items",Icon::Item,-1)) return database(Table::Items);
        } else {
            BeginDisabled(u.items.size() >= 7);
            string added, own;
            item_list("add item","Add a weapon or item",{},{},own,added);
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
        }
    }
    if (carries && army && u.side != "player" && !u.items.empty() && !c.recruits(u.id)) {
        std::vector<Record> held{{"","Nothing"}};
        for (auto& id : u.items)
            if (find_id(held,id) < 0) held.push_back({id,name_of(p.items,id)});
        reference("Item dropped",u.drop,held);
    }
    gap(4);
    BeginDisabled(locked);
    if (button("remove unit","Remove from the map",Icon::Bin,-1,Look::Delete,locked ? reason : "")) {
        doc.before_change();
        for (auto& place : c.places) if (place.unit == u.id) place.unit.clear();
        c.units.erase(c.units.begin()+index);
    }
    EndDisabled();
}

void Studio::music_field(Chapter& c) {
    rule();
    section("Music");
    const bool own = campaign::own_music(c.music);
    std::vector<Record> choices{{"","As the chapter of the disc at this place"}};
    choices.insert(choices.end(),catalog.music.begin(),catalog.music.end());
    if (!c.music.empty() && find_id(choices,c.music) < 0) choices.insert(choices.begin()+1,{c.music,own ? "Own: "+c.music : c.music});
    reference("Theme of the map",c.music,choices);
    const bool kept = !doc.root().empty() && !doc.example;
    BeginDisabled(!kept);
    if (button("own music","Use a WAV file...",Icon::Folder,-1)) {
        scored = c.id;
        requested = Picker::Music;
    }
    EndDisabled();
    if (!kept) wrap("Save the project first: it keeps a copy of the file.",faint);
    else if (own) wrap("16 or 24 bits, mono or stereo, up to 48000 Hz. It repeats from the loop marked in the file, or from the start.",faint);
    if (catalog.music.empty()) wrap("Choose your RFEE01 folder in the File menu to pick music of the disc.",faint);
    wrap("Fights keep the themes of the disc.",faint);
}

void Studio::chapter_properties() {
    auto& p = doc.project;
    auto& c = doc.current();
    heading("Chapter "+to_string(doc.chapter+1));
    edit("Title",c.name);
    id_button(Id::Chapter,c.id);
    std::vector<Record> players, present, foes, friends; // present: from the start
    for (auto& unit : c.units) {
        if (unit.side == "player" && !unit.character.empty()) {
            players.push_back({unit.id,unit_label(p,c,unit)});
            if (!c.late(unit)) present.push_back(players.back());
        }
        if (unit.side == "enemy" && !unit.sometimes() && !c.recruits(unit.id)) foes.push_back({unit.id,unit_label(p,c,unit)});
        if (unit.side != "enemy" && unit.side != "player" && singular(c,unit)) friends.push_back({unit.id,unit_label(p,c,unit)});
    }
    section("Objective");
    prop("Victory");
    string mode = victory_kind(c);
    if (combo("victory",mode,doc.army() ? army_objectives : objectives)) {
        auto next = c;
        if (auto why = set_victory(next,mode,selected); !why.empty()) fail(why);
        else {
            doc.before_change();
            c = std::move(next);
        }
    }
    if (!c.boss.empty()) {
        reference("Boss",c.boss,foes);
        wrap("Nobody else in the chapter may have the same character.",faint);
    }
    if (c.survive) {
        number("Turns to survive",c.survive,1,campaign::last_turn);
        wrap("Won as turn "+to_string(c.survive+1)+" starts.",faint);
    }
    if (c.reach && c.reach->kind == "escape") wrap("Anybody may leave by this tile. The chapter is won when the unit below does: it must be one of the defeat's, there from the start.",faint);
    if (c.reach) {
        reference("Unit to move",c.reach->unit,players);
        wrap("Destination   ("+coord(c.reach->target)+")\nClick a tile to move the flag.",gold);
    }
    if (doc.army()) {
        reference("Item won",c.prize,with("Nothing",records(p.items)));
        if (!c.prize.empty()) wrap("For the unit that must survive, after the lines of the victory.",faint);
    }
    flag_boxes("Flags set by the victory",c.sets);
    const auto first = c.lose_if_lost;
    reference("Defeat if lost",c.lose_if_lost,present);
    if (c.lose_if_lost != first) std::replace(c.also_lost.begin(),c.also_lost.end(),string(c.lose_if_lost),first); // they trade places
    if (doc.army()) {
        caption("Also defeat if lost");
        auto kept_alive = players;
        kept_alive.insert(kept_alive.end(),friends.begin(),friends.end());
        for (auto& who : kept_alive) {
            if (who.id == c.lose_if_lost) continue;
            const auto at = std::find(c.also_lost.begin(),c.also_lost.end(),who.id);
            bool kept = at != c.also_lost.end();
            const auto position = at-c.also_lost.begin();
            PushID(who.id.c_str());
            BeginDisabled(!kept && c.also_lost.size() == campaign::most_also_lost);
            const bool ticked = Checkbox("##kept",&kept);
            note("kept/"+who.id);
            EndDisabled();
            if (ticked) {
                doc.before_change();
                if (kept) c.also_lost.push_back(who.id);
                else c.also_lost.erase(c.also_lost.begin()+position);
            }
            SameLine();
            SetCursorPosY(GetCursorPosY()+5);
            caption(who.name,text);
            PopID();
        }
        number("Turn limit",c.limit,0,campaign::last_turn);
        wrap(c.limit ? "Lost as turn "+to_string(c.limit+1)+" starts." : "0: no limit.",faint);
    }
    if (doc.army()) wrap("The unit of a goal or a defeat must be alive in every version of the story. Whoever could have died before is refused.",faint);
    if (doc.army()) {
        rule();
        section("Fog of war");
        number("From turn",c.fog,0,campaign::last_turn);
        wrap(c.fog ? "Enemies show only near the units of the player and their allies. How far a unit sees is a number of its class. The scene here stays clear." : "0: no fog.",faint);
        rule();
        section("Before the battle");
        bool prepared = c.preparations;
        const bool ticked = Checkbox("Battle preparations",&prepared);
        note("preparations");
        if (ticked) {
            doc.before_change();
            c.preparations = prepared;
        }
        wrap(prepared ? "The player chooses who takes the free places, moves them there, trades items and can save. The opening scene comes before, the lines of the start after." :
                        "Without them, the free places go to the first members of the army.",faint);
        music_field(c);
    }
    rule();
    section("Scene of Radiant Dawn");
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
    section("Map size");
    prop("Width, height");
    float field = (space()-GetStyle().ItemSpacing.x)*.5f;
    SetNextItemWidth(field); InputInt("##width",&width,0); note("width");
    SameLine();
    SetNextItemWidth(field); InputInt("##height",&height,0); note("height");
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
    ways_on();
    rule();
    section("Chapter order");
    reorder(doc,p.chapters,doc.chapter);
    SameLine();
    if (button("copy","",Icon::Copy,32,Look::Normal,"Duplicate chapter",32)) {
        int at = doc.chapter+1;
        auto next = doc.current();
        next.name += " (copy)";
        next.id = unique_id(p.chapters,"chapter");
        for (auto& u : next.units) // format 2: who joins in this chapter is in the army by the next one
            if (u.deploy == "join" || next.recruits(u.id)) u.side = "player", u.deploy = "forced", u.items.clear(), u.ai.clear(), u.to.reset(), u.players();
        for (auto& m : next.moments) m.joins = false, m.also.clear();
        for (auto& place : next.places) place.unit.clear(); // nobody joins twice
        doc.before_change();
        p.chapters.insert(p.chapters.begin()+at,std::move(next));
        select_chapter(at);
        change_tool(Tool::Goal);
    }
    SameLine();
    BeginDisabled(p.chapters.size()==1);
    if (button("delete","",Icon::Bin,32,Look::Delete,"Remove chapter",32)) {
        doc.before_change();
        remove_chapter(p,doc.chapter);
        select_chapter(std::min(doc.chapter,int(p.chapters.size())-1));
    }
    EndDisabled();
}
} // namespace fe10::editor

namespace fe10::editor {
void Studio::event_list() {
    auto p = GetCursorScreenPos();
    label(p+ImVec2(0,4),"Dialogue of "+doc.current().name,white,brand,space()-110);
    SetCursorPosX(GetCursorPosX()+space()-96);
    if (button("add line","Add line",Icon::Plus,96)) {
        settle(true);
        line = std::clamp(line,0,std::max(0,int(doc.current().events.size())-1));
        add_line(0);
        doc.current().events[size_t(line)].text = "New dialogue"; // the first letter replaces it
        added = 0;
        writing = 2;
    }
    auto& events = doc.current().events;
    gap(4);
    BeginChild("lines"); // the button stays in sight above a long dialogue
    if (events.empty()) wrap("Add a line to the opening, victory or defeat sequence.");
    for (int i=0; i<int(events.size()); ++i) {
        auto& e = events[i];
        PushID(i);
        auto top = GetCursorScreenPos();
        const float width = space()-58;
        const auto said = !e.walks.empty() ? walk_text(doc.project,doc.current(),e) : e.leave ? "Leaves" : !e.text.empty() ? e.text : silent(e);
        const float tall = GetFont()->CalcTextSizeA(GetFontSize(),FLT_MAX,std::max(20.f,width),said.c_str()).y;
        if (row("event",35+tall,i == line)) line = i;
        note("event/"+to_string(i));
        if (reveal && i == line) { SetScrollHereY(); reveal = false; }
        label(top+ImVec2(12,8),nth(i),i == line ? white : faint,small);
        label(top+ImVec2(44,7),!e.walks.empty() ? "Walk" : e.speaker.empty() ? "Nobody" : name_of(doc.project.characters,e.speaker),text,bold,space()-153);
        label(top+ImVec2(space()-70,7),moment_of(doc.current(),e.trigger) >= 0 ? moment_name(doc.current().moments[size_t(moment_of(doc.current(),e.trigger))]) : e.trigger == "intro" ? "Opening" : e.trigger == "outro" ? "Closing" : name_of(triggers,e.trigger),
              i == line ? white : e.trigger == "victory" ? mint : e.trigger == "defeat" ? red : blue,bold,64);
        GetWindowDrawList()->AddText(GetFont(),GetFontSize(),{std::round(top.x+44),std::round(top.y+26)},i == line ? white : muted,said.c_str(),nullptr,std::max(20.f,width));
        PopID();
    }
    EndChild();
}

void Studio::add_line(ImGuiID group) {
    auto& events = doc.current().events;
    auto next = events.empty() ? Dialogue{"start",doc.project.characters.front().id,{}} : reply(doc.project,doc.current(),line);
    doc.end_group();
    doc.before_change(group);
    line = events.empty() ? 0 : line+1;
    events.insert(events.begin()+line,std::move(next));
    added = doc.edition();
    added_line = line;
    reveal = true;
    writing = 1;
}

bool Studio::unwritten() const {
    const auto& events = doc.current().events;
    return added && added == doc.edition() && size_t(added_line) < events.size() && events[size_t(added_line)].text.empty();
}

void Studio::settle(bool here) {
    if (!added) return;
    const auto& c = doc.current();
    if (added != doc.edition()) { // changed since: it stays
        added = 0;
        return;
    }
    const bool on_it = page == Page::Dialogue && line == added_line;
    if (on_it && !here) return;
    added = 0;
    if (size_t(added_line) >= c.events.size() || !c.events[size_t(added_line)].text.empty()) return;
    if (line >= added_line) line = std::max(0,line-1);
    const int chapter = doc.chapter;
    doc.undo();
    doc.chapter = std::min(chapter,int(doc.project.chapters.size())-1);
}

// Enter writes line after line: each has the moment of the one before, and the last two speakers take turns.
bool Studio::line_text(Dialogue& event) {
    PushID("Text");
    caption("Text",text);
    auto value = event.text;
    const auto take = writing == 2 ? Caret::All : writing ? Caret::End : Caret::Keep;
    writing = 0;
    const auto typed = prose("##edit",value,90,true,take);
    const auto group = GetItemID();
    note("field/Text");
    PopID();
    if (typed.changed) {
        doc.before_change(group);
        event.text = std::move(value);
    }
    if (IsItemDeactivated() && take == Caret::Keep) doc.end_group();
    auto& c = doc.current();
    const bool blank = unwritten() && line == added_line;
    if (typed.turn) {
        const auto all = voices(c,line);
        const auto at = std::find(all.begin(),all.end(),event.speaker)-all.begin(), count = std::ptrdiff_t(all.size());
        if (count > 1 || (count && at == count)) {
            doc.before_change(group);
            recast(c,line,all[size_t(at == count ? (typed.turn > 0 ? 0 : count-1) : (at+typed.turn+count)%count)]);
        }
    }
    if (typed.undo) {
        ClearActiveID();
        doc.end_group();
        added = 0;
        history(false);
        return true;
    }
    if (typed.next && !blank) {
        add_line(group);
        return true;
    }
    if (typed.next || typed.back) { // an empty line ends the conversation, or goes away
        const int was = line;
        ClearActiveID();
        if (blank) settle(true);
        else {
            doc.end_group();
            doc.before_change();
            c.events.erase(c.events.begin()+line);
            drop_silent_moments(doc.project,doc.chapter);
            line = std::max(0,was-1);
        }
        if (typed.back && was > 0) writing = 1;
        return true;
    }
    wrap("Enter: next line, by the other speaker.  Tab: somebody else.  Shift + Enter: line break.",faint);
    return false;
}

void Studio::flag_boxes(const char* title, std::vector<string>& sets, const string& prefix) {
    if (doc.project.flags.empty()) return;
    caption(title);
    PushID(title);
    for (auto& id : doc.project.flags) {
        const auto at = std::find(sets.begin(),sets.end(),id);
        bool set = at != sets.end();
        PushID(id.c_str());
        const bool ticked = Checkbox("##set",&set);
        note(prefix+"/"+id);
        if (ticked) {
            const auto position = at-sets.begin();
            doc.before_change();
            if (set) sets.push_back(id);
            else sets.erase(sets.begin()+position);
        }
        SameLine();
        SetCursorPosY(GetCursorPosY()+5);
        caption(id,text);
        PopID();
    }
    PopID();
}

void Studio::member_boxes(const char* title, const string& prefix, std::vector<string>& people) {
    caption(title);
    PushID(title);
    for (auto& id : doc.project.army) {
        const auto at = std::find(people.begin(),people.end(),id);
        bool in = at != people.end();
        const bool ticked = Checkbox((name_of(doc.project.characters,id)+"##"+id).c_str(),&in);
        note(prefix+"/"+id);
        if (!ticked) continue;
        const auto position = at-people.begin();
        doc.before_change();
        if (in) people.push_back(id);
        else people.erase(people.begin()+position);
    }
    PopID();
}

// Where the campaign goes after this chapter. Without a way, or when none can be taken, to the next chapter of the list.
void Studio::ways_on() {
    auto& p = doc.project;
    auto& c = doc.current();
    std::vector<Record> later;
    for (size_t i = size_t(doc.chapter)+1; i < p.chapters.size(); ++i) later.push_back({p.chapters[i].id,p.chapters[i].name});
    if (!doc.army() || later.empty()) return;
    std::vector<Record> flags;
    for (auto& id : p.flags) flags.push_back({id,id});
    rule();
    section("What comes next");
    wrap(c.next.empty() ? "The next chapter of the list: "+later.front().name+"." :
         c.goes_on() ? "The first way that can be taken. If there is none: "+later.front().name+"." : "The first way that can be taken.",faint);
    int gone = -1, up = -1;
    for (size_t i = 0; i < c.next.size(); ++i) {
        auto& way = c.next[i];
        PushID(int(i));
        caption("Way "+to_string(i+1),text,bold);
        reference("Goes to",way.to,with("The ending",later));
        if (!flags.empty()) {
            reference("Only if set",way.flag,with("Always",flags));
            reference("Not if set",way.unless,with("No matter",flags));
        }
        edit("Question to the player",way.ask);
        if (way.ask.empty()) way.yes.clear(), way.no.clear();
        else {
            if (way.yes.empty() && way.no.empty()) way.yes = "Yes", way.no = "No";
            edit("Answer that goes there",way.yes);
            edit("Other answer",way.no);
        }
        if (TreeNode("More conditions")) {
            const auto prefix = "way"+to_string(i);
            number("Won in so many turns at most (0: no matter)",way.turns,0);
            flag_boxes("Flags counted",way.flags,prefix+"/flags");
            if (way.flags.empty()) way.most = 0;
            else number("So many of them set at most",way.most,0,int(way.flags.size())-1);
            member_boxes("Levels added up",prefix+"/levels",way.levels);
            if (way.levels.empty()) way.least = 0;
            else {
                way.least = std::max(1,way.least);
                number("At least",way.least,1);
            }
            member_boxes("Gained more levels since they joined",prefix+"/gained",way.gained);
            member_boxes("than these",prefix+"/above",way.above);
            TreePop();
        }
        note("way"+to_string(i)+"/more");
        BeginDisabled(i == 0);
        if (button("way up","",Icon::Up,32,Look::Normal,"Try this way earlier",32)) up = int(i);
        EndDisabled(); SameLine();
        if (button("remove way","",Icon::Bin,32,Look::Delete,"Remove this way",32)) gone = int(i);
        PopID();
    }
    if (up > 0) {
        doc.before_change();
        std::swap(c.next[size_t(up)],c.next[size_t(up)-1]);
    }
    if (gone >= 0) {
        doc.before_change();
        c.next.erase(c.next.begin()+gone);
    }
    if (button("add way","Add a way",Icon::Plus,-1)) { // the player decides, until something else does
        doc.before_change();
        campaign::Way way;
        way.to = later[later.size() > 1].id;
        way.ask = "Go to "+later[later.size() > 1].name+"?";
        way.yes = "Yes", way.no = "No";
        c.next.push_back(std::move(way));
    }
    const bool leaving = TreeNode("Who leaves the army");
    note("depart");
    if (leaving) {
        wrap("For good, after the victory, with the items they carry. No later chapter can use them.",faint);
        member_boxes("Leave after this chapter","depart",c.departs);
        TreePop();
    }
}

void Studio::door_boxes(std::vector<Tile>& opens) {
    bool first = true;
    for (auto& place : doc.current().places) {
        if (place.kind != "door") continue;
        if (first) caption("Doors opened after the lines");
        first = false;
        const auto at = std::find_if(opens.begin(),opens.end(),[&](Tile t) { return same(t,place.position); });
        bool open = at != opens.end();
        const auto name = "Door at "+coord(place.position);
        const bool ticked = Checkbox(name.c_str(),&open);
        note("opens/"+coord(place.position));
        if (!ticked) continue;
        const auto position = at-opens.begin();
        doc.before_change();
        if (open) opens.push_back(place.position);
        else opens.erase(opens.begin()+position);
    }
}

// Who else joins in a talk: any unit of another side with a character of its own.
void Studio::also_boxes(int index) {
    auto& c = doc.current();
    auto& m = c.moments[size_t(index)];
    bool first = true;
    for (auto& u : c.units) {
        if (u.side == "player" || u.id == m.with || !singular(c,u)) continue;
        if (first) caption("Join with it");
        first = false;
        bool with = m.recruits(u.id);
        PushID(u.id.c_str());
        const bool ticked = Checkbox(unit_name(doc.project,u).c_str(),&with);
        PopID();
        note("also/"+u.id);
        if (!ticked) continue;
        auto next = doc.project;
        if (auto why = set_also(next,doc.chapter,index,u.id,with); !why.empty()) return fail(why);
        doc.before_change();
        const auto id = u.id; // of a unit that the change below may touch
        set_also(doc.project,doc.chapter,index,id,with);
        return;
    }
}

void Studio::moment_fields(int index) {
    auto& c = doc.current();
    prop("When");
    auto kind = c.moments[size_t(index)].kind;
    if (combo("moment",kind,moments)) {
        auto next = c;
        if (auto why = set_moment(next,index,kind,selected); !why.empty()) return fail(why);
        doc.before_change();
        const bool joined = c.moments[size_t(index)].joins;
        c.moments = std::move(next.moments); // only these: the panel holds a line of the dialogue
        if (joined) set_joins(doc.project,doc.chapter,index,false);
    }
    auto& m = c.moments[size_t(index)];
    if (m.kind == "turn") {
        number("Turn of the moment",m.turn,1,campaign::last_turn);
        wrap("As the player's phase starts, after the units that arrive.",faint);
        return;
    }
    if (m.kind == "area") {
        const int columns = int(c.map.front().size()), lines = int(c.map.size());
        number("Left",m.position.x,0,columns-m.width);
        number("Top",m.position.y,0,lines-m.height);
        number("Columns",m.width,1,columns-m.position.x);
        number("Rows",m.height,1,lines-m.position.y);
        wrap("Once, when a player unit ends its move here.",faint);
        reference("Gives",m.item,with("Nothing",records(doc.project.items)));
        if (m.item.empty()) m.chance = 0;
        else {
            number("Chance to find it",m.chance,0,99);
            wrap(m.chance ? "In percent, each time. Who can steal always finds it. Nothing says that it is there." : "0: whoever comes first gets it.",faint);
        }
        return;
    }
    std::vector<Record> players, foes, others, all;
    for (auto& u : c.units) {
        if (!singular(c,u)) continue;
        if (u.side == "player" || (m.kind == "talk" && c.recruits(u.id) && !m.recruits(u.id))) players.push_back({u.id,unit_label(doc.project,c,u)});
        if (u.side == "enemy") foes.push_back({u.id,unit_label(doc.project,c,u)});
        all.push_back({u.id,unit_label(doc.project,c,u)});
        if (u.id != m.unit) others.push_back({u.id,unit_label(doc.project,c,u)});
    }
    if (m.kind == "arrival") {
        std::vector<Record> coming;
        for (auto& u : c.units) if (!u.character.empty() && c.late(u)) coming.push_back({u.id,unit_label(doc.project,c,u)});
        reference("Who arrives",m.unit,coming);
        wrap("Once the unit stands on the map, at its turn or with the visit that brings it.",faint);
    } else if (m.kind == "talk") {
        reference("Who talks",m.unit,players);
        const auto was = m.with;
        reference("To whom",m.with,others);
        if (m.joins && m.with != was) set_joins(doc.project,doc.chapter,index,false); // within the change above
        const int other = find_id(c.units,m.with);
        if (other >= 0 && c.units[size_t(other)].side != "player") {
            bool joins = m.joins;
            const bool toggled = Checkbox("Joins the army after it",&joins);
            note("joins");
            if (toggled) {
                auto next = doc.project;
                if (auto why = set_joins(next,doc.chapter,index,joins); !why.empty()) return fail(why);
                doc.before_change();
                set_joins(doc.project,doc.chapter,index,joins);
            }
            if (m.joins) also_boxes(index);
        }
        wrap(m.joins ? "Once. The unit chooses Talk next to the other, who then fights for the player and keeps its items. Nobody has to: without the talk it never joins, and its place in later chapters is free." :
             "Once. The unit chooses Talk next to the other. Between two player units, either may start.",faint);
    } else if (m.kind == "death") {
        reference("Who falls",m.unit,all);
        wrap("After the fight, while the unit is still there. A boss speaks before the chapter ends.",faint);
    } else {
        reference("Enemy",m.unit,foes);
        players.insert(players.begin(),{"","Anybody else"});
        reference("Against",m.with,players);
        wrap("Once, before a fight between them, whoever attacks.",faint);
    }
}

// A line in which units walk. The panel for the one that speaks is below.
void Studio::walk_fields() {
    auto& c = doc.current();
    auto& event = c.events[size_t(line)];
    prop("Does");
    string does = "walk";
    if (combo("does",does,{{"walk","Units walk"},{"","Speaks"}})) {
        doc.before_change();
        event.walks.clear();
        event.speaker = doc.project.characters.front().id;
        event.text = "New dialogue";
        return;
    }
    std::vector<Record> units;
    for (auto& u : c.units) if (singular(c,u)) units.push_back({u.id,unit_label(doc.project,c,u)});
    int gone = -1;
    for (int i = 0; i < int(event.walks.size()); ++i) {
        auto& walk = event.walks[size_t(i)];
        const string n = event.walks.size() > 1 ? " "+to_string(i+1) : "";
        rule();
        reference(("Who walks"+n).c_str(),walk.unit,units);
        number(("To X"+n).c_str(),walk.to.x,0,int(c.map.front().size())-1);
        number(("To Y"+n).c_str(),walk.to.y,0,int(c.map.size())-1);
        PushID(i);
        bool leaves = walk.leave;
        const bool ticked = Checkbox("Leaves the map there",&leaves);
        note("walk leaves"+n);
        if (ticked) {
            doc.before_change();
            walk.leave = leaves;
        }
        if (event.walks.size() > 1 && button("remove walk","Remove",Icon::Bin,-1,Look::Delete)) gone = i;
        PopID();
    }
    if (gone >= 0) {
        doc.before_change();
        event.walks.erase(event.walks.begin()+gone);
    }
    gap(4);
    if (button("add walk","Another unit",Icon::Plus,-1,Look::Normal,"It walks at the same time")) {
        auto next = c;
        if (auto why = add_walk(next,line,selected); !why.empty()) return fail(why);
        doc.before_change();
        event.walks = std::move(next.events[size_t(line)].walks);
    }
    wrap("They set out together, and the next line waits for all of them. Two lines: one after the other.",faint);
}

void Studio::world_fields(Dialogue& event, bool mapped) {
    constexpr int farthest = 4096; // the build knows the size of the picture and says when a place is outside
    prop("World map");
    if (event.map == campaign::disc_map) {
        wrap("The map of the disc, 1024 x 760. The lines from here on play on it.",faint);
        if (button("no world map","No world map here",Icon::Cross,-1,Look::Flat)) {
            doc.before_change();
            event.map.clear();
        }
    } else {
        if (picture_field(Table::Characters,doc.current().id,event.map,"world map","With one, the lines from here on play on it, with a camera, marks and routes.",line))
            wrap("Up to 1024 x 1024 in the game. A campaign has room for 2 of its own.",faint);
        else if (button("disc map","Use the map of the disc",Icon::Map,-1,Look::Flat)) {
            doc.before_change();
            event.map = campaign::disc_map;
        }
    }
    if (!mapped && !event.on_map()) return;
    string does = event.view ? "here" : "";
    prop("Camera");
    if (combo("camera",does,{{"",event.map.empty() ? "As before" : "The whole map"},{"here","Shows a place"}})) {
        doc.before_change();
        if (does.empty()) event.view.reset();
        else event.view = campaign::View{{240,160},160};
    }
    if (event.view) {
        number("View X",event.view->at.x,0,farthest);
        number("View Y",event.view->at.y,0,farthest);
        number("View height",event.view->height,1,farthest);
        wrap("In pixels of the picture: what stands in the middle, and how much shows from top to bottom.",faint);
    }
    does = event.marks ? "here" : "";
    prop("Marks");
    if (combo("marks",does,{{"","As before"},{"here","These"}})) {
        doc.before_change();
        if (does.empty()) event.marks.reset();
        else event.marks.emplace();
    }
    int gone = -1;
    if (event.marks) {
        auto& marks = *event.marks;
        for (int i = 0; i < int(marks.size()); ++i) {
            const string n = " "+to_string(i+1);
            rule();
            number(("Mark X"+n).c_str(),marks[size_t(i)].at.x,0,farthest);
            number(("Mark Y"+n).c_str(),marks[size_t(i)].at.y,0,farthest);
            reference(("Mark color"+n).c_str(),marks[size_t(i)].color,tints(int(std::size(campaign::map_colors))));
            if (button(("remove mark"+n).c_str(),"Remove",Icon::Bin,-1,Look::Delete)) gone = i;
        }
        if (gone >= 0) {
            doc.before_change();
            marks.erase(marks.begin()+gone);
        }
        if (marks.size() < size_t(campaign::most_marks) && button("add mark","Add a mark",Icon::Plus,-1,Look::Normal,"A light on the map. It stays until a line has other marks")) {
            doc.before_change();
            marks.push_back({event.view ? event.view->at : Tile{240,160},campaign::map_colors[0]});
        }
        if (marks.empty()) wrap("Puts out all marks.",faint);
    }
    prop("Route");
    if (!event.route) {
        if (button("add route","Draw a route",Icon::Plus,-1,Look::Normal,"An arrow that grows from point to point, and stays")) {
            const Tile from = event.view ? event.view->at : Tile{240,160};
            doc.before_change();
            event.route = campaign::Route{{from,{from.x+60,from.y}},campaign::map_colors[0]};
        }
        return;
    }
    reference("Route color",event.route->color,tints(campaign::route_colors));
    auto& points = event.route->points;
    gone = -1;
    for (int i = 0; i < int(points.size()); ++i) {
        const string n = " "+to_string(i+1);
        number(("Point X"+n).c_str(),points[size_t(i)].x,0,farthest);
        number(("Point Y"+n).c_str(),points[size_t(i)].y,0,farthest);
        if (points.size() > 2 && button(("remove point"+n).c_str(),"Remove",Icon::Bin,-1,Look::Delete)) gone = i;
    }
    if (gone >= 0) {
        doc.before_change();
        points.erase(points.begin()+gone);
    }
    if (points.size() < campaign::most_points && button("add point","Add a point",Icon::Plus,-1,Look::Normal)) {
        doc.before_change();
        points.push_back({points.back().x+30,points.back().y});
    }
    if (button("no route","No route here",Icon::Cross,-1,Look::Flat)) {
        doc.before_change();
        event.route.reset();
    }
}

void Studio::event_properties() {
    auto& c = doc.current();
    heading("Dialogue");
    if (c.events.empty()) return wrap("Select Add line to write a dialogue.");
    line = std::clamp(line,0,int(c.events.size())-1);
    auto& event = c.events[line];
    auto when = triggers;
    if (doc.army()) {
        when.insert(when.begin(),{"intro","Opening scene, before the map"});
        when.push_back({"outro","Closing scene, after the victory"});
    }
    for (auto& m : c.moments) when.push_back({m.id,moment_name(m)+"   "+m.id});
    reference("Trigger",event.trigger,when);
    drop_silent_moments(doc.project,doc.chapter); // within the change above
    if (doc.army()) {
        if (const int at = moment_of(c,event.trigger); at >= 0) {
            moment_fields(at);
            flag_boxes("Flags set after the lines",c.moments[size_t(at)].sets);
            door_boxes(c.moments[size_t(at)].opens);
        }
        else if (button("new moment","During the chapter...",Icon::Plus,-1,Look::Normal,"This line plays at a turn, in an area, in a talk, before a fight or as a unit falls")) {
            doc.before_change();
            add_moment(c,line);
        }
    }
    const auto back = doc.army() ? behind(c,line) : Behind::Nothing;
    const bool scene = back != Behind::Nothing;
    if (!event.walks.empty()) walk_fields();
    else {
        reference("Speaker",event.speaker,scene ? with("Nobody",records(doc.project.characters)) : records(doc.project.characters));
        // A field that no longer applies stays in sight while it is set: the project says what is wrong, and here it goes away.
        const bool stage = scene && back != Behind::Illustration; // for portraits
        const bool leaves = (stage && !event.speaker.empty()) || event.leave, on_map = doc.army() && !scene && !campaign::scene_only(event.trigger);
        if (leaves || on_map) {
            prop("Does");
            string does = event.leave ? "leave" : "";
            std::vector<Record> choices{{"",scene ? "Speaks or comes in" : "Speaks"}};
            if (leaves) choices.push_back({"leave","Leaves the scene"});
            if (on_map) choices.push_back({"walk","Units walk"});
            if (combo("does",does,choices)) {
                auto next = c;
                if (does == "walk")
                    if (auto why = add_walk(next,line,selected); !why.empty()) return fail(why);
                doc.before_change();
                event.leave = does == "leave";
                if (!does.empty()) for (auto* field : {&event.text,&event.side,&event.mood,&event.eyes}) field->clear();
                if (does == "walk") {
                    event.speaker.clear();
                    event.walks = std::move(next.events[size_t(line)].walks);
                    return;
                }
            }
        }
        const bool looks = !event.mood.empty() || !event.eyes.empty();
        if (doc.army() && !event.leave && ((!event.speaker.empty() && back != Behind::Illustration) || !event.side.empty() || looks)) {
            reference("Portrait",event.side,scene ? scene_portraits : portraits);
            if (!event.side.empty() && !scene) wrap("Lines with a portrait make one conversation.",faint);
            if ((scene && back != Behind::Map) || (!scene && !event.side.empty()) || looks) {
                reference("Expression",event.mood,{{"","Usual"},{"smile","Smile"}});
                reference("Eyes",event.eyes,{{"","Open"},{"half","Half open"},{"closed","Closed"}});
            }
        }
        if (!event.leave && line_text(event)) return;
        if (doc.army()) {
            if (campaign::scene_only(event.trigger) || !event.map.empty() || event.on_map()) world_fields(event,back == Behind::Map);
            prop("Background");
            if (picture_field(Table::Characters,c.id,event.background,"background","With one, the lines from here on play in front of it, with large portraits.",line))
                wrap(event.background == campaign::dark ? "Lines that nobody says need no portrait here." :
                     "608 x 296 is the size in the game. Another size fills the frame, and what does not fit is cut off.",faint);
            else if (event.background.empty() && button("black screen","Black screen",Icon::Plus,-1,Look::Flat,"The lines from here on play in front of black")) {
                doc.before_change();
                event.background = campaign::dark;
            }
            prop("Illustration");
            if (picture_field(Table::Characters,c.id,event.illustration,"illustration","With one, the lines from here on play over a picture of the whole screen, without portraits.",line))
                wrap("608 x 448 is the size in the game. Another size is made to fit on black, and nothing is cut off.",faint);
            if ((event.opens() && campaign::scene_only(event.trigger)) || !event.music.empty()) {
                std::vector<Record> choices{{"","As before"}};
                choices.insert(choices.end(),catalog.music.begin(),catalog.music.end());
                if (!event.music.empty() && find_id(choices,event.music) < 0) choices.push_back({event.music,event.music});
                reference("Music from here",event.music,choices);
            }
        }
    }
    if (!doc.project.flags.empty()) {
        std::vector<Record> shown = {{"","Always"}};
        for (auto& id : doc.project.flags) shown.push_back({id,"If "+id});
        reference("Shown",event.flag,shown);
        shown.front().name = "Never";
        reference("Hidden",event.unless,shown);
    }
    rule();
    reorder(doc,c.events,line);
    SameLine();
    if (button("remove","",Icon::Bin,32,Look::Delete,"Remove this line",32)) {
        doc.before_change();
        c.events.erase(c.events.begin()+line);
        drop_silent_moments(doc.project,doc.chapter);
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
    auto top = GetCursorScreenPos();
    label(top+ImVec2(0,4),tables[tab],white,brand);
    SetCursorPosX(GetCursorPosX()+space()-102);
    if (button("add entry","Add entry",Icon::Plus,102)) return add_record(table);
    rule();
    auto list = entries(p,table);
    if (list.empty()) return wrap("The item list is empty. Add an entry to make it available in unit inventories.");
    record = std::clamp(record,0,int(list.size())-1);
    SetNextItemWidth(std::min(space()-32,320.f));
    InputTextWithHint("##find","Filter by name or ID",&filter);
    note("filter");
    SameLine();
    if (button("clear","",Icon::Cross,26,Look::Flat,"Clear filter",GetFrameHeight())) filter.clear();
    auto matches = [&](const string& value) {
        auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? c-'A'+'a' : int(c); };
        return filter.empty() || std::search(value.begin(),value.end(),filter.begin(),filter.end(),
            [&](char a, char b){ return lower(a) == lower(b); }) != value.end();
    };
    bool any = false;
    BeginChild("records");
    PushStyleVar(ImGuiStyleVar_ItemSpacing,{0,1});
    for (int i=0; i<int(list.size()); ++i) {
        const auto& entry = list[i];
        if (!matches(entry.name) && !matches(entry.id)) continue;
        any = true;
        PushID(i);
        top = GetCursorScreenPos();
        if (row("entry",28,record == i)) record = i;
        note("entry/"+entry.id);
        if (reveal && i == record) { SetScrollHereY(); reveal = false; }
        string meta;
        if (table == Table::Terrain) ground(top+ImVec2(6,5),18,entry.id);
        else icon(symbols[tab],top+ImVec2(15,14),record == i ? white : muted,15);
        switch (table) {
        case Table::Characters:
            meta = name_of(p.classes,p.characters[i].class_id)+"   ·   "+to_string(p.characters[i].hp)+" HP";
            break;
        case Table::Classes: meta = to_string(p.classes[i].move)+" move"; break;
        case Table::Items: meta = to_string(p.items[i].uses)+" uses"; break;
        case Table::Terrain: break;
        }
        const Color quiet = record == i ? white : muted;
        label(top+ImVec2(34,7),entry.name,record == i ? white : text,bold,space()*.38f-38);
        label(top+ImVec2(space()*.38f,7),entry.id,quiet,nullptr,space()*.26f);
        label(top+ImVec2(space()*.65f,7),meta,quiet,nullptr,space()*.34f);
        PopID();
    }
    PopStyleVar();
    if (!any) wrap("No matching entries.");
    EndChild();
}

void Studio::base_record(string& base, const char* prefix) {
    edit("Copies",base);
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

// True when there is a picture and it can be described.
bool Studio::picture_field(Table of, const string& id, string& path, const char* name, const char* without, int scene) {
    const bool kept = !doc.root().empty() && !doc.example;
    const bool black = scene >= 0 && path == campaign::dark;
    BeginDisabled(!kept);
    if (button(name,path.empty() ? "Choose a PNG..." : black ? "Black screen" : path.c_str(),Icon::Folder,-1)) {
        sitter = {of,id};
        limb = nullptr;
        backed = scene;
        if (scene >= 0)
            for (auto field : {&Dialogue::background,&Dialogue::illustration,&Dialogue::map})
                if (&path == &(doc.current().events[size_t(scene)].*field)) backing = field;
        requested = Picker::Picture;
    }
    EndDisabled();
    if (path.empty()) {
        wrap(kept ? without : "Save the project first: it keeps a copy of the picture.",faint);
        return false;
    }
    const auto folder = (doc.root() / "art").u8string();
    const auto shown = gallery.look({Gallery::Subject::File,string(folder.begin(),folder.end()),path});
    if (black || string(name) == "portrait") {} // face_view shows that one
    else if (shown.state == Gallery::Ready) {
        constexpr float page = Gallery::page_size, cell = Gallery::size;
        const ImVec2 from{(shown.column*cell+.5f)/page,(shown.row*cell+.5f)/page}, at = GetCursorScreenPos();
        GetWindowDrawList()->AddRectFilled(at,at+ImVec2(cell,cell),raised,3);
        Image(ImTextureID(gallery.texture(shown.page)),{cell,cell},from,from+ImVec2(1,1)*((cell-1)/page));
    } else if (shown.state == Gallery::Missing && !preview.files.empty()) wrap("This picture cannot be shown.",gold);
    const string away = string("No ")+name+" here";
    if (button(("no "+string(name)).c_str(),scene >= 0 ? away.c_str() : of == Table::Items ? "Use the icon of the copy" : "Use the face of the copy",Icon::Cross,-1,Look::Flat)) {
        doc.before_change();
        path.clear();
    }
    return true;
}

void Studio::icon_field(Item& item) {
    prop("Icon");
    if (picture_field(Table::Items,item.id,item.icon,"icon","Without one, the icon of the disc's item this one copies."))
        wrap("24 x 24 is the size in the game. Another size is made to fit, in the middle. Clear parts stay clear. All icons of the game share 256 colors, so shades may change a little.",faint);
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
            const bool enlist = Checkbox("Member of the army",&lasts);
            note("member");
            if (enlist) {
                doc.before_change();
                if (lasts) p.army.push_back(id);
                else p.army.erase(std::remove(p.army.begin(),p.army.end(),id),p.army.end());
            }
            EndDisabled();
            wrap(stands ? "A player unit needs this member." : against ? "Another side uses this character." :
                 "The level, items and death of a member last through the campaign.",faint);
            base_record(p.characters[record].base,"PID_");
            portrait_field(p.characters[record]);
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
        {
            auto& item = p.items[record];
            const int uses = item.uses;
            number("Initial uses",item.uses);
            if (item.price) item.price = price_of(*item.price/uses,item.uses); // the same for each use
            if (doc.army()) price_field(item);
        }
        if (doc.army()) { base_record(p.items[record].base,"IID_"); icon_field(p.items[record]); item_values(p.items[record]); break; }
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
        if (doc.army()) terrain_values(p.terrain[record]);
        break;
    }
    rule();
    section("Used by");
    auto uses = references(p,table,entry.id);
    if (uses.empty()) wrap("Unused");
    for (auto& link : uses) {
        auto pos = GetCursorScreenPos();
        if (row(link.path.c_str(),22,false)) return jump(link.path);
        label(pos+ImVec2(4,4),link.label,muted,nullptr,space()-24);
        icon(Icon::Right,pos+ImVec2(space()-10,11),muted,11);
        tip(link.path);
    }
    rule();
    bool only = !uses.empty() && list.size() == 1;
    if (button("duplicate","Duplicate entry",Icon::Copy,-1,Look::Normal,"Adds a copy with an ID of its own")) {
        doc.before_change();
        duplicate(p,table,record);
        database(table,record+1);
        reveal = true;
        return;
    }
    BeginDisabled(only);
    if (button("remove","Delete entry",Icon::Bin,-1,Look::Delete)) {
        dialog = Dialog::Remove;
        replacement.clear();
    }
    EndDisabled();
    if (only) wrap("Add a replacement before deleting the last referenced entry.",faint);
}

void Studio::project_properties() {
    BeginChild("settings",{std::min(space(),620.f),0});
    [&] {
    heading("Campaign settings");
    edit("Display name",doc.project.name);
    id_button(Id::Project,doc.project.id);
    number("Revision",doc.project.revision);
    wrap("Keep the ID stable after release. Increase the revision when publishing new content.",faint);
    if (doc.army()) {
        auto& p = doc.project;
        number("Gold",p.gold,0,campaign::most_gold);
        bool by_item = p.promotion_by_item;
        const bool changed = Checkbox("Promotion only by an item",&by_item);
        note("promotion");
        if (changed) doc.before_change(), p.promotion_by_item = by_item;
        wrap("What the army has at the start of the first chapter. It spends it in an armory or a vendor on a map.",faint);
        rule();
        section("Army");
        for (auto& id : p.army) caption(name_of(p.characters,id)+"   ·   "+id,text);
        wrap("Add or remove a member in Database, under Characters.",faint);
        rule();
        section("Story flags");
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
    section("Working folder");
    if (doc.example) wrap("The bundled example stays unchanged. Save a copy under a new name to work on your own version.");
    else if (doc.root().empty()) wrap("This campaign has not been saved yet.");
    else {
        const auto path = doc.root().u8string();
        wrap(string(path.begin(),path.end()),text);
    }
    if (button("copy","Save as",Icon::Save)) save(true);
    SameLine();
    if (button("check","Project checks",Icon::Check)) show_checks();
    if (!doc.army()) return;
    rule();
    section("Package");
    wrap("One ZIP to share. Players install it from the launcher and play it with their own disc.",faint);
    if (button("make package","Make package",Icon::Box)) package();
    }();
    EndChild();
}

void Studio::id_button(Id kind, const string& current) {
    prop("ID");
    label(GetCursorScreenPos()+ImVec2(2,GetStyle().FramePadding.y),current,muted,nullptr,space()-68);
    SetCursorPosX(GetCursorPosX()+space()-62);
    if (button("rename","Rename",Icon::None,62,Look::Flat,"Rename this ID and all its references",GetFrameHeight())) {
        draft = current; id_kind = kind; error.clear(); dialog = Dialog::Rename;
    }
    note("rename/"+current);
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
        auto& id = c.units[occupant(c,selected,foremost)].id;
        foremost = draft;
        if (c.lose_if_lost == id) c.lose_if_lost = draft;
        if (c.reach && c.reach->unit == id) c.reach->unit = draft;
        if (c.boss == id) c.boss = draft;
        std::replace(c.also_lost.begin(),c.also_lost.end(),string(id),draft);
        for (auto& m : c.moments) {
            if (m.unit == id) m.unit = draft;
            if (m.with == id) m.with = draft;
            std::replace(m.also.begin(),m.also.end(),string(id),draft);
        }
        for (auto& e : c.events) for (auto& w : e.walks) if (w.unit == id) w.unit = draft;
        for (auto& place : c.places) if (place.unit == id) place.unit = draft;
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
    SetNextWindowPos(GetIO().DisplaySize*.5f,ImGuiCond_Always,{.5f,.5f});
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
    } else if (dialog == Dialog::Outside) {
        heading("The project changed on disk");
        const auto files = doc.outside();
        string names;
        for (size_t i = 0; i < files.size() && i < 4; ++i) names += (i ? ", " : "")+files[i];
        if (files.size() > 4) names += " and "+to_string(files.size()-4)+" more";
        if (!names.empty()) wrap("Another program has written "+names+".",text);
        if (doc.dirty()) wrap("Your own changes here are not saved. Reload takes what is on disk, and Undo then brings yours back. Keep mine replaces those files at the next save.");
        else wrap("Reload takes what is on disk. Keep mine replaces those files at the next save.");
        if (!error.empty()) wrap("The project on disk cannot be read: "+error,red);
        gap(9);
        if (button("reload","Reload",Icon::Redo,0,Look::Primary)) {
            error = reload();
            if (error.empty()) dialog = Dialog::None;
        }
        SameLine();
        if (button("keep mine","Keep mine",Icon::Check)) {
            doc.overrule();
            dialog = Dialog::None;
            if (saving) save(false);
        }
        SameLine();
        if (button("copy mine","Save a copy",Icon::Copy)) {
            dialog = Dialog::None;
            save(true);
        }
        SameLine();
        if (button("cancel","Later",Icon::None,0,Look::Flat)) dialog = Dialog::None;
    } else {
        if (dialog == Dialog::Packed) {
            heading("Package ready");
            wrap(draft,mint);
            wrap(parcel->project.name+", revision "+to_string(parcel->project.revision)+". It holds the files of your project only, no data of your disc.");
            if (doc.dirty()) wrap("It has your latest changes, which the project itself has not saved yet.",gold);
            wrap("To play it, install the ZIP from the launcher. Increase the revision in Project settings before you share a changed version.");
        } else if (dialog == Dialog::Help) {
            heading("Controls");
            wrap("The outliner opens every chapter, its dialogue and the database, each in a tab. Goal has the title, size, objectives, order and duplication.");
            rule();
            wrap("1   Select      2   Paint      3   Place      4   Goal      5   Height      6   Scenery",text);
            wrap("Drag a unit to move it. Right-click a tile to sample it. Scroll to zoom and drag with the middle button to pan.");
            wrap("WASD moves the map cursor. F applies the current tool. In Select, target an empty tile to move the selected unit.");
            wrap("Ctrl or Cmd with N, O or S creates, opens or saves. Shift + S with that modifier saves a copy. Z undoes, Shift + Z redoes.");
            wrap("In the text of a dialogue, Enter writes the next line, by the other speaker, and Tab gives it to somebody else. Shift + Enter breaks the line. Enter in an empty line ends.");
            wrap("F5 starts or stops Radiant Dawn. Arrows move the cursor, Enter confirms, X goes back and R restarts the chapter. In Scene and Layout the same tools edit the map. In Scene, G shows the grid under the picture. Drag the tab of a panel to move it; Reset layout, in the Window menu, puts all of them back.");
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
