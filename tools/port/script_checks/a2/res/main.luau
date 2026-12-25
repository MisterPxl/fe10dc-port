--!strict
-- In-game check of the fe10.data 1.3 writes (lot A2). Run with
--   tools/port/script_checks/run_lot.sh tools/port/script_checks/a2 OUT 0|1
-- then compare the dumped records with fe10data.py:
--   python3 tools/port/script_checks/a2/compare.py OUT/game.log
--
-- Behaviour: every forecast in which a bandit strikes Micaiah, or she strikes a bandit, is checked
-- against the game's attack formula (fn_8002F220): attack = might + stat, and 3 x might + stat when
-- a bit of the weapon's effective_vs_rt is in the defender job's class_types_rt (fn_8012BF70).
-- Mode 1: in the second chapter-1 entry, before the enemy phase, the bandits' weapon gets an SFXC bit
-- that Micaiah's job lacks (item flag): the bandit's first forecast must stay plain. The handler then
-- gives her job JID_LIGHTMAGE that bit (job flag); the game's next computation of the same strike
-- must be effective. Before the enemy phase the mod also writes item flags_hi/flags_lo, references (prev_job,
-- alt_job, skill slots) and one text (a bandit's name_msg = MPID_IKE) of records the prologue does
-- not use or only displays, logs "A2 EXPECT" for each field it changed, and dumps the records
-- before ("A2 BEFORE") and after ("A2 AFTER"). compare.py checks that BEFORE equals the disc and
-- that AFTER differs from it in exactly the EXPECT fields. bot.txt (fed to FE10_BOT) puts the
-- cursor on a bandit and takes a screenshot (shot_*.ppm in OUT): mode 1 shows "Ike", mode 0
-- "Bandit"; then it ends the turn so the enemy phase brings the battle.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")
local game = require("fe10.game")
local units = require("fe10.units")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame = 0
local results: { { string | boolean } } = {}
local function check(name: string, ok: boolean) table.insert(results, { name, ok }) end
local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end

local RECORDS = { { "person", "PID_IKE" }, { "person", "PID_GOON" }, { "job", "JID_DARKKNIGHT" },
	{ "job", "JID_BANDIT" }, { "item", "IID_ALONDITE" }, { "item", "IID_LIGHT" },
	{ "item", "IID_BRONZEAXE" }, { "job", "JID_LIGHTMAGE" } }

local function enc(s: string): string
	if s:find("[^\33-\126]") then
		return "x:" .. (s:gsub(".", function(c) return string.format("%02x", string.byte(c)) end))
	end
	return s
end

local function dump(tag: string)
	for _, r in RECORDS do
		local t, id = r[1], r[2]
		local i = data.find(t :: any, id)
		local rec = i and data.get(t :: any, i :: number) :: any
		if not rec then
			out(string.format("A2 %s %s %s MISSING", tag, t, id))
		else
			local keys: { string } = {}
			for k in rec do if k ~= "index" then table.insert(keys, k) end end
			table.sort(keys)
			local parts: { string } = {}
			for _, k in keys do
				local v = rec[k]
				table.insert(parts, k .. "=" .. (if type(v) == "number" then string.format("%.17g", v) else enc(v)))
			end
			log.info(string.format("A2 %s %s %d %s", tag, t, i :: number, table.concat(parts, " ")))
		end
	end
end

local function fails(f: () -> ()): boolean
	local ok = pcall(f)
	return not ok
end

local function get(t: string, id: string): (number, any)
	local i = data.find(t :: any, id) :: number
	return i, data.get(t :: any, i)
end

-- Masks and refusals: nothing here writes (each call is refused before it touches the record).
local function static_checks()
	check("flag_mask item flags_hi", data.flag_mask("item", "flags_hi") == 0x07FFFE1F)
	check("flag_mask item flags_lo", data.flag_mask("item", "flags_lo") == 0xFFFFF708)
	check("flag_mask item effective_vs_rt", data.flag_mask("item", "effective_vs_rt") == 0x1FFF)
	check("flag_mask job class_types_rt", data.flag_mask("job", "class_types_rt") == 0x1FFF)
	check("flag_mask refuses other fields", data.flag_mask("person", "unk_b3") == nil
		and data.flag_mask("item", "might") == nil and data.flag_mask("job", "flags_hi") == nil)
	local alon = data.find("item", "IID_ALONDITE") :: number
	local dk = data.find("job", "JID_DARKKNIGHT") :: number
	local ike = data.find("person", "PID_IKE") :: number
	check("set_flags refuses a type bit", fails(function() data.set_flags("item", alon, "flags_lo", 0x1) end))
	check("set_flags refuses the unknown-SFXC bit", fails(function() data.set_flags("job", dk, "class_types_rt", 0x8000) end))
	check("set_flags refuses set and clear of one bit", fails(function() data.set_flags("job", dk, "class_types_rt", 0x80, 0x80) end))
	check("set_flags refuses a person field", fails(function() data.set_flags("person", ike, "unk_b3", 1) end))
	check("set_flags refuses a missing record", fails(function() data.set_flags("item", data.count("item") + 1, "flags_lo", 0x100) end))
	check("set_flags refuses a fraction", fails(function() data.set_flags("item", alon, "flags_lo", 0.5) end))
	check("set_ref refuses an unknown id", fails(function() data.set_ref("job", dk, "prev_job", "JID_NO_SUCH") end))
	check("set_ref refuses the record itself", fails(function() data.set_ref("job", dk, "prev_job", "JID_DARKKNIGHT") end))
	check("set_ref refuses an item field", fails(function() data.set_ref("item", alon, "skill_1", "SID_HERO") end))
	check("set_ref refuses an unknown skill", fails(function() data.set_ref("person", ike, "skill_5", "SID_NO_SUCH") end))
	local _, ikerec = get("person", "PID_IKE")
	check("set_ref refuses a skill held in another slot", ikerec.skill_1 ~= nil
		and fails(function() data.set_ref("person", ike, "skill_5", ikerec.skill_1) end))
	-- a prev_job loop: the swordmaster comes from the blade (myrmidon); the blade cannot come from it
	local sm, smrec = get("job", "JID_SWORDMASTER")
	local blade = data.find("job", "JID_BLADE") :: number
	check("set_ref refuses a prev_job loop", smrec.prev_job == "JID_BLADE"
		and fails(function() data.set_ref("job", blade, "prev_job", "JID_SWORDMASTER") end))
	check("set_text refuses an ID field", fails(function() data.set_text("person", ike, "pid", "PID_X") end))
	check("set_text refuses a space", fails(function() data.set_text("person", ike, "name_msg", "MPID X") end))
	check("set_text refuses 64 bytes", fails(function() data.set_text("person", ike, "name_msg", string.rep("A", 64)) end))
	check("records unchanged by refusals", (data.get("job", sm) :: any).prev_job == "JID_BLADE"
		and (data.get("job", blade) :: any).prev_job == nil)
end

-- Mode 1 writes, each logged as "A2 EXPECT table index field=value".
local B = 0           -- the SFXC bit made effective
local axe_i = 0       -- the bandits' weapon
local function expect(t: string, i: number, field: string, v: number | string)
	log.info(string.format("A2 EXPECT %s %d %s=%s", t, i, field, if type(v) == "number" then string.format("%.17g", v) else v))
end

-- Before the enemy phase: the bandits' weapon becomes effective against bit B (an item flag),
-- which Micaiah's job does not have yet; and the writes of records the prologue does not use.
local function early_writes(axe: number)
	local _, lmrec = get("job", "JID_LIGHTMAGE")
	local arec = data.get("item", axe) :: any
	for _, b in { 0x80, 0x100, 0x4, 0x8, 0x40 } do
		if bit32.band(lmrec.class_types_rt, b) == 0 and bit32.band(arec.effective_vs_rt, b) == 0 then B = b; break end
	end
	check("a free SFXC bit", B ~= 0)
	if B == 0 then return end
	axe_i = axe
	data.set_flags("item", axe, "effective_vs_rt", B)
	expect("item", axe, "effective_vs_rt", bit32.bor(arec.effective_vs_rt, B))
	check("effective_vs_rt reads back", (data.get("item", axe) :: any).effective_vs_rt == bit32.bor(arec.effective_vs_rt, B))
	out(string.format("SFXC bit 0x%x set on %s (job %s does not have it)", B, arec.iid, lmrec.jid))

	local alon, alrec = get("item", "IID_ALONDITE")
	data.set_flags("item", alon, "flags_lo", 0x100, 0x08000000) -- twice on, eqA off
	data.set_flags("item", alon, "flags_hi", 0x10000)           -- infinity
	local lo = bit32.bor(bit32.band(alrec.flags_lo, bit32.bnot(0x08000000)), 0x100)
	local hi = bit32.bor(alrec.flags_hi, 0x10000)
	expect("item", alon, "flags_lo", lo)
	expect("item", alon, "flags_hi", hi)
	local a2 = data.get("item", alon) :: any
	check("item flags read back", a2.flags_lo == lo and a2.flags_hi == hi)

	local dk, dkrec = get("job", "JID_DARKKNIGHT")
	data.set_ref("job", dk, "prev_job", "JID_SOLDIER")
	expect("job", dk, "prev_job", "JID_SOLDIER")
	data.set_ref("job", dk, "alt_job", "JID_BRAVE")
	local mid = (data.get("job", dk) :: any).alt_job
	data.set_ref("job", dk, "alt_job", nil)
	check("alt_job set then cleared", mid == "JID_BRAVE" and (data.get("job", dk) :: any).alt_job == dkrec.alt_job)
	local js = 0
	for n = 1, 18 do if dkrec["skill_" .. n] == nil then js = n; break end end
	if js > 0 then
		data.set_ref("job", dk, "skill_" .. js, "SID_CRITUP5")
		expect("job", dk, "skill_" .. js, "SID_CRITUP5")
	end
	local d2 = data.get("job", dk) :: any
	check("job refs read back", js > 0 and d2.prev_job == "JID_SOLDIER" and d2["skill_" .. js] == "SID_CRITUP5")
	-- the loop guard now sees the new link
	local soldier = data.find("job", "JID_SOLDIER") :: number
	check("set_ref refuses the new loop", fails(function() data.set_ref("job", soldier, "prev_job", "JID_DARKKNIGHT") end))

	local ike, irec = get("person", "PID_IKE")
	local ps = 0
	for n = 1, 18 do if irec["skill_" .. n] == nil then ps = n; break end end
	if ps > 0 then
		data.set_ref("person", ike, "skill_" .. ps, "SID_LUNA2")
		expect("person", ike, "skill_" .. ps, "SID_LUNA2")
	end
	check("person skill reads back", ps > 0 and (data.get("person", ike) :: any)["skill_" .. ps] == "SID_LUNA2")

	local goon = data.find("person", "PID_GOON") :: number
	data.set_text("person", goon, "name_msg", irec.name_msg)
	data.set_text("person", goon, "name_msg", irec.name_msg) -- the same text again: same copy
	expect("person", goon, "name_msg", irec.name_msg)
	check("name_msg reads back", (data.get("person", goon) :: any).name_msg == irec.name_msg)
end

-- Forecast checks. A forecast is "effective" when the attacker's weapon has bit B in
-- effective_vs_rt and the defender's job has it in class_types_rt, both read live from the table.
local seen = { plain = 0, effective = 0 }
local ok = { plain = true, effective = true }
local job_written, dump_after = false, false
local function weapon(u: any): (string?, any)
	local w = u.items[1]
	local wi = w and data.find("item", w.iid)
	return w and w.iid, wi and data.get("item", wi :: number)
end
battle.on_forecast(function(info)
	local a, d = info.attacker, info.defender
	if not a.unit or not d.unit then return nil end
	local ua, ud = units.get(a.unit), units.get(d.unit)
	if not ua or not ud then return nil end
	local micaiah_strikes = ua.pid == "PID_MICAIAH" and ud.jid == "JID_BANDIT"
	local bandit_strikes = ua.jid == "JID_BANDIT" and ud.pid == "PID_MICAIAH"
	if not micaiah_strikes and not bandit_strikes then return nil end
	local st = units.stats(a.unit)
	local iid, wr = weapon(ua)
	if not st or not wr then ok.plain = false; return nil end
	local stat = if micaiah_strikes then st.mag else st.str
	local job = data.get("job", data.find("job", ud.jid) :: number) :: any
	local eff = B ~= 0 and bit32.band(wr.effective_vs_rt, B) ~= 0 and bit32.band(job.class_types_rt, B) ~= 0
	local want = wr.might * (if eff then 3 else 1) + stat
	local kind = if eff then "effective" else "plain"
	out(string.format("fc %s %s might=%d stat=%d attack=%d expected=%d (%s)", ua.pid or "?", iid or "?", wr.might, stat,
		a.attack, want, kind))
	seen[kind] += 1
	if a.attack ~= want then ok[kind] = false end
	-- mode 1: the first time a bandit strikes Micaiah, after this call has been checked as plain,
	-- give her job bit B. The game computes the next strike again: it must be effective.
	if mode == 1 and bandit_strikes and not job_written and B ~= 0 and wr.iid and data.find("item", wr.iid) == axe_i then
		local lm = data.find("job", ud.jid) :: number
		data.set_flags("job", lm, "class_types_rt", B)
		expect("job", lm, "class_types_rt", bit32.bor(job.class_types_rt, B))
		job_written, dump_after = true, true
		out(string.format("job %s gets SFXC bit 0x%x", ud.jid, B))
	elseif mode == 0 and bandit_strikes and not job_written then
		job_written, dump_after = true, true -- mode 0: dump the same records at the same moment, unchanged
	end
	return nil
end)

local ch1 = 0
local loaded, early = false, false
game.on_chapter(function(c) out("chapter " .. c); if c == 1 then ch1 += 1 end end)

-- The prologue input of run_lot.sh was timed with the accept mod, which gives Micaiah 99 EXP in
-- the second chapter-1 entry (both modes). Do the same, at the same moment, so that the timeline
-- is the one the input expects.
host.on_update(function()
	frame += 1
	if not early and ch1 >= 2 and frame % 300 == 1 and game.state().chapter == 1 then
		local axe = nil
		for i = 1, 254 do
			local u = units.get(i)
			if u and u.pid == "PID_MICAIAH" then units.set(i, "exp", 99); early = true; out("exp 99 set on " .. i) end
			if u and u.jid == "JID_BANDIT" and not axe and u.items[1] then axe = data.find("item", u.items[1].iid) end
		end
		if early and mode == 1 and axe then early_writes(axe :: number) end
	end
	if dump_after then dump_after = false; dump("AFTER") end
	if not loaded and frame % 30 == 0 and data.count("person") > 0 and data.count("skill") > 0 then
		loaded = true
		dump("BEFORE")
		static_checks()
	end
end)

-- Once, at turn 2 or at a clean quit (under FE10_FAST the window may close without one).
local reported = false
local function report()
	if reported then return end
	reported = true
	check("tables seen", loaded)
	check("plain forecast attack = might + stat (" .. seen.plain .. " calls)", seen.plain > 0 and ok.plain)
	if mode == 1 then
		check("job flag written in battle", job_written and B ~= 0)
		check("effective forecast attack = 3 x might + stat after the flag writes (" .. seen.effective .. " calls)",
			seen.effective > 0 and ok.effective)
	else
		check("no effective forecast in mode 0", seen.effective == 0)
	end
	for _, r in results do log.info(((r[2] :: boolean) and "PASS " or "FAIL ") .. (r[1] :: string)) end
end
game.on_turn(function(t)
	out("turn " .. t)
	if t == 2 then report() end
end)
host.on_shutdown(report)
