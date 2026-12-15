--!strict
-- Script writes across rewind and Battle Save; run with tools/port/script_checks/rewind_save.sh.
-- Mode 0 (first session): the bot sets the game's RNG to a marker value, the script sees it and
-- writes (marker A: Edward HP - 4, Micaiah EXP 42, Edward's weapon might + 7; marker B: Edward
-- HP - 6 from the start value, Micaiah EXP 77). Mode 1 (second session, the Battle Save of the
-- first one resumed): observe only. Both modes log every change of the watched values.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")
local game = require("fe10.game")
local units = require("fe10.units")
local rng = require("fe10.rng")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame = 0
local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
out("mode " .. mode)

local function find(pid: string): (number?, any)
	for i = 1, 254 do
		local u = units.get(i)
		if u and u.pid == pid then return i, u end
	end
	return nil, nil
end

local weapon: number? = nil        -- item record of Edward's first item
local start_hp: number? = nil
local last = { ehp = -1, mexp = -1, might = -1 }
local marker_a, marker_b = false, false

local function watch()
	local ei, e = find("PID_EDDIE")
	local mi, m = find("PID_MICAIAH")
	if not ei or not mi then return end
	if not weapon and e.items[1] then weapon = data.find("item", e.items[1].iid) end
	if not start_hp then start_hp = e.hp; out(string.format("start edward=%d hp=%d micaiah=%d exp=%d weapon=%s", ei, e.hp, mi, m.exp, tostring(weapon))) end
	local might = -1
	if weapon then
		local r = data.get("item", weapon)
		if r then might = r.might end
	end
	if e.hp ~= last.ehp or m.exp ~= last.mexp or might ~= last.might then
		out(string.format("watch edward_hp=%d micaiah_exp=%d might=%d", e.hp, m.exp, might))
		last.ehp, last.mexp, last.might = e.hp, m.exp, might
	end
	if mode ~= 0 then return end
	local s = rng.state()
	if not marker_a and s.a == 0x1234 and s.b == 0x5678 and s.c == 0x9ABC then
		marker_a = true
		units.set(ei, "hp", (start_hp :: number) - 4)
		units.set(mi, "exp", 42)
		if weapon and might >= 0 then data.set("item", weapon, "might", might + 7) end
		out("wrote A")
	elseif not marker_b and s.a == 0x1111 and s.b == 0x2222 and s.c == 0x3333 then
		marker_b = true
		units.set(ei, "hp", (start_hp :: number) - 6)
		units.set(mi, "exp", 77)
		out("wrote B")
	end
end

host.on_update(function()
	frame += 1
	if game.state().chapter == 1 then watch() end
end)
game.on_chapter(function(c) out("chapter " .. c); start_hp = nil; weapon = nil end)
game.on_turn(function(t) out("turn " .. t) end)
battle.on_forecast(function(info)
	out(string.format("fc %s atk=%d | %s atk=%d", tostring(info.attacker.unit), info.attacker.attack,
		tostring(info.defender.unit), info.defender.attack))
	return nil
end)
