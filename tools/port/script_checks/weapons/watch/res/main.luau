--!strict
-- In-game side of weapons/check.sh: says every strike, with the HP of both sides before it and the HP of the attacker once the fight is over.
local log = require("fe10.log")
local battle = require("fe10.battle")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local function name(index: number?): string
	local u = index and units.get(index)
	return u and string.sub(u.pid or "", 5) or "?"
end

local ready = false
local hp: { [string]: number } = {}
host.on_update(function()
	if game.state().turn < 1 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if not u then continue end
		if not ready and u.pid == "PID_user3" then units.set(i, "hp", 5) end
		local who = name(i)
		if hp[who] and hp[who] ~= u.hp and ready then log.info(string.format("HP %s %d to %d", who, hp[who], u.hp)) end
		hp[who] = u.hp
	end
	ready = units.count() > 0
end)

local told = ""
battle.on_forecast(function(f)
	local a = f.attacker
	local now = string.format("SEEN %s attack %d defense %d crit %d", name(a.unit), a.attack, f.defender.defense, a.crit_rate)
	if now ~= told then
		told = now
		log.info(now)
	end
	return nil
end)
battle.on_strike(function(e)
	log.info(string.format("STRIKE %s %s %d of %d", name(e.attacker), tostring(e.result), e.damage, e.defender_hp or -1))
	return nil
end)
battle.on_counter(function(e)
	log.info(string.format("BACK %s gets %d of %d", name(e.defender), e.damage, e.defender_hp or -1))
	return nil
end)
