--!strict
-- In-game checks of fe10.events lot E2 (.cmb host builtins). Run with
-- tools/port/script_checks/e2/check.sh OUT MODE: build_cmb.py patches C0101.cmb (a new Startup that
-- calls Mod_* builtins, then the disc's Startup) and writes expected.luau, cmb.py's decoding of it.
-- Mode 0 registers only the observer Mod_Report: every other call reaches an unregistered name and
-- must give 0. Mode 1 registers Mod_Add, Mod_Sum3, Mod_Str, Mod_Neg and Mod_Fail too (Mod_Missing
-- never): arguments must equal the decoding, and each result must come back through the VM stack
-- to Mod_Report. Mod_Fail raises last, which stops this mod (check.sh reads the rest in game.log).
local log = require("fe10.log")
local config = require("fe10.config")
local events = require("fe10.events")
local expected = require("./expected")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. name .. (detail and (" (" .. detail .. ")") or ""))
end
log.info("mode " .. mode)

local registered: { [string]: boolean } = { Mod_Report = true }
if mode == 1 then
	for _, n in { "Mod_Add", "Mod_Sum3", "Mod_Str", "Mod_Neg", "Mod_Fail" } do registered[n] = true end
end

local calls = expected.calls
local position = 1                      -- next expected call
local returned: { [number]: number } = {} -- call number -> value the VM should have pushed

-- The expected call this handler call stands for: the next one with this name. Calls of names
-- that are not registered in between never reach a handler; the game pushes 0 for them.
local function arrive(name: string): number?
	for i = position, #calls do
		if calls[i].name == name then
			for j = position, i - 1 do
				if not registered[calls[j].name] then returned[j] = 0 end
			end
			position = i + 1
			return i
		end
		if registered[calls[i].name] then break end -- a registered call was skipped
	end
	check("order " .. name, false, "no expected call at position " .. position)
	return nil
end

local function value_of(a: any): any
	if type(a) == "table" then return returned[a.ret] end
	return a
end

local function args_ok(i: number, got: { any }): (boolean, string)
	local want = calls[i].args
	local ok = #got == #want
	local w, g = {}, {}
	for k = 1, math.max(#got, #want) do
		local x = value_of(want[k])
		ok = ok and got[k] == x
		table.insert(w, tostring(x))
		table.insert(g, tostring(got[k]))
	end
	return ok, "got " .. table.concat(g, ",") .. " want " .. table.concat(w, ",")
end

local function builtin(name: string, signature: string, compute: (...any) -> number)
	if not registered[name] then return end
	events.register_builtin(name, signature, function(...)
		local got = { ... }
		local i = arrive(name)
		if not i then return 0 end
		local ok, detail = args_ok(i, got)
		if name ~= "Mod_Report" then check("args " .. name, ok, detail) end
		local r = compute(...)
		returned[i] = r
		return r
	end)
end

local reports = 0
builtin("Mod_Report", "ii", function(k: number, v: number): number
	reports += 1
	local i = position - 1
	local want = value_of(calls[i].args[2])
	check("report " .. k, v == want, "VM pushed " .. tostring(v) .. ", expected " .. tostring(want))
	if mode == 0 and k == 6 then check("sequence (mode 0)", reports == 6, reports .. " reports") end
	return k
end)
builtin("Mod_Add", "ii", function(a: number, b: number): number return a + b end)
builtin("Mod_Sum3", "iii", function(a: number, b: number, c: number): number return a + b + c end)
builtin("Mod_Str", "si", function(s: string, n: number): number return #s * n end)
builtin("Mod_Neg", "i", function(n: number): number return -n end)
builtin("Mod_Fail", "", function(): number
	check("sequence before Mod_Fail (mode 1)", reports == 5, reports .. " reports")
	error("deliberate failure of the E2 check")
end)

-- Registrations the runtime must refuse (each raises).
local refused, tried = 0, 0
local function refuse(f: () -> ())
	tried += 1
	if not pcall(f) then refused += 1 end
end
local noop = function() return 0 end
refuse(function() events.register_builtin("UnitGetHP", "i", noop) end)       -- a game native's name
refuse(function() events.register_builtin("Mod_bad name", "", noop) end)     -- characters
refuse(function() events.register_builtin("Mod_", "", noop) end)             -- empty after the prefix
refuse(function() events.register_builtin("Mod_X", "ix", noop) end)          -- signature letter
refuse(function() events.register_builtin("Mod_X", "iiiiiiiii", noop) end)   -- 9 arguments
refuse(function() events.register_builtin("Mod_Report", "ii", noop) end)     -- already registered
refuse(function() events.register_builtin("Mod_X", "i", (5 :: any)) end)     -- not a function
check("refused registrations", refused == tried, refused .. "/" .. tried)
