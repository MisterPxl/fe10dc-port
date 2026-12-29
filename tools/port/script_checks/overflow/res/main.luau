--!strict
-- The script of the chapter (build_cmb.py) calls Mod_Look before and after what it does to Edward.
local events = require("fe10.events")
local units = require("fe10.units")
local log = require("fe10.log")

local before: { [string]: any } = {}

local function look(number: number): { [string]: any }
	local unit = units.get(number)
	local names = {}
	for _, skill in units.skills(number) or {} do
		table.insert(names, skill.sid)
	end
	return { class = unit and unit.jid, hp = unit and unit.hp, skills = names }
end

local function check(ok: boolean, text: string)
	log.info((if ok then "PASS " else "FAIL ") .. text)
end

events.register_builtin("Mod_Look", "ii", function(step: number, number: number): number
	local now = look(number)
	if step == 0 then
		before = now
	elseif step == 1 then
		check(now.class == before.class and now.class ~= nil, "a class without another form stays: " .. tostring(now.class))
		check(#now.skills == #before.skills, `it keeps its {#before.skills} skills: {#now.skills}`)
	else
		check(#now.skills == 18, `the skill list is full: {#now.skills}`)
		local kept = true
		for i, sid in before.skills do
			kept = kept and table.find(now.skills, sid) ~= nil
		end
		check(kept, "the skills it had are still there")
	end
	return 0
end)
