--!strict
-- Battle rules of the Game Boy Advance games (The Blazing Blade, western version) for a campaign.
-- Copy this file to res/ of a project, list it in "rules" and call it from res/main.luau:
--   require("./gba").apply({ bosses = { PID_batta = true } })
-- What it changes, what it cannot, and the evidence: docs/port/GBA_RULES.md.
local units = require("fe10.units")
local data = require("fe10.data")
local battle = require("fe10.battle")
local rng = require("fe10.rng")

export type Options = {
	--- PID_* of the bosses: 40 more EXP for a kill.
	bosses: { [string]: boolean }?,
	--- JID_* of the thieves: 20 more EXP for a kill.
	thieves: { [string]: boolean }?,
	--- JID_* to the power of the class in the EXP formulas. 3 for a class that is not here.
	power: { [string]: number }?,
	--- JID_* of the promoted classes to their bonus for a kill: 60, or 40 for a few.
	promoted: { [string]: number }?,
}

local gba = {}

local function clamp(value: number, low: number, high: number): number
	return math.max(low, math.min(high, value))
end

-- EXP of a fight. `power`, `level`, `promoted` are those of the unit, the others those of its opponent.
export type Fighter = { level: number, power: number, promoted: number? }
function gba.exp(own: Fighter, other: Fighter, dealt: boolean, killed: boolean, bonus: number): number
	if not dealt then return 1 end
	local function rank(f: Fighter): number return f.level + (if f.promoted then 20 else 0) end
	local function worth(f: Fighter): number return f.level * f.power + (f.promoted or 0) end
	local exp = math.max(0, 31 + rank(other) - rank(own)) // own.power
	if killed then exp += math.max(0, worth(other) - worth(own) + 20 + bonus) end
	return clamp(exp, 0, 100)
end

-- Attack speed: what the weapon weighs over the statistic that carries it slows the unit, down to 0.
function gba.speed(speed: number, weight: number, carry: number): number
	return math.max(0, speed - math.max(0, weight - carry))
end

-- Gains of one level: all are rolled again, twice at most, when none rises. `roll` gives 0 to 99.
function gba.gains(growths: { number }, roll: () -> number): { number }
	local gains: { number } = {}
	for _ = 1, 3 do
		local any = false
		for i, growth in growths do
			gains[i] = growth // 100 + (if roll() < growth % 100 then 1 else 0)
			any = any or gains[i] > 0
		end
		if any then break end
	end
	return gains
end

-- Attack with an effective weapon. The game counts what the weapon gives three times, triangle included; there it counts
-- twice. `carry` is the statistic in the attack. Below twice the might something has cancelled the effect: nothing changes.
function gba.effective(attack: number, carry: number, might: number): number
	local thrice = attack - carry
	return if thrice >= 2 * might and thrice % 3 == 0 then attack - thrice // 3 else attack
end

-- What the module needs of the weapon that a unit holds, nil without one.
type Weapon = { weight: number, might: number, against: number, magic: boolean, bare: boolean, reaver: boolean }
local weapons: { [string]: Weapon } = {}
local function known(iid: string): Weapon?
	if not weapons[iid] then
		local record = data.find("item", iid)
		local fields = record and data.get("item", record)
		if not fields then return nil end
		local kind = fields.type2_rt :: number
		weapons[iid] = {
			weight = fields.weight :: number, might = fields.might :: number, against = fields.effective_vs_rt :: number,
			magic = kind >= 6 and kind <= 10 or kind >= 16 and kind <= 18,
			bare = bit32.band(fields.flags_lo :: number, 0x4000) ~= 0, -- a ballista: no statistic in the attack
			reaver = bit32.band(fields.flags_lo :: number, 0x400) ~= 0, -- the field "reaver" of an item
		}
	end
	return weapons[iid]
end
local function held(unit: Unit): Weapon?
	for _, item in unit.items do
		if item.flags >= 0x80 then return known(item.iid) end -- equipped
	end
	return nil
end

-- The kinds of a class: armor, horse, flier...
local kinds: { [string]: number } = {}
local function kind(jid: string?): number
	if not jid then return 0 end
	if not kinds[jid] then
		local record = data.find("job", jid)
		local fields = record and data.get("job", record)
		kinds[jid] = if fields then fields.class_types_rt :: number else 0
	end
	return kinds[jid]
end

local stats = { "hp", "str", "mag", "skl", "spd", "lck", "def", "res" }

