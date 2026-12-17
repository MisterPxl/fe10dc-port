--!strict
-- In-game checks of fe10.map 1.1 (lot C of docs/port/DOMAIN_SERVICES_PLAN.md); run with
-- tools/port/script_checks/c/check.sh OUT MODE (it generates res/expected.luau from
-- tools/formats/mapdata.py and dispos.py and gives bot.txt to the test bot).
-- Mode 0 observes only. Mode 1 also blocks one tile of Edward's range with a terrain override,
-- tries the refused door and chest writes, and turns fog of war on and off at turn 2.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local game = require("fe10.game")
local units = require("fe10.units")
local map = require("fe10.map")
local E = require("./expected")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame = 0
local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
local function check(ok: boolean, what: string)
	log.info(string.format("%s f=%d %s", ok and "PASS" or "FAIL", frame, what))
end
out("mode " .. mode)

-- The tile the check blocks (mode 1): next to Edward's tile at turn 1, inside his range, free.
local TX, TY = 11, 11
local BLOCK = 131 -- TerrainData 131 (樽, barrels): no movement type of this map can enter it

local function find(pid: string): number?
	for i = 1, 254 do
		local u = units.get(i)
		if u and u.pid == pid then return i end
	end
	return nil
end

local function bits(grid: buffer, w: number, x: number, y: number): number
	return buffer.readu8(grid, x + y * w)
end

local function count(grid: buffer, mask: number): number
	local n = 0
	for i = 0, buffer.len(grid) - 1 do
		if bit32.band(buffer.readu8(grid, i), mask) ~= 0 then n += 1 end
	end
	return n
end

local function show(grid: buffer, w: number, h: number, x0: number, y0: number, x1: number, y1: number, label: string)
	for y = math.max(0, y0), math.min(h - 1, y1) do
		local row = {}
		for x = math.max(0, x0), math.min(w - 1, x1) do
			local b = bits(grid, w, x, y)
			table.insert(row, b == 0 and "." or b == 1 and "m" or b == 2 and "a" or "M")
		end
		out(string.format("%s y=%2d x=%d..: %s", label, y, math.max(0, x0), table.concat(row)))
	end
end

local function overrides(): { [number]: number }
	local o = {}
	for _, ob in map.objects() do
		if ob.type == 0x11 then o[ob.x + ob.y * 64] = ob.data[1] end
	end
	return o
end

-- runtime terrain against mapdata.py, with the game's own overrides (object type 0x11) applied
local function terrain_mismatches(w: number, h: number): number
	local o = overrides()
	local bad = 0
	for y = 0, h - 1 do
		for x = 0, w - 1 do
			local want = o[x + y * 64] or E.terrain[y + 1][x + 1]
			if map.terrain(x, y) ~= want then
				bad += 1
				if bad <= 5 then out(string.format("terrain %d,%d game %s expected %d", x, y, tostring(map.terrain(x, y)), want)) end
			end
		end
	end
	return bad
end

