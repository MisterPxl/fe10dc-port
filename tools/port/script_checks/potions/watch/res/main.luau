--!strict
-- In-game side of potions/check.sh: wounds the unit of each lane, then says what it has gained and has left after a turn.
-- The flat map has a margin of 7 columns and 6 rows; the lanes are two rows apart, below the player.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local HP = 17 -- of 60: the game heals below 30 %
local patients: { [number]: number } = {}
local lanes, frames = 0, 0
local given = false

host.on_update(function()
	if game.state().turn < 1 or game.state().phase ~= 0 then return end
	frames += 1
	if frames < 90 then return end
	if lanes == 0 then
		for i = 1, units.count() do
			local u = units.get(i)
			if u and u.hp > 0 and u.x == 7 and u.y >= 8 then
				local lane = (u.y - 8) // 2
				patients[lane] = i
				units.set(i, "hp", HP)
				lanes = math.max(lanes, lane + 1)
			end
		end
		log.info("LANES " .. lanes)
	elseif not given then
		-- Inventories only change while the player holds the cursor: after the opening.
		given = pcall(function()
			for lane = 0, lanes - 1, 2 do
				local copies = units.get(patients[lane + 1])
				if not copies then continue end
				for _, item in copies.items do
					units.give_item(patients[lane], "IID_" .. string.upper((string.gsub(item.iid, "IID_", ""))), 3)
				end
			end
		end)
		if given then log.info("GIVEN") end
	end
end)

game.on_turn(function(turn)
	for lane = 0, lanes - 1 do
		local u = units.get(patients[lane])
		if not u then continue end
		local left = {}
		for _, item in u.items do table.insert(left, item.iid .. "=" .. item.uses) end
		log.info(string.format("TURN%d %d hp=%d %s", turn, lane, u.hp - HP, table.concat(left, " ")))
	end
end)
