--!strict
-- The choices of the game being played. A new game takes them from the settings and keeps them with its saves
-- (fe10.save), so a later change of the settings, or another save, does not move anything in it.
local log = require("fe10.log")
local config = require("fe10.config")
local save = require("fe10.save")
local storage = require("fe10.storage")

export type Options = {
	seed: number,
	growths: string, bases: boolean, recruit_stats: number, personal_skills: boolean, affinities: boolean,
	enemy_level: number, enemy_stats: number, enemy_classes: boolean, enemy_weapons: boolean, enemy_skills: number,
	weapon_stats: number, weapon_triangle: boolean, shops: boolean, found_items: boolean,
}

local NAMES = { "growths", "bases", "recruit_stats", "personal_skills", "affinities", "enemy_level", "enemy_stats", "enemy_classes",
	"enemy_weapons", "enemy_skills", "weapon_stats", "weapon_triangle", "shops", "found_items" }
local PRESETS: { [string]: { any } } = { -- in the order of NAMES
	light = { "shuffle", false, 1, false, true, 1, 1, false, true, 0, 0, false, true, true },
	balanced = { "spread", false, 2, true, true, 2, 2, true, true, 15, 1, true, true, true },
	wild = { "spread", true, 4, true, true, 3, 3, true, true, 30, 3, true, true, true },
	chaos = { "chaos", true, 6, true, true, 5, 5, true, true, 60, 5, true, true, true },
}
local KEY = "options.txt"

local Module = {}
--- nil: the game in play is not randomized.
Module.current = nil :: Options?
--- Goes up with every change of `current`.
Module.version = 0

local function text(b: buffer?): string?
	return if b then buffer.readstring(b, 0, buffer.len(b)) else nil
end

local function encode(o: Options): string
	local lines = { "seed=" .. o.seed }
	for _, name in NAMES do table.insert(lines, name .. "=" .. tostring((o :: any)[name])) end
	return table.concat(lines, "\n")
end

-- An unknown or missing line reads as "changes nothing": a save of another version stays playable.
local function decode(s: string): Options?
	local o: any = {}
	for _, name in NAMES do
		local plain = PRESETS.light[table.find(NAMES, name) :: number]
		o[name] = if type(plain) == "number" then 0 elseif type(plain) == "boolean" then false else "off"
	end
	for name, value in string.gmatch(s, "([%w_]+)=([%w%-]+)") do
		if name == "seed" or type(o[name]) == "number" then
			o[name] = tonumber(value) or 0
		elseif type(o[name]) == "boolean" then
			o[name] = value == "true"
		elseif o[name] then
			o[name] = value
		end
	end
	return if o.seed then o else nil
end

-- `keep`: the seed picked before counts again (a save without its own seed, loaded once more).
local function fromSettings(keep: boolean): Options
	local o: any = {}
	local preset = PRESETS[config.get("preset") :: string]
	for i, name in NAMES do o[name] = if preset then preset[i] else config.get(name) end
	o.seed = config.get("seed")
	if o.seed == 0 then
		local old = if keep then tonumber(text(storage.read("seed.txt")) or "") else nil
		if old and old >= 1 and old <= 2147483647 and old == math.floor(old) then
			o.seed = old
		else
			o.seed = (os.time() * 1000 + math.floor(os.clock() * 1000000)) % 2147483647 + 1
			if keep then storage.write("seed.txt", tostring(o.seed)) end
		end
	end
	return o
end

local function use(o: Options?, what: string)
	Module.current = o
	Module.version += 1
	log.info(if o then string.format("%s: seed %d", what, o.seed) else what)
end

-- A new game writes its first save before a script hears of it, so that save may lack the choices: they wait in this file.
local function firstSave(info: SaveInfo): string
	return string.format("new_%s%d.txt", info.kind, info.slot)
end

save.on_load(function(info)
	local kept = text(save.get(KEY)) or text(storage.read(firstSave(info)))
	local own = if kept then decode(kept) else nil
	if own then
		save.set(KEY, encode(own))
		use(own, "this game's own choices")
	elseif config.get("any_save") or save.get("joined.txt") then -- joined.txt: a save of version 1
		local made = fromSettings(true)
		save.set(KEY, encode(made))
		use(made, "a game started without the randomizer")
	else
		use(nil, "this game was started without the randomizer: nothing changes")
	end
end)

save.on_save(function(info)
	if info.new_playthrough then
		local made = fromSettings(false)
		save.set(KEY, encode(made))
		storage.write(firstSave(info), encode(made))
		use(made, "new game")
	elseif Module.current then
		storage.remove(firstSave(info)) -- the save has them now
	end
end)

-- Until a save is loaded, the game in play can only be a new one.
local first = fromSettings(false)
save.set(KEY, encode(first))
use(first, "ready for a new game")

return Module
