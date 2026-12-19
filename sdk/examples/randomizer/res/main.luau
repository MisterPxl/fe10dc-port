--!strict
-- Randomizer: enemies (deployment records), weapon triangle, characters who join.
-- Every draw comes from the seed and a fixed key (a record, a matchup, a person), never from the
-- order of the calls: the game reads a deployment record several times and must get the same unit.
local log = require("fe10.log")
local config = require("fe10.config")
local data = require("fe10.data")
local map = require("fe10.map")
local units = require("fe10.units")
local battle = require("fe10.battle")
local save = require("fe10.save")
local storage = require("fe10.storage")
local Prng = require("./prng")

local enemyLevel = config.get("enemy_level") :: number
local enemyStats = config.get("enemy_stats") :: number
local enemyWeapons = config.get("enemy_weapons") :: boolean
local enemySkills = config.get("enemy_skills") :: number
local shuffleTriangle = config.get("weapon_triangle") :: boolean
local recruitStats = config.get("recruit_stats") :: number
local logChanges = config.get("log_changes") :: boolean

local STATS = { "hp", "str", "mag", "skl", "spd", "lck", "def", "res" }

-- seed 0: reuse the remembered seed, else pick one and remember it.
local function resolveSeed(): number
	local seed = config.get("seed") :: number
	if seed ~= 0 then return seed end
	local stored = storage.read("seed.txt")
	local old = stored and tonumber(buffer.readstring(stored, 0, buffer.len(stored)))
	if old and old >= 1 and old <= 2147483647 and old == math.floor(old) then
		seed = old
	else
		seed = (os.time() * 1000 + math.floor(os.clock() * 1000000)) % 2147483647 + 1
		storage.write("seed.txt", tostring(seed))
	end
	log.info(string.format("seed %d; set the seed setting to it to pin it", seed))
	return seed
end
local seed = resolveSeed()

local function note(text: string)
	if logChanges then log.info(text) end
end

-- Weapons ---------------------------------------------------------------------------------------
-- The pools are the weapons of one type and one rank E to A, so whoever could use the old weapon
-- can use the new one. Types and ranks are read off known weapons instead of naming the codes.
local TYPES = { "IID_IRONSWORD", "IID_IRONLANCE", "IID_IRONAXE", "IID_IRONBOW", "IID_IRONKNIFE",
	"IID_FIRE", "IID_THUNDER", "IID_WIND", "IID_LIGHT", "IID_WORM" }
local RANKS = { "IID_BRONZESWORD", "IID_IRONSWORD", "IID_STEELSWORD", "IID_STEELBLADE", "IID_SILVERSWORD" }
local pools: { [string]: { string } }? = nil
local poolOf: { [string]: string } = {}

local function weaponPools(): { [string]: { string } }
	if pools then return pools end
	local types: { [number]: boolean }, ranks: { [number]: boolean } = {}, {}
	local function field(iid: string, name: string): number
		return (data.get("item", data.find("item", iid) :: number) :: DataRecord)[name] :: number
	end
	for _, iid in TYPES do types[field(iid, "type_rt")] = true end
	for _, iid in RANKS do ranks[field(iid, "rank_rt")] = true end
	local made: { [string]: { string } } = {}
	for i = 1, data.count("item") do
		local item = data.get("item", i) :: any
		-- range 3 and more: siege weapons, which the AI uses in its own way
		if types[item.type_rt] and ranks[item.rank_rt] and item.range_min <= 2 then
			local key = item.type_rt .. ":" .. item.rank_rt
			made[key] = made[key] or {}
			table.insert(made[key], item.iid)
			poolOf[item.iid] = key
		end
	end
	pools = made
	return made
end

