--!strict
-- Logs each strike, with where both stand, and the attack and hit of each forecast. The flat map has a margin of 7 columns and 6 rows.
local log = require("fe10.log")
local game = require("fe10.game")
local units = require("fe10.units")
local battle = require("fe10.battle")
local gba = require("./gba")

local rules = true -- make.py plain turns this off
if rules then gba.apply() end
-- It starts at random and changes the hit.
battle.on_biorhythm(function() return { hit = 0, avoid = 0, crit = 0, skill = 0 } end)

local function who(index: number?): string
	local u = index and units.get(index)
	return if u then string.format("%s@%d,%d", (u.pid:gsub("^PID_", "")), u.x - 7, u.y - 6) else "nobody"
end
local said: { [string]: boolean } = {}
battle.on_forecast(function(f)
	local line = string.format("FORECAST T%d %s %s %s %d", game.state().turn, who(f.attacker.unit), who(f.defender.unit), f.attacker.weapon or "-", f.attacker.attack)
	if not said[line] then log.info(line) end
	said[line] = true
	return nil
end)
battle.on_strike(function(e)
	log.info(string.format("STRIKE T%d %s %s", game.state().turn, who(e.attacker), who(e.defender)))
	return nil
end)
