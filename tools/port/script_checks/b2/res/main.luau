--!strict
-- In-game check of lot B2 (fe10.units move, spawn, remove); run with check.sh in this folder.
-- Session 1 (prologue, bot.txt):
--   marker A (RNG 1234 5678 9ABC): every unit of sides 0..3 is where map.unit and units.at say;
--     in mode 1 the script moves Edward 2 or 3 tiles, spawns a bandit (PID_GOON, JID_BANDIT,
--     side 1) next to him and gives it a Bronze Axe, removes the enemy farthest from him, and
--     tries the refusals (same tile, occupied tile, a tile his class cannot enter, a spawn on an
--     occupied tile, a second Micaiah).
--   enemy phase: the spawned bandit must strike or move; the removed enemy must never appear.
--   marker B (RNG 1111 2222 3333, after `rewind 1` at turn 2): the state right after the writes.
--     The script logs it ("saved ...") for compare.py; the bot then makes a Battle Save.
--   marker C (RNG 4444 5555 6666, after a second `rewind 1`): the state before the writes.
-- Session 2 (session = 2): the Battle Save resumed; the script logs every unit ("resumed ...").
-- Every check prints PASS or FAIL. Terrain costs are read from fe10.data (TerrainData
-- move_cost_<movement type + 1> of the job's unk_b8, 255 = cannot enter), not from the service.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")
local game = require("fe10.game")
local units = require("fe10.units")
local map = require("fe10.map")
local rng = require("fe10.rng")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local session = config.declare({ name = "session", type = "int", default = 1 }) :: number
-- The map's border (map.cmp header byte 0x11, read by check.sh with mapdata.py): the playable
-- rectangle is border .. size - border - 1 on both axes (fn_80113428).
local border = config.declare({ name = "border", type = "int", default = 0 }) :: number
local frame = 0
local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. name .. (detail and (" (" .. detail .. ")") or ""))
end
out(string.format("mode %d session %d border %d", mode, session, border))

local SPAWN_PID, SPAWN_JID, SPAWN_ITEM = "PID_GOON", "JID_BANDIT", "IID_BRONZEAXE"

local function find(pid: string): number?
	for i = 1, 254 do
		local u = units.get(i)
		if u and u.pid == pid then return i end
	end
	return nil
end
local function on_map(u: any): boolean return u ~= nil and u.side >= 0 and u.side <= 3 end
-- The unit of sides 0..3 on a tile, from the unit records alone.
local function standing(x: number, y: number): number?
	for i = 1, 254 do
		local u = units.get(i)
		if on_map(u) and (u :: any).x == x and (u :: any).y == y then return i end
	end
	return nil
end
-- Cost of a tile for a job (fe10.data), 255 = cannot enter, nil when unknown.
local function cost(jid: string, x: number, y: number): number?
	local j = data.find("job", jid)
	local job = j and data.get("job", j) :: any
	local t = map.terrain(x, y)
	if not job or not t or t < 0 then return nil end
	local r = data.get("terrain", t + 1) :: any
	return r and r["move_cost_" .. tostring(job.unk_b8 + 1)]
end
local function inside(x: number, y: number): boolean
	local s = map.size()
	return x >= border and y >= border and x <= s.w - border - 1 and y <= s.h - border - 1
end
local function free_for(jid: string, x: number, y: number): boolean
	if not inside(x, y) then return false end
	local c = cost(jid, x, y)
	return standing(x, y) == nil and c ~= nil and c ~= 255 and c > 0
end
local function dist(ax: number, ay: number, bx: number, by: number): number return math.abs(ax - bx) + math.abs(ay - by) end
-- The first free tile at distance lo..hi of (x, y) that the job can enter, nearest first.
local function near(jid: string, x: number, y: number, lo: number, hi: number, avoid: { [string]: boolean }?): (number?, number?)
	local s = map.size()
	for d = lo, hi do
		for ty = 0, s.h - 1 do
			for tx = 0, s.w - 1 do
				if dist(tx, ty, x, y) == d and not (avoid and avoid[tx .. "," .. ty]) and free_for(jid, tx, ty) then return tx, ty end
			end
		end
	end
	return nil, nil
