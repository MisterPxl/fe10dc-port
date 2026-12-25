--!strict
-- In-game checks of lot D1 (fe10.battle on_strikes, on_follow_up, on_triangle, on_affinity,
-- on_biorhythm); run with tools/port/script_checks/d1/run.sh, which also reads the state dump.
-- Changes (mode 1) start at the second entry of chapter 1 (after the tutorial maps), as in the
-- accept mod. Mode 1: a player attacker strikes 3 times per round and never follows up, an
-- enemy always follows up (the reverse of the speed rule in the checked battle), every strike deals 0 damage (nobody dies, so every strike is logged),
-- the triangle gives the player +7 damage / +33 hit (the enemy -7 / -33), the player's support
-- affinity +2 attack and chapter affinity +11 hit, the player's biorhythm hit +5, avoid +6,
-- crit +4, skill 0.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")
local game = require("fe10.game")
local units = require("fe10.units")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame = 0
local ch1 = 0
local function out(s: string) log.info(string.format("f=%d d1 %s", frame, s)) end
out("mode " .. mode)

host.on_update(function() frame += 1 end)
game.on_chapter(function(c) if c == 1 then ch1 += 1 end end)

local function active(): boolean return mode == 1 and ch1 >= 2 end
local function side_of(u: number?): number?
	if not u then return nil end
	local r = units.get(u)
	return r and r.side
end

