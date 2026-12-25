--!strict
-- In-game side of formats/check.sh: the units, the table values and the text that came out of the
-- files make.py wrote, once the bot set its marker in the game's RNG.
local log = require("fe10.log")
local host = require("fe10.host")
local data = require("fe10.data")
local events = require("fe10.events")
local map = require("fe10.map")
local rng = require("fe10.rng")
local units = require("fe10.units")

local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. name .. (detail and (" (" .. detail .. ")") or ""))
end

local done = false
host.on_update(function()
	local s = rng.state()
	if done or s.a ~= 0x5E5E or s.b ~= 0x5E5E or s.c ~= 1 then return end
	done = true
	local goons, good = 0, 0
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 1 and u.pid == "PID_GOON" then
			goons += 1
			if u.level == 4 and #u.items == 2 and u.items[2].iid == "IID_VULNERARY" then good += 1 end
		end
	end
	check("dispos: four bandits, level 4, with a Vulnerary", goons == 4 and good == 4, goons .. " bandits, " .. good .. " as written")
	local axe = data.get("item", data.find("item", "IID_BRONZEAXE") :: number) :: any
	local edward = data.get("person", data.find("person", "PID_EDDIE") :: number) :: any
	check("FE10Data.cms: the two numbers", axe.might == 9 and edward.base_lck == 21, string.format("%d %d", axe.might, edward.base_lck))
	check("Mess: the new text, the others unchanged", events.message("MIID_BRONZEAXE") == "Writer Axe" and events.message("MIID_IRONAXE") == "Iron Axe",
		events.message("MIID_BRONZEAXE"))
	local size = map.size()
	check("map.cmp packed again: the map is there", size.w > 10 and size.h > 10, size.w .. "x" .. size.h)
end)
