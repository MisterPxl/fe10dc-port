--!strict
-- In-game side of beasts/check.sh: every strike, and which items the game keeps for who has transformed.
local log = require("fe10.log")
local battle = require("fe10.battle")
local data = require("fe10.data")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local function name(index: number?): string
	local u = index and units.get(index)
	return u and string.sub(u.pid or "", 5) or "?"
end

local told = false
host.on_update(function()
	if told or game.state().turn < 1 then return end
	told = true
	for _, iid in { "IID_REDBREATH1", "IID_TIGERFANG1", "IID_FLUTTER", "IID_IRONSWORD", "IID_flame", "IID_claw" } do
		local record = data.find("item", iid)
		local fields = record and data.get("item", record)
		log.info(string.format("ITEM %s %s", iid, if fields then tostring(bit32.band(fields.flags_lo :: number, 5)) else "none"))
	end
end)
battle.on_strike(function(e)
	log.info(string.format("STRIKE T%d P%d %s %s %d", game.state().turn, game.state().phase, name(e.attacker), tostring(e.result), e.damage))
	return nil
end)
