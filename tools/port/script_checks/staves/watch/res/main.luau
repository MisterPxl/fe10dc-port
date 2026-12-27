--!strict
-- In-game side of staves/check.sh: wounds each patient once, then says what changes their HP.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local last: { [string]: number } = {}
local seen: { [string]: number } = {}
local still: { [string]: number } = {} -- updates without a change: the game adds the HP one by one

host.on_update(function()
	if game.state().turn < 1 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if not u then continue end
		local pid = u.pid or ""
		if string.find(pid, "PID_healer") then
			if not last[pid] then
				local stats = units.stats(i)
				last[pid] = stats and stats.mag or 0
				log.info(string.format("MAG %s %d", pid, last[pid]))
			end
		elseif string.find(pid, "PID_patient") then
			if not last[pid] then
				units.set(i, "hp", 1)
				last[pid] = 1
			elseif u.hp ~= seen[pid] then
				seen[pid], still[pid] = u.hp, 0
			else
				still[pid] += 1
				if still[pid] == 30 and u.hp ~= last[pid] then
					log.info(string.format("HEAL %s %d turn=%d", pid, u.hp - last[pid], game.state().turn))
					last[pid] = u.hp
				end
			end
		end
	end
end)
