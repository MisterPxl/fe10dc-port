--!strict
-- In-game check of fe10.map doors, chests and fog, and fe10.battle on_staff_exp, on bmap0105 (1-4).
-- Run with check.sh in this folder, which gives the door and chest tiles of the map file.
-- Mode 0 reads only; mode 1 opens and closes a door (its tile must become enterable and not again),
-- opens and closes a chest, turns fog of war on and off, and replaces a staff's EXP by 40.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local units = require("fe10.units")
local map = require("fe10.map")
local rng = require("fe10.rng")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local doors_text = config.declare({ name = "doors", type = "string", default = "" }) :: string
local chests_text = config.declare({ name = "chests", type = "string", default = "" }) :: string
local STAFF_EXP, DOOR_OPEN, CHEST_OPEN = 40, 0x21, 0x23
local frame = 0
local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. name .. (detail and (" (" .. detail .. ")") or ""))
end
type Tile = { x: number, y: number }
local function tiles(text: string): { Tile }
	local r = {}
	for x, y in text:gmatch("(%d+):(%d+)") do table.insert(r, { x = tonumber(x) :: number, y = tonumber(y) :: number }) end
	return r
end
local doors, chests = tiles(doors_text), tiles(chests_text)

local staff: any = nil
battle.on_staff_exp(function(s)
	staff = s
	out(string.format("staff exp unit %s target %s item %s exp %d", tostring(s.unit), tostring(s.target), tostring(s.item), s.exp))
	return mode == 1 and STAFF_EXP or nil
end)

local function object(x: number, y: number, kind: number): boolean
	for _, o in map.objects() do if o.x == x and o.y == y and o.type == kind then return true end end
	return false
end
local function same(kind: string, want: { Tile }, read: (number, number) -> string?)
	local set: { [string]: boolean } = {}
	for _, t in want do set[t.x .. "," .. t.y] = true end
	local s, n, bad = map.size(), 0, {}
	for y = 0, s.h - 1 do
		for x = 0, s.w - 1 do
			local v = read(x, y)
			if v then n += 1 end
			if (v ~= nil) ~= (set[x .. "," .. y] == true) or (v and v ~= "closed") then table.insert(bad, string.format("%d,%d %s", x, y, tostring(v))) end
		end
	end
	check(kind .. " are those of the map file, closed", n == #want and n > 0 and #bad == 0, string.format("%d of %d %s", n, #want, table.concat(bad, "; ")))
end
local function hidden(): number
	local s, n = map.size(), 0
	for y = 0, s.h - 1 do for x = 0, s.w - 1 do if map.visible(x, y) == false then n += 1 end end end
	return n
end

local unit, home = 2, { x = 0, y = 0 }
local door: Tile, chest: Tile
local fog0, hidden0 = 0, 0
local function enter(want: boolean, when: string)
	local ok, why = units.move(unit, door.x, door.y)
	check("door tile " .. when .. ": " .. (want and "a unit can stand there" or "refused"), ok == want, tostring(why))
	if ok then units.move(unit, home.x, home.y) end
end
-- Each step runs some frames after the previous one, so the game and the screenshot see its effect.
local steps: { () -> () } = {
	function() enter(false, "closed") end,
	function()
		map.set_door(door.x, door.y, true)
		check("set_door open: door() and the object list", map.door(door.x, door.y) == "open" and object(door.x, door.y, DOOR_OPEN))
	end,
	function() enter(true, "open") end,
	function()
		map.set_door(door.x, door.y, false)
		check("set_door closed", map.door(door.x, door.y) == "closed" and not object(door.x, door.y, DOOR_OPEN))
	end,
	function() enter(false, "closed again") end,
	function()
		map.set_chest(chest.x, chest.y, true)
		check("set_chest open: chest() and the object list", map.chest(chest.x, chest.y) == "open" and object(chest.x, chest.y, CHEST_OPEN))
	end,
	function()
		map.set_chest(chest.x, chest.y, false)
		check("set_chest closed", map.chest(chest.x, chest.y) == "closed" and not object(chest.x, chest.y, CHEST_OPEN))
	end,
	function()
		fog0, hidden0 = map.fog() :: number, hidden()
		map.set_fog(1)
	end,
	function()
		local u = units.get(unit) :: any
		check("set_fog 1: tiles are hidden, not the one under a player unit", map.fog() == 1 and hidden() > hidden0 and map.visible(u.x, u.y) == true,
			string.format("mode %s, %d hidden, before %d", tostring(map.fog()), hidden(), hidden0))
	end,
	function() map.set_fog(fog0) end,
	function() check("set_fog back", map.fog() == fog0 and hidden() == hidden0, string.format("mode %s, %d hidden", tostring(map.fog()), hidden())) end,
}

local a, done, started, step = false, false, 0, 0
local exp0 = 0
host.on_update(function()
	frame += 1
	local s = rng.state()
	if not a and s.a == 0x1234 and s.b == 0x5678 and s.c == 0x9ABC then
		a, started = true, frame
		same("doors", doors, function(x, y) return map.door(x, y) end)
		same("chests", chests, function(x, y) return map.chest(x, y) end)
		door, chest = doors[1], chests[1]
		local u = units.get(unit) :: any
		home = { x = u.x, y = u.y }
		exp0 = u.exp
		out(string.format("unit %d %s at %d,%d exp %d fog %s", unit, u.pid, u.x, u.y, u.exp, tostring(map.fog())))
	elseif a and not done and mode == 1 and step < #steps and frame >= started + 40 * (step + 1) then
		step += 1
		steps[step]()
	end
	if a and not done and s.a == 0x1111 and s.b == 0x2222 and s.c == 0x3333 then
		done = true
		local u = units.get(unit) :: any
		check("on_staff_exp called for the healer", staff ~= nil and staff.unit == unit and staff.target == 1,
			staff and string.format("unit %s target %s %s exp %d", tostring(staff.unit), tostring(staff.target), tostring(staff.item), staff.exp))
		if staff then
			local want = exp0 + (mode == 1 and STAFF_EXP or staff.exp)
			check("staff EXP of the unit", u.exp == want % 100, string.format("%d -> %d, want %d", exp0, u.exp, want))
		end
	end
end)
