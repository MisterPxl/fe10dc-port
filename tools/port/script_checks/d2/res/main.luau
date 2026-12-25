--!strict
-- Lot D2 in-game check (docs/port/DOMAIN_SERVICES_PLAN.md): run with
--   tools/port/script_checks/run_lot.sh tools/port/script_checks/d2 OUT MODE 34000
-- Setup in both modes (second prologue entry only): enemy strikes get hit rate 0 through
-- on_forecast, so they miss, and player strikes get attack = defense + 2, so the enemy survives
-- to counter whatever the rolls; bot.txt sets Edward to 5 HP so that his Wrath is logged.
-- Mode 0 observes. Mode 1: on_strike gives a missed strike 1 damage (defender above 1 HP).
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local game = require("fe10.game")
local units = require("fe10.units")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame, ch1 = 0, 0
local strikes, misses, miss_hurt, hits_checked = 0, 0, 0, 0
local miss_ok, hit_ok, result_ok = true, true, true
local skills_seen, wrath_seen, wrath_listed = 0, false, false
local skill_ok = true
local counters, staff = 0, 0
local last_damage: number? = nil           -- the final on_damage value of the strike in progress
local expect: { [number]: number } = {}    -- unit -> HP the last hooked strike leaves
local last_strike = -1
local hp_checked, hp_ok = 0, true

local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
out("mode " .. mode)

local function live(): boolean return ch1 >= 2 and game.state().chapter == 1 end
local function side_of(u: number?): number
	if not u then return -2 end
	local r = units.get(u)
	return r and r.side or -2
end

local function check_hp()
	for u, e in expect do
		local r = units.get(u)
		local hp = r and r.hp or 0
		out(string.format("hp check unit %d expected %d got %d", u, e, hp))
		if hp ~= e then hp_ok = false end
		hp_checked += 1
	end
	expect = {}
end

host.on_update(function()
	frame += 1
	if last_strike >= 0 and frame - last_strike > 1200 then
		check_hp(); last_strike = -1
	end
end)
game.on_chapter(function(c) if c == 1 then ch1 += 1 end end)

battle.on_forecast(function(info)
	if not live() then return nil end
	local side = side_of(info.attacker.unit)
	if side == 1 then return { attacker = { hit_rate = 0 } } end
	-- player strikes deal 2 (6 on a crit, Wrath adds 50 crit after this hook): the enemy lives to counter
	if side == 0 then return { attacker = { attack = info.defender.defense + 2 } } end
	return nil
end)

battle.on_damage(function(info)
	if live() then last_damage = info.damage end
	return nil
end)

battle.on_skill(function(s)
	if not live() then return end
	skills_seen += 1
	out(string.format("skill %s code=%#x unit=%s attacker=%s defender=%s during=%s", s.skill, s.code,
		tostring(s.unit), tostring(s.attacker), tostring(s.defender), s.during))
	if s.skill == "SID_WRATH" then
		wrath_seen = true
		local r = s.unit and units.get(s.unit)
		if not r or r.pid ~= "PID_EDDIE" or s.unit ~= s.attacker or s.code ~= 0x49 then skill_ok = false end
	end
end)

battle.on_strike(function(info)
	if not live() then return nil end
	strikes += 1
	local names = {}
	for _, s in info.skills or {} do
		table.insert(names, s.skill .. "/" .. s.by)
		if s.skill == "SID_WRATH" then wrath_listed = true end
	end
	local dmg = info.damage
	if info.result == "miss" then
		misses += 1
		if info.damage ~= 0 then miss_ok = false end
		if mode == 1 and info.defender_hp and info.defender_hp > 1 then dmg = 1 end
	elseif info.result == "hit" or info.result == "crit" then
		-- no Miracle-type cap in the prologue: the final damage is on_damage's
		hits_checked += 1
		if last_damage ~= info.damage then hit_ok = false end
	else
		result_ok = false
	end
	last_damage = nil
	out(string.format("strike %s->%s %s damage=%d defender_hp=%s nullified=%s skills=[%s] -> %d", tostring(info.attacker),
		tostring(info.defender), tostring(info.result), info.damage, tostring(info.defender_hp), tostring(info.nullified),
		table.concat(names, ","), dmg))
	if info.defender and info.defender_hp then
		expect[info.defender] = math.max(0, info.defender_hp - dmg)
		last_strike = frame
	end
	if info.result == "miss" and dmg > 0 then miss_hurt += 1 end
	if dmg ~= info.damage then return dmg end
	return nil
end)

battle.on_counter(function(info)
	counters += 1
	out(string.format("counter %s->%s %s damage=%d", tostring(info.attacker), tostring(info.defender), tostring(info.skill), info.damage))
	return nil
end)

battle.on_staff_exp(function(info)
	staff += 1
	out(string.format("staff exp unit=%s target=%s item=%s exp=%d", tostring(info.unit), tostring(info.target), tostring(info.item), info.exp))
	return nil
end)

-- Once: shortly before run_lot.sh closes the window (frame 34000), or at a clean quit, which FE10_FAST
-- does not always give.
local reported = false
local function report()
	if reported then return end
	reported = true
	if last_strike >= 0 then check_hp() end
	local function check(name: string, ok: boolean) log.info((ok and "PASS " or "FAIL ") .. name) end
	check("on_strike fired", strikes > 0)
	check("on_strike results named", result_ok)
	check("on_strike hit damage equals on_damage", hits_checked > 0 and hit_ok)
	check("on_strike miss damage 0 from the game", misses > 0 and miss_ok)
	check("on_skill Wrath of Edward", wrath_seen and skill_ok)
	check("on_strike skills list Wrath", wrath_listed)
	check("strike damage equals HP lost", hp_checked > 0 and hp_ok)
	if mode == 1 then check("miss with damage 1 changed HP", miss_hurt > 0 and hp_ok) end
	out(string.format("totals strikes=%d misses=%d hits=%d skills=%d counters=%d staff=%d hp_checks=%d miss_hurt=%d",
		strikes, misses, hits_checked, skills_seen, counters, staff, hp_checked, miss_hurt))
end
host.on_update(function()
	if frame == 33500 then report() end
end)
host.on_shutdown(report)
