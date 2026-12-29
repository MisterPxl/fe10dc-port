--!strict
-- In-game side of raids/check.sh: which places are destroyed, and who stands where as each phase of the player starts.
-- The flat map has a margin of 7 columns and 6 rows; the lanes are four rows apart. "e8" is an enemy at 8.
local log = require("fe10.log")
local game = require("fe10.game")
local events = require("fe10.events")
local host = require("fe10.host")
local units = require("fe10.units")

local last = 0

-- A place is a location event: 9 is Visit, 38 the one of whoever destroys it.
events.on_event(function(ev)
	if ev.kind ~= 5 or ev.ended then return end
	local def = events.get(ev.script, ev.index)
	if def then log.info(string.format("PLACE T%d %d %d", game.state().turn, (def.params.y - 6) // 4, def.params.command)) end
end)

host.on_update(function()
	local state = game.state()
	if state.phase ~= 0 or state.turn < 1 or state.turn == last then return end
	local lanes: { [number]: { string } } = {}
	local any = false
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.hp > 0 and u.x >= 7 and u.y >= 6 then
			any = true
			local lane = (u.y - 6) // 4
			lanes[lane] = lanes[lane] or {}
			table.insert(lanes[lane], (if u.side == 0 then "p" else "e") .. (u.x - 7))
		end
	end
	if not any then return end
	last = state.turn
	for lane, list in lanes do
		table.sort(list)
		log.info(string.format("TURN%d %d %s", last, lane, table.concat(list, " ")))
	end
end)
