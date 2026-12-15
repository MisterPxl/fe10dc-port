--!strict
-- In-game checks of the script services; run with tools/port/script_checks/run.sh.
-- Mode 1 changes data, rates and level-up gains only from the second prologue entry on (the
-- tutorial maps break when an enemy they expect to survive dies).
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")
local game = require("fe10.game")
local units = require("fe10.units")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame = 0
local phases, phase_ok, forecasts, levelups, bumped = 0, true, 0, 0, 0
local rolled: { number } = {}
local gains_checked, gains_ok = 0, true
local player_hurt, enemy_fell = false, false
local known: { [number]: { side: number, hp: number, level: number, exp: number, gains: { number } } } = {}
local ch1 = 0
local boosted = false

local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
out("mode " .. mode)

local function scan()
	for i = 1, 254 do
		local u = units.get(i)
		if u then
			local k = known[i]
			if not k then
				known[i] = { side = u.side, hp = u.hp, level = u.level, exp = u.exp,
					gains = { u.gain_hp, u.gain_str, u.gain_mag, u.gain_skl, u.gain_spd, u.gain_lck, u.gain_def, u.gain_res } }
				out(string.format("unit %d %s side=%d hp=%d lv=%d exp=%d x=%d y=%d", i, u.pid or "?", u.side, u.hp, u.level, u.exp, u.x, u.y))
			end
		end
	end
end

local function poll()
	for i, k in known do
		local u = units.get(i)
		if not u then
			out(string.format("gone %d", i)); known[i] = nil
		else
			if u.hp ~= k.hp then
				out(string.format("hp %d side=%d %d->%d", i, u.side, k.hp, u.hp))
				if ch1 >= 2 and u.side == 0 and u.hp < k.hp then player_hurt = true end
				if ch1 >= 2 and u.side == 1 and u.hp == 0 then enemy_fell = true end
				k.hp = u.hp
			end
			if u.level ~= k.level then out(string.format("level %d %d->%d gains %d %d %d %d %d %d %d %d", i, k.level, u.level, u.gain_hp, u.gain_str, u.gain_mag, u.gain_skl, u.gain_spd, u.gain_lck, u.gain_def, u.gain_res)); 
				if #rolled == 8 then
					local now = { u.gain_hp, u.gain_str, u.gain_mag, u.gain_skl, u.gain_spd, u.gain_lck, u.gain_def, u.gain_res }
					for s = 1, 8 do
						if now[s] - k.gains[s] ~= rolled[s] then gains_ok = false end
					end
					gains_checked += 1
				end
				rolled = {}
				k.gains = { u.gain_hp, u.gain_str, u.gain_mag, u.gain_skl, u.gain_spd, u.gain_lck, u.gain_def, u.gain_res }
				k.level = u.level
			end
			if u.exp ~= k.exp then out(string.format("exp %d %d->%d", i, k.exp, u.exp)); k.exp = u.exp end
		end
	end
end

local tables = false
host.on_update(function()
	frame += 1
	local st = game.state()
	if st.tables_loaded and not tables then
		tables = true
		out("tables loaded")
	end
	if mode == 1 and ch1 >= 2 and bumped == 0 and st.chapter == 1 then
		do
			for i = 1, data.count("item") do
				local r = data.get("item", i)
				if r and r.might and r.might > 0 and r.might <= 200 then
					data.set("item", i, "might", r.might + 5); bumped += 1
				end
			end
			out("might bumped " .. bumped)
		end
	end
	if st.chapter ~= 0 then
		if frame % 300 == 0 then scan() end
		if frame % 5 == 0 then poll() end
		if ch1 >= 2 and not boosted and frame % 300 == 1 then
			for i, k in known do
				local u = units.get(i)
				if u and u.pid == "PID_MICAIAH" then
					units.set(i, "exp", 99); k.exp = 99; boosted = true
					out(string.format("gains before %d %d %d %d %d %d %d %d", u.gain_hp, u.gain_str, u.gain_mag, u.gain_skl, u.gain_spd, u.gain_lck, u.gain_def, u.gain_res))
					out("exp 99 set on " .. i)
				end
			end
		end
	end
end)

game.on_chapter(function(c) out("chapter " .. c); known = {}; if c == 1 then ch1 += 1 end end)
game.on_turn(function(t) out("turn " .. t) end)
game.on_phase(function(p)
	phases += 1
	local st = game.state()
	if st.phase ~= p then phase_ok = false end
	out(string.format("phase %d (state %d, turn %d)", p, st.phase, st.turn))
end)

local function side_of(u: number?): number
	if not u then return -2 end
	local k = known[u]
	if k then return k.side end
	local r = units.get(u)
	return r and r.side or -2
end

battle.on_forecast(function(info)
	forecasts += 1
	local a, d = info.attacker, info.defender
	local sa = side_of(a.unit)
	out(string.format("fc %s(s%d) atk=%d def=%d spd=%d hr=%d cr=%d | %s(s%d) atk=%d def=%d spd=%d hr=%d cr=%d",
		tostring(a.unit), sa, a.attack, a.defense, a.speed, a.hit_rate, a.crit_rate,
		tostring(d.unit), side_of(d.unit), d.attack, d.defense, d.speed, d.hit_rate, d.crit_rate))
	if mode ~= 1 or ch1 < 2 or game.state().chapter ~= 1 then return nil end
	if sa == 0 then
		return { attacker = { hit_rate = 100, crit_rate = 100 } }
	else
		return { attacker = { hit_rate = 0, crit_rate = 0 } }
	end
end)

battle.on_levelup_gain(function(r)
	levelups += 1
	out(string.format("lvgain stat=%d growth=%d level=%d gain=%d", r.stat, r.growth, r.level, r.gain))
	if mode == 1 then rolled[r.stat + 1] = 2; return 2 end
	rolled[r.stat + 1] = r.gain
	return nil
end)

host.on_shutdown(function()
	local function check(name: string, ok: boolean) log.info((ok and "PASS " or "FAIL ") .. name) end
	check("shutdown", true)
	check("on_phase fired", phases > 0)
	check("on_phase arg equals state", phase_ok)
	check("on_forecast fired", forecasts > 0)
	check("on_levelup_gain fired", levelups > 0)
	check("level-up gains applied", gains_checked > 0 and gains_ok)
	if mode == 1 then
		check("data.set might", bumped > 0)
		check("forced rates: player unhurt", not player_hurt)
		check("forced rates: enemy fell", enemy_fell)
	end
	out(string.format("totals phases=%d forecasts=%d levelups=%d", phases, forecasts, levelups))
end)
