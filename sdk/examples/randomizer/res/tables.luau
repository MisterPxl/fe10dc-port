--!strict
-- What changes in the game's tables: characters (growths, base stats, personal skills, affinity) and weapons.
-- The first value of every field written is remembered, so another save gets its own changes, or the disc's values back.
local data = require("fe10.data")
local Prng = require("./prng")
local Options = require("./options")
local Items = require("./items")

local STATS = { "hp", "str", "mag", "skl", "spd", "lck", "def", "res" }
-- Change places in "shuffle": what a character attacks with stays, so everybody stays playable.
local SHUFFLED = { "skl", "spd", "lck", "def", "res" }
local AFFINITIES = 8
local HERONS = { PID_RAFIEL = true, PID_RIEUSION = true, PID_LEARNE = true }

type Note = (text: string) -> ()
type Slot = { person: number, pid: string, job: string, field: string, sid: string }

local Tables = {}
local numbers: { [string]: { table: DataTable, index: number, field: string, value: number } } = {}
local skills: { [string]: Slot } = {}

local function write(which: DataTable, index: number, field: string, old: number, value: number)
	local key = which .. index .. field
	if not numbers[key] then numbers[key] = { table = which, index = index, field = field, value = old } end
	data.set(which, index, field, value)
end

local function restore()
	for _, n in numbers do data.set(n.table, n.index, n.field, n.value) end
	table.clear(numbers)
	-- first empty, then fill: a record refuses the same skill twice
	for _, s in skills do data.set_ref("person", s.person, s.field, nil) end
	for _, s in skills do data.set_ref("person", s.person, s.field, s.sid) end
	table.clear(skills)
end

-- The characters who can join: those with a support record. In the order of the file.
local function characters(): { number }
	local list = {}
	for i = 1, data.count("reliance") do
		local pid = (data.get("reliance", i) :: DataRecord).pid :: string?
		local person = pid and data.find("person", pid)
		if person then table.insert(list, person) end
	end
	return list
end

local function shuffle<T>(list: { T }, rng: Prng.Prng)
	for i = #list, 2, -1 do
		local j = Prng.range(rng, 1, i)
		list[i], list[j] = list[j], list[i]
	end
end

local function growths(mode: string, old: { [string]: number }, rng: Prng.Prng): { [string]: number }
	local new = table.clone(old)
	if mode == "shuffle" then
		local values = {}
		for _, stat in SHUFFLED do table.insert(values, old[stat]) end
		shuffle(values, rng)
		for i, stat in SHUFFLED do new[stat] = values[i] end
	elseif mode == "spread" then
		-- in pairs, one up and one down by the same amount: the total stays
		local order = table.clone(STATS)
		shuffle(order, rng)
		for i = 1, #order, 2 do
			local up, down = order[i], order[i + 1]
			local by = math.min(Prng.range(rng, 0, 30), old[down], 255 - old[up])
			new[up] += by
			new[down] -= by
		end
	elseif mode == "chaos" then
		for _, stat in STATS do new[stat] = 5 * Prng.range(rng, 1, 20) end
	end
	return new
end

-- Personal skills -------------------------------------------------------------------------------
-- What a skill asks of its owner, from its record: list_b names who may have it, list_a who may not (flag 1) and what
-- else it needs (flag 0). Only skills that are open to beorc and laguz alike and need nothing else change hands.
local function openSkill(sid: string): (number?, { [string]: boolean })
	local index = data.find("skill", sid)
	local s: any = index and data.get("skill", index)
	local barred: { [string]: boolean } = {}
	if not s or s.capacity == 0 then return nil, barred end
	local human, laguz = false, false
	for i = 1, s.list_b_count do
		human = human or s["list_b_" .. i] == "SFXC_HUMAN"
		laguz = laguz or s["list_b_" .. i] == "SFXC_ALIZE"
	end
	for i = 1, s.list_a_count do
		if s["list_a_flag_" .. i] == 0 then return nil, barred end
		barred[s["list_a_" .. i]] = true
	end
	return if human and laguz then s.capacity else nil, barred
end

