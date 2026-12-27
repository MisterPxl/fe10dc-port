--!strict
-- In-game side of copies/check.sh: compares the record of each copy with that of the disc's item, then how far the healers see.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")
local data = require("fe10.data")
local map = require("fe10.map")

-- What a copy has of its own.
local own = { index = true, record_index = true, iid = true, name_msg = true, uses = true }

local function compare()
	local count, wrong = 0, 0
	for i = 1, data.count("item") do
		local copy = data.get("item", i) :: any
		local id = string.sub(copy.iid, 5)
		if id == string.upper(id) then continue end
		count += 1
		local base = data.get("item", data.find("item", "IID_" .. string.upper((string.gsub(id, "-", "_")))) :: number) :: any
		local bad = {}
		for field, value in base do
			if not own[field] and copy[field] ~= value then table.insert(bad, `{field} {copy[field]} not {value}`) end
		end
		for field in copy do
			if base[field] == nil then table.insert(bad, field .. " is new") end
		end
		if #bad > 0 then
			wrong += 1
			log.info(`DIFFERS {copy.iid}: {table.concat(bad, ", ")}`)
		end
	end
	log.info(`COPIES {count} different={wrong}`)
end

local function sees(y0: number, y1: number): number
	local n = 0
	for y = y0, y1 do
		for x = 7, 18 do
			if map.visible(x, y) then n += 1 end
		end
	end
	return n
end

local frames, step = 0, 0
host.on_update(function()
	if game.state().turn < 1 or game.state().phase ~= 0 then return end
	frames += 1
	if frames < 90 * (step + 1) then return end
	if step == 0 then
		compare()
		step = 1
	elseif step == 1 then
		-- Commands and inventories only work while the player holds the cursor.
		if pcall(map.set_fog, 1) then step = 2 end
	elseif step == 2 then
				for i = 1, units.count() do
			local u = units.get(i)
			if u and u.hp > 0 and u.y == 6 and u.x == 7 then
				if pcall(function()
					units.move(i, 8, 6)
					log.info(`SEES without={sees(6, 16)}`)
					units.take_item(i, 1)
					units.give_item(i, "IID_TORCH")
					units.move(i, 7, 6)
					units.move(i, 8, 6)
				end) then step = 3 end
			elseif u and u.hp > 0 and u.y == 36 and u.x == 7 and step == 3 then
				units.move(i, 8, 36)
			end
		end
	elseif step == 3 then
		log.info(`SEES disc={sees(6, 16)} copy={sees(26, 36)}`)
		step = 4
	end
end)