local function swapWeapon(entry: string, rng: Prng.Prng): string
	local made = weaponPools()
	local iid, options = string.match(entry, "^([^/]+)(.*)$") -- "IID_IRONAXE/D": a dropped item
	local pool = iid and poolOf[iid] and made[poolOf[iid]]
	return if pool then pool[Prng.range(rng, 1, #pool)] .. options else entry
end

-- Enemies: map.on_deploy ------------------------------------------------------------------------
local SKILLS = { "SID_ADEPT", "SID_CANCEL", "SID_COUNTER", "SID_MIRACLE", "SID_PAVIS", "SID_RESOLVE", "SID_VANTAGE", "SID_WRATH" }

-- Whether the record, its person or its class already gives the skill.
local function hasSkill(u: DeployUnit, sid: string): boolean
	for _, entry in u.skills do
		if string.match(entry, "^[^/]+") == sid then return true end
	end
	local person = u.pid and data.find("person", u.pid)
	local job = u.jid and data.find("job", u.jid)
	for _, record in { person and data.get("person", person) or {}, job and data.get("job", job) or {} } do
		for k = 1, 18 do
			if (record :: any)["skill_" .. k] == sid then return true end
		end
	end
	return false
end

local seen: { [string]: boolean } = {}
map.on_deploy(function(u)
	if u.army ~= 1 or data.count("item") == 0 then return nil end
	local key = string.format("%d %s %s %d,%d", u.serial, u.pid or "", u.jid or "", u.x, u.y)
	-- One generator per kind of change: switching one off does not move the others.
	local change: DeployChange = {}
	if enemyLevel > 0 and u.level > 0 then -- 0 is the person's own level
		local top = if u.level > 20 then 40 else 20
		change.level = math.clamp(u.level + Prng.range(Prng.new(seed, "level " .. key), -enemyLevel, enemyLevel), 1, top)
	end
	if enemyStats > 0 then
		local rng, mod = Prng.new(seed, "stats " .. key), {}
		for _, stat in STATS do
			mod[stat] = math.clamp((u.stat_mod :: any)[stat] + Prng.range(rng, -enemyStats, enemyStats), -128, 127)
		end
		change.stat_mod = mod :: any
	end
	if enemyWeapons then
		local rng, items = Prng.new(seed, "weapons " .. key), {}
		for i, entry in u.items do items[i] = swapWeapon(entry, rng) end
		change.items = items
	end
	if enemySkills > 0 and #u.skills < 5 then
		local rng = Prng.new(seed, "skills " .. key)
		local sid = SKILLS[Prng.range(rng, 1, #SKILLS)]
		if Prng.range(rng, 1, 100) <= enemySkills and not hasSkill(u, sid) then
			change.skills = table.clone(u.skills)
			table.insert(change.skills :: { string }, sid)
		end
	end
	if not seen[key] then -- once per record: the same record is read again later
		seen[key] = true
		note(string.format("enemy %s: level %d -> %d, %s -> %s%s", key, u.level, change.level or u.level, table.concat(u.items, " "),
			table.concat(change.items or u.items, " "), if change.skills then ", " .. change.skills[#change.skills] else ""))
	end
	return change
end)

-- Weapon triangle: battle.on_triangle -----------------------------------------------------------
-- A matchup is reversed for both sides and both directions, in the preview and in the battle.
if shuffleTriangle then
	local reversed: { [string]: boolean } = {}
	battle.on_triangle(function(t)
		if t.attacker_damage == 0 and t.attacker_hit == 0 and t.defender_damage == 0 and t.defender_hit == 0 then return nil end
		local pair = math.min(t.attacker_type, t.defender_type) .. ":" .. math.max(t.attacker_type, t.defender_type)
		if reversed[pair] == nil then
			reversed[pair] = Prng.range(Prng.new(seed, "triangle " .. pair), 0, 1) == 1
			note(string.format("triangle %s: %s", pair, if reversed[pair] then "reversed" else "kept"))
		end
		if not reversed[pair] then return nil end
		return { attacker_damage = -t.attacker_damage, attacker_hit = -t.attacker_hit,
			defender_damage = -t.defender_damage, defender_hit = -t.defender_hit }
	end)
end

-- Characters who join: units.on_side ------------------------------------------------------------
-- The changed gains are part of the unit, so the game saves them. Who was changed is kept with the
-- save slot: a character who leaves and comes back keeps the stats they have.
local JOINED = "joined.txt"
local function joined(): { [string]: boolean }
	local text, set = save.get(JOINED), {}
	for pid in string.gmatch(if text then buffer.readstring(text, 0, buffer.len(text)) else "", "%S+") do set[pid] = true end
	return set
end

local function join(unit: number, pid: string)
	local before, stats = units.get(unit) :: any, units.stats(unit) :: any
	if not stats then return end
	local rng, shown = Prng.new(seed, "join " .. pid), {}
	for _, stat in STATS do
		local delta = Prng.range(rng, -recruitStats, recruitStats)
		local now = if stat == "hp" then stats.hp_max else stats[stat]
		-- no stat below 1, and a stat of 0 stays (the magic of a swordsman)
		delta = if now == 0 then 0 else math.max(delta, 1 - now)
		units.set(unit, ("gain_" .. stat) :: any, math.clamp(before["gain_" .. stat] + delta, -128, 127))
		table.insert(shown, string.format("%s %+d", stat, delta))
	end
	local full = (units.stats(unit) :: any).hp_max
	units.set(unit, "hp", if before.hp >= stats.hp_max then full else math.min(before.hp, full))
	note(string.format("joined %s: %s", pid, table.concat(shown, ", ")))
end

if recruitStats > 0 then
	units.on_side(function(move)
		-- From 4: a new unit. From 1 to 3: an enemy, ally or other unit that joins. From 5 up: back from the bench.
		if move.to ~= 0 or move.from > 4 or move.from < 1 then return end
		local now = units.get(move.unit)
		if not now or now.side ~= 0 or now.pid ~= move.pid then return end
		local known = joined()
		if move.from ~= 4 and known[move.pid] then return end
		join(move.unit, move.pid)
		if not known[move.pid] then
			known[move.pid] = true
			local list = {}
			for pid in known do table.insert(list, pid) end
			table.sort(list)
			save.set(JOINED, table.concat(list, "\n"))
		end
	end)
end
