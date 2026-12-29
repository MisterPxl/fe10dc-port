--!strict
-- Weapons of the same type and rank, scrolls and stat boosters: what may stand in for what, in the hands of an enemy, in
-- a shop and in the scripts of the chapters.
local data = require("fe10.data")
local vfs = require("fe10.vfs")
local events = require("fe10.events")
local Prng = require("./prng")
local Options = require("./options")

local Items = {}
type Note = (text: string) -> ()

-- The pools are the weapons of one type and one rank E to A, so whoever could use the old weapon
-- can use the new one. Types and ranks are read off known weapons instead of naming the codes.
local TYPES = { sword = "IID_IRONSWORD", lance = "IID_IRONLANCE", axe = "IID_IRONAXE", bow = "IID_IRONBOW", knife = "IID_IRONKNIFE",
	fire = "IID_FIRE", thunder = "IID_THUNDER", wind = "IID_WIND", light = "IID_LIGHT", dark = "IID_WORM" }
local RANKS = { "IID_BRONZESWORD", "IID_IRONSWORD", "IID_STEELSWORD", "IID_STEELBLADE", "IID_SILVERSWORD" } -- E to A
local BOOSTERS = { "IID_ANGELROBE", "IID_ENERGYDROP", "IID_SPIRITPOWDER", "IID_SECRETBOOK", "IID_SPEEDWING", "IID_GODDESSICON",
	"IID_DRAGONSHIELD", "IID_TALISMAN" }
-- The scrolls the disc hands out or sells. Scrolls of royal and personal skills are not among them.
local SCROLLS = { "IID_ADEPT", "IID_BATTLEWISE", "IID_BEASTBUSTER", "IID_BIRDBUSTER", "IID_BLOSSOM", "IID_CALL", "IID_CORROSION", "IID_CURE",
	"IID_DAUNT", "IID_DRAGONBUSTER", "IID_GUARD", "IID_HOWL", "IID_PARITY", "IID_PAVIS", "IID_RENEWAL", "IID_SONIC", "IID_THROUGH",
	"IID_VANTAGE", "IID_VORTEX", "IID_WARMUP" }

local pools: { [string]: { string } }? = nil
local poolOf: { [string]: string } = {}
local rankCodes: { number } = {}
local typeCodes: { [string]: number } = {}

local function code(iid: string, name: string): number
	return (data.get("item", data.find("item", iid) :: number) :: DataRecord)[name] :: number
end

--- The weapon pools by "type:rank", once the tables are loaded.
function Items.pools(): { [string]: { string } }
	if pools then return pools end
	local types: { [number]: boolean }, ranks: { [number]: boolean } = {}, {}
	for name, iid in TYPES do
		typeCodes[name] = code(iid, "type_rt")
		types[typeCodes[name]] = true
	end
	for i, iid in RANKS do
		rankCodes[i] = code(iid, "rank_rt")
		ranks[rankCodes[i]] = true
	end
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

--- The rank of a pool weapon, 1 (E) to 5 (A), or nil for anything else.
function Items.rank(iid: string): number?
	Items.pools()
	local key = poolOf[iid]
	return key and table.find(rankCodes, tonumber(string.match(key, ":(%d+)$")) :: number)
end

--- A weapon of a type, of this rank or the nearest lower one that has any.
function Items.weapon(kind: string, rank: number, rng: Prng.Prng): string?
	local made = Items.pools()
	for r = rank, 1, -1 do
		local pool = made[typeCodes[kind] .. ":" .. rankCodes[r]]
		if pool then return pool[Prng.range(rng, 1, #pool)] end
	end
	return nil
end

--- Another weapon of the same type and rank; anything else stays. `entry` may have options: "IID_IRONAXE/D".
function Items.swapWeapon(entry: string, rng: Prng.Prng): string
	local made = Items.pools()
	local iid, options = string.match(entry, "^([^/]+)(.*)$")
	local pool = iid and poolOf[iid] and made[poolOf[iid]]
	return if pool then pool[Prng.range(rng, 1, #pool)] .. options else entry
end

--- The list an item may be exchanged within, or nil.
local function group(iid: string): { string }?
	local made = Items.pools()
	if poolOf[iid] then return made[poolOf[iid]] end
	return if table.find(SCROLLS, iid) then SCROLLS elseif table.find(BOOSTERS, iid) then BOOSTERS else nil
end

--- Another item of the same kind, no longer than `longest` letters and not in `taken`.
function Items.swap(iid: string, rng: Prng.Prng, longest: number?, taken: { [string]: boolean }?): string
	local fit = {}
	for _, other in group(iid) or {} do
		if #other <= (longest or 64) and not (taken and taken[other]) then table.insert(fit, other) end
	end
	return if #fit > 0 then fit[Prng.range(rng, 1, #fit)] else iid
end

-- The scripts of the chapters -------------------------------------------------------------------
-- A script names the items it gives in its table of texts, each ended by a zero byte. The new name goes over the old
-- one and is not longer, so nothing else in the file moves.
local originals: { [string]: buffer } = {}
local patched: { [string]: boolean } = {}

local function scripts(): { string }
	local list = {}
	for part = 1, 4 do
		for n = 1, 15 do table.insert(list, string.format("C%02d%02d", part, n)) end
	end
	for _, last in { "a", "b", "c", "d", "e" } do table.insert(list, "C0407" .. last) end
	return list
end

--- Puts the chapter scripts in the state the options ask for.
function Items.patchScripts(o: Options.Options?, note: Note)
	for _, name in scripts() do
		local path = "Scripts/" .. name .. ".cmb"
		if patched[path] then
			vfs.remove_buffer(path)
			patched[path] = nil
		end
		if o and o.found_items then
			local b = originals[path] or vfs.read(path)
			if b then
				originals[path] = b
				local text = buffer.tostring(b)
				local out: buffer? = nil
				for at, iid in string.gmatch(text, "%z()(IID_[%w_]+)%f[%z]") do
					local new = Items.swap(iid, Prng.new(o.seed, "found " .. name .. " " .. iid), #iid, { [iid] = true })
					if new ~= iid then
						out = out or buffer.fromstring(text)
						buffer.writestring(out :: buffer, (at :: any) - 1, new .. string.rep("\0", #iid - #new))
						note(string.format("found %s: %s -> %s", name, iid, new))
					end
				end
				if out then
					vfs.add_buffer(path, out)
					patched[path] = true
				end
			end
		end
	end
end

-- The shops of the base: events.on_shop ---------------------------------------------------------
-- The list stays changed while the base is open, so every change starts from the list as it was first seen.
local stocks: { [string]: { ShopEntry } } = {}
events.on_shop(function(s)
	if not s.open or not s.kind or data.count("item") == 0 then return end
	local kind, label = s.kind :: any, s.label or ""
	local o = Options.current
	local list = events.shop_stock(kind)
	if not list then return end
	local before = stocks[label]
	if not (o and o.shops) then
		if before then events.set_shop_stock(kind, before :: any) end
		return
	end
	before = before or list
	stocks[label] = before
	local new, taken = {}, {}
	for _, e in before do taken[e.item] = group(e.item) == nil end
	for i, e in before do
		local item = Items.swap(e.item, Prng.new(o.seed, string.format("shop %s %d", label, i)), nil, taken)
		taken[item] = true
		new[i] = { item = item, limited = e.limited, flag = e.flag }
	end
	events.set_shop_stock(kind, new :: any)
end)

return Items
