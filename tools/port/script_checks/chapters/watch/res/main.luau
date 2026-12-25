--!strict
-- In-game side of chapters/check.sh: prints every chapter start and end and who stands on the map.
local log = require("fe10.log")
local host = require("fe10.host")
local events = require("fe10.events")
local game = require("fe10.game")
local map = require("fe10.map")
local units = require("fe10.units")

events.on_chapter_start(function(c)
	log.info(string.format("START %d %s", c.chapter, c.script))
end)
events.on_chapter_end(function(c)
	log.info(string.format("END %s cleared=%s now=%d", c.script, tostring(c.cleared), game.state().chapter))
end)
events.on_base(function(s)
	log.info("BASE open=" .. tostring(s.open))
end)

local shown = 0
local frames = 0
host.on_update(function()
	local chapter = game.state().chapter
	if chapter == shown or game.state().turn ~= 1 then return end
	local list = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.x >= 0 and u.hp > 0 and (u.x > 0 or u.y > 0) then
			table.insert(list, string.format("%s:%d,%d:exp%d", u.pid or "?", u.x, u.y, u.exp))
		end
	end
	frames = if #list == 3 then frames + 1 else 0
	if frames < 60 then return end
	shown = chapter
	frames = 0
	table.sort(list)
	local size = map.size()
	log.info(string.format("MAP %d %dx%d %s", chapter, size.w, size.h, table.concat(list, " ")))
end)
