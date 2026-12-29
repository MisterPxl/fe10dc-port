--!strict
-- In-game side of enemies/check.sh: the level and the stats of each enemy of the prologue's own map, once.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")
local STATS = { "hp_max", "str", "mag", "skl", "spd", "lck", "def", "res" }
local seen: { [string]: boolean } = {}

host.on_update(function()
	local state = game.state()
	if not state.tables_loaded or state.turn < 1 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 1 and u.hp > 0 and u.pid then
			local key = string.format("%s %s %d,%d", u.pid, u.jid or "", u.x, u.y)
			local stats = if seen[key] then nil else units.stats(i) :: any
			if stats then
				seen[key] = true
				local out = {}
				for k, stat in STATS do out[k] = tostring(stats[stat]) end
				local boss = false
				for _, s in units.skills(i) or {} do boss = boss or s.sid == "SID_BOSS" or s.sid == "SID_FINALBOSS" end
				log.info(string.format("ENEMY %s level=%d %s %s", key, u.level, if boss then "boss" else "plain", table.concat(out, " ")))
			end
		end
	end
end)
