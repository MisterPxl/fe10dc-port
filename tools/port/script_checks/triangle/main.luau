--!strict
-- Logs the triangle of each fight, with the names of the two weapons, and the attack and hit that come out of it.
local log = require("fe10.log")
local units = require("fe10.units")
local battle = require("fe10.battle")
local gba = require("./gba")

local rules = true -- make.py plain turns this off
if rules then gba.apply() end
-- It starts at random and changes the hit: without it, two fights differ by the triangle alone.
battle.on_biorhythm(function() return { hit = 0, avoid = 0, crit = 0, skill = 0 } end)

local said: { [string]: boolean } = {}
local function once(line: string)
	if not said[line] then log.info(line) end
	said[line] = true
end
-- PID_hanger2 fights with the weapon hanger.
local function weapon(index: number?): string
	local unit = index and units.get(index)
	return ((unit and unit.pid or "PID_none0"):gsub("^PID_", ""):gsub("%d$", ""))
end
battle.on_triangle(function(e)
	once(string.format("TRIANGLE %s %s %d %d %d %d", weapon(e.attacker), weapon(e.defender), e.attacker_damage, e.attacker_hit, e.defender_damage, e.defender_hit))
	return nil
end)
battle.on_forecast(function(f)
	once(string.format("FORECAST %s %s %d %d %d %d", weapon(f.attacker.unit), weapon(f.defender.unit), f.attacker.attack, f.attacker.hit, f.defender.attack, f.defender.hit))
	return nil
end)
battle.on_strike(function(e)
	once(string.format("STRIKE %s %s", weapon(e.attacker), weapon(e.defender)))
	return nil
end)
