--!strict
-- In-game side of behaviour/check.sh: where the unit of each lane stands after a turn, and whether it and its target struck. The flat map has a margin of 7 columns and 6 rows; the lanes are two rows apart.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")
local battle = require("fe10.battle")

local actors: { [number]: number } = {}
local targets: { [number]: number } = {}
local lanes, frames = 0, 0
local struck: { [number]: boolean } = {}

host.on_update(function()
	if lanes > 0 or game.state().turn ~= 1 or game.state().phase ~= 0 then return end
	frames += 1
	if frames < 90 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.hp > 0 and u.x >= 7 and u.y >= 6 then
			local lane = (u.y - 6) // 2
			if u.x > 7 then actors[lane] = i else targets[lane] = i end
			lanes = math.max(lanes, lane + 1)
		end
	end
	log.info("LANES " .. lanes)
end)

battle.on_strike(function(s)
	if s.attacker then struck[s.attacker] = true end
	return nil
end)

game.on_turn(function(turn)
	if lanes == 0 then return end
	for lane = 0, lanes - 1 do
		local a = units.get(actors[lane])
		log.info(string.format("TURN%d %d at %d%s", turn, lane, if a then a.x - 7 else -1,
			if struck[actors[lane]] then " struck" else "") .. (if struck[targets[lane]] then ", struck back" else ""))
	end
end)
