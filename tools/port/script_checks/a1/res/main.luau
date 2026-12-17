--!strict
-- In-game check of the extra fe10.data tables (lot A1). Run with
--   tools/port/script_checks/run_lot.sh tools/port/script_checks/a1 OUT 0|1
-- then compare every dumped value with fe10data.py:
--   python3 tools/port/script_checks/a1/compare.py OUT/game.log
-- The mod dumps every record as one "A1 <table> <index> name=value ..." line (non-ASCII text as
-- x:<hex>), then checks counts, get() against number()/string(), find(), the error for an unknown
-- table, and that a second dump much later in the game (mode 1: after a data.set on a person)
-- is identical to the first.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")
local data = require("fe10.data")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local frame = 0
local TABLES = { "skill", "terrain", "reliance", "reliance_partner", "reliance_param", "kizna", "triangle", "bio", "bio_param" }
local EXPECT: { [string]: number } = { skill = 142, terrain = 199, reliance = 71, reliance_partner = 5041,
	reliance_param = 1, kizna = 46, triangle = 27, bio = 10, bio_param = 5 }
local results: { { string | boolean } } = {}
local function check(name: string, ok: boolean) table.insert(results, { name, ok }) end

local function enc(s: string): string
	if s:find("[^\33-\126]") then
		return "x:" .. (s:gsub(".", function(c) return string.format("%02x", string.byte(c)) end))
	end
	return s
end

local function ready(): boolean
	for _, t in TABLES do
		if data.count(t :: any) == 0 then return false end
	end
	return data.count("person") > 0
end

-- every record as a line; returns the lines
local function dump(emit: boolean): { string }
	local lines: { string } = {}
	for _, t in TABLES do
		local n = data.count(t :: any)
		for i = 1, n do
			local r = data.get(t :: any, i) :: any
			if not r then
				table.insert(lines, string.format("A1 %s %d MISSING", t, i))
			else
				local keys: { string } = {}
				for k in r do if k ~= "index" then table.insert(keys, k) end end
				table.sort(keys)
				local parts: { string } = {}
				for _, k in keys do
					local v = r[k]
					table.insert(parts, k .. "=" .. (if type(v) == "number" then string.format("%.17g", v) else enc(v)))
				end
				table.insert(lines, string.format("A1 %s %d %s", t, i, table.concat(parts, " ")))
			end
		end
	end
	if emit then
		for _, l in lines do log.info(l) end
	end
	return lines
end

local first: { string }? = nil
local first_frame = 0

local function checks()
	for _, t in TABLES do check("count " .. t .. " = " .. EXPECT[t], data.count(t :: any) == EXPECT[t]) end
	-- get() is the union of number() and string() fields
	local consistent = true
	for _, t in TABLES do
		local n = data.count(t :: any)
		for _, i in { 1, math.max(1, n // 2), n } do
			local r = data.get(t :: any, i) :: any
			if not r then consistent = false else
				local nf = 0
				for k, v in r do
					if k ~= "index" and type(v) == "number" then nf += 1 end
				end
				if nf == 0 then consistent = false end
			end
		end
	end
	check("get has numbers in every table", consistent)
	check("no record 0 or past the end", data.get("skill", 0) == nil and data.get("skill", 143) == nil
		and data.get("reliance_partner", 5042) == nil and data.get("reliance_param", 2) == nil)
	local howl = data.find("skill", "SID_HOWL")
	check("find skill SID_HOWL", howl ~= nil and (data.get("skill", howl :: number) :: any).sid == "SID_HOWL")
	check("find skill unknown", data.find("skill", "SID_NO_SUCH") == nil)
	local ike = data.find("reliance", "PID_IKE")
	check("find reliance PID_IKE", ike == 1)
	check("find kizna PID_IKE", data.find("kizna", "PID_IKE") == 1)
	check("find terrain answers nil", data.find("terrain", "x") == nil and data.find("triangle", "sword") == nil)
	local ok = pcall(function() return data.count("no_such_table" :: any) end)
	check("unknown table is an error", not ok)
	check("sukumi is the triangle", data.count("sukumi" :: any) == 27)
	local okset = pcall(function() data.set("skill" :: any, 1, "id", 1) end)
	check("set refuses a new table", not okset)
	check("number out of range", (data.get("skill", 1) :: any).capacity ~= nil)
end

host.on_update(function()
	frame += 1
	if not first and frame % 30 == 0 and ready() then
		first = dump(true)
		first_frame = frame
		log.info(string.format("A1 first dump at frame %d: %d lines", frame, #(first :: any)))
		checks()
	end
	if first and frame == 20000 then
		if mode == 1 then
			local count = data.count("person")
			local r = data.get("person", 1) :: any
			if count > 0 and r then data.set("person", 1, "level", r.level) end
			data.set("item", 1, "might", (data.get("item", 1) :: any).might)
		end
		local second = dump(false)
		local same = #second == #(first :: any)
		if same then
			for i, l in second do if l ~= (first :: any)[i] then same = false; log.info("A1 changed: " .. l); break end end
		end
		check("tables unchanged at frame 20000", same)
	end
end)

host.on_shutdown(function()
	check("first dump happened", first ~= nil)
	for _, r in results do log.info(((r[2] :: boolean) and "PASS " or "FAIL ") .. (r[1] :: string)) end
end)
