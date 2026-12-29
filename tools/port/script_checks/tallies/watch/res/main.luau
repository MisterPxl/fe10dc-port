--!strict
-- In-game side of tallies/check.sh: who is on the map each time the list changes in the player's phase and then rests for 40 frames.
-- "ivo 0,2" is one of the player's units at 0,2 of the chapter; "~ivo" is an ally.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local said, last, frames = "", "", 0

host.on_update(function()
	local state = game.state()
	if state.phase ~= 0 or state.turn < 1 then return end
	local list = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side ~= 1 and u.hp > 0 and u.x >= 7 and u.y >= 6 then
			table.insert(list, string.format("%s%s %d,%d", if u.side == 0 then "" else "~", string.gsub(u.pid, "PID_", ""), u.x - 7, u.y - 6))
		end
	end
	if #list == 0 then return end
	table.sort(list)
	local now = string.format("C%d T%d %s", state.chapter, state.turn, table.concat(list, "; "))
	frames = if now == last then frames + 1 else 0
	last = now
	if frames < 40 or now == said then return end
	said = now
	log.info(now)
end)
