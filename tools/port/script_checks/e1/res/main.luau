--!strict
-- In-game checks of fe10.events lot E1 (event skip, trigger parameters, chapter transitions).
-- Run with tools/port/script_checks/e1/check.sh OUT MODE (expected.luau comes from cmb.py and
-- mess.py on the local disc extract). The bot plays the prologue (C0101) to turn 3, then sets
-- gf_complete; the chapter's own end event runs and Part 1 chapter 1 starts.
-- Mode 0 observes. Mode 1 skips the battle talk C0101 #19 every time it triggers, asks to skip
-- the mandatory #18 (after_action) and #25 (gf_complete) too, and moves the turn event #28 from
-- the enemy phase of turn 2 to the player phase.
local log = require("fe10.log")
local config = require("fe10.config")
local game = require("fe10.game")
local events = require("fe10.events")
local host = require("fe10.host")
local expected = require("./expected")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame = 0
local function out(s: string)
	local st = game.state()
	log.info(string.format("f=%d t=%d p=%d c=%d %s", frame, st.turn, st.phase, st.chapter, s))
end
local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. name .. (detail and (" (" .. detail .. ")") or ""))
end
out("mode " .. mode)

local order: { string } = {}       -- "start C0101", "end C0101", ...
local defs_checked = false
local triggers: { [number]: number } = {}   -- C0101 index -> on_trigger calls
local begins: { [number]: number } = {}     -- C0101 index -> on_event begins
local active19 = false
local talk_in_19, talk_bt_seen = 0, 0
local ev28: { turn: number, phase: number }? = nil
local refusals_ok = false
local cleared: boolean? = nil

local function params_text(p: { [string]: number }): string
	local t = {}
	for k, v in p do table.insert(t, k .. "=" .. v) end
	table.sort(t)
	return table.concat(t, ",")
end

local function check_defs()
	-- every function of the loaded C0101 against cmb.py (kind, plain parameters, mandatory)
	local bad, n = 0, 0
	for i = 0, expected.count - 1 do
		local e, x = events.get("C0101", i), expected.functions[i]
		n += 1
		if not e or e.index ~= i or e.kind ~= x.kind or e.mandatory ~= x.mandatory
			or params_text(e.params) ~= params_text(x.params) or e.script ~= "C0101.cmb" then
			bad += 1
			out(string.format("def mismatch %d: %s", i, e and string.format("kind=%d mandatory=%s %s", e.kind,
				tostring(e.mandatory), params_text(e.params)) or "nil"))
		end
	end
	local past = events.get("C0101", expected.count)
	check("events.get equals cmb.py", bad == 0 and past == nil and events.get("C0101.cmb", 19) ~= nil,
		string.format("%d functions, %d mismatches", n, bad))
	-- refusals: out of range, unknown name, no plain parameter, unknown script, not an integer
	local refused = 0
	for _, a in {
		{ "C0101", 19, "both_ways", 2 }, { "C0101", 28, "turn_min", 10000 }, { "C0101", 28, "phase", -2 },
		{ "C0101", 28, "x0", 1 }, { "C0101", 14, "x", 0 }, { "C0099", 0, "phase", 0 }, { "C0101", 28, "phase", 0.5 },
		{ "C0101", 99, "phase", 0 },
	} do
		local ok = pcall(events.set_param, a[1] :: string, a[2] :: number, a[3] :: string, a[4] :: number)
		if not ok then refused += 1 end
	end
	local after = events.get("C0101", 28)
	refusals_ok = refused == 8 and after ~= nil and after.params.phase == 1 and after.params.turn_min == 2
	check("set_param refusals", refusals_ok, string.format("%d of 8 refused, #28 unchanged", refused))
	if mode == 1 then
		events.set_param("C0101", 28, "phase", 0)
		local e = events.get("C0101", 28)
		check("set_param writes", e ~= nil and e.params.phase == 0 and e.params.turn_min == 2 and e.params.turn_max == 2,
			e and params_text(e.params) or "nil")
	end
	defs_checked = true
end

events.on_chapter_start(function(c)
	table.insert(order, "start " .. c.script)
	out(string.format("chapter_start %d %s", c.chapter, c.script))
	if c.script == "C0101" and not defs_checked then check_defs() end
end)

events.on_chapter_end(function(c)
	table.insert(order, "end " .. c.script)
	cleared = c.cleared
	out(string.format("chapter_end %d %s cleared=%s", c.chapter, c.script, tostring(c.cleared)))
end)

events.on_trigger(function(e)
	if e.script ~= "C0101.cmb" then return nil end
	triggers[e.index] = (triggers[e.index] or 0) + 1
	out(string.format("trigger #%d kind=%d mandatory=%s %s", e.index, e.kind, tostring(e.mandatory), params_text(e.params)))
	if mode == 1 and (e.index == 19 or e.index == 18 or e.index == 25) then return true end
	return nil
end)

events.on_event(function(e)
	if e.script ~= "C0101.cmb" then return end
	if not e.ended then
		begins[e.index] = (begins[e.index] or 0) + 1
		if e.index == 28 then
			local st = game.state()
			ev28 = { turn = st.turn, phase = st.phase }
		end
	end
	if e.index == 19 then active19 = not e.ended end
	out(string.format("event #%d kind=%d %s", e.index, e.kind, e.ended and "end" or "begin"))
end)

local bt = expected.battle_talk
events.on_talk(function(t)
	if active19 then talk_in_19 += 1 end
	if string.sub(t, 1, #bt) == bt then talk_bt_seen += 1 end
	out("talk " .. #t)
end)

local final_at: number? = nil
local function final()
	local s = table.concat(order, ", ")
	out("order: " .. s)
	out(string.format("triggers #18=%d #19=%d #25=%d #28=%d; begins #18=%d #19=%d #25=%d #28=%d; talks in #19=%d, battle talk text seen=%d",
		triggers[18] or 0, triggers[19] or 0, triggers[25] or 0, triggers[28] or 0, begins[18] or 0, begins[19] or 0,
		begins[25] or 0, begins[28] or 0, talk_in_19, talk_bt_seen))
	if mode == 0 then
		check("battle talk plays", (triggers[19] or 0) == 1 and (begins[19] or 0) == 1 and talk_bt_seen == 1 and talk_in_19 >= 1)
		check("turn event #28 at turn 2 enemy phase", ev28 ~= nil and ev28.turn == 2 and ev28.phase == 1,
			ev28 and string.format("turn %d phase %d", ev28.turn, ev28.phase) or "did not run")
	else
		check("battle talk skipped", (triggers[19] or 0) >= 1 and (begins[19] or 0) == 0 and talk_bt_seen == 0,
			string.format("%d triggers", triggers[19] or 0))
		check("mandatory skips refused", (triggers[18] or 0) >= 1 and begins[18] == triggers[18]
			and (triggers[25] or 0) == 1 and begins[25] == 1)
		check("turn event #28 moved to turn 2 player phase", ev28 ~= nil and ev28.turn == 2 and ev28.phase == 0,
			ev28 and string.format("turn %d phase %d", ev28.turn, ev28.phase) or "did not run")
	end
	check("chapter completes", (begins[25] or 0) == 1 and cleared == true, "gf_complete event #25 ran, cleared at the end")
	check("transitions once each, in order", s == "start C0101, end C0101, start C0102", s)
end

host.on_update(function()
	frame += 1
	-- the checks run 300 updates after the next chapter's script loaded (the shutdown callbacks
	-- do not run when the game thread holds the CPU lock at the window close)
	if not final_at and order[#order] == "start C0102" then final_at = frame + 300 end
	if final_at and frame == final_at then final() end
end)
