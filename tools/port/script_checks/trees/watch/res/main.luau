--!strict
-- In-game side of trees/check.sh: where each unit stands, whether each tree stands and the terrain it falls on, each time they change.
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

-- On the map, which has a margin of 7 columns and 6 rows.
local TREES = { east = { 9, 6, 10, 6 }, west = { 15, 8, 14, 8 }, south = { 9, 10, 9, 11 }, north = { 15, 14, 15, 13 } }

host.on_update(function()
	if game.state().turn < 1 then return end
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.hp > 0 then note("AT " .. u.pid, u.x .. "," .. u.y) end
	end
	for name, t in TREES do
		note("TREE " .. name, map.door(t[1], t[2]) or "none")
		note("WATER " .. name, tostring(map.terrain(t[3], t[4])))
	end
end)
