--!strict
-- In-game side of records/check.sh: prints the new unit at each marker of the bot (RNG 0x5E5E
-- 0x5E5E n), and once it is on the map of a resumed save.
local log = require("fe10.log")
local host = require("fe10.host")
local data = require("fe10.data")
local events = require("fe10.events")
local game = require("fe10.game")
local rng = require("fe10.rng")
local units = require("fe10.units")

local function show(when: string)
	log.info(string.format("TABLE %s person=%d job=%d item=%d of %d %d %d", when, data.find("person", "PID_RECRUIT") or 0,
		data.find("job", "JID_DUELIST") or 0, data.find("item", "IID_SABRE") or 0, data.count("person"), data.count("job"), data.count("item")))
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.pid == "PID_RECRUIT" then
			local s = units.stats(i) :: any
			local items = {}
			for _, it in u.items do table.insert(items, string.format("%s:%d", it.iid or "?", it.uses)) end
			log.info(string.format("UNIT %s %s lv=%d exp=%d hp=%d/%d str=%d lck=%d def=%d mov=%d at=%d,%d items=%s", when,
				u.jid or "?", u.level, u.exp, u.hp, s.hp_max, s.str, s.lck, s.def, s.mov, u.x, u.y, table.concat(items, ",")))
			log.info(string.format("TEXT %s %s / %s / %s", when, events.message("MPID_RECRUIT") or "", events.message("MJID_DUELIST") or "",
				events.message("MIID_SABRE") or ""))
			return
		end
	end
	log.info("UNIT " .. when .. " none of " .. units.count())
end

local seen = 0
local resumed = 0
host.on_update(function()
	local s = rng.state()
	if s.a == 0x5E5E and s.b == 0x5E5E and s.c ~= seen then
		seen = s.c
		show("mark" .. seen)
	end
	if seen == 0 and resumed < 120 and game.state().turn == 1 and units.count() > 0 and data.count("person") > 0 then
		-- a resumed save is on turn 1 at once; a new game passes its tutorial maps first
		for i = 1, 8 do
			local u = units.get(i)
			if u and u.pid == "PID_MICAIAH" and u.x >= 0 then
				resumed += 1
				if resumed == 120 then show("map") end
				break
			end
		end
	end
end)
