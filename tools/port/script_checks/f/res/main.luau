-- Lot F in-game check (fe10.rng 1.1, docs/port/DOMAIN_SERVICES_PLAN.md); run with
-- tools/port/script_checks/f/check.sh (or run_lot.sh, which skips the rewind check).
-- The bot (bot.txt) sets the game's RNG to marker values the script watches for:
--   A 0x1234 0x5678 0x9ABC  before Edward attacks: 4 mod-stream draws (mode 1: rng.advance first)
--   C 0x2222 0x3333 0x4444  after the attack: the battle's draws are checked, 4 more mod draws
--   B 0x1111 0x2222 0x3333  after the rewinds: the stream must be back, 4 draws again
-- After C the bot rewinds one step at a time (up to 4) down to "Chapter start", the only snapshot
-- surely taken before marker A (a newer one is refreshed while it is the newest).
-- Expected values: res/expected.luau, written by expected.py (independent Python).
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local game = require("fe10.game")
local rng = require("fe10.rng")
local save = require("fe10.save")
local battle = require("fe10.battle")
local E = require("./expected")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local rewindCheck = config.declare({ name = "rewind", type = "int", default = 0 }) :: number
-- hooks 0: no on_draw / on_forecast / on_damage handler, only mod-stream draws (check.sh session s3)
local hooks = config.declare({ name = "hooks", type = "int", default = 1 }) :: number
local frame = 0
local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
local function verdict(ok: boolean, what: string, detail: string)
	log.info(string.format("%s %s: %s", ok and "PASS" or "FAIL", what, detail))
end

local function stream(): (number?, number?)
	local b = save.get("fe10.rng")
	if not b or buffer.len(b) ~= 8 then return nil, nil end
	return buffer.readu32(b, 0), buffer.readu32(b, 4)
end
local function same_state(want): (boolean, string)
	local lo, hi = stream()
	return lo == want.lo and hi == want.hi, string.format("%s:%s want %d:%d", tostring(hi), tostring(lo), want.hi, want.lo)
end
local function four(): { number }
	return { rng.random(1, 100), rng.random(1, 100), rng.random(0, 4294967295), rng.random() }
end
local function show(t: { number }): string
	local s = {}
	for i, v in t do s[i] = string.format("%.17g", v) end
	return table.concat(s, " ")
end
local function equal(a: { number }, b: { number }): boolean
	if #a ~= #b then return false end
	for i = 1, #a do if a[i] ~= b[i] then return false end end
	return true
end

-- the seed is set at start, so every rewind snapshot of the chapter holds a stream
rng.seed(E.seed)
do
	local ok, d = same_state(E.s0)
	verdict(ok, "seed", "fe10.rng save value " .. d)
end

-- on_draw: collected between markers A and C
local window = false
local draws = {}
local rates: { [number]: boolean } = {}
local damages = 0
if hooks ~= 0 then
	rng.on_draw(function(d)
		if window then table.insert(draws, d) end
	end)
	battle.on_forecast(function(info)
		if window then
			rates[info.attacker.hit_rate] = true
			rates[info.defender.hit_rate] = true
		end
		return nil
	end)
	battle.on_damage(function(info)
		if window then damages += 1 end
		return nil
	end)
end

local function pct(raw: number): number return raw * 100 // 65536 end
local function tdiv(a: number, b: number): number
	local q = a / b
	return if q >= 0 then math.floor(q) else math.ceil(q)
end

