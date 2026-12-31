#include "document.hpp"

#include <charconv>
#include <string_view>

namespace fe10::editor {
using std::to_string;

std::vector<Link> references(const Project& p, Table table, const string& id) {
    std::vector<Link> links;
    if (table == Table::Classes) {
        for (size_t i = 0; i < p.characters.size(); ++i)
            if (p.characters[i].class_id == id)
                links.push_back({p.characters[i].name,"database.json#/characters/"+to_string(i)});
        for (size_t i = 0; i < p.classes.size(); ++i)
            if (p.classes[i].promotes == id)
                links.push_back({p.classes[i].name,"database.json#/classes/"+to_string(i)});
        for (size_t i = 0; i < p.items.size(); ++i)
            if (std::find(p.items[i].classes.begin(),p.items[i].classes.end(),id) != p.items[i].classes.end())
                links.push_back({p.items[i].name,"database.json#/items/"+to_string(i)});
        return links;
    }
    if (table == Table::Characters)
        for (size_t i = 0; i < p.army.size(); ++i)
            if (p.army[i] == id) links.push_back({"The army","campaign.json#/army/"+to_string(i)});
    if (table == Table::Characters)
        for (size_t i = 0; i < p.items.size(); ++i)
            if (p.items[i].only == id) links.push_back({p.items[i].name,"database.json#/items/"+to_string(i)});
    for (auto& c : p.chapters) {
        auto path = "chapters/"+c.id+".json#/";
        auto label = c.name+"  ·  ";
        if (table == Table::Terrain) {
            size_t count = 0;
            string first;
            for (size_t y = 0; y < c.map.size(); ++y) {
                auto& row = c.map[y];
                for (size_t x = 0; x < row.size(); ++x) {
                    if (row[x] != id) continue;
                    if (++count == 1) first = path+"map/"+to_string(y)+"/"+to_string(x);
                }
            }
            for (size_t i = 0; i < c.places.size(); ++i)
                if (c.places[i].terrain == id) links.push_back({label+kind_name(c.places[i])+" "+to_string(i+1),path+"places/"+to_string(i)});
            if (count) links.push_back({label+to_string(count)+(count == 1 ? " tile" : " tiles"),first});
            continue;
        }
        for (size_t i = 0; i < c.units.size(); ++i) {
            auto& u = c.units[i];
            if (table == Table::Items ? std::find(u.items.begin(),u.items.end(),id) != u.items.end()
                                      : u.character == id)
                links.push_back({label+u.id,path+"units/"+to_string(i)});
        }
        if (table == Table::Characters)
            for (size_t i = 0; i < c.events.size(); ++i)
                if (c.events[i].speaker == id)
                    links.push_back({label+"Line "+to_string(i+1),path+"events/"+to_string(i)});
        for (size_t i = 0; i < c.places.size(); ++i)
            if (table == Table::Items ? c.places[i].item == id || c.places[i].needs == id || std::count(c.places[i].stock.begin(),c.places[i].stock.end(),id) : table == Table::Characters && (c.places[i].speaker == id || std::count(c.places[i].opponents.begin(),c.places[i].opponents.end(),id)))
                links.push_back({label+kind_name(c.places[i])+" "+to_string(i+1),path+"places/"+to_string(i)});
        if (table == Table::Items)
            for (size_t i = 0; i < c.moments.size(); ++i) if (c.moments[i].item == id) links.push_back({label+"Moment "+c.moments[i].id,path+"moments/"+to_string(i)});
        if (table == Table::Items && c.prize == id) links.push_back({label+"Victory",path+"victory"});
    }
    return links;
}

Location locate(const Project& p, const string& path) {
    std::string_view rest(path.data(),path.find(':') == string::npos ? path.size() : path.find(':'));
    auto part = [&]() {
        auto out = rest.substr(0,rest.find('/'));
        rest.remove_prefix(std::min(out.size()+1,rest.size()));
        return out;
    };
    auto index = [&]() {
        auto number = part();
        int i = -1;
        if (!number.empty()) {
            auto end = number.data()+number.size();
            auto result = std::from_chars(number.data(),end,i);
            if (result.ec != std::errc{} || result.ptr != end) return -1;
        }
        return i;
    };
    auto file = part();
    if (file == "database.json#") {
        auto field = part();
        int i = std::max(0,index());
        if (field == "classes") return {Location::Database,0,i,Table::Classes};
        if (field == "characters") return {Location::Database,0,i,Table::Characters};
        if (field == "items") return {Location::Database,0,i,Table::Items};
        if (field == "terrain") return {Location::Database,0,i,Table::Terrain};
    }
    if (file != "chapters") return {Location::Campaign};
    auto name = part();
    for (int i=0; i<int(p.chapters.size()); ++i) {
        auto& c = p.chapters[i];
        if (name != c.id+".json#" && name != c.id+".json") continue;
        auto field = part();
        int n = index();
        if (field == "events" && n >= 0 && n < int(c.events.size()))
            return {Location::Event,i,n};
        Location loc{Location::Cell,i};
        if (field == "units" && n >= 0 && n < int(c.units.size())) {
            loc.tile = c.units[n].position;
            return loc;
        }
        if (field == "places" && n >= 0 && n < int(c.places.size())) {
            loc.tile = c.places[n].position;
            return loc;
        }
        if (field == "map") {
            loc.tile = {index(),n};
            if (inside(c,loc.tile)) return loc;
        }
        return {Location::Settings,i};
    }
    return {Location::Campaign};
}
} // namespace fe10::editor
