--!strict
-- In-game side of randomizer/check.sh: what the game's tables, a chapter script and the shops hold, each time it changes.
local log = require("fe10.log")
local data = require("fe10.data")
local events = require("fe10.events")
local game = require("fe10.game")
local host = require("fe10.host")
local vfs = require("fe10.vfs")

local STATS = { "hp", "str", "mag", "skl", "spd", "lck", "def", "res" }
local PEOPLE = { "PID_EDDIE", "PID_LEONARDO", "PID_NOYCE", "PID_IKE", "PID_NEPHENEE", "PID_CHINON", "PID_KEVIN", "PID_TIBARN", "PID_RAFIEL" }
local WEAPONS = { "IID_IRONSWORD", "IID_STEELAXE", "IID_FIRE", "IID_RAGNELL" }
local last: { [string]: string } = {}
local function say(name: string, text: string)
	if last[name] ~= text then
		last[name] = text
		log.info(name .. " " .. text)
	end
end

local frames = 0
host.on_update(function()
	frames += 1
	if frames % 30 ~= 0 or not game.state().tables_loaded then return end
	for _, pid in PEOPLE do
		local p = data.get("person", data.find("person", pid) :: number) :: any
		local growths, bases, skills = {}, {}, {}
		for i, stat in STATS do growths[i], bases[i] = p["growth_" .. stat], p["base_" .. stat] end
		for k = 1, 18 do table.insert(skills, p["skill_" .. k]) end
		say("PERSON " .. pid, string.format("%s|%s|%d|%s", table.concat(growths, " "), table.concat(bases, " "), p.affinity_rt, table.concat(skills, " ")))
	end
	for _, iid in WEAPONS do
		local w = data.get("item", data.find("item", iid) :: number) :: any
		say("WEAPON " .. iid, string.format("%d %d %d %d", w.might, w.hit, w.weight, w.crit))
	end
	for _, name in { "C0103", "C0105", "C0111" } do
		local b, found = vfs.read("Scripts/" .. name .. ".cmb"), {}
		for iid in string.gmatch(if b then buffer.tostring(b) else "", "%z(IID_[%w_]+)") do table.insert(found, iid) end
		say("SCRIPT " .. name, string.format("%d %s", if b then buffer.len(b) else 0, table.concat(found, " ")))
	end
end)

events.on_shop(function(s)
	if not s.open then return end
	local list = {}
	for _, e in events.shop_stock(s.kind :: any) or {} do table.insert(list, e.item .. (if e.limited then "*" .. tostring(e.flag) else "")) end
	log.info(string.format("SHOP %s %s", s.kind or "", table.concat(list, " ")))
end)
