--!strict
-- In-game side of songs/check.sh: where each player unit is and its experience, each time that changes.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local known: { [string]: string } = {}

host.on_update(function()
	if game.state().turn < 1 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 0 and u.hp > 0 then
			local now = string.format("%d,%d exp=%d", u.x - 7, u.y - 6, u.exp)
			if known[u.pid] ~= now then
				known[u.pid] = now
				log.info(string.format("UNIT %s %s turn=%d", string.gsub(u.pid, "PID_", ""), now, game.state().turn))
			end
		end
	end
end)