function gba.apply(options: Options?)
	local o: Options = options or {}
	local bosses, thieves = o.bosses or {}, o.thieves or {}
	local power, promoted = o.power or {}, o.promoted or {}

	-- Triangle: 1 damage and 15 hit, twice as much when one of the two weapons turns it around. The game gives the
	-- side that has the advantage, already turned.
	local function turns(index: number?): boolean
		local unit = index and units.get(index)
		local weapon = unit and held(unit)
		return weapon ~= nil and weapon.reaver
	end
	battle.on_triangle(function(e)
		local times = if turns(e.attacker) ~= turns(e.defender) then 2 else 1
		return {
			attacker_damage = times * math.sign(e.attacker_damage), attacker_hit = 15 * times * math.sign(e.attacker_hit),
			defender_damage = times * math.sign(e.defender_damage), defender_hit = 15 * times * math.sign(e.defender_hit),
		}
	end)

	-- Neither biorhythm nor the affinity of the chapter exists there.
	battle.on_biorhythm(function() return { hit = 0, avoid = 0, crit = 0, skill = 0 } end)
	battle.on_affinity(function(e)
		if e.kind ~= "chapter" then return nil end
		return { attack = 0, defense = 0, hit = 0, avoid = 0, crit = 0, crit_avoid = 0 }
	end)

	-- Speed: constitution carries the weapon, not strength. Hit: half of the luck. The game decides on a
	-- second attack from this speed, 4 above the other's in both games. An effective weapon has twice its might.
	-- A ballista has the strength of its archer.
	battle.on_forecast(function(f)
		local function side(s: ForecastSide, other: ForecastSide): (ForecastSideChange?)
			local unit = s.unit and units.get(s.unit)
			local now = s.unit and units.stats(s.unit)
			if not unit or not now then return nil end
			local weapon = if s.weapon then known(s.weapon) else held(unit) -- whoever shoots with a ballista still holds a bow
			local weight = if weapon then weapon.weight else 0
			local change = gba.speed(now.spd, weight, now.con) - gba.speed(now.spd, weight, now.str)
			local new: ForecastSideChange = { speed = s.speed + change, avoid = s.avoid + 2 * change, hit = s.hit - now.lck + now.lck // 2 }
			local foe = other.unit and units.get(other.unit)
			if weapon and foe and bit32.band(weapon.against, kind(foe.jid)) ~= 0 then
				new.attack = gba.effective(s.attack, if weapon.bare then 0 elseif weapon.magic then now.mag else now.str, weapon.might)
			end
			if weapon and weapon.bare then new.attack = (new.attack or s.attack) + now.str end
			return new
		end
		local a, d = side(f.attacker, f.defender), side(f.defender, f.attacker)
		if not a or not d then return nil end
		-- A rate that is not the plain difference was decided by the game: a side that cannot strike, a skill.
		local function rate(s: ForecastSide, other: ForecastSide, new: ForecastSideChange, against: ForecastSideChange)
			if s.hit_rate == clamp(s.hit - other.avoid, 0, 100) then
				new.hit_rate = clamp((new.hit :: number) - (against.avoid :: number), 0, 100)
			end
		end
		rate(f.attacker, f.defender, a, d)
		rate(f.defender, f.attacker, d, a)
		return { attacker = a, defender = d }
	end)

	-- EXP. A fight without damage gives 1.
	local struck: { [number]: number } = {} -- unit to the opponent it has hurt
	battle.on_strike(function(e)
		if e.damage > 0 and e.attacker and e.defender then struck[e.attacker] = e.defender end
		return nil
	end)
	local growing: string? = nil -- PID of the unit whose level may rise now
	battle.on_exp(function(e)
		local own = e.unit and units.get(e.unit)
		local other = e.opponent and units.get(e.opponent)
		if not own or not other then return nil end
		local dealt = struck[own.index] == other.index
		struck[own.index] = nil
		growing = own.pid
		local function fighter(u: Unit): Fighter
			local job = u.jid or ""
			return { level = u.level, power = power[job] or 3, promoted = promoted[job] }
		end
		local bonus = (if bosses[other.pid or ""] then 40 else 0) + (if thieves[other.jid or ""] then 20 else 0)
		return gba.exp(fighter(own), fighter(other), dealt, e.killed == true, bonus)
	end)
	battle.on_staff_exp(function(e)
		local own = e.unit and units.get(e.unit)
		growing = own and own.pid
		return nil
	end)

	-- Level-up. The game asks for one statistic after the other and skips those at their cap, so all are
	-- rolled at the first question.
	local growths: { number }?, gains: { number }? = nil, nil
	battle.on_levelup_gain(function(e)
		if growing then
			local record = data.find("person", growing)
			local person = record and data.get("person", record)
			growing, growths, gains = nil, nil, nil
			if person then
				local all: { number } = {}
				for i, stat in stats do all[i] = person["growth_" .. stat] :: number end
				growths, gains = all, gba.gains(all, function() return rng.random(0, 99) end)
			end
		end
		if not growths or not gains or growths[e.stat + 1] ~= e.growth then return nil end -- not this unit
		return gains[e.stat + 1]
	end)
end

return gba
