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
local stats_seen, stats_ok = 0, true
local events = require("fe10.events")
local damages = 0
local expect_hp: { [number]: number } = {}   -- unit -> HP the last hooked strike leaves
local hp_changed: { [number]: number } = {}  -- unit -> frame of its last HP change
local damage_checked, damage_ok = 0, true
local exps, last_exp = 0, nil :: { unit: number, exp: number, before: number, level: number }?
local exp_checked, exp_ok = 0, true
local ev_begin, ev_end, ev_named = 0, 0, 0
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
				local st = units.stats(i)
				if st then
					stats_seen += 1
					if st.hp_max < u.hp or st.hp_max < 1 then stats_ok = false end
					out(string.format("stats %d %s %s hp_max=%d str=%d mag=%d skl=%d spd=%d lck=%d def=%d res=%d mov=%d con=%d gains=%d,%d,%d,%d,%d,%d,%d,%d",
						i, u.pid or "?", u.jid or "?", st.hp_max, st.str, st.mag, st.skl, st.spd, st.lck, st.def, st.res, st.mov, st.con,
						u.gain_hp, u.gain_str, u.gain_mag, u.gain_skl, u.gain_spd, u.gain_lck, u.gain_def, u.gain_res))
				else
					stats_ok = false
				end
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
				hp_changed[i] = frame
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
			if u.exp ~= k.exp then
				out(string.format("exp %d %d->%d", i, k.exp, u.exp))
				local le = last_exp
				if le and le.unit == i then
					local gained = (u.level - le.level) * 100 + u.exp - le.before
					if gained ~= le.exp then exp_ok = false end
					out(string.format("exp check unit %d hook %d observed %d", i, le.exp, gained))
					exp_checked += 1
					last_exp = nil
				end
				k.exp = u.exp
			end
			local e = expect_hp[i]
			if e and hp_changed[i] and frame - hp_changed[i] > 120 then
				out(string.format("damage check unit %d expected hp %d got %d", i, e, u.hp))
				if u.hp ~= e then damage_ok = false end
				damage_checked += 1
				expect_hp[i] = nil
			end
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

battle.on_damage(function(info)
	damages += 1
	local dmg = info.damage
	if mode == 1 and ch1 >= 2 and side_of(info.attacker) == 0 then dmg = 3 end
	out(string.format("damage %s->%s %d crit=%s defender_hp=%s -> %d", tostring(info.attacker), tostring(info.defender),
		info.damage, tostring(info.crit), tostring(info.defender_hp), dmg))
	if info.defender and info.defender_hp then
		-- the whole battle is computed before its animation: compare once the HP has moved and settled
		expect_hp[info.defender] = math.max(0, info.defender_hp - dmg)
		hp_changed[info.defender] = nil
	end
	if dmg ~= info.damage then return dmg end
	return nil
end)

battle.on_exp(function(info)
	exps += 1
	local e = info.exp
	if mode == 1 and ch1 >= 2 then e = 50 end
	out(string.format("exp hook unit=%s opponent=%s exp=%d killed=%s -> %d", tostring(info.unit), tostring(info.opponent),
		info.exp, tostring(info.killed), e))
	if info.unit then
		local k = known[info.unit]
		if k then last_exp = { unit = info.unit, exp = e, before = k.exp, level = k.level } end
	end
	if e ~= info.exp then return e end
	return nil
end)

events.on_event(function(ev)
	if ev.ended then ev_end += 1 else ev_begin += 1 end
	if ev.script ~= "" then ev_named += 1 end
	if ev_begin + ev_end <= 400 then
		out(string.format("event %s kind=%d index=%d script=%s%s", ev.ended and "end" or "begin", ev.kind, ev.index,
			ev.script, ev.ended and (" result=" .. tostring(ev.result)) or ""))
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
	check("units.stats", stats_seen > 0 and stats_ok)
	check("on_damage equals HP lost", damage_checked > 0 and damage_ok)
	check("on_exp equals EXP gained", exp_checked > 0 and exp_ok)
	check("on_event begin and end", ev_begin > 0 and ev_end > 0 and ev_named == ev_begin + ev_end)
	if mode == 1 then
		check("data.set might", bumped > 0)
		check("forced rates: player unhurt", not player_hurt)
		check("forced rates and on_damage 3: enemy survived", not enemy_fell)
	end
	out(string.format("totals phases=%d forecasts=%d levelups=%d damages=%d exps=%d events=%d/%d checks dmg=%d exp=%d",
		phases, forecasts, levelups, damages, exps, ev_begin, ev_end, damage_checked, exp_checked))
end)