local function stage_static(w: number, h: number)
	-- fog of war: mode against the map header (mapdata.py fow_mode), visibility layer
	local fog = map.fog()
	check(fog == E.fog, string.format("fog mode %s, mapdata.py %d", tostring(fog), E.fog))
	local vis = 0
	for y = 0, h - 1 do for x = 0, w - 1 do if map.visible(x, y) then vis += 1 end end end
	check(vis == w * h and map.visible(-1, 0) == nil and map.visible(w, 0) == nil,
		string.format("visible %d of %d tiles without fog (mode %s)", vis, w * h, tostring(fog)))

	-- map objects and terrain
	local objs = map.objects()
	for _, ob in objs do
		out(string.format("object x=%d y=%d type=0x%02x ext=%d data=%d,%d,%d,%d", ob.x, ob.y, ob.type, ob.ext,
			ob.data[1], ob.data[2], ob.data[3], ob.data[4]))
	end
	out("objects " .. #objs)
	check(terrain_mismatches(w, h) == 0, string.format("terrain %dx%d equals mapdata.py with the game's overrides", w, h))

	-- doors and chests: no door object on this map (mapdata.py: no mapdesc with flags 0x1000 and not 0x10)
	local doors, chests = 0, 0
	for y = 0, h - 1 do
		for x = 0, w - 1 do
			if map.door(x, y) ~= nil then doors += 1 end
			if map.chest(x, y) ~= nil then chests += 1 end
		end
	end
	check(doors == 0 and E.door_descs == 0, string.format("door objects %d, mapdata.py door descs %d", doors, E.door_descs))
	out(string.format("tiles with a chest-lookup object %d (the game's TBoxOpen lookup, animated props included)", chests))

	-- dispos: every group the game has loaded, against dispos.py
	local loaded, units_ok, units_bad = 0, 0, 0
	for name, want in E.dispos do
		local got = map.dispos(name)
		if got then
			loaded += 1
			if #got ~= #want then units_bad += 1; out(string.format("dispos %s count %d expected %d", name, #got, #want)) end
			for i = 1, math.min(#got, #want) do
				local a, b = got[i], want[i]
				local same = a.serial == b.serial and a.flags == b.flags and a.pid == b.pid and a.jid == b.jid and a.x == b.x
					and a.y == b.y and a.x_end == b.x_end and a.y_end == b.y_end and a.level == b.level and a.army == b.army
					and #a.items == #b.items
				for k = 1, math.min(#a.items, #b.items) do if a.items[k] ~= b.items[k] then same = false end end
				if same then units_ok += 1 else
					units_bad += 1
					out(string.format("dispos %s #%d %s %s %d,%d differs", name, i, a.pid or "?", a.jid or "?", a.x, a.y))
				end
			end
			out(string.format("dispos %s loaded, %d units", name, #got))
		end
	end
	check(loaded > 0 and units_bad == 0, string.format("dispos: %d groups loaded, %d units equal dispos.py, %d differ", loaded, units_ok, units_bad))
	check(map.dispos("bmap9999_none_h") == nil and map.dispos("../x") == nil and map.dispos("") == nil,
		"dispos: unknown group and bad names give nil")
end

local function enemies(): { number }
	local l = {}
	for i = 1, 254 do
		local u = units.get(i)
		if u and u.side == 1 and map.unit(u.x, u.y) == i then table.insert(l, i) end
	end
	return l
end

local function stage_range(w: number, h: number, ed: number)
	local u = units.get(ed) :: any
	local r1 = map.range(ed) :: buffer
	local r2 = map.range(ed) :: buffer
	show(r1, w, h, u.x - 7, u.y - 7, u.x + 7, u.y + 7, "edward")
	check(bits(r1, w, u.x, u.y) % 2 == 1 and buffer.tostring(r1) == buffer.tostring(r2),
		string.format("range of Edward at %d,%d: %d move tiles, %d attack tiles; own tile movable, same twice",
			u.x, u.y, count(r1, 1), count(r1, 2)))
	-- danger zone of the enemy army = the OR of each enemy's range
	local d = map.danger(1) :: buffer
	local union = buffer.create(w * h)
	local l = enemies()
	for _, e in l do
		local r = map.range(e) :: buffer
		for i = 0, w * h - 1 do buffer.writeu8(union, i, bit32.bor(buffer.readu8(union, i), buffer.readu8(r, i))) end
	end
	check(#l > 0 and buffer.tostring(d) == buffer.tostring(union),
		string.format("danger(1) of %d enemies = OR of their ranges (%d attack tiles)", #l, count(d, 2)))
	show(d, w, h, 0, 0, w - 1, h - 1, "danger")
	check(not pcall(map.danger, 4) and map.range(254) == nil, "danger(4) refused, range of an empty slot nil")
	return r1
end

local function stage_edit(w: number, h: number, ed: number, before: buffer)
	check(bits(before, w, TX, TY) % 2 == 1 and map.unit(TX, TY) == nil,
		string.format("tile %d,%d is a free move tile of Edward before the edit (terrain %s)", TX, TY, tostring(map.terrain(TX, TY))))
	local old = map.terrain(TX, TY)
	check(not pcall(map.set_terrain, TX, TY, 199) and not pcall(map.set_terrain, -1, 0, 1)
		and not pcall(map.set_terrain, w, 0, 1) and map.terrain(TX, TY) == old, "set_terrain refusals (id 199, outside the map)")
	map.set_terrain(TX, TY, BLOCK)
	local after = map.range(ed) :: buffer
	check(map.terrain(TX, TY) == BLOCK and overrides()[TX + TY * 64] == BLOCK,
		string.format("terrain %d,%d %d -> %d, override object type 0x11 present", TX, TY, old or -1, BLOCK))
	check(bits(after, w, TX, TY) % 2 == 0, string.format("tile %d,%d left Edward's move range (%d -> %d move tiles)",
		TX, TY, count(before, 1), count(after, 1)))
	show(after, w, h, TX - 7, TY - 7, TX + 7, TY + 7, "edward-after")
	check(terrain_mismatches(w, h) == 0, "the rest of the terrain unchanged (mapdata.py with overrides)")
	-- doors and chests: this map has none the game's commands accept; the writes refuse
	check(not pcall(map.set_door, TX, TY, true), "set_door refused on a tile without a door object")
	check(not pcall(map.set_chest, TX, TY, true), "set_chest refused on a tile without a chest object")
	check(not pcall(map.set_fog, 4), "set_fog(4) refused")
end

-- state
local stage = 0
local ed: number? = nil
local edStart = { x = 0, y = 0 }
local atT = false
local phaseStart: { [number]: { x: number, y: number, range: buffer } } = {}
local danger1: buffer? = nil
local hpAtPhase: { [number]: number } = {}
local lastPos: { [number]: { x: number, y: number } } = {}
local turn2 = 0
local fogDone = false

local function positions()
	for i = 1, 254 do
		local u = units.get(i)
		if u then lastPos[i] = { x = u.x, y = u.y } end
	end
end

game.on_phase(function(p)
	local st = game.state()
	out(string.format("phase %d turn %d", p, st.turn))
	if st.chapter ~= 1 or stage < 1 then return end
	local sz = map.size()
	if p == 1 and st.turn == 1 then
		-- hook decision evidence: the watcher runs before the AI moved any enemy
		local moved = 0
		for _, e in enemies() do
			local u = units.get(e) :: any
			local was = lastPos[e]
			if was and (was.x ~= u.x or was.y ~= u.y) then moved += 1 end
			phaseStart[e] = { x = u.x, y = u.y, range = map.range(e) :: buffer }
		end
		danger1 = map.danger(1)
		for i = 1, 254 do
			local u = units.get(i)
			if u and u.side == 0 then hpAtPhase[i] = u.hp end
		end
		check(moved == 0, string.format("on_phase(1): no enemy has moved yet (%d enemies)", #enemies()))
	elseif p == 0 and st.turn == 2 and danger1 then
		local inside, total = 0, 0
		for e, s in phaseStart do
			local u = units.get(e)
			if u and map.unit(u.x, u.y) == e then
				total += 1
				if bits(s.range, sz.w, u.x, u.y) % 2 == 1 then inside += 1
				else out(string.format("enemy %d moved %d,%d -> %d,%d outside its range", e, s.x, s.y, u.x, u.y)) end
				if u.x ~= s.x or u.y ~= s.y then out(string.format("enemy %d moved %d,%d -> %d,%d", e, s.x, s.y, u.x, u.y)) end
			end
		end
		check(total > 0 and inside == total, string.format("enemy phase: %d of %d enemies ended on a tile of their range at phase start", inside, total))
		local hurt, inDanger = 0, 0
		for i, hp in hpAtPhase do
			local u = units.get(i)
			if u and u.hp < hp then
				hurt += 1
				if bit32.band(bits(danger1 :: buffer, sz.w, u.x, u.y), 2) ~= 0 then inDanger += 1 end
				out(string.format("player unit %d hp %d -> %d at %d,%d", i, hp, u.hp, u.x, u.y))
			end
		end
		if hurt > 0 then
			check(inDanger == hurt, string.format("enemy phase: %d of %d player units hit stood in danger(1) at phase start", inDanger, hurt))
		else
			out("enemy phase: no player unit lost HP (danger zone against attacks not observed)")
		end
	end
end)

local function show_vis(w: number, h: number)
	for y = 0, h - 1 do
		local row = {}
		for x = 0, w - 1 do table.insert(row, map.visible(x, y) and "o" or ".") end
		out(string.format("visible y=%2d %s", y, table.concat(row)))
	end
end

local function fog_check(w: number, h: number)
	-- the visibility rule of fn_80114D00: tiles within each player-side unit's sight (diamonds);
	-- an enemy on a hidden tile gets unit flag 0x40
	local players: { { x: number, y: number } } = {}
	for i = 1, 254 do
		local u = units.get(i)
		if u and u.side ~= 1 and map.unit(u.x, u.y) == i then table.insert(players, { x = u.x, y = u.y }) end
	end
	local vis, own = 0, 0
	for y = 0, h - 1 do for x = 0, w - 1 do if map.visible(x, y) then vis += 1 end end end
	for _, p in players do if map.visible(p.x, p.y) then own += 1 end end
	-- every visible tile lies in a full diamond around a player unit
	local radius: { number } = {}
	for k, p in players do
		local r = 0
		while true do
			local full = true
			for y = p.y - (r + 1), p.y + r + 1 do
				for x = p.x - (r + 1), p.x + r + 1 do
					if math.abs(x - p.x) + math.abs(y - p.y) <= r + 1 and x >= 0 and y >= 0 and x < w and y < h and not map.visible(x, y) then full = false end
				end
			end
			if not full or r > 20 then break end
			r += 1
		end
		radius[k] = r
	end
	local stray = 0
	for y = 0, h - 1 do
		for x = 0, w - 1 do
			if map.visible(x, y) then
				local covered = false
				for k, p in players do if math.abs(x - p.x) + math.abs(y - p.y) <= radius[k] then covered = true end end
				if not covered then stray += 1 end
			end
		end
	end
	local hidden_ok, hidden, shown = true, 0, 0
	for i = 1, 254 do
		local u = units.get(i)
		if u and u.side == 1 and u.hp > 0 and u.x >= 0 and u.y >= 0 and u.x < w and u.y < h then
			local flagged = bit32.band(u.flags_lo, 0x40) ~= 0
			if map.visible(u.x, u.y) then shown += 1 else hidden += 1 end
			if flagged == (map.visible(u.x, u.y) == true) then hidden_ok = false end
		end
	end
	local rs = {}
	for _, r in radius do table.insert(rs, tostring(r)) end
	check(map.fog() == 1 and vis < w * h and own == #players and stray == 0,
		string.format("fog 1: %d visible tiles, all within the sight diamonds of %d player-side units (radius %s)", vis, #players, table.concat(rs, ",")))
	check(hidden_ok and hidden + shown > 0, string.format("fog 1: %d enemies on hidden tiles have flag 0x40, %d on visible tiles do not", hidden, shown))
	show_vis(w, h)
end

host.on_update(function()
	frame += 1
	local st = game.state()
	if st.chapter ~= 1 then return end
	local sz = map.size()
	if sz.w == 0 then return end
	if stage == 0 and frame % 10 == 0 then
		local mi = find("PID_MICAIAH")
		ed = find("PID_EDDIE")
		local m = mi and units.get(mi)
		if m and ed and bit32.band(m.flags_lo, 1) == 1 and st.phase == 0 then
			stage = 1
			check(sz.w == E.w and sz.h == E.h, string.format("map %dx%d, mapdata.py %s %dx%d", sz.w, sz.h, E.map, E.w, E.h))
			stage_static(sz.w, sz.h)
			local u = units.get(ed :: number) :: any
			edStart = { x = u.x, y = u.y }
			local before = stage_range(sz.w, sz.h, ed :: number)
			if mode == 1 then stage_edit(sz.w, sz.h, ed :: number, before) end
			positions()
		end
	elseif stage == 1 then
		local u = ed and units.get(ed)
		if u and u.x == TX and u.y == TY then atT = true end
		if frame % 30 == 0 then positions() end
		if st.phase ~= 0 then
			stage = 2
			-- the later position: the bot put the cursor on the tile and pressed OK
			if mode == 1 then
				check(not atT, string.format("Edward never stood on the blocked tile %d,%d (the game refused the move)", TX, TY))
			else
				check(atT, string.format("Edward stood on %d,%d (no edit in mode 0)", TX, TY))
			end
		end
	elseif stage == 2 and st.turn == 2 and st.phase == 0 then
		turn2 += 1
		if mode == 1 and turn2 == 150 then
			map.set_fog(1)
			fog_check(sz.w, sz.h)
		elseif mode == 1 and turn2 == 900 and not fogDone then
			fogDone = true
			map.set_fog(E.fog)
			local vis = 0
			for y = 0, sz.h - 1 do for x = 0, sz.w - 1 do if map.visible(x, y) then vis += 1 end end end
			local flagged = 0
			for i = 1, 254 do
				local u = units.get(i)
				if u and u.side == 1 and bit32.band(u.flags_lo, 0x40) ~= 0 then flagged += 1 end
			end
			check(map.fog() == E.fog and vis == sz.w * sz.h and flagged == 0,
				string.format("fog back to %d: %d of %d tiles visible, %d enemies flagged hidden", E.fog, vis, sz.w * sz.h, flagged))
			map.set_terrain(TX, TY, nil)
			check(map.terrain(TX, TY) == E.terrain[TY + 1][TX + 1] and overrides()[TX + TY * 64] == nil,
				string.format("override removed: terrain %d,%d back to %s", TX, TY, tostring(map.terrain(TX, TY))))
		end
	end
end)
