--!strict
-- In-game side of rods/check.sh: says what each unit is, first and whenever it changes and then stays so for a while.
-- The one in need of a healer is wounded as the turn of that healer comes: the staff takes whoever needs it.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local last: { [string]: string } = {}
local said: { [string]: string } = {}
local still: { [string]: number } = {}
local ready = false

host.on_update(function()
	if game.state().turn < 1 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		local s = units.stats(i)
		if not u or not s then continue end
		local pid = string.sub(u.pid or "", 5)
		if not ready then
			if pid == "friend3" then units.set_item_uses(i, 1, 2) end
			if pid == "friend5" or pid == "friend6" then units.set(i, "hp", 1) end
		end
		local uses = ""
		for _, item in u.items do uses ..= " " .. tostring(item.uses) end
		local skills = ""
		for _, skill in units.skills(i) or {} do skills ..= " " .. tostring(skill.sid) end
		local now = string.format("at %d,%d hp %d res %d uses%s flags %x %x skills%s", u.x, u.y, u.hp, s.res, uses, u.flags_hi, u.flags_lo, skills)
		still[pid] = if now == last[pid] then (still[pid] or 0) + 1 else 0
		last[pid] = now
		if still[pid] == 40 and said[pid] ~= now then
			said[pid] = now
			log.info(string.format("IS %s %s", pid, now))
		end
	end
	ready = true
end)
