--!strict
-- In-game check of fe10.map on_deploy, fe10.units on_side, fe10.battle on_proc, on_counter and
-- on_action_exp. Run with
--   tools/port/script_checks/run_lot.sh tools/port/script_checks/g OUT 0|1 40000
-- Mode 0 observes: every record on_deploy shows equals the one map.dispos reads from the disc file,
-- and no activation roll happens (nobody on the map has such a skill).
-- Mode 1 changes every PID_GOON at deployment (level 5, +6 HP, Counter and Pavise, a Vulnerary) and
-- checks the units the game made of it; the first strike that can roll Pavise is forced to activate
-- it, later ones not; Counter sends damage back, which on_counter changes to 3; Sacrifice's EXP is
-- replaced by 33; a removed unit and every death are reported by on_side.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")
local units = require("fe10.units")
local map = require("fe10.map")
local rng = require("fe10.rng")
local battle = require("fe10.battle")
local game = require("fe10.game")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame = 0
local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. name .. (detail and (" (" .. detail .. ")") or ""))
end

local LEVEL, HP, COUNTER_DAMAGE, ACTION_EXP = 5, 6, 3, 33
local SKILLS = { "SID_COUNTER", "SID_PAVIS" }
local GROUPS = { "bmap0101_mikata_n", "bmap0101_teki_n", "bmap0101_z01_n" }

-- on_deploy ------------------------------------------------------------------
local deployed: { [number]: any } = {}
local calls = 0
map.on_deploy(function(u)
	calls += 1
	deployed[u.serial] = u
	if mode ~= 1 or u.pid ~= "PID_GOON" then return nil end
	-- The record is read several times: change it from what is fixed, never by adding to it.
	return { level = LEVEL, stat_mod = { hp = HP }, skills = SKILLS, items = { "IID_BRONZEAXE", "IID_VULNERARY/D" } }
end)

-- on_side ---------------------------------------------------------------------
local sides: { any } = {}
units.on_side(function(m)
	table.insert(sides, m)
	out(string.format("side unit %d %s %d -> %d%s", m.unit, m.pid, m.from, m.to, m.dead and " dead" or ""))
end)
local function side_move(unit: number, from: number): any
	for _, m in sides do if m.unit == unit and m.from == from then return m end end
	return nil
end

-- battle ------------------------------------------------------------------------
local marker_a = false
local procs, forced, pavise = 0, 0, 0
local counters, last_counter = 0, nil :: any
local nullified_seen = false
local hp: { [number]: number } = {} -- what the strikes and counters reported leave each unit
battle.on_forecast(function(info)
	if not marker_a then return nil end
	return { attacker = { hit_rate = 100, crit_rate = 0 } }
end)
battle.on_proc(function(p)
	procs += 1
	out(string.format("proc %s unit %s opponent %s rate %d game %s", p.skill, tostring(p.unit), tostring(p.opponent), p.rate, tostring(p.proc)))
	if mode ~= 1 or not marker_a then return nil end
	if p.skill == "SID_PAVIS" then
		pavise += 1
		if pavise == 1 then forced += 1 return true end
		return false
	end
	return true
end)
battle.on_strike(function(s)
	out(string.format("strike %s -> %s %s damage %d nullified %s hp %s", tostring(s.attacker), tostring(s.defender), tostring(s.result), s.damage,
		tostring(s.nullified), tostring(s.defender_hp)))
	if s.nullified then nullified_seen = true end
	if marker_a and s.defender and s.defender_hp and s.result ~= "miss" then
		hp[s.defender] = math.max(0, s.defender_hp - (s.nullified and 0 or s.damage))
	end
	return nil
end)
battle.on_counter(function(c)
	counters += 1
	out(string.format("counter by %s on %s damage %d hp %s skill %s", tostring(c.attacker), tostring(c.defender), c.damage, tostring(c.defender_hp),
		tostring(c.skill)))
	if not last_counter then last_counter = c end
	if c.defender and c.defender_hp then hp[c.defender] = math.max(0, c.defender_hp - (mode == 1 and COUNTER_DAMAGE or c.damage)) end
	return mode == 1 and COUNTER_DAMAGE or nil
end)
local action: any = nil
battle.on_action_exp(function(a)
	out(string.format("action exp unit %s base %d exp %d", tostring(a.unit), a.base, a.exp))
	action = a
	return mode == 1 and ACTION_EXP or nil
end)

local function find(pid: string): number?
	for i = 1, 254 do
		local u = units.get(i)
		if u and u.pid == pid and u.side <= 3 then return i end
	end
	return nil
end

