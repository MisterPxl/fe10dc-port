--!strict
-- In-game side of healers/check.sh: wounds the patient of each lane, then says what it has gained after a turn.
-- The flat map has a margin of 7 columns and 6 rows; the lanes are two rows apart, below the player.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local healers: { [number]: number } = {}
local patients: { [number]: number } = {}
local lanes, frames = 0, 0
local bare: number? = nil -- the healer that gets the staff of the disc

host.on_update(function()
	-- Inventories only change while the player holds the cursor: after the opening.
	if bare and pcall(units.give_item, bare, "IID_LIVE") then bare = nil end
	if lanes > 0 or game.state().turn < 1 or game.state().phase ~= 0 then return end
	frames += 1
	if frames < 90 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.hp > 0 and u.x >= 7 and u.y >= 8 then
			local lane = (u.y - 8) // 2
			if u.x > 7 then
				healers[lane] = i
				if #u.items == 0 then bare = i end
			else
				patients[lane] = i
				units.set(i, "hp", 1)
			end
			lanes = math.max(lanes, lane + 1)
		end
	end
	log.info("LANES " .. lanes)
end)

game.on_turn(function(turn)
	for lane = 0, lanes - 1 do
		local u, h, stats = units.get(patients[lane]), units.get(healers[lane]), units.stats(healers[lane])
		if u and h and stats then
			log.info(string.format("TURN%d %d hp=%d mag=%d at=%d items=%d", turn, lane, u.hp - 1, stats.mag, h.x - 7, #h.items))
		end
	end
end)