end
local function unit_line(tag: string, i: number)
	local u = units.get(i) :: any
	if not u then out(string.format("%s gone %d", tag, i)) return end
	local it = {}
	for _, e in u.items do table.insert(it, e.iid) end
	out(string.format("%s unit %d %s %s side %d x %d y %d hp %d items %s", tag, i, tostring(u.pid), tostring(u.jid), u.side, u.x, u.y,
		u.hp, table.concat(it, ",")))
end
-- Every unit of sides 0..3 is on the unit layer at its own tile (no fog in the prologue).
local function layer_checks(tag: string)
	local bad, n = {}, 0
	for i = 1, 254 do
		local u = units.get(i) :: any
		if on_map(u) then
			n += 1
			if map.unit(u.x, u.y) ~= i or units.at(u.x, u.y) ~= i then
				table.insert(bad, string.format("%d@%d,%d:%s/%s", i, u.x, u.y, tostring(map.unit(u.x, u.y)), tostring(units.at(u.x, u.y))))
			end
		end
	end
	check(tag .. ": every map unit is on the unit layer at its tile", #bad == 0 and n > 0, string.format("%d units %s", n, table.concat(bad, " ")))
end

-- What mode 1 did at marker A (unit numbers and tiles), for the later checks.
local moved: any = nil
local spawned: any = nil
local removed: any = nil

local function write_checks()
	local e = find("PID_EDDIE")
	local m = find("PID_MICAIAH")
	if not e or not m then check("Edward and Micaiah found", false) return end
	local eu = units.get(e) :: any
	local mu = units.get(m) :: any
	-- refusals first: nothing may change
	local ok1, why1 = units.move(e, eu.x, eu.y)
	check("move refuses the unit's own tile", ok1 == false and why1 == "already on the tile", tostring(why1))
	local ok2, why2 = units.move(e, mu.x, mu.y)
	check("move refuses an occupied tile", ok2 == false and why2 == "tile occupied", tostring(why2))
	local s = map.size()
	local wall: { number }? = nil
	for ty = 0, s.h - 1 do
		for tx = 0, s.w - 1 do
			if not wall and inside(tx, ty) and standing(tx, ty) == nil and cost(eu.jid, tx, ty) == 255 then wall = { tx, ty } end
		end
	end
	if wall then
		local ok3, why3 = units.move(e, wall[1], wall[2])
		check("move refuses a tile the class cannot enter", ok3 == false and why3 == "the unit cannot enter the tile",
			string.format("%d,%d terrain %d: %s", wall[1], wall[2], map.terrain(wall[1], wall[2]), tostring(why3)))
	else
		check("an impassable tile exists for the refusal test", false)
	end
	local ox, oy = border - 1, eu.y
	local ok4, why4 = units.move(e, ox, oy)
	check("move refuses a tile outside the playable area", border > 0 and ok4 == false and why4 == "outside the playable area",
		string.format("%d,%d border %d: %s", ox, oy, border, tostring(why4)))
	local s0, w0 = units.spawn(SPAWN_PID, SPAWN_JID, 1, ox, oy)
	check("spawn refuses a tile outside the playable area", s0 == nil and w0 == "outside the playable area", tostring(w0))
	local s1, w1 = units.spawn(SPAWN_PID, SPAWN_JID, 1, mu.x, mu.y)
	check("spawn refuses an occupied tile", s1 == nil and w1 == "tile occupied", tostring(w1))
	local fx, fy = near("JID_LIGHTMAGE", mu.x, mu.y, 1, 3)
	local s2 = fx and units.spawn("PID_MICAIAH", nil, 0, fx :: number, fy :: number)
	check("spawn refuses a second unit of a player person", fx ~= nil and s2 == nil)
	local after = units.get(e) :: any
	check("refusals changed nothing", after.x == eu.x and after.y == eu.y and map.unit(eu.x, eu.y) == e)

	-- move
	local tx, ty = near(eu.jid, eu.x, eu.y, 2, 3)
	if not tx then check("a free tile near Edward", false) return end
	local okm, whym = units.move(e, tx :: number, ty :: number)
	local nu = units.get(e) :: any
	moved = { unit = e, fx = eu.x, fy = eu.y, x = tx, y = ty }
	check("move puts the unit on the tile", okm == true and nu.x == tx and nu.y == ty, string.format("%s %s -> %d,%d", tostring(okm), tostring(whym), nu.x, nu.y))
	check("moved: map.unit and units.at find it", map.unit(tx :: number, ty :: number) == e and units.at(tx :: number, ty :: number) == e)
	check("moved: the old tile is empty", map.unit(eu.x, eu.y) == nil and units.at(eu.x, eu.y) == nil,
		string.format("%s", tostring(map.unit(eu.x, eu.y))))
	out(string.format("moved %d %d,%d -> %d,%d", e, eu.x, eu.y, tx :: number, ty :: number))

	-- spawn next to him
	local avoid = { [eu.x .. "," .. eu.y] = true }
	local sx, sy = near(SPAWN_JID, tx :: number, ty :: number, 2, 3, avoid)
	if not sx then check("a free tile for the spawn", false) return end
	local n, why = units.spawn(SPAWN_PID, SPAWN_JID, 1, sx :: number, sy :: number)
	check("spawn returns a unit number", n ~= nil, tostring(why))
	if n then
		local slot = units.give_item(n, SPAWN_ITEM)
		local su = units.get(n) :: any
		local st = units.stats(n) :: any
		spawned = { unit = n, x = sx, y = sy }
		check("spawned: person, class, side and tile", su ~= nil and su.pid == SPAWN_PID and su.jid == SPAWN_JID and su.side == 1
			and su.x == sx and su.y == sy, su and string.format("%s %s side %d %d,%d", su.pid, su.jid, su.side, su.x, su.y) or "nil")
		check("spawned: map.unit and units.at find it", map.unit(sx :: number, sy :: number) == n and units.at(sx :: number, sy :: number) == n)
		check("spawned: full hp, level from the person", su ~= nil and st ~= nil and su.hp == st.hp_max and su.level >= 1,
			su and string.format("hp %d/%s level %d", su.hp, tostring(st and st.hp_max), su.level) or "nil")
		check("spawned: given weapon", slot == 1 and su.items[1] ~= nil and su.items[1].iid == SPAWN_ITEM)
		out(string.format("spawned %d at %d,%d", n, sx :: number, sy :: number))
	end

	-- remove the enemy farthest from Edward (not the new one)
	local far, fd = nil, -1
	for i = 1, 254 do
		local u = units.get(i) :: any
		if u and u.side == 1 and i ~= n then
			local d = dist(u.x, u.y, tx :: number, ty :: number)
			if d > fd then far, fd = i, d end
		end
	end
	if not far then check("an enemy to remove", false) return end
	local ru = units.get(far) :: any
	units.remove(far)
	removed = { unit = far, pid = ru.pid, x = ru.x, y = ru.y }
	check("removed: the slot is empty", units.get(far) == nil)
	check("removed: map.unit and units.at find nothing", map.unit(ru.x, ru.y) == nil and units.at(ru.x, ru.y) == nil)
	out(string.format("removed %d %s at %d,%d", far, ru.pid, ru.x, ru.y))
	layer_checks("after the writes")
end

-- The state right after the writes (marker B) or before them (marker C).
local function state_checks(tag: string, afterWrites: boolean)
	layer_checks(tag)
	if not moved then return end
	local e = units.get(moved.unit) :: any
	local wx, wy = afterWrites and moved.x or moved.fx, afterWrites and moved.y or moved.fy
	check(tag .. ": Edward's tile", e ~= nil and e.x == wx and e.y == wy and map.unit(wx, wy) == moved.unit,
		e and string.format("%d,%d", e.x, e.y) or "nil")
	if spawned then
		local s = units.get(spawned.unit) :: any
		if afterWrites then
			check(tag .. ": spawned unit present", s ~= nil and s.pid == SPAWN_PID and s.side == 1 and s.x == spawned.x and s.y == spawned.y
				and map.unit(spawned.x, spawned.y) == spawned.unit and units.at(spawned.x, spawned.y) == spawned.unit,
				s and string.format("%s side %d %d,%d", tostring(s.pid), s.side, s.x, s.y) or "nil")
		else
			check(tag .. ": spawned unit gone", s == nil and map.unit(spawned.x, spawned.y) == nil, s and tostring(s.pid) or "nil")
		end
	end
	if removed then
		local r = units.get(removed.unit) :: any
		if afterWrites then
			check(tag .. ": removed unit absent", r == nil and map.unit(removed.x, removed.y) == nil)
		else
			check(tag .. ": removed unit back", r ~= nil and r.pid == removed.pid and r.x == removed.x and r.y == removed.y
				and map.unit(removed.x, removed.y) == removed.unit, r and string.format("%s %d,%d", tostring(r.pid), r.x, r.y) or "nil")
		end
	end
end

local marks = { a = false, b = false, c = false }
local acted, seenRemoved = false, false
local turn2 = 0

battle.on_damage(function(info)
	if spawned and info.attacker == spawned.unit then acted = true end
	if removed and (info.attacker == removed.unit or info.defender == removed.unit) and not marks.b then seenRemoved = true end
	return nil
end)

local resumedDone, resumeWait = false, 0
host.on_update(function()
	frame += 1
	local st = game.state()
	if st.chapter ~= 1 then return end
	if session == 2 then
		if not resumedDone and find("PID_EDDIE") then
			resumeWait += 1 -- the unit layer is rebuilt a few frames after the units are read
			if resumeWait < 300 then return end
			resumedDone = true
			for i = 1, 254 do
				local u = units.get(i) :: any
				if on_map(u) then unit_line("resumed", i) end
			end
			layer_checks("resumed")
		end
		return
	end
	local s = rng.state()
	if not marks.a and s.a == 0x1234 and s.b == 0x5678 and s.c == 0x9ABC then
		marks.a = true
		layer_checks("marker A")
		if mode == 1 then write_checks() end
	elseif marks.a and not marks.b and s.a == 0x1111 and s.b == 0x2222 and s.c == 0x3333 then
		marks.b = true
		state_checks("rewound to after the writes", mode == 1)
		for i = 1, 254 do
			local u = units.get(i) :: any
			if on_map(u) then unit_line("saved", i) end
		end
		if removed then unit_line("saved", removed.unit) end
	elseif marks.b and not marks.c and s.a == 0x4444 and s.b == 0x5555 and s.c == 0x6666 then
		marks.c = true
		state_checks("rewound to before the writes", mode == 0)
	end
	-- turn 2, player phase: the enemy phase has run
	if marks.a and not marks.b and st.turn == 2 and st.phase == 0 then
		turn2 += 1
		if turn2 == 120 then
			layer_checks("turn 2")
			if spawned then
				local u = units.get(spawned.unit) :: any
				local movedOn = u ~= nil and (u.x ~= spawned.x or u.y ~= spawned.y)
				check("spawned enemy acted in the enemy phase (struck or moved)", acted or movedOn,
					string.format("struck %s, now %s", tostring(acted), u and string.format("%d,%d", u.x, u.y) or "dead"))
				unit_line("turn2", spawned.unit)
			end
			if removed then
				check("removed enemy stayed out of the enemy phase", not seenRemoved and units.get(removed.unit) == nil)
			end
		end
	end
end)
