--!strict
-- In-game side of promotions/check.sh: says the class, level and statistics of each member, first and whenever they change.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local chapter = ""
local last: { [string]: string } = {}
local still: { [string]: number } = {}
local ready = false

host.on_update(function()
	if game.state().turn < 1 then return end
	local now_in = tostring(game.state().chapter)
	if now_in ~= chapter then
		chapter, last, still = now_in, {}, {}
		log.info("CHAPTER " .. chapter)
	end
	for i = 1, units.count() do
		local u = units.get(i)
		local s = units.stats(i)
		if not u or not s or u.side ~= 0 then continue end
		local pid = u.pid or ""
		if not ready and pid == "PID_top" then
			units.set(i, "exp", 99)
			ready = true
		end
		local now = string.format("%s lv%d exp%d hp%d %d/%d/%d/%d/%d/%d/%d mov%d items%d", u.jid or "", u.level, u.exp, s.hp_max,
			s.str, s.mag, s.skl, s.spd, s.lck, s.def, s.res, s.mov, #u.items)
		still[pid] = if now == last[pid] then (still[pid] or 0) + 1 else 0
		last[pid] = now
		if still[pid] == 30 then log.info(string.format("IS %s %s", pid, now)) end
	end
end)
