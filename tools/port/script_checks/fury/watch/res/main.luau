--!strict
-- In-game side of fury/check.sh: says the turn, who strikes whom, and where each unit is once it stays there.
local log = require("fe10.log")
local battle = require("fe10.battle")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local function name(index: number?): string
	local u = index and units.get(index)
	return u and string.sub(u.pid or "", 5) or "?"
end

local turn, phase = 0, -1
local last: { [string]: string } = {}
local said: { [string]: string } = {}
local still: { [string]: number } = {}
host.on_update(function()
	local now = game.state()
	if now.turn < 1 then return end
	if now.turn ~= turn or now.phase ~= phase then
		turn, phase = now.turn, now.phase
		log.info(string.format("TURN %d phase %d", turn, phase))
	end
	for i = 1, units.count() do
		local u = units.get(i)
		if not u then continue end
		local who = name(i)
		local uses = ""
		for _, item in u.items do uses ..= " " .. tostring(item.uses) end
		local is = string.format("at %d,%d hp %d uses%s", u.x, u.y, u.hp, uses)
		still[who] = if is == last[who] then (still[who] or 0) + 1 else 0
		last[who] = is
		if still[who] == 20 and said[who] ~= is then
			said[who] = is
			log.info(string.format("IS %s %s", who, is))
		end
	end
end)
battle.on_strike(function(e)
	log.info(string.format("STRIKE %s %s", name(e.attacker), name(e.defender)))
	return nil
end)
