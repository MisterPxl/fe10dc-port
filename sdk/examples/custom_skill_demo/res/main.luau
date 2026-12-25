--!strict
-- Custom Skill Demo: a skill the game does not have, without a line of C++.
-- The skill table cannot grow, so Grudge takes the place of an existing record (Serenity): its ID,
-- icon and capacity cost stay, its name and help text are replaced, its effect is written here.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local game = require("fe10.game")
local units = require("fe10.units")
local battle = require("fe10.battle")
local events = require("fe10.events")
local rng = require("fe10.rng")

local SID = "SID_SERENITY"
local TEXTS = {
	MSID_SERENITY = "Grudge",
	MH_SKILL_SERENITY = "Adds half of the HP this unit\nhas lost to its attack.",
}
local chance = config.get("chance") :: number
local holders: { [string]: boolean } = {}
for pid in string.gmatch(config.get("holders") :: string, "%S+") do holders[pid] = true end

local function hasSkill(unit: number): boolean
	for _, skill in units.skills(unit) or {} do
		if skill.sid == SID then return true end
	end
	return false
end

-- The effect --------------------------------------------------------------------------------------
-- A battle is resolved in one frame and a unit's hp changes only at its end: what the strikes of this
-- battle left each unit is kept here until the next update.
local hp: { [number]: number } = {}

battle.on_strike(function(s)
	if not s.attacker or not s.defender or not s.defender_hp then return nil end
	local damage = s.damage
	if s.result ~= "miss" and not s.nullified and hasSkill(s.attacker) then
		local stats, unit = units.stats(s.attacker), units.get(s.attacker)
		if stats and unit then
			local lost = stats.hp_max - (hp[s.attacker] or unit.hp)
			local bonus = lost // 2
			-- this mod's own random numbers: the game's stream does not move
			if bonus > 0 and rng.random(100) <= (if chance > 0 then chance else stats.skl) then
				damage = math.min(127, damage + bonus)
				log.info(string.format("Grudge: %s lost %d HP, damage %d -> %d", unit.pid or "?", lost, s.damage, damage))
			end
		end
	end
	local taken = if s.result == "miss" or s.nullified then 0 else damage
	hp[s.defender] = math.max(0, s.defender_hp - taken)
	return if damage ~= s.damage then damage else nil
end)
battle.on_counter(function(c) -- Counter and the like hurt the unit that struck
	if c.defender and c.defender_hp then hp[c.defender] = math.max(0, c.defender_hp - c.damage) end
	return nil
end)

-- The texts and the holders -----------------------------------------------------------------------
local refused: { [number]: string } = {}

local function giveSkill()
	for i = 1, units.count() do
		local unit = units.get(i)
		if unit and unit.side == 0 and unit.pid and holders[unit.pid] and refused[i] ~= unit.pid and not hasSkill(i) then
			-- Raises while the game is busy (only the free cursor is safe): the next try comes later.
			local ran, ok, why = pcall(units.add_skill, i, SID)
			if ran and ok then
				log.info(string.format("%s has the skill", unit.pid))
			elseif ran then
				refused[i] = unit.pid -- no capacity or no slot: say so once
				log.warn(string.format("%s cannot have the skill: %s", unit.pid, why or "?"))
			end
		end
	end
end

local frame = 0
host.on_update(function()
	table.clear(hp)
	frame += 1
	if frame % 30 ~= 0 or not game.state().tables_loaded then return end
	for id, text in TEXTS do
		-- nil: not loaded yet; another text: the game has (re)loaded its own
		local now = events.message(id)
		if now and now ~= text then events.set_message(id, text) end
	end
	giveSkill()
end)
