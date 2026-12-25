--!strict
-- Growth Randomizer: changes every character's growth rates in the runtime person table.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")
local game = require("fe10.game")
local storage = require("fe10.storage")
local Prng = require("./prng")

local STATS = { "hp", "str", "mag", "skl", "spd", "lck", "def", "res" }
local SEED_FILE = "seed.txt"

-- Declared by mod.json; config.get applies the same min/max rules as the launcher.
local seedSetting = config.get("seed") :: number
local spread = config.get("spread") :: number
local keepTotal = config.get("keep_total") :: boolean
local logChanges = config.get("log_changes") :: boolean

local function parseSeed(text: string): number?
	local n = tonumber(text)
	if n ~= nil and n >= 1 and n <= 2147483647 and n == math.floor(n) then
		return n
	end
	return nil
end

-- seed 0: reuse the remembered seed, else pick one and remember it.
local function resolveSeed(): number
	if seedSetting ~= 0 then
		return seedSetting
	end
	local stored = storage.read(SEED_FILE)
	if stored ~= nil then
		local seed = parseSeed(buffer.readstring(stored, 0, buffer.len(stored)))
		if seed ~= nil then
			log.info(string.format("seed %d read from storage (%s)", seed, SEED_FILE))
			return seed
		end
	end
	local seed = (os.time() * 1000 + math.floor(os.clock() * 1000000)) % 2147483647 + 1
	storage.write(SEED_FILE, tostring(seed))
	log.info(string.format("seed %d chosen and stored; set the seed setting to it to pin it", seed))
	return seed
end

-- Moves `old` into new values within old +- spread (and 0..255) with the same sum.
local function rerollGrowths(old: { number }, rng: Prng.Prng): { number }
	local lo, hi, new = {}, {}, {}
	local total = 0
	for i, v in old do
		lo[i] = math.max(0, v - spread)
		hi[i] = math.min(255, v + spread)
		new[i] = Prng.range(rng, lo[i], hi[i])
		total += v - new[i]
	end
	if not keepTotal then
		return new
	end
	-- Hand the missing or surplus points out one at a time, round robin from a random stat.
	-- Each stat keeps its bounds, and the old values are inside them, so this always ends.
	local i = Prng.range(rng, 1, #STATS)
	while total ~= 0 do
		if total > 0 and new[i] < hi[i] then
			new[i] += 1
			total -= 1
		elseif total < 0 and new[i] > lo[i] then
			new[i] -= 1
			total += 1
		end
		i = i % #STATS + 1
	end
	return new
end

-- Returns true when the record was changed.
local function randomizePerson(index: number, seed: number): boolean
	local record = data.get("person", index)
	if record == nil then
		return false
	end
	local old, any = {}, false
	for i, stat in STATS do
		old[i] = record["growth_" .. stat] :: number
		any = any or old[i] ~= 0
	end
	if not any then
		return false -- not a character with growths
	end
	local pid = record.pid :: string
	local new = rerollGrowths(old, Prng.new(seed, pid))
	local changed = false
	for i, stat in STATS do
		if new[i] ~= old[i] then
			data.set("person", index, "growth_" .. stat, new[i])
			changed = true
		end
	end
	if changed and logChanges then
		log.info(string.format("%s: %s -> %s", pid, table.concat(old, " "), table.concat(new, " ")))
	end
	return changed
end

local function run()
	local seed = resolveSeed()
	local started = os.clock()
	local changed = 0
	for index = 1, data.count("person") do
		if randomizePerson(index, seed) then
			changed += 1
		end
	end
	log.info(string.format("%d characters changed (seed %d, spread %d, keep_total %s, %.1f ms)", changed,
		seed, spread, tostring(keepTotal), (os.clock() - started) * 1000))
end

local done = false
host.on_update(function()
	if done or not game.state().tables_loaded then
		return
	end
	done = true -- once only; the work fits in one frame
	run()
end)
