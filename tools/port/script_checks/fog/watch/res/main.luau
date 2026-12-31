--!strict
-- In-game side of fog/check.sh: what the player's units see each time it changes in the player's phase and then rests for 40 frames.
-- "scout 8": the tiles in a row that the unit sees beside it. "far -" is an enemy in the fog, "near +" one in sight.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local map = require("fe10.map")
local units = require("fe10.units")

local said, last, frames = "", "", 0

local function reach(x: number, y: number): number
	local to = if x < 20 then 1 else -1 -- towards the middle of the map
	local n = 0
	while n < 25 and map.visible(x + to * (n + 1), y) do n += 1 end
	return if map.visible(x, y) then n else -1
end

host.on_update(function()
	local state = game.state()
	if state.phase ~= 0 or state.turn < 1 then return end
	local list = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.hp > 0 and u.x >= 7 and u.y >= 6 then
			local who = string.gsub(u.pid, "PID_", "")
			table.insert(list, if u.side == 1 then string.format("%s %s", who, if map.visible(u.x, u.y) then "+" else "-")
				else string.format("%s %d", who, reach(u.x, u.y)))
		end
	end
	if #list == 0 then return end
	table.sort(list)
	local now = string.format("C%d T%d fog %d: %s", state.chapter, state.turn, map.fog() or -1, table.concat(list, ", "))
	frames = if now == last then frames + 1 else 0
	last = now
	if frames < 40 or now == said then return end
	said = now
	log.info(now)
end)