local function swapSkills(seed: number, people: { number }, note: Note)
	local byCost: { [number]: { Slot } }, bars: { [string]: { [string]: boolean } } = {}, {}
	local owns: { [number]: { [string]: boolean } }, mage: { [number]: boolean } = {}, {}
	for _, person in people do
		local p = data.get("person", person) :: any
		owns[person] = {}
		local job = p.job and data.find("job", p.job)
		local j: any = job and data.get("job", job) or {}
		mage[person] = bit32.btest(j.class_types_rt or 0, 1) -- SFXC_MAGE
		for k = 1, 18 do
			if j["skill_" .. k] then owns[person][j["skill_" .. k]] = true end
			local sid = p["skill_" .. k]
			if sid then
				owns[person][sid] = true
				local cost, barred = openSkill(sid)
				if cost and not HERONS[p.pid] then
					bars[sid] = barred
					byCost[cost] = byCost[cost] or {}
					table.insert(byCost[cost], { person = person, pid = p.pid, job = p.job or "", field = "skill_" .. k, sid = sid })
				end
			end
		end
	end
	local function fits(slot: Slot, sid: string): boolean
		local barred = bars[sid]
		return not owns[slot.person][sid] and not barred[slot.pid] and not barred[slot.job] and not (mage[slot.person] and barred.SFXC_MAGE)
	end
	local changed: { { slot: Slot, sid: string } } = {}
	for cost, slots in byCost do
		local rng = Prng.new(seed, "personal skills " .. cost)
		local now = {}
		for i, slot in slots do now[i] = slot.sid end
		-- exchange two at a time, each only when both may have what they get; three rounds mix enough
		for _ = 1, 3 do
			for i = 1, #slots do
				local j = Prng.range(rng, 1, #slots)
				local a, b = now[i], now[j]
				if a ~= b and slots[i].person ~= slots[j].person and fits(slots[i], b) and fits(slots[j], a) then
					now[i], now[j] = b, a
					owns[slots[i].person][a], owns[slots[i].person][b] = nil, true
					owns[slots[j].person][b], owns[slots[j].person][a] = nil, true
				end
			end
		end
		for i, slot in slots do
			if now[i] ~= slot.sid then table.insert(changed, { slot = slot, sid = now[i] }) end
		end
	end
	for _, c in changed do
		skills[c.slot.person .. c.slot.field] = c.slot
		data.set_ref("person", c.slot.person, c.slot.field, nil)
	end
	for _, c in changed do
		data.set_ref("person", c.slot.person, c.slot.field, c.sid)
		note(string.format("skill %s: %s -> %s", c.slot.pid, c.slot.sid, c.sid))
	end
end

-- Weapons ---------------------------------------------------------------------------------------
local function weapons(seed: number, spread: number, note: Note)
	for _, pool in Items.pools() do
		for _, iid in pool do
			local index = data.find("item", iid) :: number
			local w = data.get("item", index) :: any
			local rng, shown = Prng.new(seed, "weapon " .. iid), {}
			for _, c in { { "might", 1, 1 }, { "hit", 5, 10 }, { "weight", 1, 1 }, { "crit", 5, 0 } } do
				local field, step, least = c[1] :: string, c[2] :: number, c[3] :: number
				local old = w[field] :: number
				local new = math.clamp(old + step * Prng.range(rng, -spread, spread), least, 200)
				if new ~= old then write("item", index, field, old, new) end
				table.insert(shown, string.format("%s %d -> %d", field, old, new))
			end
			note(string.format("weapon %s: %s", iid, table.concat(shown, ", ")))
		end
	end
end

--- Puts the tables in the state the options ask for; nil gives the disc's values.
function Tables.apply(o: Options.Options?, note: Note)
	restore()
	if not o then return end
	local people = characters()
	for _, person in people do
		local p = data.get("person", person) :: any
		if o.growths ~= "off" then
			local old = {}
			for _, stat in STATS do old[stat] = p["growth_" .. stat] end
			local new = growths(o.growths, old, Prng.new(o.seed, "growths " .. p.pid))
			local a, b = {}, {}
			for i, stat in STATS do
				a[i], b[i] = old[stat], new[stat]
				if new[stat] ~= old[stat] then write("person", person, "growth_" .. stat, old[stat], new[stat]) end
			end
			note(string.format("growths %s: %s -> %s", p.pid, table.concat(a, " "), table.concat(b, " ")))
		end
		if o.bases then
			local values = {}
			for i, stat in SHUFFLED do values[i] = p["base_" .. stat] end
			local before = table.concat(values, " ")
			shuffle(values, Prng.new(o.seed, "bases " .. p.pid))
			for i, stat in SHUFFLED do
				if values[i] ~= p["base_" .. stat] then write("person", person, "base_" .. stat, p["base_" .. stat], values[i]) end
			end
			note(string.format("bases %s: %s -> %s", p.pid, before, table.concat(values, " ")))
		end
		if o.affinities and p.affinity_rt >= 1 and p.affinity_rt <= AFFINITIES then
			local new = (p.affinity_rt - 1 + Prng.range(Prng.new(o.seed, "affinity " .. p.pid), 1, AFFINITIES - 1)) % AFFINITIES + 1
			write("person", person, "affinity_rt", p.affinity_rt, new)
			note(string.format("affinity %s: %d -> %d", p.pid, p.affinity_rt, new))
		end
	end
	if o.personal_skills then swapSkills(o.seed, people, note) end
	if o.weapon_stats > 0 then weapons(o.seed, o.weapon_stats, note) end
end

return Tables