-- Each reported draw must be the next game words from marker A, in order. Words may be skipped:
-- the enemy AI draws on another thread, which on_draw does not report but counts in `index`.
local function check_draws(first: number)
	local k = first
	local bad, chance2, hits, gapWords, gapCalls = 0, 0, 0, 0, 0
	local firstBad = ""
	local lastIndex: number? = nil
	for i, d in draws do
		local at = nil
		for j = k, #E.words do
			if E.words[j] == d.raw and (d.kind ~= "chance2" or E.words[j + 1] == d.raw2) then at = j; break end
		end
		local result
		if d.kind == "percent" then result = pct(d.raw)
		elseif d.kind == "below" then result = tdiv(d.raw * d.n, 65536)
		elseif d.kind == "between" then result = d.lo + tdiv(d.raw * (d.hi - d.lo), 65536)
		elseif d.kind == "chance" then result = pct(d.raw) < d.rate
		elseif d.kind == "chance2" then result = (pct(d.raw) + pct(d.raw2)) // 2 < d.rate
		end
		local ok = at ~= nil and d.result == result
		if at then
			gapWords += at - k
			k = at + (if d.kind == "chance2" then 2 else 1)
		end
		if lastIndex then gapCalls += d.index - lastIndex - 1 end
		lastIndex = d.index
		if d.kind == "chance2" then
			chance2 += 1
			if d.result then hits += 1 end
			if not rates[d.rate] then ok = false end
		end
		out(string.format("draw %d index=%d %s raw=%d raw2=%s rate=%s roll=%s result=%s word=%s",
			i, d.index, d.kind, d.raw, tostring(d.raw2), tostring(d.rate), tostring(d.roll), tostring(d.result), tostring(at)))
		if not ok then
			bad += 1
			if firstBad == "" then firstBad = "draw " .. i end
		end
	end
	verdict(#draws >= 2 and bad == 0, "on_draw words",
		string.format("%d draws, %d mismatches %s (game words from marker A, results by the game's formulas)", #draws, bad, firstBad))
	verdict(gapWords == gapCalls, "unreported draws counted",
		string.format("%d words skipped between reported draws, %d index jumps (single-word draws on another thread)", gapWords, gapCalls))
	verdict(chance2 >= 1 and hits == damages, "on_draw hit rolls",
		string.format("%d chance2 rolls with forecast hit_rate, %d hits, %d on_damage calls", chance2, hits, damages))
end

local stage = "start"
local firstWord = 1
host.on_update(function()
	frame += 1
	if game.state().chapter ~= 1 then return end
	local s = rng.state()
	if stage == "start" and s.a == 0x1234 and s.b == 0x5678 and s.c == 0x9ABC then
		stage = "A"
		out("marker A")
		if mode == 1 then
			local v = rng.advance(100)
			local after = rng.state()
			local want = E.words[1] * 100 // 65536
			verdict(v == want and after.a == E.words[1] and after.b == 0x1234 and after.c == 0x5678, "advance",
				string.format("result %d want %d, state %04x %04x %04x", v, want, after.a, after.b, after.c))
			firstWord = 2
		end
		local a = four()
		verdict(equal(a, E.draws_a), "seeded draws A", show(a) .. " | want " .. show(E.draws_a))
		local ok, d = same_state(E.s4)
		verdict(ok, "stream after A", d)
		local g = rng.state()
		local gw = if mode == 1 then { E.words[1], 0x1234, 0x5678 } else E.marker
		verdict(g.a == gw[1] and g.b == gw[2] and g.c == gw[3], "game words untouched by mod draws",
			string.format("%04x %04x %04x", g.a, g.b, g.c))
		window = true
	elseif stage == "A" and s.a == 0x2222 and s.b == 0x3333 and s.c == 0x4444 then
		stage = "C"
		window = false
		out("marker C")
		if hooks ~= 0 then check_draws(firstWord) end
		local c = four()
		verdict(equal(c, E.draws_c), "seeded draws C", show(c) .. " | want " .. show(E.draws_c))
		local ok, d = same_state(E.s8)
		verdict(ok, "stream after C", d)
	elseif stage == "C" and s.a == 0x1111 and s.b == 0x2222 and s.c == 0x3333 then
		stage = "B"
		out("marker B")
		if rewindCheck == 0 then
			out("SKIP rewind: run check.sh, which turns rewind on")
			return
		end
		local ok, d = same_state(E.s0)
		verdict(ok, "rewind restored the stream", d)
		local b = four()
		verdict(equal(b, E.draws_a), "draws after rewind", show(b) .. " | want " .. show(E.draws_a))
	end
end)
out("mode " .. mode .. " rewind " .. rewindCheck .. " hooks " .. hooks)
