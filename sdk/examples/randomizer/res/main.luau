--!strict
-- Randomizer. What it does is in the modules: options (the choices of each game), tables (characters and weapons), items
-- (shops, found items). Here: enemies (deployment records), weapon triangle, characters who join.
-- Every draw comes from the seed and a fixed key (a record, a matchup, a person), never from the
-- order of the calls: the game reads a deployment record several times and must get the same unit.
local log = require("fe10.log")
local config = require("fe10.config")
local data = require("fe10.data")
local game = require("fe10.game")
local host = require("fe10.host")
local map = require("fe10.map")
local units = require("fe10.units")
local battle = require("fe10.battle")
local save = require("fe10.save")
local Prng = require("./prng")
local Options = require("./options")
local Tables = require("./tables")
local Items = require("./items")

local logChanges = config.get("log_changes") :: boolean
local STATS = { "hp", "str", "mag", "skl", "spd", "lck", "def", "res" }

local function note(text: string)
	if logChanges then log.info(text) end
end

-- The tables and scripts follow the options: after a new game, a load, and once the game has its tables. The events that
-- build units ask first, since they can come before the next update.
local applied = -1
local function ready(): Options.Options?
	if applied ~= Options.version and data.count("item") > 0 then
		applied = Options.version
		Tables.apply(Options.current, note)
		Items.patchScripts(Options.current, note)
	end
	return Options.current
end
host.on_update(function()
	if game.state().tables_loaded then ready() end
end)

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


-- Classes that take each other's place: the same tier and the same way to move, because maps have walls, cliffs and
-- indoor floors. Thieves, bandits (they destroy villages), healers, fliers and laguz keep theirs. With each class its
-- weapons and the highest rank (1 is E) it starts with.
type Class = { jid: string, kind: string, rank: number }
local function class(jid: string, kind: string, rank: number): Class return { jid = jid, kind = kind, rank = rank } end
local CLASSES: { { Class } } = {
	{ class("JID_SOLDIER", "lance", 2), class("JID_FIGHTER", "axe", 2), class("JID_ARCHER", "bow", 2), class("JID_BLADE", "sword", 2),
		class("JID_SWORDARMOR", "sword", 2), class("JID_LANCEARMOR", "lance", 2), class("JID_AXARMOR", "axe", 2),
		class("JID_FIREMAGE", "fire", 2), class("JID_THUNDERMAGE", "thunder", 2), class("JID_WINDMAGE", "wind", 2) },
	{ class("JID_HALBERDIER", "lance", 2), class("JID_SWORDMASTER", "sword", 3), class("JID_WARRIOR", "axe", 2), class("JID_SNIPER", "bow", 3),
		class("JID_GLORYDUX", "lance", 3), class("JID_GREATDUX", "axe", 3), class("JID_BLADEDUX", "sword", 3),
		class("JID_FIRESAGE", "fire", 3), class("JID_THUNDERSAGE", "thunder", 3), class("JID_WINDSAGE", "wind", 3) },
	{ class("JID_SWORDKNIGHT", "sword", 2), class("JID_LANCEKNIGHT", "lance", 2), class("JID_AXEKNIGHT", "axe", 2), class("JID_BOWKNIGHT", "bow", 2) },
	{ class("JID_BLADEKNIGHT", "sword", 3), class("JID_GLORYKNIGHT", "lance", 3), class("JID_GREATKNIGHT", "axe", 3), class("JID_ARROWKNIGHT", "bow", 3) },
}
local groupOf: { [string]: { Class } } = {}
for _, group in CLASSES do
	for _, c in group do groupOf[c.jid] = group end
end

