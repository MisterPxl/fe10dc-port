--!strict
-- The rules of the project that gba/check.sh plays, and a log of what they give.
local log = require("fe10.log")
local host = require("fe10.host")
local units = require("fe10.units")
local battle = require("fe10.battle")
local rng = require("fe10.rng")
local gba = require("./gba")

local rules = true -- make.py plain turns this off
if rules then gba.apply({ bosses = { PID_watch = true } }) end

-- The formulas alone, on fixed numbers.
local function exp(l1: number, l2: number, dealt: boolean, killed: boolean, bonus: number, promoted: number?)
	return gba.exp({ level = l1, power = 3 }, { level = l2, power = 3, promoted = promoted }, dealt, killed, bonus)
end
log.info(string.format("EXP %d %d %d %d %d %d", exp(1, 2, false, false, 0), exp(1, 2, true, false, 0), exp(1, 2, true, true, 0),
	exp(20, 1, true, true, 0), exp(1, 4, true, true, 40), exp(10, 5, true, true, 0, 60)))
-- Three times 5 on 2, three times 8 on 10; an effect that the game has cancelled; an attack of 0 by a skill.
log.info(string.format("STRONG %d %d %d %d", gba.effective(17, 2, 4), gba.effective(34, 10, 8), gba.effective(5, 2, 4), gba.effective(6, 6, 0)))
local rolls = 0
local function sequence(list: { number }): () -> number
	rolls = 0
	return function() rolls += 1 return list[(rolls - 1) % #list + 1] end
end
local function gains(growths: { number }, list: { number })
	log.info(string.format("GAINS %s after %d", table.concat(gba.gains(growths, sequence(list)), "/"), rolls))
end
gains({ 50, 50 }, { 49, 50 })               -- the first roll is enough
gains({ 50, 50 }, { 99, 99, 99, 0 })        -- nothing, then the second
gains({ 50, 50 }, { 99 })                   -- nothing, three times
gains({ 120, 0 }, { 20 })                   -- one for sure, and 0 never rises

local seeded = false
host.on_update(function()
	if not seeded and units.at(7, 7) then
		seeded = true
		rng.seed(12345)
	end
end)

local last = ""
battle.on_forecast(function(f)
	local function text(s: typeof(f.attacker)): string
		return string.format("attack %d speed %d hit %d avoid %d rate %d crit %d", s.attack, s.speed, s.hit, s.avoid, s.hit_rate, s.crit_rate)
	end
	local a = f.attacker.unit and units.get(f.attacker.unit)
	local line = string.format("%s %s | %s", if a then a.pid or "" else "", text(f.attacker), text(f.defender))
	if line ~= last then log.info("FORECAST " .. line) end
	last = line
	return nil
end)
battle.on_strike(function(e)
	local a = e.attacker and units.get(e.attacker)
	log.info(string.format("STRIKE %s %s %d", if a then a.pid or "" else "", e.result or "", e.damage))
	return nil
end)
battle.on_exp(function(e)
	log.info(string.format("GAINED %d", e.exp))
	return nil
end)
battle.on_levelup_gain(function(e)
	log.info(string.format("LEVELUP %d %d%% %d", e.stat, e.growth, e.gain))
	return nil
end)
