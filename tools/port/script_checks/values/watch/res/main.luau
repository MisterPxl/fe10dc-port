--!strict
-- In-game side of values/check.sh: the numbers of every unit at the first turn, who can use which rank of
-- weapon, one battle forecast, and the level-up after the battle.
local log = require("fe10.log")
local host = require("fe10.host")
local game = require("fe10.game")
local units = require("fe10.units")
local battle = require("fe10.battle")

local function number(pid: string): number?
	for i = 1, units.count() do
		local u = units.get(i)
		if u and u.pid == pid and u.hp > 0 then return i end
	end
	return nil
end

local function show(when: string, pid: string)
	local i = number(pid)
	local u = i and units.get(i)
	local s = i and units.stats(i)
	if not (i and u and s) then return end
	local known = {}
	for _, k in units.skills(i) or {} do table.insert(known, k.sid) end
	table.sort(known)
	log.info(string.format("%s %s lv%d hp%d %d/%d/%d/%d/%d/%d/%d con%d %s", when, pid, u.level, s.hp_max,
		s.str, s.mag, s.skl, s.spd, s.lck, s.def, s.res, s.con, table.concat(known, "+")))
end

-- Gives a weapon, tries to hold it, takes it back.
local function tries(pid: string, iid: string)
	local i = number(pid)
	local slot = i and units.give_item(i, iid)
	if not (i and slot) then return log.info("RANK " .. pid .. " " .. iid .. " not given") end
	local held = units.equip(i, slot)
	log.info(string.format("RANK %s %s %s", pid, iid, if held then "yes" else "no"))
	units.take_item(i, held or slot)
end

-- Inventories only change while the player holds the cursor: after the opening.
local function free(): boolean
	local i = number("PID_nell")
	return i ~= nil and (pcall(units.equip, i, 1))
end

local fought, frames, step = false, 0, 0
host.on_update(function()
	if game.state().turn ~= 1 or not number("PID_nell") then return end
	frames += 1
	if frames == 90 then
		for _, pid in { "PID_nell", "PID_ivo", "PID_watch" } do show("UNIT", pid) end
	elseif step == 0 and frames > 90 then
		if not free() then return end
		step = 1
		for _, iid in { "IID_rank_e", "IID_rank_c", "IID_rank_b" } do
			tries("PID_nell", iid)
			tries("PID_ivo", iid)
		end
		local i = number("PID_nell")
		if i then units.equip(i, 1) end
	elseif fought and step == 1 then
		local i = number("PID_nell")
		local u = i and units.get(i)
		if u and u.level == 8 then
			step = 2
			show("AFTER", "PID_nell")
		end
	end
end)

local last = ""
battle.on_forecast(function(f)
	local a, d = f.attacker, f.defender
	local line = string.format("FORECAST %d attack %d speed %d hit %d crit %d, against defense %d", a.unit or 0, a.attack,
		a.speed, a.hit, a.crit, d.defense)
	if line ~= last then log.info(line) end
	last = line
	return nil
end)
battle.on_exp(function(e)
	fought = true
	return 100
end)
battle.on_levelup_gain(function(r)
	log.info(string.format("GROWTH %d %d%% gain %d", r.stat, r.growth, r.gain))
	return nil
end)
