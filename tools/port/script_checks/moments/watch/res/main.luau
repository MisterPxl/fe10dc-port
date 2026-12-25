--!strict
-- In-game side of moments/check.sh: each conversation or window of text, with the turn and the phase.
local log = require("fe10.log")
local events = require("fe10.events")
local game = require("fe10.game")

events.on_talk(function(text)
	local state = game.state()
	-- Control codes are gone, and so is the list of faces: a conversation starts with the slot and side of a face.
	local plain = string.gsub(string.gsub(text, "^\5FL|.-||", ""), "\4R.-|", "")
	plain = string.gsub(string.gsub(plain, "\2sd", ""), "%c+", "~")
	log.info(string.format("T%d P%d %s", state.turn, state.phase, plain))
end)

events.on_chapter_end(function(c)
	log.info(string.format("END %s cleared=%s turn=%d", c.script, tostring(c.cleared), game.state().turn))
end)