local function deploy_checks()
	local n, bad = 0, {}
	for _, g in GROUPS do
		for _, d in map.dispos(g) or {} do
			local u = deployed[d.serial]
			if u then
				n += 1
				for _, k in { "pid", "jid", "x", "y", "x_end", "y_end", "level", "army", "flags" } do
					if (u :: any)[k] ~= (d :: any)[k] then
						table.insert(bad, string.format("%d.%s %s/%s", d.serial, k, tostring((u :: any)[k]), tostring((d :: any)[k])))
					end
				end
				if table.concat(u.items, ",") ~= table.concat(d.items, ",") then table.insert(bad, d.serial .. ".items " .. table.concat(u.items, ",")) end
			end
		end
	end
	check("on_deploy records equal map.dispos", n >= 6 and #bad == 0, string.format("%d records, %d calls %s", n, calls, table.concat(bad, " ")))
	local goons = 0
	for i = 1, 254 do
		local u = units.get(i) :: any
		if u and u.side == 1 and u.pid == "PID_GOON" then
			goons += 1
			local sk: { [string]: boolean } = {}
			for _, s in units.skills(i) or {} do sk[s.sid] = true end
			local items = {}
			for _, it in u.items do table.insert(items, it.iid) end
			local st = units.stats(i) :: any
			local has = sk.SID_COUNTER == true and sk.SID_PAVIS == true
			out(string.format("goon %d level %d hp %d/%d items %s counter+pavise %s", i, u.level, u.hp, st.hp_max, table.concat(items, ","), tostring(has)))
			if mode == 1 then
				check("goon " .. i .. ": level, skills and items of the change", u.level == LEVEL and has
					and table.concat(items, ",") == "IID_BRONZEAXE,IID_VULNERARY", string.format("level %d %s", u.level, table.concat(items, ",")))
				check("goon " .. i .. ": starts at full HP", u.hp == st.hp_max, string.format("%d/%d", u.hp, st.hp_max))
			else
				check("goon " .. i .. ": as the disc", u.level == 1 and not has and u.hp == 25)
			end
		end
	end
	check("three bandits", goons == 3, tostring(goons))
end

local removed: number? = nil
local removed_wait = 0
local micaiah_exp: number? = nil
local done: { [string]: boolean } = {}
local function marker(name: string, a: number, b: number, c: number): boolean
	local s = rng.state()
	if done[name] or s.a ~= a or s.b ~= b or s.c ~= c then return false end
	done[name] = true
	out("marker " .. name)
	return true
end

host.on_update(function()
	frame += 1
	if game.state().chapter ~= 1 then return end
	if marker("a", 0x1234, 0x5678, 0x9ABC) then
		marker_a = true
		deploy_checks()
		if mode == 0 then check("no roll without a skill", procs == 0, tostring(procs)) end
	elseif marker("hp", 0x7777, 0x7777, 0x7777) then
		local bad, n, dead = {}, 0, 0
		for i, want in hp do
			n += 1
			local u = units.get(i)
			if want == 0 then
				dead += 1
				local mv = side_move(i, 1) or side_move(i, 0)
				if not mv or not mv.dead or mv.to < 4 then table.insert(bad, i .. " defeated, no on_side") end
				if u and u.side <= 3 then table.insert(bad, i .. " still on the map") end
			elseif not u or u.hp ~= want then
				table.insert(bad, string.format("%d hp %s want %d", i, tostring(u and u.hp), want))
			end
		end
		check("HP and defeats after the battles are what the hooks said", n >= 2 and #bad == 0,
			string.format("%d units, %d defeated %s", n, dead, table.concat(bad, "; ")))
		if mode == 0 then check("a bandit was defeated", dead == 1, tostring(dead)) end
	elseif marker("b", 0x1111, 0x2222, 0x3333) then
		if mode == 1 then
			check("Pavise forced: on_strike says nullified", forced == 1 and nullified_seen)
			check("Counter: on_counter called", counters > 0 and last_counter.skill == "SID_COUNTER", tostring(last_counter and last_counter.skill))
		else
			check("no counter without the skill", counters == 0)
		end
		local m = find("PID_MICAIAH")
		micaiah_exp = m and (units.get(m) :: any).exp
		-- Micaiah next to Edward, for the bot's Sacrifice
		local e = find("PID_EDDIE")
		if m and e then
			local eu = units.get(e) :: any
			local ok, why = false, nil
			for _, d in { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } } do
				if not ok then ok, why = units.move(m, eu.x + d[1], eu.y + d[2]) end
			end
			out(string.format("Micaiah next to Edward: %s %s", tostring(ok), tostring(why)))
		end
	elseif marker("c", 0x4444, 0x5555, 0x6666) then
		local m = find("PID_MICAIAH")
		local now = m and (units.get(m) :: any).exp
		check("Sacrifice: on_action_exp called", action ~= nil and action.unit == m, action and string.format("base %d exp %d", action.base, action.exp))
		if action then
			local want = (micaiah_exp or 0) + (mode == 1 and ACTION_EXP or action.exp)
			check("Sacrifice: the EXP of the unit", now == want % 100, string.format("%s -> %s, want %d", tostring(micaiah_exp), tostring(now), want))
		end
		for i = 1, 254 do
			local u = units.get(i)
			if u and u.side == 1 and u.pid == "PID_GOON" then removed = i end
		end
		if removed then units.remove(removed) end
	end
	if removed and removed_wait < 5 then
		removed_wait += 1
		if removed_wait == 5 then
			local mv = side_move(removed, 1)
			check("units.remove reported by on_side", mv ~= nil and mv.pid == "PID_GOON" and mv.to == 4 and not mv.dead, mv and string.format("to %d", mv.to))
		end
	end
end)
