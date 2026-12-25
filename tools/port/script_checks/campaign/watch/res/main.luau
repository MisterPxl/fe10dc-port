--!strict
-- In-game side of campaign/check.sh: prints every chapter start and end, and who stands on the map at
-- the first turn of a chapter: "pid x,y hp/max move items skill".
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

local shown, frames, seen = 0, 0, 0
host.on_update(function()
	local chapter = game.state().chapter
	if chapter == shown or game.state().turn ~= 1 then return end
	local list = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.hp > 0 and u.x > 0 and u.y > 0 then
			local bag = {}
			for _, it in u.items do table.insert(bag, string.format("%s:%d", it.iid, it.uses)) end
			local s = units.stats(i)
			table.insert(list, string.format("%s#%d %d,%d hp%d/%d mov%d lv%d %s", u.pid or "?", i, u.x, u.y, u.hp,
				s and s.hp_max or -1, s and s.mov or -1, u.level, table.concat(bag, "+")))
		end
	end
	frames = if #list == seen and seen > 0 then frames + 1 else 0
	seen = #list
	if frames < 90 then return end
	shown, frames, seen = chapter, 0, 0
	table.sort(list)
	local size = map.size()
	log.info(string.format("MAP %d %dx%d", chapter, size.w, size.h))
	for _, line in list do log.info("UNIT " .. chapter .. " " .. line) end
end)
