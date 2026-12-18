--!strict
-- In-game checks of fe10.events lot E3 (messages, base, preparations and shop hooks, shop stock).
-- Run with tools/port/script_checks/e3/check.sh OUT MODE (expected.luau comes from fe10data.py and
-- mess.py on the local disc extract). The bot plays from New Game to Part 1 chapter 4 (C0105) by
-- setting gf_complete in each map, opens the Armory and the Shop of its base, leaves the base and
-- goes through the preparations onto the map.
-- Mode 0 observes. Mode 1 patches MS_0102_OP_02 into Mess/e_c0102.m when C0102 starts, renames
-- the base menu's Support (MMM_BSUPPORT) to "Bonds" and changes both shop lists when they open.
local log = require("fe10.log")
local config = require("fe10.config")
local game = require("fe10.game")
local events = require("fe10.events")
local host = require("fe10.host")
local expected = require("./expected")

local mode = config.declare({ name = "mode", type = "int", default = 0 }) :: number
local function out(s: string)
	local st = game.state()
	log.info(string.format("t=%d c=%d %s", st.turn, st.chapter, s))
end
local function check(name: string, ok: boolean, detail: string?)
	log.info((ok and "PASS " or "FAIL ") .. name .. (detail and (" (" .. detail .. ")") or ""))
end
out("mode " .. mode)

type Entry = { item: string, limited: boolean, flag: number }
local function stock_text(list: { Entry }?): string
	if not list then return "nil" end
	local t = {}
	for _, e in list do table.insert(t, e.item .. (e.limited and ("*" .. e.flag) or "")) end
	return table.concat(t, ",")
end
local function raises(f: () -> ()): boolean
	return not pcall(f)
end

local order: { string } = {}
local function note(s: string) table.insert(order, s); out("event " .. s) end

local PATCHED = "E3 patched: this way is blocked."
local op02 = string.gsub(expected.op02, "This way's no good either%.", PATCHED)
local talk_op02, talk_patched = 0, 0

-- Messages: the VFS route for a chapter file, before the chapter loads it.
events.on_chapter_start(function(c)
	note("chapter_start " .. c.script)
	if c.script == "C0102" then
		check("shop_stock outside the base is nil", events.shop_stock("weapon") == nil and events.shop_stock("item", "C0105") == nil)
		if mode == 1 then
			local n = events.patch_messages("Mess/e_c0102.m", { MS_0102_OP_02 = op02 })
			check("patch_messages Mess/e_c0102.m", n == 1, tostring(n))
			local bad = 0
			if raises(function() events.patch_messages("Mess/e_c0102.m", { MS_NOT_THERE = "x" }) end) then bad += 1 end
			if raises(function() events.patch_messages("Scripts/C0102.cmb", { MS_0102_OP_02 = "x" }) end) then bad += 1 end
			if raises(function() events.patch_messages("Mess/e_c0102.m", { MS_0102_OP_02 = string.rep("x", 5000) }) end) then bad += 1 end
			check("patch_messages refusals", bad == 3, bad .. "/3")
		end
	end
end)
events.on_talk(function(t)
	if game.state().chapter ~= 2 then return end
	if t == expected.op02 then talk_op02 += 1 end
	if t == op02 and mode == 1 then
		talk_patched += 1
		check("message of the patched file", events.message("MS_0102_OP_02") == op02)
	elseif t == expected.op02 then
		check("message of the disc file", events.message("MS_0102_OP_02") == expected.op02)
	end
end)

-- Base, shops, preparations.
local base_opens, base_closes, prep_opens, prep_closes = 0, 0, 0, 0
local shops: { [string]: number } = {}
events.on_base(function(e)
	note("base " .. (e.open and "open" or "close") .. " ch=" .. e.chapter)
	if e.open then
		base_opens += 1
		check("base opens in chapter 5", e.chapter == 5, tostring(e.chapter))
		check("MMM_BSUPPORT is the disc text", events.message("MMM_BSUPPORT") == expected.support, tostring(events.message("MMM_BSUPPORT")))
		check("message of a record ID is nil", events.message("PID_MICAIAH") == nil and events.message("IID_IRONSWORD") == nil
			and events.message("NOT_A_MESSAGE") == nil)
		check("set_message of a record ID is refused", events.set_message("PID_MICAIAH", "x") == false)
		check("shop file not loaded yet at base start", events.shop_stock("weapon") == nil)
		if mode == 1 then
			check("set_message MMM_BSUPPORT", events.set_message("MMM_BSUPPORT", "Bonds") == true)
			check("message after set_message", events.message("MMM_BSUPPORT") == "Bonds", tostring(events.message("MMM_BSUPPORT")))
			local bad = 0
			if raises(function() events.set_message("MMM_BSUPPORT", string.rep("x", 4096)) end) then bad += 1 end
			if raises(function() events.set_message("", "x") end) then bad += 1 end
			if raises(function() events.set_message("MMM\tX", "x") end) then bad += 1 end
			check("set_message refusals", bad == 3, bad .. "/3")
		end
	else
		base_closes += 1
	end
end)

