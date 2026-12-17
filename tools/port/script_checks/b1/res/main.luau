--!strict
-- In-game check of lot B1 (fe10.units items, skills, supports); run with check.sh in this folder.
-- Session 1 (prologue, bot.txt): at the RNG marker 1234 5678 9ABC (bot `rngset`) the script reads
-- Edward's items, skills and supports; in mode 1 it also gives him a Steel Sword (refused by equip,
-- taken back) and a Bronze Sword (7 uses) that it equips, removes his Vulnerary, adds SID_MIRACLE, adds and removes SID_SERENITY, tries an
-- over-capacity skill, and sets his support points with Micaiah to 120. The bot then opens his
-- status screen (screenshots), attacks (forecast) and makes a Battle Save.
-- Session 2 (session = 2): the Battle Save resumed; the script reads Edward again.
-- Every check prints PASS or FAIL; check.sh compares the logged values with savegame.py.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")
local game = require("fe10.game")
local units = require("fe10.units")
local rng = require("fe10.rng")
local battle = require("fe10.battle")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local session = config.declare({ name = "session", type = "int", default = 1 }) :: number
local frame = 0
local function out(s: string) log.info(string.format("f=%d %s", frame, s)) end
local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. name .. (detail and (" (" .. detail .. ")") or ""))
end
out(string.format("mode %d session %d", mode, session))

local NOUSE = "IID_STEELSWORD" -- rank C: Edward (sword rank D) cannot use it
local GIVE, TAKE, SKILL, SKILL2, BIG, PARTNER, POINTS = "IID_BRONZESWORD", "IID_VULNERARY", "SID_MIRACLE", "SID_SERENITY", "SID_ASTRA", "PID_MICAIAH", 120
local TRI = { [0] = { [0] = 0, [1] = -1, [2] = 1 }, [1] = { [0] = 1, [1] = 0, [2] = -1 }, [2] = { [0] = -1, [1] = 1, [2] = 0 } }

local function find(pid: string): number?
	for i = 1, 254 do
		local u = units.get(i)
		if u and u.pid == pid then return i end
	end
	return nil
end
local function item_rec(iid: string): any
	local i = data.find("item", iid)
	return i and data.get("item", i)
end
local function has_item(u: any, iid: string): boolean
	for _, it in u.items do if it.iid == iid then return true end end
	return false
end
local function equipped(u: any): any
	for _, it in u.items do
		if bit32.band(it.flags, 0x80) ~= 0 then
			local r = item_rec(it.iid)
			if r and r.type_rt <= 11 then return it end
		end
	end
	return nil
end
local function skill_list(i: number): { string }
	local t = {}
	for _, k in units.skills(i) or {} do table.insert(t, k.sid) end
	return t
end
local function has_skill(i: number, sid: string): boolean
	return table.find(skill_list(i), sid) ~= nil
end
local function support_of(i: number, pid: string): any
	for _, s in units.supports(i) or {} do if s.pid == pid then return s end end
	return nil
end
local function items_text(u: any): string
	local t = {}
	for _, it in u.items do table.insert(t, string.format("%d:%s:%d:%02x", it.slot, it.iid, it.uses, it.flags)) end
	return table.concat(t, " ")
end
-- One line check.sh compares with savegame.py: items, skills, support points with the partner.
local function report(tag: string, e: number)
	local u = units.get(e)
	if not u then return end
	local s = support_of(e, PARTNER)
	out(string.format("%s items %s", tag, items_text(u)))
	out(string.format("%s skills %s", tag, table.concat(skill_list(e), ",")))
	local cap, used = units.skill_capacity(e)
	out(string.format("%s capacity %s used %s", tag, tostring(cap), tostring(used)))
	out(string.format("%s support %s points %d level %d index %d", tag, PARTNER, s and s.points or -1, s and s.level or -1, s and s.index or -1))
end

local edward: number? = nil
local marker, wrote = false, false
local fc_done = false

-- Reads that need no writes: capacity against the job table, skill records against fe10.data.
local function read_checks(e: number)
	local u = units.get(e) :: any
	local cap, used = units.skill_capacity(e)
	local job = data.get("job", data.find("job", u.jid))
	check("skill_capacity equals the job's skill_capacity", cap ~= nil and job ~= nil and cap == job.skill_capacity,
		string.format("%s vs %s", tostring(cap), tostring(job and job.skill_capacity)))
	local sum = 0
	for _, k in units.skills(e) or {} do if bit32.band(k.flags, 2) == 0 then sum += k.capacity end end
	check("capacity used equals the listed skill costs", used == sum, string.format("%s vs %d", tostring(used), sum))
	local s = support_of(e, PARTNER)
	check("supports list the partner", s ~= nil)
	if s then
		local lv = s.points <= 50 and 0 or s.points <= 100 and 1 or s.points <= 150 and 2 or 3
		check("support level follows the RelianceParam thresholds", s.level == lv, string.format("%d points, level %d", s.points, s.level))
	end
end

