--!strict
-- In-game side of arrivals/check.sh: who stands in each lane at the end of a phase of the player, and how the chapter ends.
-- The flat map has a margin of 7 columns and 6 rows; the lanes are two rows apart. "e8" is an enemy at 8.
local log = require("fe10.log")
local game = require("fe10.game")
local events = require("fe10.events")
local host = require("fe10.host")
local units = require("fe10.units")

local turn = 0
local lanes: { [number]: { string } } = {}
local side = { [0] = "p", "e", "a", "o" }

local function report()
	if turn == 0 then return end
	for lane, list in lanes do
		table.sort(list)
		log.info(string.format("TURN%d %d %s", turn, lane, table.concat(list, " ")))
	end
	turn = 0
end

host.on_update(function()
	if game.state().phase ~= 0 or game.state().turn < 1 then return report() end
	turn = game.state().turn
	lanes = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.hp > 0 and side[u.side] and u.x >= 7 and u.y >= 6 then
			local lane = (u.y - 6) // 2
			lanes[lane] = lanes[lane] or {}
			table.insert(lanes[lane], side[u.side] .. (u.x - 7))
		end
	end
end)

events.on_talk(function(text)
	local line = string.match(text, "Here I %a+%.")
	if line then
		log.info(string.format("SAID %s turn=%d phase=%d", line, game.state().turn, game.state().phase))
	end
end)

events.on_chapter_end(function(c)
	log.info(string.format("END %s cleared=%s turn=%d", c.script, tostring(c.cleared), game.state().turn))
end)