local function same(a: { Entry }?, b: { Entry }): boolean
	return stock_text(a) == stock_text(b)
end

events.on_shop(function(e)
	note("shop " .. e.kind .. " " .. (e.open and "open" or "close") .. " " .. tostring(e.label))
	if not e.open then return end
	shops[e.kind] = (shops[e.kind] or 0) + 1
	local want = e.kind == "weapon" and expected.weapons or expected.items
	check("shop label " .. e.kind, e.label == (e.kind == "weapon" and "WSHOP_ITEMS_C0105" or "ISHOP_ITEMS_C0105"), tostring(e.label))
	local now = events.shop_stock(e.kind)
	check("shop_stock " .. e.kind .. " = fe10data.py", same(now, want), stock_text(now))
	check("shop_stock by chapter ID", same(events.shop_stock(e.kind, "C0105"), want))
	check("the file holds the lists of other chapters too", events.shop_stock(e.kind, "C0401") ~= nil)
	check("no list for an unknown chapter", events.shop_stock(e.kind, "C9999") == nil)
	check("message of a shop label is nil", events.message(e.label or "") == nil)
	if mode == 1 then
		local new: { any } = {}
		if e.kind == "weapon" then
			new = { "IID_SILVERSWORD" }
			for _, x in want do table.insert(new, x.item) end
		else
			new = { { item = "IID_ELIXIR" } }
			for _, x in want do table.insert(new, { item = x.item, limited = x.limited, flag = x.flag }) end
		end
		check("set_shop_stock " .. e.kind, events.set_shop_stock(e.kind, new) == true)
		local back = events.shop_stock(e.kind) :: { Entry }
		local first = e.kind == "weapon" and "IID_SILVERSWORD" or "IID_ELIXIR"
		check("shop_stock after the write", back ~= nil and #back == #want + 1 and back[1].item == first
			and stock_text({ table.unpack(back, 2) }) == stock_text(want), stock_text(back))
		local bad = 0
		if raises(function() events.set_shop_stock(e.kind, { "IID_NOT_AN_ITEM" }) end) then bad += 1 end
		local many = {}
		for i = 1, 65 do many[i] = "IID_IRONSWORD" end
		if raises(function() events.set_shop_stock(e.kind, many) end) then bad += 1 end
		if raises(function() events.set_shop_stock(e.kind, { { item = "IID_IRONSWORD", limited = true, flag = 64 } }) end) then bad += 1 end
		if raises(function() events.set_shop_stock("armor", {}) end) then bad += 1 end
		if raises(function() events.set_shop_stock(e.kind, {}, "C01-05") end) then bad += 1 end
		check("set_shop_stock refusals", bad == 5, bad .. "/5")
		check("refusals left the list", events.shop_stock(e.kind) ~= nil and #(events.shop_stock(e.kind) :: { Entry }) == #want + 1)
		check("set_shop_stock of a list that is not loaded", events.set_shop_stock(e.kind, { "IID_IRONSWORD" }, "C9999") == false)
	end
end)

events.on_preparations(function(e)
	note("preparations " .. (e.open and "open" or "close") .. " ch=" .. e.chapter)
	if e.open then prep_opens += 1 else prep_closes += 1 end
end)

-- The summary, 300 frames after the preparations closed (the chapter 5 map is starting).
local done, wait = false, 0
host.on_update(function()
	if done or prep_closes == 0 then return end
	wait += 1
	if wait < 300 then return end
	done = true
	out("chapter 5 map")
	check("base opened and closed once", base_opens == 1 and base_closes == 1, base_opens .. "/" .. base_closes)
	check("both shops opened once", shops.weapon == 1 and shops.item == 1, tostring(shops.weapon) .. "/" .. tostring(shops.item))
	check("preparations opened and closed once", prep_opens == 1 and prep_closes == 1, prep_opens .. "/" .. prep_closes)
	local text = table.concat(order, ";")
	local want = "chapter_start C0105;base open ch=5;shop weapon open WSHOP_ITEMS_C0105;shop weapon close WSHOP_ITEMS_C0105;"
		.. "shop item open ISHOP_ITEMS_C0105;shop item close ISHOP_ITEMS_C0105;base close ch=5;preparations open ch=5;preparations close ch=5"
	check("event order", string.find(text, want, 1, true) ~= nil, text)
	if mode == 0 then
		check("talk MS_0102_OP_02 = mess.py", talk_op02 == 1, tostring(talk_op02))
	else
		check("talk MS_0102_OP_02 patched", talk_patched == 1 and talk_op02 == 0, talk_patched .. "/" .. talk_op02)
	end
	check("MMM_BSUPPORT after the base", events.message("MMM_BSUPPORT") == (mode == 1 and "Bonds" or expected.support))
end)
