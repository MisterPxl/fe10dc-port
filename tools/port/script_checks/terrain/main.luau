--!strict
-- Logs what terrain does in the project that terrain/check.sh plays.
local log = require("fe10.log")
local host = require("fe10.host")
local map = require("fe10.map")
local units = require("fe10.units")
local battle = require("fe10.battle")
local rng = require("fe10.rng")

local seeded = false
host.on_update(function()
	if not seeded and units.at(7, 7) then
		seeded = true
		rng.seed(12345)
		log.info(string.format("TILES %d %d", map.terrain(10, 6) or -1, map.terrain(10, 7) or -1))
	end
end)

-- The phase of an enemy's biorhythm is random: leave it out of the numbers.
battle.on_biorhythm(function() return { hit = 0, avoid = 0, crit = 0, skill = 0 } end)
local last = ""
battle.on_forecast(function(f)
	local a, d = f.attacker, f.defender
	local line = string.format("attack %d-%d defense %d-%d avoid %d-%d", a.attack, d.attack, a.defense, d.defense, a.avoid, d.avoid)
	if line ~= last then log.info("FORECAST " .. line) end
	last = line
	return nil
end)
battle.on_strike(function(e)
	local a = e.attacker and units.get(e.attacker)
	log.info(string.format("STRIKE %s %s %d", if a then a.pid or "" else "", e.result or "", e.damage))
	return nil
end)

-- The HP of Nell when the player's turn comes back, before and after the healing.
local hp = -1
host.on_update(function()
	local u = units.at(10, 7)
	local unit = u and units.get(u)
	if unit and unit.hp ~= hp then
		hp = unit.hp
		log.info(string.format("HP %d", hp))
	end
end)