-- counts and the last values each hook left for a unit (after this mod's own change)
local n = { strikes_battle = 0, strikes_forecast = 0, follow_battle = 0, follow_forecast = 0, triangle = 0,
	affinity = 0, bio = 0, forecast = 0 }
local tri: { [number]: { damage: number, hit: number } } = {}
local aff: { [number]: { [string]: { [string]: number } } } = {}
local bio: { [number]: { [string]: number } } = {}
local last_line: { [string]: string } = {}
local function once(key: string, line: string)
	if last_line[key] ~= line then last_line[key] = line; out(line) end
end

battle.on_strikes(function(e)
	if e.forecast then n.strikes_forecast += 1 else n.strikes_battle += 1 end
	local v = e.strikes
	if active() then v = side_of(e.attacker) == 0 and 3 or e.strikes end
	local line = string.format("strikes %s attacker=%s defender=%s game=%d -> %d", e.forecast and "forecast" or "battle",
		tostring(e.attacker), tostring(e.defender), e.strikes, v)
	if e.forecast then once("sf" .. tostring(e.attacker), line) else out(line) end
	if v ~= e.strikes then return v end
	return nil
end)

battle.on_follow_up(function(e)
	if e.forecast then n.follow_forecast += 1 else n.follow_battle += 1 end
	local v = e.follow_up
	if active() then v = side_of(e.attacker) ~= 0 end
	local rule = e.attacker_speed and e.defender_speed and e.attacker_speed >= e.defender_speed + 4
	local line = string.format("follow %s attacker=%s defender=%s speed=%s/%s game=%s -> %s", e.forecast and "forecast" or "battle",
		tostring(e.attacker), tostring(e.defender), tostring(e.attacker_speed), tostring(e.defender_speed), tostring(e.follow_up), tostring(v))
	if e.forecast then once("ff" .. tostring(e.attacker), line) else out(line) end
	if e.follow_up and not rule then out("follow-up: the game said yes below the speed rule") end
	if v ~= e.follow_up then return v end
	return nil
end)

battle.on_damage(function(e)
	if active() then return 0 end
	return nil
end)

battle.on_triangle(function(e)
	n.triangle += 1
	local r = { attacker_damage = e.attacker_damage, attacker_hit = e.attacker_hit, defender_damage = e.defender_damage,
		defender_hit = e.defender_hit }
	if active() then
		local p = side_of(e.attacker) == 0
		r.attacker_damage = p and 7 or -7; r.attacker_hit = p and 33 or -33
		r.defender_damage = p and -7 or 7; r.defender_hit = p and -33 or 33
	end
	for _, u in { e.attacker, e.defender } do
		local rec = u and units.get(u)
		if rec and #rec.items > 0 then once("weapon" .. tostring(u), string.format("weapon unit=%d side=%d iid=%s", u, rec.side, rec.items[1].iid or "?")) end
	end
	if e.attacker then tri[e.attacker] = { damage = r.attacker_damage, hit = r.attacker_hit } end
	if e.defender then tri[e.defender] = { damage = r.defender_damage, hit = r.defender_hit } end
	once("tri" .. tostring(e.attacker), string.format("triangle attacker=%s type=%d %d/%d defender=%s type=%d %d/%d -> %d/%d %d/%d", tostring(e.attacker),
		e.attacker_type, e.attacker_damage, e.attacker_hit, tostring(e.defender), e.defender_type, e.defender_damage, e.defender_hit,
		r.attacker_damage, r.attacker_hit, r.defender_damage, r.defender_hit))
	if active() then return r end
	return nil
end)

local aff_fields = { "attack", "defense", "hit", "avoid", "crit", "crit_avoid" }
battle.on_affinity(function(e)
	n.affinity += 1
	local r: { [string]: number } = {}
	for _, f in aff_fields do r[f] = (e :: any)[f] end
	if active() and side_of(e.unit) == 0 then
		if e.kind == "support" then r.attack += 2 else r.hit += 11 end
	end
	if e.unit then
		aff[e.unit] = aff[e.unit] or {}
		aff[e.unit][e.kind] = r
	end
	once("aff" .. e.kind .. tostring(e.unit), string.format("affinity %s unit=%s %d %d %d %d %d %d", e.kind, tostring(e.unit), e.attack,
		e.defense, e.hit, e.avoid, e.crit, e.crit_avoid))
	if active() and side_of(e.unit) == 0 then return r end
	return nil
end)

battle.on_biorhythm(function(e)
	n.bio += 1
	local r = { hit = e.hit, avoid = e.avoid, crit = e.crit, skill = e.skill }
	if active() and side_of(e.unit) == 0 then r = { hit = e.hit + 5, avoid = e.avoid + 6, crit = e.crit + 4, skill = 0 } end
	if e.unit then bio[e.unit] = r end
	once("bio" .. tostring(e.unit), string.format("biorhythm unit=%s value=%s %d %d %d %d", tostring(e.unit), tostring(e.value),
		e.hit, e.avoid, e.crit, e.skill))
	if r.hit ~= e.hit or r.avoid ~= e.avoid or r.crit ~= e.crit or r.skill ~= e.skill then return r end
	return nil
end)

-- Independent formula (units.stats, data.get of the first item): attack = might + str + triangle
-- damage + both affinity attacks; hit = weapon hit + 2 skl + lck + triangle hit + biorhythm hit +
-- both affinity hits. Compared with the stats on_forecast sees after every hook of the same call.
local checked, mismatches, skipped = 0, 0, 0
local function expect(u: number?, side: any)
	if not u or side_of(u) ~= 0 then return end
	local unit = units.get(u)
	local st = units.stats(u)
	local t, b, a = tri[u], bio[u], aff[u]
	if not unit or not st or not t or not b or not a or not a.support or not a.chapter or #unit.items == 0 then skipped += 1; return end
	local item = data.find("item", unit.items[1].iid)
	local rec = item and data.get("item", item)
	if not rec or not rec.might or not rec.hit then skipped += 1; return end
	local atk = rec.might + st.str + t.damage + a.support.attack + a.chapter.attack
	local hit = rec.hit + 2 * st.skl + st.lck + t.hit + b.hit + a.support.hit + a.chapter.hit
	checked += 1
	local ok = atk == side.attack and hit == side.hit
	if not ok then mismatches += 1 end
	once("expect" .. u, string.format("formula unit=%d attack %d/%d hit %d/%d %s", u, side.attack, atk, side.hit, hit, ok and "ok" or "MISMATCH"))
end
battle.on_forecast(function(e)
	n.forecast += 1
	if ch1 >= 2 then
		expect(e.attacker.unit, e.attacker)
		expect(e.defender.unit, e.defender)
	end
	return nil
end)

-- Once: shortly before run_lot.sh closes the window (frame 34000), or at a clean quit, which FE10_FAST
-- does not always give.
local reported = false
local function report()
	if reported then return end
	reported = true
	local function check(name: string, ok: boolean) log.info((ok and "PASS " or "FAIL ") .. "d1 " .. name) end
	check("on_strikes called in battle and forecast", n.strikes_battle > 0 and n.strikes_forecast > 0)
	check("on_follow_up called in battle and forecast", n.follow_battle > 0 and n.follow_forecast > 0)
	check("on_triangle, on_affinity, on_biorhythm called", n.triangle > 0 and n.affinity > 0 and n.bio > 0)
	check(string.format("player attack and hit equal the formula (%d calls, %d mismatches, %d skipped)", checked, mismatches, skipped),
		checked > 0 and mismatches == 0)
	out(string.format("totals strikes=%d/%d follow=%d/%d triangle=%d affinity=%d bio=%d forecast=%d", n.strikes_battle,
		n.strikes_forecast, n.follow_battle, n.follow_forecast, n.triangle, n.affinity, n.bio, n.forecast))
end
host.on_update(function()
	if frame == 33500 then report() end
end)
host.on_shutdown(report)