-- Another class with weapons to match, or nil: bosses, people with a model of their own and whoever carries a special
-- weapon stay as they are.
local function otherClass(u: DeployUnit, rng: Prng.Prng): (Class?, { string })
	local index = u.pid and data.find("person", u.pid)
	local person: any = index and data.get("person", index)
	if not person or hasSkill(u, "SID_BOSS") or hasSkill(u, "SID_FINALBOSS") then return nil, u.items end
	for k = 1, 4 do
		if person["anim_" .. k] then return nil, u.items end
	end
	local group = groupOf[u.jid or person.job or ""]
	if not group then return nil, u.items end
	local new = group[Prng.range(rng, 1, #group)]
	local items, armed = {}, false
	for i, entry in u.items do
		local iid, options = string.match(entry, "^([^/]+)(.*)$")
		local item = iid and data.find("item", iid)
		local rank = iid and Items.rank(iid)
		if rank then
			local weapon = Items.weapon(new.kind, math.min(rank, new.rank), rng)
			if not weapon then return nil, u.items end
			items[i], armed = weapon .. options, true
		elseif item and (data.get("item", item) :: any).might > 0 then
			return nil, u.items -- a siege weapon, or one that is somebody's own
		else
			items[i] = entry
		end
	end
	if not armed then return nil, u.items end
	return new, items
end

local seen: { [string]: boolean } = {}
map.on_deploy(function(u)
	if data.count("item") == 0 then return nil end
	local o = ready()
	if not o or u.army ~= 1 then return nil end
	local seed = o.seed
	local key = string.format("%d %s %s %d,%d", u.serial, u.pid or "", u.jid or "", u.x, u.y)
	-- One generator per kind of change: switching one off does not move the others.
	local change: DeployChange = {}
	if o.enemy_level > 0 and u.level > 0 then -- 0 is the person's own level
		local top = if u.level > 20 then 40 else 20
		change.level = math.clamp(u.level + Prng.range(Prng.new(seed, "level " .. key), -o.enemy_level, o.enemy_level), 1, top)
	end
	if o.enemy_stats > 0 then
		local rng, mod = Prng.new(seed, "stats " .. key), {}
		for _, stat in STATS do
			mod[stat] = math.clamp((u.stat_mod :: any)[stat] + Prng.range(rng, -o.enemy_stats, o.enemy_stats), -128, 127)
		end
		change.stat_mod = mod :: any
	end
	if o.enemy_classes then
		local new, items = otherClass(u, Prng.new(seed, "class " .. key))
		if new then
			change.jid = new.jid
			change.items = items
		end
	end
	if o.enemy_weapons and not change.jid then
		local rng, items = Prng.new(seed, "weapons " .. key), {}
		for i, entry in u.items do items[i] = Items.swapWeapon(entry, rng) end
		change.items = items
	end
	if o.found_items then -- what an enemy drops
		local items = change.items or table.clone(u.items)
		for i, entry in items do
			local iid = string.match(entry, "^([^/]+)/D$")
			if iid and not Items.rank(iid) then items[i] = Items.swap(iid, Prng.new(seed, "drop " .. key .. i)) .. "/D" end
		end
		change.items = items
	end
	if o.enemy_skills > 0 and #u.skills < 5 then
		local rng = Prng.new(seed, "skills " .. key)
		local sid = SKILLS[Prng.range(rng, 1, #SKILLS)]
		if Prng.range(rng, 1, 100) <= o.enemy_skills and not hasSkill(u, sid) then
			change.skills = table.clone(u.skills)
			table.insert(change.skills :: { string }, sid)
		end
	end
	if not seen[key] then -- once per record: the same record is read again later
		seen[key] = true
		note(string.format("enemy %s: level %d -> %d%s, %s -> %s%s", key, u.level, change.level or u.level,
			if change.jid then ", " .. change.jid else "", table.concat(u.items, " "),
			table.concat(change.items or u.items, " "), if change.skills then ", " .. change.skills[#change.skills] else ""))
	end
	return change
end)

-- Weapon triangle: battle.on_triangle -----------------------------------------------------------
-- A matchup is reversed for both sides and both directions, in the preview and in the battle.
battle.on_triangle(function(t)
	local o = Options.current
	if not o or not o.weapon_triangle then return nil end
	if t.attacker_damage == 0 and t.attacker_hit == 0 and t.defender_damage == 0 and t.defender_hit == 0 then return nil end
	local pair = math.min(t.attacker_type, t.defender_type) .. ":" .. math.max(t.attacker_type, t.defender_type)
	local reversed = Prng.range(Prng.new(o.seed, "triangle " .. pair), 0, 1) == 1
	if not seen[pair .. o.seed] then
		seen[pair .. o.seed] = true
		note(string.format("triangle %s: %s", pair, if reversed then "reversed" else "kept"))
	end
	if not reversed then return nil end
	return { attacker_damage = -t.attacker_damage, attacker_hit = -t.attacker_hit,
		defender_damage = -t.defender_damage, defender_hit = -t.defender_hit }
end)

-- Characters who join: units.on_side ------------------------------------------------------------
-- The changed gains are part of the unit, so the game saves them. Who was changed is kept with the
-- save slot: a character who leaves and comes back keeps the stats they have.
local JOINED = "joined.txt"
local function joined(): { [string]: boolean }
	local text, set = save.get(JOINED), {}
	for pid in string.gmatch(if text then buffer.readstring(text, 0, buffer.len(text)) else "", "%S+") do set[pid] = true end
	return set
end

local function join(unit: number, pid: string, seed: number, spread: number)
	local before, stats = units.get(unit) :: any, units.stats(unit) :: any
	if not stats then return end
	local rng, shown = Prng.new(seed, "join " .. pid), {}
	for _, stat in STATS do
		local delta = Prng.range(rng, -spread, spread)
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

units.on_side(function(move)
	local o = Options.current
	if not o or o.recruit_stats == 0 then return end
	-- From 4: a new unit. From 1 to 3: an enemy, ally or other unit that joins. From 5 up: back from the bench.
	if move.to ~= 0 or move.from > 4 or move.from < 1 then return end
	local now = units.get(move.unit)
	if not now or now.side ~= 0 or now.pid ~= move.pid then return end
	local known = joined()
	if move.from ~= 4 and known[move.pid] then return end
	join(move.unit, move.pid, o.seed, o.recruit_stats)
	if not known[move.pid] then
		known[move.pid] = true
		local list = {}
		for pid in known do table.insert(list, pid) end
		table.sort(list)
		save.set(JOINED, table.concat(list, "\n"))
	end
end)
