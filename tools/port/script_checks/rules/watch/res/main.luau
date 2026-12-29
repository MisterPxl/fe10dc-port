--!strict
-- In-game side of rules/check.sh: what each of the player's units has each time it changes, who is there as a chapter begins, and the
-- forecasts and triangles that the game works out.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")
local battle = require("fe10.battle")

local seen: { [string]: string } = {}
local begun = ""

battle.on_forecast(function(f)
	log.info(string.format("HIT unit=%s hit=%d", tostring(f.attacker.unit), f.attacker.hit))
	return nil
end)
battle.on_triangle(function(_)
	log.info("TRIANGLE")
	return nil
end)
host.on_update(function()
	local state = game.state()
	if state.turn < 1 then return end
	local list = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 0 and u.pid then
			local name = string.gsub(u.pid, "PID_", "")
			if u.hp > 0 then table.insert(list, name) end
			local item = u.items[1]
			local gains = u.gain_hp + u.gain_str + u.gain_mag + u.gain_skl + u.gain_spd + u.gain_lck + u.gain_def + u.gain_res
			local now = string.format("C%d %s level=%d exp=%d gains=%d uses=%d", state.chapter, name, u.level, u.exp, gains, item and item.uses or -1)
			if seen[name] ~= now then
				seen[name] = now
				log.info(now)
			end
		end
	end
	table.sort(list)
	local now = string.format("ARMY C%d %s", state.chapter, table.concat(list, " "))
	if state.phase == 0 and now ~= begun then
		begun = now
		log.info(now)
	end
end)
