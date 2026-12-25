--!strict
-- In-game side of walls/check.sh: what each player unit carries, where it stands and whether each wall stands, each time they change.
local log = require("fe10.log")
local game = require("fe10.game")
local host = require("fe10.host")
local map = require("fe10.map")
local units = require("fe10.units")

local seen: { [string]: string } = {}

local function note(key: string, value: string)
	if seen[key] == value then return end
	seen[key] = value
	log.info(string.format("%s %s turn=%d", key, value, game.state().turn))
end

host.on_update(function()
	if game.state().turn < 1 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.side == 0 and u.hp > 0 then
			local names = {}
			for _, item in u.items do table.insert(names, (string.gsub(item.iid, "IID_", ""))) end
			note("BAG " .. u.pid, #names .. " " .. (names[#names] or "-"))
			note("AT " .. u.pid, u.x .. "," .. u.y)
		end
	end
	for y = 6, 10, 2 do note("WALL " .. y, map.door(9, y) or "none") end
end)
