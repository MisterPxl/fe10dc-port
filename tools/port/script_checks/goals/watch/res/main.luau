--!strict
-- In-game side of goals/check.sh: the events that start, the end of each chapter, and the player's units
-- each time the list changes in the player's phase and then rests for 40 frames.
local log = require("fe10.log")
local events = require("fe10.events")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local said, last, frames = "", "", 0

host.on_update(function()
	local state = game.state()
	if state.phase ~= 0 or state.turn < 1 then return end
	local list = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 0 and u.hp > 0 and u.x >= 7 and u.y >= 6 then
			table.insert(list, string.format("%s %d,%d", (string.gsub(u.pid, "PID_", "")), u.x - 7, u.y - 6))
		end
	end
	if #list == 0 then return end
	table.sort(list)
	local now = string.format("C%d T%d %s", state.chapter, state.turn, table.concat(list, "; "))
	frames = if now == last then frames + 1 else 0
	last = now
	if frames < 40 or now == said then return end
	said = now
	log.info(now)
end)

events.on_talk(function(text)
	if string.find(text, "Lost.", 1, true) then log.info(string.format("LOST turn=%d", game.state().turn)) end
end)

events.on_chapter_end(function(c)
	log.info(string.format("END %s cleared=%s turn=%d", c.script, tostring(c.cleared), game.state().turn))
end)
