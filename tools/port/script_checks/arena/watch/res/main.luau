--!strict
-- In-game side of arena/check.sh: who is on the map each time that changes and then rests for 30 frames.
-- Every blow hits and none is critical, so that no luck decides who falls. "champion 60 L5 E0" has 60 HP, level 5 and 0 experience; "!axeman" is an enemy.
local log = require("fe10.log")
local battle = require("fe10.battle")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local said, last, frames = "", "", 0

host.on_update(function()
	if game.state().turn < 1 then return end
	local list = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.hp > 0 and u.x >= 7 and u.y >= 6 then
			table.insert(list, string.format("%s%s %d L%d E%d", if u.side == 1 then "!" else "", string.gsub(u.pid, "PID_", ""), u.hp, u.level, u.exp))
		end
	end
	if #list == 0 then return end
	table.sort(list)
	local now = table.concat(list, "; ")
	frames = if now == last then frames + 1 else 0
	last = now
	if frames < 30 or now == said then return end
	said = now
	log.info("MAP " .. now)
end)

battle.on_forecast(function(f)
	return { attacker = { hit_rate = 100, crit_rate = 0 }, defender = { hit_rate = 100, crit_rate = 0 } }
end)
