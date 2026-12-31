--!strict
-- In-game side of rings/check.sh: every strike with its damage, and the rates of both sides before a fight. Then every blow hits.
local log = require("fe10.log")
local battle = require("fe10.battle")
local game = require("fe10.game")
local units = require("fe10.units")

local function name(index: number?): string
	local u = index and units.get(index)
	return u and string.sub(u.pid or "", 5) or "?"
end

local told: { [string]: boolean } = {}
battle.on_forecast(function(f)
	local now = game.state()
	local a, d = f.attacker, f.defender
	if not d.unit or name(d.unit) == "?" then return nil end
	local line = string.format("RATES T%d P%d %s hit %d crit %d, %s hit %d crit %d", now.turn, now.phase, name(a.unit), a.hit_rate, a.crit_rate, name(d.unit), d.hit_rate, d.crit_rate)
	if not told[line] then
		told[line] = true
		log.info(line)
	end
	return { attacker = { hit_rate = 100 }, defender = { hit_rate = 100 } }
end)
battle.on_strike(function(e)
	local now = game.state()
	log.info(string.format("STRIKE T%d P%d %s %s %d", now.turn, now.phase, name(e.attacker), tostring(e.result), e.damage))
	return nil
end)
