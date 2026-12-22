--!strict
-- In-game side of places/check.sh: what each player unit carries, each time it changes.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local units = require("fe10.units")

local bags: { [string]: string } = {}

host.on_update(function()
	if game.state().turn < 1 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 0 and u.hp > 0 then
			local names = {}
			for _, item in u.items do table.insert(names, (string.gsub(item.iid, "IID_", ""))) end
			local bag = #names .. " " .. (names[#names] or "-")
			if bags[u.pid] ~= bag then
				bags[u.pid] = bag
				log.info(string.format("BAG %s %s turn=%d", u.pid, bag, game.state().turn))
			end
		end
	end
end)
