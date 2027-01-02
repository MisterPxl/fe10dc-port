// The Database page in format 2: the numbers, weapon ranks and skills a record changes in the one it copies.
// docs/formats/campaign.md, "Database".
#include "ui.hpp"

namespace fe10::editor {
using namespace ui;
namespace {
const std::vector<string> starting(std::begin(stat_names)+1,std::end(stat_names)); // HP has a field of its own
const std::vector<string> grown(stat_names,stat_names+grown_stats);

string upper(string s) {
    for (char& c : s) c = char(std::toupper((unsigned char)c));
    return s;
}
string word(string s) {
    s[0] = char(std::toupper((unsigned char)s[0]));
    return s;
}
int order(const string& rank) {
    return int(std::find(std::begin(weapon_ranks),std::end(weapon_ranks),rank)-std::begin(weapon_ranks));
}
const Values* find(const rd::Catalog& disc, const string& id) {
    auto found = disc.values.find(id);
    return found == disc.values.end() ? nullptr : &found->second;
}
// The disc's classes that fight with a weapon type, and whose look another class can take.
std::vector<Record> fighters(const rd::Catalog& disc, const char* type) {
    std::vector<Record> list;
    for (auto& job : disc.jobs)
        if (auto* values = find(disc,job.id); !job.transforms && job.claws.empty() && values && values->ranks.count(type))
            list.push_back({job.id,job.name+"   "+job.id.substr(4)});
    return list;
}
// The title of a group, with a button to go back to the copy.
bool restore(const char* id, const char* name, bool changed) {
    gap(2);
    const auto top = GetCursorScreenPos();
    label(top+ImVec2(0,8),name,faint,small);
    if (!changed) return Dummy({1,26}), false;
    SetCursorPosX(GetCursorPosX()+space()-104);
    const bool back = button(id,"As the copy",Icon::None,104,Look::Flat,"Take the values of the copied record again",26);
    note(string("restore/")+name);
    return back;
}
} // namespace

// One number that may be absent. True after a change.
bool Studio::value_field(const char* name, std::optional<int>& value, const string& copied, int minimum, int limit) {
    PushID(name);
    label(GetCursorScreenPos(),name,value ? text : muted,small,space());
    Dummy({1,small->FontSize});
    SetNextItemWidth(-1);
    auto typed = value ? to_string(*value) : string{};
    const bool changed = InputTextWithHint("##value",copied.c_str(),&typed,ImGuiInputTextFlags_CharsDecimal);
    if (changed) {
        doc.before_change(GetItemID());
        value.reset();
        if (typed.find_first_of("0123456789") != string::npos)
            value = int(std::clamp(std::strtol(typed.c_str(),nullptr,10),long(minimum),long(limit)));
    }
    if (IsItemDeactivated()) doc.end_group();
    note(string("field/")+name);
    PopID();
    return changed;
}

void Studio::value_grid(const char* name, std::map<string,int>& own, const std::vector<string>& names,
                        const std::map<string,int>& copied, int limit) {
    PushID(name);
    if (restore("restore",name,!own.empty())) {
        doc.before_change();
        own.clear();
    }
    if (BeginTable("values",4,ImGuiTableFlags_SizingStretchSame)) {
        for (auto& key : names) {
            TableNextColumn();
            auto mine = own.find(key);
            auto theirs = copied.find(key);
            std::optional<int> value;
            if (mine != own.end()) value = mine->second;
            if (value_field(upper(key).c_str(),value,theirs == copied.end() ? "copy" : to_string(theirs->second),0,limit)) {
                if (value) own[key] = *value;
                else own.erase(key);
            }
            note(string(name)+"/"+key);
        }
        EndTable();
    }
    PopID();
}

void Studio::skill_list(Values& own, const Values* copied) {
    const auto& disc = catalog;
    if (restore("skills","SKILLS",own.skills.has_value())) {
        doc.before_change();
        own.skills.reset();
    }
    auto list = own.skills ? *own.skills : copied && copied->skills ? *copied->skills : std::vector<string>{};
    bool changed = false;
    if (list.empty()) wrap(own.skills || copied ? "None" : "Those of the copy",faint);
    for (size_t i = 0; i < list.size() && !changed; ++i) {
        PushID(int(i));
        const auto top = GetCursorScreenPos();
        label(top+ImVec2(2,8),name_of(disc.skills,list[i]),own.skills ? text : muted,nullptr,space()-44);
        SetCursorPosX(GetCursorPosX()+space()-32);
        if (button("remove","",Icon::Cross,32,Look::Flat,"Remove this skill",32)) {
            list.erase(list.begin()+int(i));
            changed = true;
        } else note("skill/"+list[i]+"/remove");
        PopID();
    }
    SetNextItemWidth(-1);
    if (list.size() < 6 && !disc.skills.empty() && BeginCombo("##add skill","Add a skill",ImGuiComboFlags_HeightLarge)) {
        if (IsWindowAppearing()) { item_search.clear(); SetKeyboardFocusHere(); }
        SetNextItemWidth(-1);
        InputTextWithHint("##find skill","Search by name or ID",&item_search);
        for (auto& skill : disc.skills) {
            if (!matches(item_search,skill.name+" "+skill.id) || std::find(list.begin(),list.end(),skill.id) != list.end()) continue;
            PushID(skill.id.c_str());
            if (Selectable((skill.name+"   "+skill.id.substr(4)).c_str())) {
                list.push_back(skill.id);
                changed = true;
            }
            PopID();
            if (changed) break;
        }
        EndCombo();
    }
    if (changed) {
        doc.before_change();
        own.skills = std::move(list);
    }
}

void Studio::character_values(Character& who) {
    const auto& disc = catalog;
    const auto& role = doc.project.classes[size_t(find_id(doc.project.classes,who.class_id))];
    const auto *copied = find(disc,who.base), *job = find(disc,role.base);
    std::optional<int> level;
    if (who.own.level) level = who.own.level;
    if (value_field("Starting level",level,copied ? to_string(copied->level) : "copy",1,20)) who.own.level = level.value_or(0);

    auto cap = [&](const string& stat) {
        if (auto own = role.own.caps.find(stat); own != role.own.caps.end()) return own->second;
        if (job) if (auto found = job->caps.find(stat); found != job->caps.end()) return found->second;
        return 127;
    };
    std::map<string,int> start;
    if (copied && job)
        for (auto& [stat,more] : copied->stats)
            if (auto base = job->stats.find(stat); base != job->stats.end())
                start[stat] = std::clamp(base->second+more,0,cap(stat));
    value_grid("STARTING STATISTICS",who.own.stats,starting,start,127);
    for (auto& [stat,value] : who.own.stats)
        if (value > cap(stat)) wrap(upper(stat)+": "+role.name+" allows "+to_string(cap(stat))+" at most.",gold);
    value_grid("GROWTHS, IN PERCENT",who.own.growths,grown,copied ? copied->growths : std::map<string,int>{},255);

    // Up to the highest rank of the class. A type without a rank of the character starts at that of the class.
    const auto best = !role.own.ranks.empty() ? role.own.ranks : job ? job->ranks : who.own.ranks;
    if (restore("ranks","WEAPON RANKS",!who.own.ranks.empty())) {
        doc.before_change();
        who.own.ranks.clear();
    }
    if (best.empty()) wrap(job ? "This class uses no weapon." : "Those of the copy",faint);
    std::map<string,string> now = who.own.ranks;
    if (now.empty() && copied)
        for (auto& [type,rank] : copied->ranks)
            if (auto top = best.find(type); top != best.end()) now[type] = order(rank) < order(top->second) ? rank : top->second;
    for (const char* type : weapon_types) {
        const auto top = best.find(type);
        if (top == best.end() && !who.own.ranks.count(type)) continue;
        std::vector<Record> choices;
        if (now.size() > 1 || !now.count(type)) choices.push_back({"","That of the class"}); // the last type stays
        for (const char* rank : weapon_ranks) if (top != best.end() && order(rank) <= order(top->second)) choices.push_back({rank,rank});
        auto value = now.count(type) ? now[type] : string{};
        caption(word(type));
        if (combo((string("rank ")+type).c_str(),value,choices)) {
            doc.before_change();
            if (value.empty()) now.erase(type);
            else now[type] = value;
            who.own.ranks = now;
        }
    }
    skill_list(who.own,copied);
}

void Studio::class_values(Class& role) {
    const auto* copied = find(catalog,role.base);
    value_grid("HIGHEST STATISTICS",role.own.caps,grown,copied ? copied->caps : std::map<string,int>{},127);
    if (restore("ranks","HIGHEST WEAPON RANKS",!role.own.ranks.empty())) {
        doc.before_change();
        role.own.ranks.clear();
    }
    if (role.own.ranks.empty() && !role.looks.empty()) role.looks.clear(); // each one needs its rank
    auto now = !role.own.ranks.empty() || !copied ? role.own.ranks : copied->ranks;
    if (now.empty()) wrap(copied ? "The copied class uses no weapon." : "Those of the copy",faint);
    for (const char* type : weapon_types) {
        const auto top = now.find(type);
        const bool extra = copied && !copied->ranks.count(type);
        if (top == now.end() && (!copied || extra)) continue;
        std::vector<Record> choices;
        if (now.size() > 1 || top == now.end()) choices.push_back({"","Cannot use it"}); // the last type stays
        for (const char* rank : weapon_ranks) choices.push_back({rank,rank});
        auto value = top == now.end() ? string{} : top->second;
        caption(word(type));
        if (combo((string("rank ")+type).c_str(),value,choices)) {
            doc.before_change();
            role.own.ranks = now;
            if (value.empty()) role.own.ranks.erase(type), role.looks.erase(type);
            else role.own.ranks[type] = value;
        }
        if (value.empty() || !(extra || role.looks.count(type))) continue;
        auto look = role.looks.count(type) ? role.looks[type] : string{};
        caption(("Looks like, with "+string(type)).c_str());
        if (combo((string("look ")+type).c_str(),look,fighters(catalog,type))) {
            doc.before_change();
            role.looks[type] = look;
        }
    }
    std::vector<Record> more;
    if (copied) for (const char* type : weapon_types)
        if (!now.count(type) && !copied->ranks.count(type) && !fighters(catalog,type).empty()) more.push_back({type,word(type)});
    string added;
    if (!more.empty()) caption("Another weapon type");
    if (!more.empty() && combo("add type",added,more)) {
        doc.before_change();
        role.own.ranks = now;
        role.own.ranks[added] = "A";
        const auto like = fighters(catalog,added.c_str());
        // One that moves as far, so that a rider stays a rider when there is one.
        const auto* own = catalog.job(role.base);
        auto same = std::find_if(like.begin(),like.end(),[&](auto& r) {
            const auto* job = catalog.job(r.id);
            return own && job && job->move == own->move;
        });
        role.looks[added] = (same == like.end() ? like.front() : *same).id;
    }
    value_field("SIGHT IN THE FOG",role.own.sight,copied && copied->sight ? to_string(*copied->sight) : "copy",0,campaign::farthest_sight);
    skill_list(role.own,copied);
    std::vector<Record> next{{"",campaign::own_promotions(doc.project) ? "Nothing: the last of its line" : "As the copy"}};
    for (auto& c : doc.project.classes) if (&c != &role) next.push_back({c.id,c.name});
    reference("Promotes to",role.promotes,next);
    wrap("Once one class has a next one, the promotions of the disc no longer count: each class needs its own, or is the last.",faint);
    value_grid("GAINED ON PROMOTION TO IT",role.own.gains,grown,{},127);
}

void Studio::terrain_values(Terrain& t) {
    if (t.radiant.empty() && !t.changed()) return; // the tile stays as the scene has it
    if (t.radiant.empty()) wrap("Choose an RD terrain: these numbers change it.",gold);
    auto copied = catalog.terrain.find(t.radiant);
    const auto preset = copied == catalog.terrain.end() ? std::map<string,int>{} : copied->second;
    value_grid("BONUSES",t.own,{std::begin(terrain_numbers),std::end(terrain_numbers)},preset,100);
    wrap("Avoid, defense and resistance of a unit that stands here, and the HP it gets back at the start of its turn, "
         "in percent. Units that fly keep the bonuses of the preset.",faint);
    value_grid("COSTS OF MOVEMENT",t.costs,{std::begin(terrain_walkers),std::end(terrain_walkers)},preset,20);
    wrap("What a unit pays to enter, by the kind of its class. 0: it cannot enter.",faint);
    std::vector<Record> choices{{"","As the preset"}};
    for (auto& g : rd::grounds) if (*g.key && t.radiant == g.key) choices[0].name += " ("+string(rd::look_of(g.look).label)+")";
    for (auto& l : rd::looks) choices.push_back({l.key,l.label});
    reference("Ground texture",t.look,choices);
    wrap("What the ground looks like on a flat map. The rules stay the same.",faint);
    choices = {{"","As the preset"}};
    for (auto& g : rd::grounds)
        for (auto& f : rd::fights)
            if (*g.key && t.radiant == g.key && string(g.fight) == f.key) choices[0].name += " ("+string(f.label)+")";
    for (auto& f : rd::fights) choices.push_back({f.key,f.label});
    reference("Scene of a fight",t.fight,choices);
    wrap("Where the 3D battle takes place when somebody is attacked here.",faint);
}

void Studio::price_field(Item& item) {
    const auto* listed = catalog.item(item.base);
    std::optional<int> each;
    if (item.price) each = *item.price/item.uses;
    if (value_field("PRICE OF EACH USE",each,listed ? to_string(listed->price) : "copy",0,campaign::highest_price)) {
        if (each) item.price = price_of(*each,item.uses);
        else item.price.reset();
    }
    if (each || listed) caption("A shop asks "+to_string(price_of(each ? *each : listed->price,item.uses))+" G for all "+to_string(item.uses)+" uses.");
}

void Studio::item_values(Item& item) {
    const auto& disc = catalog;
    const auto* copied = find(disc,item.base);
    if (campaign::promotes_units(item) || !item.classes.empty()) {
        caption(item.classes.empty() ? "Promotes: every class that has a next one" : "Promotes only");
        for (auto& c : doc.project.classes) {
            const auto at = std::find(item.classes.begin(),item.classes.end(),c.id);
            bool on = at != item.classes.end();
            if (c.promotes.empty() && !on) continue;
            PushID(c.id.c_str());
            const bool ticked = Checkbox("##promotes",&on);
            note("promotes/"+c.id);
            if (ticked) {
                const auto position = at-item.classes.begin();
                doc.before_change();
                if (on) item.classes.push_back(c.id);
                else item.classes.erase(item.classes.begin()+position);
            }
            SameLine();
            SetCursorPosY(GetCursorPosY()+5);
            caption(c.name.c_str(),text);
            PopID();
        }
    }
    if (disc.item(item.base) && !copied) { // of the disc, and not a weapon
        if (item.own.weapon.empty() && item.own.rank.empty() && item.only.empty() && item.effective.empty() && !item.reaver && !item.magic && item.effect.empty()) return;
        wrap("The copied item is not a weapon: it cannot have these numbers.",gold);
    }
    value_grid("WEAPON",item.own.weapon,{std::begin(weapon_numbers),std::end(weapon_numbers)},
               copied ? copied->weapon : std::map<string,int>{},255);
    std::vector<Record> choices{{"","As the copy"+(copied && !copied->rank.empty() ? " ("+copied->rank+")" : string{})}};
    for (const char* rank : weapon_ranks) choices.push_back({rank,rank});
    reference("Rank to use it",item.own.rank,choices);
    std::vector<Record> owners{{"","As the copy"}};
    for (auto& who : doc.project.characters) owners.push_back({who.id,who.name});
    reference("Only for",item.only,owners);
    caption(item.effective.empty() ? "Effective against: as the copy" : "Effective against");
    for (const char* kind : effective_kinds) {
        const auto at = std::find(item.effective.begin(),item.effective.end(),kind);
        bool on = at != item.effective.end();
        PushID(kind);
        const bool ticked = Checkbox("##effective",&on);
        note(string("effective/")+kind);
        if (ticked) {
            const auto position = at-item.effective.begin();
            doc.before_change();
            if (on) item.effective.push_back(kind);
            else item.effective.erase(item.effective.begin()+position);
        }
        SameLine();
        SetCursorPosY(GetCursorPosY()+5);
        caption(kind,text);
        PopID();
    }
    const auto* listed = disc.item(item.base);
    if (item.base == "IID_SLEEP")
        reference("What it does",item.effect,{{"","As the copy"},{"enrages","The target attacks anybody"}});
    else if (item.base == "IID_RESCUE")
        reference("What it does",item.effect,{{"","As the copy"},{"warps","Sends an ally to a tile"}});
    else if (item.base == "IID_MSHIELD")
        reference("What it does",item.effect,{{"","As the copy"},{"raises-attack","Raises the attack"},{"raises-defense","Raises the defense"},{"raises-critical","Raises the critical rate"},{"raises-avoid","Raises the avoid"}});
    else if (!item.effect.empty() || (listed && rd::weapon_kind(listed->type) != "staff"))
        reference("Beside the damage",item.effect,{{"","As the copy"},{"drains","Gives the damage as HP"},{"pierces","Ignores the defense"},{"halves","Takes half of the HP"},{"backfires","May strike its user"}});
    if (item.effect == "enrages") wrap("For five turns the target obeys nobody: when its side has moved, it attacks somebody within reach, friend or foe.",faint);
    if (item.effect == "warps") wrap("An ally next to the user goes to a tile as far as half of the user's magic, and at least 5. The computer never uses it.",faint);
    if (campaign::raises(item.effect)) wrap("10 more for an ally next to the user, until the next phase of its side. Only for who has the skill Galdrar, which lets others act again.",faint);
    if (item.effect == "backfires") wrap("Once in about three hits, its user takes the damage and not the target. Less often with luck, and never from 31 on.",faint);
    const auto own_kind = listed ? rd::weapon_kind(listed->type) : string{};
    bool magic = item.magic;
    if (magic || own_kind == "sword" || own_kind == "lance" || own_kind == "axe" || own_kind == "bow" || own_kind == "knife") {
        const bool charmed = Checkbox("Strikes as magic",&magic);
        note("magic");
        if (charmed) {
            doc.before_change();
            item.magic = magic;
        }
        if (item.magic) wrap("Against the resistance, with half of the strength, and never a critical hit.",faint);
    }
    if (!item.reaver && listed && !rd::in_triangle(rd::weapon_kind(listed->type))) return;
    bool reaver = item.reaver;
    const bool turned = Checkbox("Turns the weapon triangle around",&reaver);
    note("reaver");
    if (turned) {
        doc.before_change();
        item.reaver = reaver;
    }
    if (item.reaver) wrap("It wins where it would lose, and loses where it would win. Against another such weapon nothing changes.",faint);
}
} // namespace fe10::editor