local function write_checks(e: number)
	local before = units.get(e) :: any
	local was = equipped(before)
	local bad = units.give_item(e, NOUSE)
	local refused = bad and units.equip(e, bad)
	local u0 = units.get(e) :: any
	local still = equipped(u0)
	check("equip refuses a weapon the unit cannot use, nothing changed", bad ~= nil and refused == nil and still ~= nil and was ~= nil
		and still.slot == was.slot and still.iid == was.iid and u0.items[bad].iid == NOUSE and bit32.band(u0.items[bad].flags, 0x80) == 0,
		items_text(u0))
	if bad then units.take_item(e, bad) end
	check("take_item takes the refused weapon back", not has_item(units.get(e) :: any, NOUSE))
	local mt = (item_rec(GIVE) :: any).might
	local slot = units.give_item(e, GIVE, 7)
	local u = units.get(e) :: any
	local given = slot and u.items[slot]
	check("give_item stores the item with its uses", given ~= nil and given.iid == GIVE and given.uses == 7,
		string.format("slot %s", tostring(slot)))
	local now = slot and units.equip(e, slot)
	u = units.get(e) :: any
	local eq = equipped(u)
	check("equip moves the weapon to slot 1, equipped", now == 1 and eq ~= nil and eq.slot == 1 and eq.iid == GIVE and eq.uses == 7,
		string.format("now %s, %s", tostring(now), items_text(u)))
	out(string.format("equipped %s might %d", GIVE, mt))
	local take = nil
	for _, it in u.items do if it.iid == TAKE then take = it.slot end end
	if take then units.take_item(e, take) end
	u = units.get(e) :: any
	local compact = true
	for k, it in u.items do if it.slot ~= k then compact = false end end
	check("take_item removes the item and compacts", take ~= nil and not has_item(u, TAKE) and compact and #u.items == #before.items,
		items_text(u))
	local ok, why = units.add_skill(e, SKILL)
	check("add_skill adds the skill", ok == true and has_skill(e, SKILL), tostring(why))
	local cap, used = units.skill_capacity(e)
	local ok2 = units.add_skill(e, SKILL2)
	local ok3 = units.remove_skill(e, SKILL2)
	local cap2, used2 = units.skill_capacity(e)
	check("add_skill then remove_skill leaves the list as it was", ok2 == true and ok3 == true and not has_skill(e, SKILL2) and used2 == used,
		string.format("%s %s used %s -> %s", tostring(ok2), tostring(ok3), tostring(used), tostring(used2)))
	local ok4, why4 = units.add_skill(e, BIG)
	check("add_skill refuses over capacity", ok4 == false and why4 == "over the skill capacity" and not has_skill(e, BIG), tostring(why4))
	local ok5, why5 = units.add_skill(e, SKILL)
	check("add_skill refuses a skill the unit has", ok5 == false and why5 == "already has the skill", tostring(why5))
	check("remove_skill of a missing skill is false", units.remove_skill(e, BIG) == false)
	local s = support_of(e, PARTNER)
	if s then units.set_support_points(e, s.index, POINTS) end
	local s2 = support_of(e, PARTNER)
	check("set_support_points", s2 ~= nil and s2.points == POINTS and s2.level == 2, s2 and string.format("%d L%d", s2.points, s2.level) or "none")
	local over = pcall(units.set_support_points, e, 1, 256)
	check("set_support_points refuses 256", not over)
	local bad2 = pcall(units.give_item, e, "IID_NOT_AN_ITEM")
	check("give_item refuses an unknown IID", not bad2)
	local _ = cap
	local _ = cap2
end

host.on_update(function()
	frame += 1
	if game.state().chapter ~= 1 then return end
	if not edward then
		edward = find("PID_EDDIE")
		if not edward then return end
		out("edward " .. edward)
		if session == 2 then
			-- the Battle Save resumed: what session 1 left must be back
			report("resumed", edward)
			local u = units.get(edward) :: any
			if mode == 1 then
				check("resumed: added skill kept", has_skill(edward, SKILL))
				check("resumed: removed item stays gone", not has_item(u, TAKE))
				local eq = equipped(u)
				-- the attack after the writes used some of its 7 uses
				check("resumed: given weapon equipped", eq ~= nil and eq.iid == GIVE and eq.uses >= 1 and eq.uses < 7)
				local s = support_of(edward, PARTNER)
				check("resumed: support points kept", s ~= nil and s.points == POINTS)
			else
				check("resumed: skills unchanged", not has_skill(edward, SKILL))
				check("resumed: items unchanged", has_item(u, TAKE))
			end
			read_checks(edward)
		end
	end
	if session ~= 1 then return end
	local s = rng.state()
	if not marker and s.a == 0x1234 and s.b == 0x5678 and s.c == 0x9ABC then
		marker = true
		local e = edward :: number
		edward = find("PID_EDDIE") -- the unit table is rebuilt between the tutorial maps
		e = edward :: number
		report("before", e)
		read_checks(e)
		if mode == 1 then write_checks(e) end
		report("after", e)
		wrote = true
	end
end)

battle.on_forecast(function(info)
	local a, d = info.attacker, info.defender
	if session ~= 1 or not wrote or fc_done or not edward or a.unit ~= edward or not d.unit then return nil end
	fc_done = true
	local u = units.get(edward) :: any
	local st = units.stats(edward) :: any
	local eq = equipped(u)
	local du = units.get(d.unit) :: any
	local deq = du and equipped(du)
	local r = eq and item_rec(eq.iid)
	local dr = deq and item_rec(deq.iid)
	local tri = (r and dr and TRI[r.type_rt] and TRI[r.type_rt][dr.type_rt]) or 0
	local want = st.str + (r and r.might or 0) + tri
	out(string.format("forecast attack %d str %d weapon %s might %s triangle %d", a.attack, st.str, eq and eq.iid or "none", tostring(r and r.might), tri))
	check("forecast attack = str + might of the equipped weapon + triangle", a.attack == want, string.format("%d vs %d", a.attack, want))
	if mode == 1 then check("forecast uses the given weapon", eq ~= nil and eq.iid == GIVE) end
	return nil
end)
