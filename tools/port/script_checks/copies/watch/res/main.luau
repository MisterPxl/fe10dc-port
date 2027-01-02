--!strict
-- In-game side of copies/check.sh: compares the record of each copy with that of the disc, then how far the healers see.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")
local data = require("fe10.data")
local map = require("fe10.map")

-- What a copy has of its own.
local own = { index = true, record_index = true, iid = true, jid = true, pid = true, name_msg = true }
local own_of = { item = { uses = true }, job = {}, person = { help_msg = true, job = true } } :: any

-- The number of the record that this one copies.
local function base_of(kind: any, id: string): number?
	local number = string.match(id, "^record%-(%d+)$")
	if number then return tonumber(number) end
	if kind ~= "item" or id == string.upper(id) then return nil end
	return data.find("item", "IID_" .. string.upper((string.gsub(id, "-", "_"))))
end

-- What the builder changes: the right to seize goes to the unit that the chapter names, and nobody starts with more HP than the class allows.
local dropped = { SID_HERO = true, SID_ANIMALIZE = true, SID_LYCANTHROPE = true }
local function expected(record: any, copy: any): any
	local out, n = {}, 0
	for field, value in record do
		if not string.match(field, "^skill_%d+$") then out[field] = value end
	end
	for i = 1, 128 do
		local skill = record["skill_" .. i]
		if skill and not dropped[skill] then
			n += 1
			out["skill_" .. n] = skill
		end
	end
	if copy.base_hp < record.base_hp then out.base_hp = copy.base_hp end
	return out
end

local function compare(kind: any, name: string)
	local count, wrong = 0, 0
	for i = 1, data.count(kind) do
		local copy = data.get(kind, i) :: any
		local at = base_of(kind, string.sub(copy[name], 5))
		if not at then continue end
		count += 1
		local base = data.get(kind, at) :: any
		if kind == "person" then base = expected(base, copy) end
		-- A beast is one for good: no person to turn back into, nothing it is born with, and the 20 levels of everybody who does not transform.
		if kind == "job" and base.alt_job then
			base = expected(base, copy)
			base.alt_job, base.natural_weapon, base.max_level_rt = nil, nil, 20
		end
		-- Claws and breaths of the disc are for who has transformed (4), copies for everybody.
		if kind == "item" then base.flags_lo = bit32.band(base.flags_lo, bit32.bnot(4)) end
		local bad = {}
		for field, value in base do
			if not own[field] and not own_of[kind][field] and copy[field] ~= value then table.insert(bad, `{field} {copy[field]} not {value}`) end
		end
		for field in copy do
			if base[field] == nil and not own_of[kind][field] then table.insert(bad, field .. " is new") end
		end
		if #bad > 0 then
			wrong += 1
			log.info(`DIFFERS {copy[name]} from {base[name]}: {table.concat(bad, ", ")}`)
		end
	end
	log.info(`COPIES {kind} {count} different={wrong}`)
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
		compare("item", "iid")
		compare("job", "jid")
		compare("person", "pid")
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
