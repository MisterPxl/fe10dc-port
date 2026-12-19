--!strict
-- Observer of examples/check.sh: the units at every marker the bot sets in the game's RNG (a, 1, n),
-- every matchup, strike and counter, as lines check.py reads.
local log = require("fe10.log")
local host = require("fe10.host")
local events = require("fe10.events")
local units = require("fe10.units")
local battle = require("fe10.battle")
local rng = require("fe10.rng")
local game = require("fe10.game")
local data = require("fe10.data")

local STATS = { "hp_max", "str", "mag", "skl", "spd", "lck", "def", "res" }

local function dump(name: string)
	for i = 1, units.count() do
		local u, stats = units.get(i) :: any, units.stats(i) :: any
		if u and stats and u.side >= 0 and u.side <= 3 then
			local items, skills, values = {}, {}, {}
			for _, item in u.items do -- with the codes of its type and rank
				local record = data.get("item", data.find("item", item.iid) :: number) :: any
				table.insert(items, string.format("%s:%d:%d", item.iid, record.type_rt, record.rank_rt))
			end
			for _, skill in units.skills(i) or {} do
				if skill.visible then table.insert(skills, skill.sid) end
			end
			for _, stat in STATS do table.insert(values, tostring(stats[stat])) end
			log.info(string.format("UNIT %s|%d|%d|%s|%d|%d|%s|%s|%s", name, i, u.side, u.pid or "", u.level, u.hp, table.concat(values, " "),
				table.concat(items, " "), table.concat(skills, " ")))
		end
	end
	log.info("AT " .. name)
	log.info(string.format("TEXT %s|%s", name, events.message("MSID_SERENITY") or ""))
end

battle.on_triangle(function(t)
	log.info(string.format("TRIANGLE %d %d %d %d %d %d", t.attacker_type, t.defender_type, t.attacker_damage, t.attacker_hit, t.defender_damage, t.defender_hit))
	return nil
end)
battle.on_strike(function(s)
	log.info(string.format("STRIKE %d %d %s %d %d %s", s.attacker or 0, s.defender or 0, s.result or "", s.damage, s.defender_hp or 0, tostring(s.nullified)))
	return nil
end)

local last = 0
local resumed = 0
host.on_update(function()
	local s = rng.state()
	if s.a == 0x5E5E and s.b == 0x5E5E and s.c ~= last and s.c <= 16 then
		last = s.c
		dump("m" .. s.c)
	end
	-- a resumed Battle Save has no bot: dump once the units are there for a while
	if last == 0 and game.state().chapter == 1 and units.get(5) then
		resumed += 1
		if resumed == 300 then dump("resumed") end
	end
end)
