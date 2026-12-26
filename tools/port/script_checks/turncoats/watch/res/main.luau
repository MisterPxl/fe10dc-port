--!strict
-- In-game side of turncoats/check.sh: the player's units each time the list changes in the player's phase and then rests for 40 frames,
-- then who is on another side, and what is said.
-- "ivo 0,2 lamp !" is Ivo at 0,2 of the chapter with a lamp; the "!" is SID_HERO, the skill of Seize.
local log = require("fe10.log")
local events = require("fe10.events")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local said, last, frames = "", "", 0

host.on_update(function()
	local state = game.state()
	if state.phase ~= 0 or state.turn < 1 then return end
	local list, foes = {}, {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 0 and u.hp > 0 and u.x >= 7 and u.y >= 6 then
			local line = string.format("%s %d,%d", string.gsub(u.pid, "PID_", ""), u.x - 7, u.y - 6)
			for _, item in u.items do line ..= " " .. string.gsub(item.iid, "IID_", "") end
			for _, skill in units.skills(i) or {} do
				if skill.sid == "SID_HERO" then line ..= " !" end
			end
			table.insert(list, line)
		elseif u and u.side ~= 0 and u.hp > 0 and u.x >= 7 and u.y >= 6 then
			table.insert(foes, (string.gsub(u.pid, "PID_", "")))
		end
	end
	if #list == 0 then return end
	table.sort(list)
	table.sort(foes)
	local now = string.format("C%d T%d %s | %s", state.chapter, state.turn, table.concat(list, "; "), table.concat(foes, " "))
	frames = if now == last then frames + 1 else 0
	last = now
	if frames < 40 or now == said then return end
	said = now
	log.info(now)
end)

-- Each text that is said, without its control characters.
events.on_talk(function(text)
	local plain = string.gsub(string.gsub(text, "^\5FL|.-||", ""), "\4R.-|", "")
	log.info(string.format("SAID T%d %s", game.state().turn, string.match(plain, "I am %a+%.") or "?"))
end)

events.on_chapter_end(function(c)
	log.info(string.format("END %s cleared=%s turn=%d", c.script, tostring(c.cleared), game.state().turn))
end)
