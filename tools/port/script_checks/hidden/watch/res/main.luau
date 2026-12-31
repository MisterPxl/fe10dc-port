--!strict
-- In-game side of hidden/check.sh: what the player's units carry, each time it changes and then rests for 30 frames.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local said, last, frames = "", "", 0

host.on_update(function()
	if game.state().turn < 1 then return end
	local list = {}
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 0 and u.hp > 0 then
			local bag = string.gsub(u.pid, "PID_", "")
			for _, item in u.items do bag ..= " " .. string.gsub(item.iid, "IID_", "") end
			table.insert(list, bag)
		end
	end
	if #list == 0 then return end
	table.sort(list)
	local now = table.concat(list, "; ")
	frames = if now == last then frames + 1 else 0
	last = now
	if frames < 30 or now == said then return end
	said = now
	log.info("BAGS " .. now)
end)
