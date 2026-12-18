--!strict
-- Closing lot Z in-game check (docs/port/DOMAIN_SERVICES_PLAN.md): run with check.sh in this folder.
-- Both modes register the same handlers; they differ in one line.
--   Mode 0: observe. on_damage records the call and returns nil.
--   Mode 1: the first on_damage call of the checked battle (second prologue entry) records the
--     call and then raises an error, so the error happens while the game computes the battle.
--     The mod is stopped (SCRIPTING.md, rule 4): nothing of this mod runs afterwards.
-- 1. Failing handler: check.sh reads the log (a stopped mod prints nothing more, not even a
--    shutdown line), and compares the unit table of the dumps of both modes.
-- 2. Enemy unit (side 1): before the battle, for every unit with side 1, units.get, units.stats,
--    units.at and map.unit agree; the line "enemy ..." is compared with the dispos by compare.py;
--    on_forecast, with an enemy as attacker or defender, reports the same unit number.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local game = require("fe10.game")
local units = require("fe10.units")
local map = require("fe10.map")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame, ch1 = 0, 0
local function out(s: string) log.info(string.format("f=%d z %s", frame, s)) end
local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. "z " .. name .. (detail and (" (" .. detail .. ")") or ""))
end
out("mode " .. mode)

local function live(): boolean return ch1 >= 2 and game.state().chapter == 1 end

-- The enemies read before the battle: unit number -> pid, for the forecast comparison.
local enemies: { [number]: { pid: string?, x: number, y: number } } = {}
local enemies_done = false
local function items_text(r: any): string
	local t = {}
	for _, it in r.items do table.insert(t, string.format("%s", it.iid or "?")) end
	return table.concat(t, ",")
end

local function check_enemies()
	local seen = 0
	for i = 1, units.count() do
		local r = units.get(i)
		if r and r.side == 1 then
			seen += 1
			local st = units.stats(i)
			local at, mp = units.at(r.x, r.y), map.unit(r.x, r.y)
			out(string.format("enemy unit=%d pid=%s jid=%s level=%d hp=%d hp_max=%s x=%d y=%d items=%s", i, tostring(r.pid), tostring(r.jid),
				r.level, r.hp, st and tostring(st.hp_max) or "nil", r.x, r.y, items_text(r)))
			enemies[i] = { pid = r.pid, x = r.x, y = r.y }
			check(string.format("enemy %d (%s): units.at and map.unit of its own tile (%d,%d) are itself", i, tostring(r.pid), r.x, r.y),
				at == i and mp == i, string.format("units.at %s, map.unit %s", tostring(at), tostring(mp)))
			check(string.format("enemy %d: units.stats exists and hp_max equals its HP at the start", i), st ~= nil and st.hp_max == r.hp,
				st and string.format("hp %d, hp_max %d", r.hp, st.hp_max) or "nil")
			check(string.format("enemy %d: inventory is read (%d items)", i, #r.items), #r.items > 0 and r.items[1].iid ~= nil)
		end
	end
	out(string.format("enemies seen %d", seen))
	check("enemy units found (side 1)", seen > 0, tostring(seen))
end

-- Forecasts: one line and one PASS/FAIL per role and unit.
local fseen: { [string]: boolean } = {}
local fcalls = 0
battle.on_forecast(function(e)
	fcalls += 1
	-- The first forecast of the second prologue entry: the enemies stand where the opening
	-- cutscene left them (a read at the first player phase would see them still walking).
	if not enemies_done and live() then enemies_done = true; check_enemies() end
	if not enemies_done then return nil end
	for _, role in { "attacker", "defender" } do
		local s = (e :: any)[role]
		local u: number? = s.unit
		local r = u and units.get(u)
		if r and r.side == 1 then
			local key = role .. tostring(u)
			if not fseen[key] then
				fseen[key] = true
				local en = enemies[u :: number]
				local ok = en ~= nil and en.pid == r.pid and units.at(r.x, r.y) == u and map.unit(r.x, r.y) == u
				out(string.format("forecast enemy-as-%s unit=%d pid=%s", role, u :: number, tostring(r.pid)))
				check(string.format("forecast enemy-as-%s reports unit %d, the enemy read before the battle (%s), standing on its tile", role,
					u :: number, tostring(r.pid)), ok)
			end
		end
	end
	return nil
end)

-- The handlers of the failing-handler check.
local calls, calls_b, phases = 0, 0, 0
battle.on_damage(function(e)
	calls += 1
	out(string.format("on_damage call %d attacker=%s defender=%s damage=%d", calls, tostring(e.attacker), tostring(e.defender), e.damage))
	if mode == 1 and live() then
		out("on_damage raises now")
		error("z: handler fails on purpose")
	end
	return nil
end)
battle.on_damage(function(e)
	calls_b += 1
	out(string.format("second on_damage handler call %d", calls_b))
	return nil
end)
game.on_phase(function(p)
	phases += 1
	out(string.format("phase %d (turn %d)", p, game.state().turn))
end)
game.on_chapter(function(c) if c == 1 then ch1 += 1 end end)

host.on_update(function()
	frame += 1
	if frame % 600 == 0 then out("tick") end
end)

host.on_shutdown(function()
	out(string.format("shutdown: on_damage calls %d, second handler %d, phases %d, forecasts %d", calls, calls_b, phases, fcalls))
end)
