-- Type definitions for the Luau script runtime of the FE10 port ("fe10.luau@1").
-- Source of truth: port/mods/luau_runtime.cpp, port/mods/luau_fe_*.cpp and port/mods/services.cpp.
-- Reference: docs/port/SCRIPTING.md. Only what the runtime installs is declared here.
--
-- Errors: every function can raise. A wrong argument type raises a Luau argument error;
-- a refused name, path, type or size raises "<function>: invalid name, path, type or size".

--- The five levels of fe10.log. Each takes one message line.
export type LogModule = {
	--- Writes a debug line to stderr: fe10: mod '<folder>' debug: <message>.
	debug: (message: string) -> (),
	--- Writes an info line to stderr.
	info: (message: string) -> (),
	--- Writes a warning line to stderr.
	warn: (message: string) -> (),
	--- Writes an error line to stderr. It does not stop the mod.
	error: (message: string) -> (),
}

--- Facts about the port and this mod, plus the callback hooks. All strings are fixed at start.
export type HostModule = {
	--- Version of the mod interface of this port build, for example "1.0.0".
	port_version: string,
	--- The mod's folder name: the key of its switches and settings in settings.ini.
	mod_folder: string,
	--- The package ID from mod.json (the folder name when mod.json has no id).
	mod_id: string,
	--- The display name from mod.json.
	mod_name: string,
	--- The version string from mod.json.
	mod_version: string,
	--- Registers a function called once per frame on the game thread. At most 64.
	on_update: (callback: () -> ()) -> (),
	--- Registers a function called when the game quits cleanly. At most 64.
	on_shutdown: (callback: () -> ()) -> (),
	--- Stops this mod at once (its buffers are removed) and raises an error with the message.
	fail: (message: string?) -> never,
}

--- The kinds of setting a mod can declare.
export type ConfigType = "bool" | "int" | "float" | "string"

--- A setting value: boolean for "bool", number for "int" and "float", string for "string".
export type ConfigValue = boolean | number | string

--- The table passed to config.declare.
export type ConfigDesc = {
	--- 1 to 64 characters of A-Z a-z 0-9 _ -.
	name: string,
	--- The value type. It cannot change once declared.
	type: ConfigType,
	--- The value used until the user stores another one. Omitted: false, 0, 0 or "".
	default: ConfigValue?,
}

--- Typed settings of this mod, kept in settings.ini under mod-config.<folder>.<name>.
export type ConfigModule = {
	--- Declares a setting and returns its current value (stored value, else the default).
	declare: (desc: ConfigDesc) -> ConfigValue,
	--- Returns the current value of a declared setting. Raises "not found" for an unknown name.
	get: (name: string) -> ConfigValue,
	--- Stores a value of the declared type. Written to settings.ini a little later.
	set: (name: string, value: ConfigValue) -> (),
}

--- The game's files by disc path (for example "Mess/e_common.m") and this mod's res/ folder.
export type VfsModule = {
	--- Whether a file exists on the disc or was added by a mod or buffer. An invalid path gives false.
	exists: (path: string) -> boolean,
	--- Current data of a disc path (buffers and mods applied), or nil when there is no such file.
	read: (path: string) -> buffer?,
	--- The disc's own data of a path, ignoring buffers and mods, or nil.
	read_original: (path: string) -> buffer?,
	--- Replaces or adds a file in memory (the data is copied). Removed when the mod stops.
	add_buffer: (path: string, data: buffer | string) -> (),
	--- Removes a buffer this mod added. Returns whether there was one.
	remove_buffer: (path: string) -> boolean,
	--- Reads a file of this mod's res/ folder (relative path with "/"), or nil when missing.
	resource: (path: string) -> buffer?,
}

--- Files this mod keeps between sessions: <user dir>/mod-data/<folder>/<name>.
export type StorageModule = {
	--- Reads a stored file, or nil when there is none. Name: 1 to 64 of A-Z a-z 0-9 . _ -, not starting with ".".
	read: (name: string) -> buffer?,
	--- Writes a stored file (replacing it). At most 16 MiB per file and 64 files. Name: no trailing ".", no Windows device name.
	write: (name: string, data: buffer | string) -> (),
	--- Deletes a stored file. Returns whether there was one.
	remove: (name: string) -> boolean,
}

export type SaveSlot = {
	--- "save": a save file; "suspend": its battle save.
	kind: "save" | "suspend",
	--- 1 to 6, the file's position in the game's file list.
	slot: number,
}

export type SaveInfo = {
	kind: "save" | "suspend",
	slot: number,
	--- on_save only: the slot holds another playthrough than the one loaded before (every mod's data was emptied).
	new_playthrough: boolean?,
}

--- Data that follows the game's save slots (host files; FE10_US.dat is never changed). Names as in fe10.storage.
export type SaveModule = {
	--- The slot the data belongs to (last loaded or written), or nil before any.
	current: () -> SaveSlot?,
	--- A value, or nil.
	get: (name: string) -> buffer?,
	--- Keeps a value; it is written with the game's next save. At most 64 names and 1 MiB per mod.
	set: (name: string, data: buffer | string) -> (),
	--- Removes a value. Returns whether there was one.
	remove: (name: string) -> boolean,
	--- Removes every value of this mod.
	clear: () -> (),
	--- Runs at the next update after the game loaded a slot.
	on_load: (callback: (info: SaveInfo) -> ()) -> (),
	--- Runs at the next update after the game wrote a slot.
	on_save: (callback: (info: SaveInfo) -> ()) -> (),
}

--- Replacement textures (Dolphin texture pack names: tex1_<w>x<h>[_m]_<texhash>[_<tluthash>|_$]_<fmt>[_arb].png|.dds).
export type TextureModule = {
	--- Replaces the textures `name` addresses with a PNG or DDS file. At most 32 MiB, 512 textures, 256 MiB per mod.
	replace: (name: string, data: buffer | string) -> (),
	--- Removes one of this mod's textures. Returns whether there was one.
	remove: (name: string) -> boolean,
	--- Removes all of this mod's textures.
	clear: () -> (),
}

--- Values shown by the "status" items of the mod's launcher panel (mod.json "panel").
export type UiModule = {
	--- Key: 1 to 64 of A-Z a-z 0-9 _ -. Text: UTF-8, at most 256 bytes, no control characters. At most 32 keys.
	set_status: (key: string, text: string) -> (),
	--- Returns whether the key had a value.
	clear_status: (key: string) -> boolean,
}

--- The data tables the game exposes: persons, jobs (classes) and items (writable fields, see set), and
--- the read-only tables "skill", "terrain", "reliance" (supports), "reliance_partner" (every support
--- partner entry, flattened), "reliance_param", "kizna" (bonds), "triangle" (weapon triangle, also
--- named "sukumi"), "bio" and "bio_param" (biorhythm). Fields: docs/port/SCRIPTING.md, fe10.data.
export type DataTable = "person" | "job" | "item"
	| "skill" | "terrain" | "reliance" | "reliance_partner" | "reliance_param" | "kizna" | "triangle" | "sukumi" | "bio" | "bio_param"

--- One record: numeric fields (numbers) and string fields (strings, the game's own bytes,
--- Shift-JIS). String fields whose slot is empty are absent. Also holds "index" (the record number).
export type DataRecord = { [string]: number | string }

--- Read-only view of the game's data tables. Until the game has loaded FE10Data.cms, count is 0 and find and get give nil.
export type DataModule = {
	--- Number of records of a table (0 until the tables are loaded). Raises for another table name.
	count: (table: DataTable) -> number,
	--- The record number (from 1) of an ID such as "PID_...", "JID_..." or "IID_...", or nil.
	find: (table: DataTable, id: string) -> number?,
	--- The record with this number (from 1) as a new table, or nil when out of range or not loaded.
	get: (table: DataTable, index: number) -> DataRecord?,
	--- Writes one plain numeric field of the live table (whole number within the field's width and sign). No undo. Only in service 1.1 or later (person affinity_rt, 1 to 8: 1.4). Only person, job and item: the other tables are read-only and raise.
	set: (table: DataTable, index: number, field: string, value: number) -> (),
	--- The bits of a flag field a script may change: item "flags_hi", "flags_lo", "effective_vs_rt"; job "class_types_rt". nil for any other field. Only in service 1.3 or later.
	flag_mask: (table: DataTable, field: string) -> number?,
	--- Sets and clears bits of a flag field of the live table: new = (old without clear) with set. Every bit must be in flag_mask, none in both. Only in service 1.3 or later.
	set_flags: (table: DataTable, index: number, field: string, set: number, clear: number?) -> (),
	--- Points a reference field at an existing record, nil clears it: job "prev_job", "next_job", "alt_job" (a "JID_..."), person or job "skill_1" .. "skill_18" (a "SID_..."). Only in service 1.3 or later.
	set_ref: (table: DataTable, index: number, field: string, id: string?) -> (),
	--- Points "name_msg" or "help_msg" of a person, job or item at a new copy of text (1 to 63 printable ASCII bytes, no space; a message ID). At most 256 texts per session. Only in service 1.3 or later.
	set_text: (table: DataTable, index: number, field: string, text: string) -> (),
}

--- Where the game is.
export type GameState = {
	--- Whether the person, job and item tables are loaded.
	tables_loaded: boolean,
	--- Chapter ID of the game data (0 on the title screen).
	chapter: number,
	--- 0 player, 1 enemy, 2 allied, 3 other.
	phase: number,
	--- Turn number.
	turn: number,
}

--- Game state and change watchers.
export type GameModule = {
	--- A snapshot of the state, as a new table.
	state: () -> GameState,
	--- Called with the new chapter ID when it changes (only while tables are loaded; not for the first value). At most 64.
	on_chapter: (callback: (chapter: number) -> ()) -> (),
	--- Called with the new turn number when it changes. At most 64.
	on_turn: (callback: (turn: number) -> ()) -> (),
	--- Called with the new phase when it changes. At most 64.
	on_phase: (callback: (phase: number) -> ()) -> (),
}

--- One event script function that started or ended at the top level of a script VM.
export type EventInfo = {
	--- Trigger kind of the function (docs/formats/maps_events.md 4.2). Plain functions (0) are not reported.
	kind: number,
	--- Function index in its script.
	index: number,
	--- File name of the owning .cmb script, "" if unreadable.
	script: string,
	--- false when the function starts, true when it returns.
	ended: boolean,
	--- The function's return value. Only when ended is true.
	result: number?,
}

--- One event script function as on_trigger and events.get see it (lot E1).
export type EventDef = {
	--- Trigger kind (docs/formats/maps_events.md 4.2); 0 for a plain function.
	kind: number,
	--- Function index in its script.
	index: number,
	--- File name of the owning .cmb script ("C0101.cmb"), "" if unreadable.
	script: string,
	--- true when a mod may not skip it: its kind is not 3, 4, 6, 8, 9 or 15, or its code (local calls included) names a gf_ flag.
	mandatory: boolean,
	--- The plain-value trigger parameters, by name: turn_min, turn_max, phase (kinds 3, 6); x0, y0, x1, y1, army (4); x, y, command (5); both_ways (8, 9). Empty for other kinds.
	params: { [string]: number },
}

--- A chapter transition (lot E1).
export type ChapterInfo = {
	--- Chapter id given to the game's chapter script loader (GameData +0x10 numbering); -1 at an end without a recorded start.
	chapter: number,
	--- The chapter's script name ("C0101"); "" at an end without a recorded start.
	script: string,
	--- on_chapter_end only: whether the gf_complete flag was set (absent when the flag is not registered).
	cleared: boolean?,
}

--- Conversations and event scripts: observation, skipping, trigger parameters, chapter transitions.
export type EventsModule = {
	--- Called with the resolved message body (the game's raw bytes, Shift-JIS, at most 4096) when a conversation starts or continues with a new text. At most 64.
	on_talk: (callback: (text: string) -> ()) -> (),
	--- Called when an event script function with a trigger kind starts at the top level of a VM and when it returns. Events that wait (dialogue) end later. Observation only: it cannot change or skip an event. Events run by other entry points may not be reported. At most 64.
	on_event: (callback: (ev: EventInfo) -> ()) -> (),
	--- Called when an event's trigger matched in the game's event runner (fn_8009E900), just before it runs. Return true to skip it: the game treats it as a trigger that did not match (no side effect of its body happens, and an event guarded by a flag its body sets fires again next time). Ignored, with a warning, for a mandatory event. Not called for events run by other entry points (location, base conversations, ...). At most 64.
	on_trigger: (callback: (ev: EventDef) -> boolean?) -> (),
	--- The function `index` of the loaded script `script` ("C0101" or "C0101.cmb"), or nil.
	get: (script: string, index: number) -> EventDef?,
	--- Writes one plain-value trigger parameter (see EventDef.params for names; ranges in SCRIPTING.md). Raises for an unknown script, function or name, or a value out of range. The game reads it at its next trigger scan; reloading the script (next chapter, a resumed save) restores the disc value.
	set_param: (script: string, index: number, name: string, value: number) -> (),
	--- Called after a chapter's event script was loaded (fn_80092A00), before its events run. At most 64.
	on_chapter_start: (callback: (c: ChapterInfo) -> ()) -> (),
	--- Called before the chapter's event script and messages are unloaded (fn_80092BF8). At most 64.
	on_chapter_end: (callback: (c: ChapterInfo) -> ()) -> (),
	--- Adds a builtin that .cmb event scripts call by name (callname), like a game native. `name` is "Mod_" and 1 to 43 letters, digits or '_'; `signature` one character per argument, at most 8: 'i' integer, 's' string (nil when unreadable). The handler's number (rounded, clamped to int32) or boolean (1/0) is what the script gets; anything else, an error or a stopped mod gives 0. Raises for a bad or taken name, a bad signature or a full table (64 per session). Cannot be removed.
	register_builtin: (name: string, signature: string, handler: (...any) -> any) -> (),
	-- lot E3: messages, base, preparations and shops
	--- The current text of message `id` (raw bytes, Shift-JIS, at most 8191), as the game finds it in its name registry; nil when no loaded message file (Mess/*.m) has that label. A leading "@" (a reference to another message) is not followed.
	message: (id: string) -> string?,
	--- Replaces the text of a loaded message (the game shows it the next time it draws or looks it up). At most 4095 bytes; at most 256 distinct texts and 64 KiB per session. false when the message is not loaded; raises for a bad ID or text, or a full pool. Lost when the game reloads the file (chapter messages: next chapter).
	set_message: (id: string, text: string) -> boolean,
	--- Adds a VFS buffer of the message file `path` ("Mess/e_c0102.m") whose messages `changes` (ID -> text) are replaced; the game reads it the next time it loads the file (a chapter file: in on_chapter_start of that chapter, or in main.luau). Returns the number of changed messages; raises for a path outside Mess/*.m, an ID the file does not have, or a text over 4095 bytes.
	patch_messages: (path: string, changes: { [string]: string }) -> number,
	--- The stock list of the base's weapon shop ("weapon", Armory) or item shop ("item") of chapter `chapter` (default: the current one), as the shop reads it when it opens; nil when the shop file is not loaded (outside the base and the preparations) or the chapter has no list.
	shop_stock: (kind: "weapon" | "item", chapter: string?) -> { ShopEntry }?,
	--- Replaces that list (at most 64 entries: item IDs, or ShopEntry tables). Takes effect when the shop next opens (in on_shop with open = true: at once); lost when the base unloads its shop file (leaving the base). false when the list is not loaded; raises for an unknown item, more than 64 entries or a flag outside 0..63.
	set_shop_stock: (kind: "weapon" | "item", entries: { string | ShopEntry }, chapter: string?) -> boolean,
	--- Called when the base opens (its process starts, before its files load) and closes. At most 64.
	on_base: (callback: (s: ScreenInfo) -> ()) -> (),
	--- Called when the battle preparations open (their first file preload) and close. At most 64.
	on_preparations: (callback: (s: ScreenInfo) -> ()) -> (),
	--- Called when a base shop opens (before it reads its stock list: set_shop_stock here changes what it shows) and when it closes. kind is "weapon" or "item", label the stock list name. At most 64.
	on_shop: (callback: (s: ScreenInfo) -> ()) -> (),
}

--- One entry of a shop's stock list (fe10.events shop_stock / set_shop_stock).
export type ShopEntry = {
	--- Item ID, such as "IID_IRONSWORD".
	item: string,
	--- A one-time entry: once bought (its flag set), the shop no longer offers it.
	limited: boolean?,
	--- The GameData bit (+0x104) that marks a one-time entry as bought, 0..63.
	flag: number?,
}

--- The table given to on_base, on_preparations and on_shop.
export type ScreenInfo = {
	--- true when the screen opens, false when it closes.
	open: boolean,
	--- The chapter id (game state).
	chapter: number,
	--- on_shop only: "weapon" or "item".
	kind: string?,
	--- on_shop only: the stock list's label, such as "WSHOP_ITEMS_C0105".
	label: string?,
}

--- One inventory entry of a unit.
export type UnitItem = {
	--- Stored inventory slot, 1 to 7.
	slot: number,
	--- Item ID, such as "IID_...".
	iid: string,
	--- Uses left.
	uses: number,
	--- The game's item flag byte.
	flags: number,
}

--- A unit as a snapshot. Strings are absent when they cannot be resolved.
export type Unit = {
	--- Unit number, 1 to 254.
	index: number,
	--- Army ID, -1 without one.
	side: number,
	level: number,
	exp: number,
	--- The hp byte of the game's unit record (not documented as current or maximum HP).
	hp: number,
	x: number,
	y: number,
	--- The 64-bit unit flags, high word first.
	flags_hi: number,
	flags_lo: number,
	gain_hp: number,
	gain_str: number,
	gain_mag: number,
	gain_skl: number,
	gain_spd: number,
	gain_lck: number,
	gain_def: number,
	gain_res: number,
	--- Person ID, such as "PID_...".
	pid: string?,
	--- Job ID, such as "JID_...".
	jid: string?,
	--- The non-empty inventory slots in slot order (an index is not a slot number).
	items: { UnitItem },
}

--- The current stats of a unit as the game computes them (bases, gains, job caps, laguz doubling, item bonuses, auras, biorhythm, difficulty bonus). Current HP is Unit.hp.
export type UnitStats = {
	hp_max: number,
	str: number,
	mag: number,
	skl: number,
	spd: number,
	lck: number,
	def: number,
	res: number,
	mov: number,
	con: number,
}

--- One entry of units.skills.
export type UnitSkill = {
	--- Stored slot 1..18.
	slot: number,
	sid: string,
	--- Slot byte +4: 0 and 1 for the person's and class's own skills, 2 for skills added by scrolls, events, the base menu and add_skill.
	kind: number,
	--- Slot byte +5: 1 = the skill has no first condition list, 2 = costs no capacity.
	flags: number,
	--- Capacity cost of the skill.
	capacity: number,
	--- Shown on the status screen (counts toward the limit of six).
	visible: boolean,
}

--- One entry of units.supports.
export type UnitSupport = {
	--- Partner index, for set_support_points.
	index: number,
	--- The partner's person ID; absent when it cannot be resolved.
	pid: string?,
	--- Support points, 0..255.
	points: number,
	--- 0 none, 1 C, 2 B, 3 A, from the points and the thresholds of RelianceParam.
	level: number,
}

--- The two fields units.set can write.
export type UnitWritable = "hp" | "exp" | "gain_hp" | "gain_str" | "gain_mag" | "gain_skl" | "gain_spd" | "gain_lck" | "gain_def" | "gain_res"

--- A unit that changed lists since the last update (on_side).
export type SideChange = {
	unit: number,
	pid: string,
	--- 0 player, 1 enemy, 2 ally, 3 other, 4 free (a new unit comes from there, a deleted one goes there), 5 and up: in the army but not on the map.
	from: number,
	to: number,
	--- true when the unit left because it was defeated.
	dead: boolean,
}

--- The units of the current map. Writes: set, set_item_uses, from 1.4 items, skills and support points, from 1.5 move, spawn and remove.
export type UnitsModule = {
	--- Number of unit slots (254), not of units present.
	count: () -> number,
	--- The unit with this number (1 to 254) as a new table, or nil for an empty slot.
	get: (unit: number) -> Unit?,
	--- The number of the unit on a tile, or nil.
	at: (x: number, y: number) -> number?,
	--- Writes one byte of an occupied slot: "hp" 0..127, "exp" 0..99, "gain_*" -128..127 (gain_* from 1.2). Calls no game function. No undo. Only in service 1.1 or later (person affinity_rt, 1 to 8: 1.4).
	set: (unit: number, field: UnitWritable, value: number) -> (),
	--- Sets the uses (0..255) of the stored inventory slot 1..7 if it holds an item. Calls no game function. Only in service 1.2 or later.
	set_item_uses: (unit: number, slot: number, uses: number) -> (),
	--- The unit's current stats as a new table, or nil for an empty slot or a unit whose person or job is not a table record. Pure read. Only in service 1.3 or later.
	stats: (unit: number) -> UnitStats?,
	--- Gives an item through the game's add path (auto-equips a weapon when none is equipped). uses: 0..255, default the item's maximum. Returns the stored slot, or nil when the inventory is full. Needs the free player-phase map cursor. Only in service 1.4 or later (as every function below).
	give_item: (unit: number, iid: string, uses: number?) -> number?,
	--- Removes the item of stored slot 1..7; later items move up (fn_8012A80C). Needs the free cursor.
	take_item: (unit: number, slot: number) -> (),
	--- Equips the weapon, staff or accessory of stored slot 1..7. Returns its slot afterwards (an equipped weapon moves to slot 1), or nil when the unit cannot use it (nothing changed). Needs the free cursor.
	equip: (unit: number, slot: number) -> number?,
	--- The unit's skill list as a new array, or nil for an empty slot.
	skills: (unit: number) -> { UnitSkill }?,
	--- The unit's skill capacity and the part its skills use, or nil.
	skill_capacity: (unit: number) -> (number?, number?),
	--- Adds a skill (kind 2, as a scroll or the base menu). false and a reason when the unit has it, has no free slot, would show a seventh skill or exceed its capacity. Needs the free cursor.
	add_skill: (unit: number, sid: string) -> (boolean, string?),
	--- Removes a skill; false when the unit does not have it. Needs the free cursor.
	remove_skill: (unit: number, sid: string) -> boolean,
	--- The unit's support partners with their points and level, or nil for an empty slot.
	supports: (unit: number) -> { UnitSupport }?,
	--- Sets the support points (0..255) with partner `index` of supports(). Calls no game function.
	set_support_points: (unit: number, index: number, points: number) -> (),
	--- Moves a unit of sides 0..3 to tile x, y and refreshes the map's unit, fog and danger layers, as the event command UnitSetPos does (no walk animation). false and a reason for a tile outside the playable area (the map minus its border; 10 tiles on the prologue map), the unit's own tile, a tile another unit stands on (hidden units included) or a tile its class cannot enter. A unit that rescues or is rescued is refused (error). Needs the free cursor. Only in service 1.5 or later (as the two below).
	move: (unit: number, x: number, y: number) -> (boolean, string?),
	--- Creates a unit of person pid (class jid, nil = the person's own) on side 0..3 (player, enemy, ally, other) at a free tile of the playable area that its class can enter, through the game's reinforcement path. level: 1..40, nil or 0 = the person's own (the game caps it at 20 for beorc). No items (use give_item); AI: attack in reach and approach the nearest unit for sides 1 and 3, none for 0 and 2. Returns the new unit number, or nil and a reason (tile refused, no free unit, or side 0 with a person that already has a unit). Needs the free cursor.
	spawn: (pid: string, jid: string?, side: number, x: number, y: number, level: number?) -> (number?, string?),
	--- Takes a unit of sides 0..3 off the map, as the event command UnitEscape: a player unit leaves for the escaped list (still in the army), any other unit is deleted. Needs the free cursor.
	remove: (unit: number) -> (),
	--- Registers a handler called at the next update after a unit changed lists: deployed, recruited, retreated, defeated or deleted. Moves of one unit between two updates are one call. At most 64.
	on_side: (callback: (change: SideChange) -> ()) -> (),
}

--- The size of the battle map.
export type MapSize = {
	--- Width in tiles, 0 when no map is loaded.
	w: number,
	--- Height in tiles, 0 when no map is loaded.
	h: number,
}

--- An entry of the map object list (villages, opened doors and chests, terrain overrides...).
export type MapObject = {
	x: number,
	y: number,
	--- Object type: 0x11 terrain override, 0x21 door open, 0x22 roof open, 0x23 chest opened, others.
	type: number,
	ext: number,
	--- The four type-specific bytes (data[1] is the terrain id of a type 0x11 override).
	data: { number },
}

--- One unit record of a dispos placement group, as in the disc file.
export type DisposUnit = {
	serial: number,
	flags: number,
	pid: string?,
	jid: string?,
	--- Start tile.
	x: number,
	y: number,
	--- End tile (the unit walks or warps there).
	x_end: number,
	y_end: number,
	level: number,
	--- 0 player, 1 enemy, 2 allied, 3 other.
	army: number,
	--- Item IDs as stored ("IID_HERB/D" keeps its suffix).
	items: { string },
}

--- The stat changes of a deployment record (-128..127): added to what the game computes.
export type DeployStats = { hp: number, str: number, mag: number, skl: number, spd: number, lck: number, def: number, res: number }
export type DeployStatsChange = { hp: number?, str: number?, mag: number?, skl: number?, spd: number?, lck: number?, def: number?, res: number? }

--- A unit's deployment record as an on_deploy handler sees it (after the earlier handlers).
export type DeployUnit = {
	--- Number of the record in the disc file: the same record, the same number.
	serial: number,
	flags: number,
	pid: string?,
	jid: string?,
	--- 0 player, 1 enemy, 2 allied, 3 other.
	army: number,
	level: number,
	x: number,
	y: number,
	x_end: number,
	y_end: number,
	--- Transformation gauge of a laguz, 0..30.
	gauge: number,
	items: { string },
	--- Skills this record adds to the person's and the class's.
	skills: { string },
	stat_mod: DeployStats,
}
--- What an on_deploy handler may return; a field left out stays. One bad field and the whole change is ignored.
export type DeployChange = {
	pid: string?,
	jid: string?,
	army: number?,
	--- 0..40; 0 is the person's own level.
	level: number?,
	x: number?,
	y: number?,
	x_end: number?,
	y_end: number?,
	gauge: number?,
	--- The whole list, at most 7: item IDs, each with the options "/D" (dropped), "/2", "/L", "/S".
	items: { string }?,
	--- The whole list, at most 5: skill IDs, each with the options "/F", "/N".
	skills: { string }?,
	stat_mod: DeployStatsChange?,
}

--- The battle map. Functions after `unit` exist only when the service is 1.1 or later.
export type MapModule = {
	--- The map size, 0 by 0 when no map is loaded.
	size: () -> MapSize,
	--- Terrain ID of a tile, or nil outside the map.
	terrain: (x: number, y: number) -> number?,
	--- Number of the unit on a tile, or nil.
	unit: (x: number, y: number) -> number?,
	--- Overrides the terrain ID (0..198) of a tile through the game's own list, or removes the
	--- override with nil. Tactical layer only: the 3D map does not change.
	set_terrain: (x: number, y: number, id: number?) -> (),
	--- The game's move and attack range of a unit as w * h bytes (x + y * w): bit 0 (1) the unit
	--- can move there, bit 1 (2) it can attack there. nil for a unit not standing on the map.
	range: (unit: number) -> buffer?,
	--- The ranges of every unit of an army (default 1, the enemy) that stands on the map, ORed.
	danger: (side: number?) -> buffer?,
	--- Fog-of-war mode: 0 none, 1 and 2 fog, 3 darkened outside the play area. nil without a map.
	fog: () -> number?,
	--- Whether a tile is visible (not hidden by fog of war); nil outside the map.
	visible: (x: number, y: number) -> boolean?,
	--- Changes the fog-of-war mode (0..3) with the game's SetSight command.
	set_fog: (mode: number) -> (),
	--- The map object list, a new table.
	objects: () -> { MapObject },
	--- "open" or "closed" for a door object on the tile, nil without one.
	door: (x: number, y: number) -> ("open" | "closed")?,
	--- Opens or closes a door with the game's InstantDoorOpen / InstantDoorClose.
	set_door: (x: number, y: number, open: boolean) -> (),
	--- "open" or "closed" for an object the game's chest command accepts, nil without one.
	chest: (x: number, y: number) -> ("open" | "closed")?,
	--- Opens a chest (TBoxOpen, no item given) or marks it closed again.
	set_chest: (x: number, y: number, open: boolean) -> (),
	--- The units of a loaded placement group ("bmap0101_teki_h"), or nil.
	dispos: (group: string) -> { DisposUnit }?,
	--- Registers a handler for every deployment record the game reads (chapter start, reinforcements), before the unit exists. The returned table changes the unit. The game reads a record several times (planning, spawning, models): return the same change for the same serial, from fixed values, never from a counter or a new random draw. At most 64.
	on_deploy: (callback: (unit: DeployUnit) -> DeployChange?) -> (),
}

--- The three 16-bit words of the game's random number generator.
export type RngState = {
	a: number,
	b: number,
	c: number,
}

--- One draw of the game's own stream, as `rng.on_draw` handlers see it (observe only).
export type RngDraw = {
	--- "percent" (0..99), "below" (0..n-1), "between" (lo..hi-1), "chance" (one roll < rate)
	--- or "chance2" (two rolls averaged < rate: the battle's hit roll).
	kind: "percent" | "below" | "between" | "chance" | "chance2",
	n: number?,
	lo: number?,
	hi: number?,
	--- The rate the roll is compared with (chance kinds).
	rate: number?,
	--- The 16-bit word drawn (the first of two for chance2); 0 under the bot's rnglow.
	raw: number,
	--- The second word of chance2.
	raw2: number?,
	--- The 0..99 value compared with `rate` (chance kinds).
	roll: number?,
	--- The function's return: a number, or a boolean for the chance kinds.
	result: number | boolean,
	--- Game draws on any thread since the first on_draw handler was registered; a jump means
	--- draws this handler was not shown (the enemy AI draws on another thread).
	index: number,
}

--- The game's random number generator, and one random stream per mod (fe10.rng 1.1).
export type RngModule = {
	--- The game's state (read-only).
	state: () -> RngState,
	--- Sets this mod's stream: a whole number 0..2^53-1, or a string (hashed). Only a seeded
	--- stream gives the same draws in another session.
	seed: (seed: number | string) -> (),
	--- A draw on this mod's stream (never the game's), like math.random: [0, 1), 1..n or m..n.
	random: ((() -> number) & ((n: number) -> number) & ((m: number, n: number) -> number)),
	--- One draw on the game's own stream (its fn_80089C88(n), n 1..32767, default 100): 0..n-1.
	--- Changes what the game draws next, so the session no longer matches Dolphin (oracle.py).
	advance: (n: number?) -> number,
	--- Observes the game's draws (observe only; see RngDraw for what is not reported).
	on_draw: (callback: (draw: RngDraw) -> ()) -> (),
}

--- What a level-up handler is told about one stat roll.
export type LevelupRoll = {
	--- The stat's growth value as the game passes it.
	growth: number,
	--- The game's "blossom" argument.
	blossom: number,
	--- The unit's level.
	level: number,
	--- 0 HP, 1 Str, 2 Mag, 3 Skl, 4 Spd, 5 Lck, 6 Def, 7 Res.
	stat: number,
	--- The gain so far (the port's rule, then earlier handlers).
	gain: number,
}

--- The numbers of one combatant of a strike. Signed 16-bit values.
export type ForecastSide = {
	--- Unit number (as in fe10.units); absent when it cannot be resolved.
	unit: number?,
	--- IID_* of what this side strikes with, a ballista for whoever shoots with one; absent when it cannot strike back.
	weapon: string?,
	attack: number,
	defense: number,
	--- From its formula only; not independently confirmed.
	speed: number,
	hit: number,
	avoid: number,
	--- The game's roll reads this directly.
	hit_rate: number,
	crit: number,
	crit_avoid: number,
	--- The game's roll reads this directly.
	crit_rate: number,
}

--- What on_forecast handlers are told. attacker is the striking side of that call.
export type Forecast = {
	attacker: ForecastSide,
	defender: ForecastSide,
}

--- Replacements a handler may return: whole numbers -32768..32767. Changing hit, avoid, crit or crit_avoid does not recompute the rates.
export type ForecastSideChange = {
	attack: number?,
	defense: number?,
	speed: number?,
	hit: number?,
	avoid: number?,
	hit_rate: number?,
	crit: number?,
	crit_avoid: number?,
	crit_rate: number?,
}

--- The table an on_forecast handler may return.
export type ForecastChange = {
	attacker: ForecastSideChange?,
	defender: ForecastSideChange?,
}

--- The argument of an on_damage handler.
export type DamageInfo = {
	--- Unit number of the attacker, if known.
	attacker: number?,
	--- Unit number of the defender, if known.
	defender: number?,
	--- Damage of this strike after the crit multiplier and skill procs.
	damage: number,
	--- true when the strike was a critical hit.
	crit: boolean,
	--- The defender's HP before this strike.
	defender_hp: number?,
}

--- The argument of an on_exp handler.
export type ExpInfo = {
	--- Unit number of the unit that gains EXP, if known.
	unit: number?,
	--- Unit number of the opponent, if known.
	opponent: number?,
	--- The EXP the game computed (formula, Paragon/Blossom multiplier, cap).
	exp: number,
	--- true when the opponent's HP is 0.
	killed: boolean?,
}

--- on_strikes argument: one round's strikes before Astra/Adept/doubling skills (1, or 2 with a brave weapon).
export type StrikesInfo = { attacker: number?, defender: number?, strikes: number, forecast: boolean }
--- on_follow_up argument: `follow_up` is the game's speed rule.
export type FollowUpInfo = {
	attacker: number?, defender: number?, attacker_speed: number?, defender_speed: number?,
	follow_up: boolean, forecast: boolean,
}
--- on_triangle argument: the bonuses the game set from 3SukumiData; types are item byte +0x13.
export type TriangleInfo = {
	attacker: number?, defender: number?, attacker_type: number, defender_type: number,
	attacker_damage: number, attacker_hit: number, defender_damage: number, defender_hit: number,
}
export type TriangleChange = { attacker_damage: number?, attacker_hit: number?, defender_damage: number?, defender_hit: number? }
--- on_affinity argument: "support" (partner bonus) or "chapter" (unit affinity against the chapter's: hit, avoid).
export type AffinityInfo = {
	unit: number?, kind: "support" | "chapter",
	attack: number, defense: number, hit: number, avoid: number, crit: number, crit_avoid: number,
}
export type AffinityChange = { attack: number?, defense: number?, hit: number?, avoid: number?, crit: number?, crit_avoid: number? }
--- on_biorhythm argument: the unit's biorhythm value and the bonuses derived from it (`skill`: skill activation).
export type BiorhythmInfo = { unit: number?, value: number?, hit: number, avoid: number, crit: number, skill: number }
export type BiorhythmChange = { hit: number?, avoid: number?, crit: number?, skill: number? }
--- The argument of an on_strike handler (lot D2).
export type StrikeSkill = {
	--- Skill ID, e.g. "SID_WRATH".
	skill: string,
	--- The battle log code.
	code: number,
	--- Whose skill it is.
	by: "attacker" | "defender",
}
export type StrikeInfo = {
	attacker: number?,
	defender: number?,
	--- "hit", "crit" or "miss"; a nullified strike is a "hit" with nullified = true.
	result: ("hit" | "crit" | "miss")?,
	--- The damage the game is about to deal, after on_damage and the Miracle-type caps.
	damage: number,
	--- The defender's HP before this strike.
	defender_hp: number?,
	--- true when Pavise or Mantle stopped the strike.
	nullified: boolean,
	--- The skills this strike logged.
	skills: { StrikeSkill }?,
}

--- The argument of an on_skill handler (observation only).
export type SkillInfo = {
	skill: string,
	code: number,
	--- Unit number of the unit whose skill it is, if known.
	unit: number?,
	attacker: number?,
	defender: number?,
	during: "strike" | "counter",
}

--- The argument of an on_counter handler: attacker is the unit that counters.
export type CounterInfo = {
	attacker: number?,
	defender: number?,
	--- Damage sent back, 0..127, before Mercy's cap.
	damage: number,
	defender_hp: number?,
	code: number,
	skill: string?,
}

--- The argument of an on_staff_exp handler.
export type StaffExpInfo = {
	unit: number?,
	target: number?,
	--- Item ID of the staff, if readable.
	item: string?,
	exp: number,
}

--- The argument of an on_action_exp handler: an action that is neither a battle nor a staff (Sacrifice...).
export type ActionExpInfo = {
	unit: number?,
	--- The action's own value, before the multiplier of skills and the cap.
	base: number,
	exp: number,
}

--- The argument of an on_proc handler: one skill activation roll of a battle.
export type ProcInfo = {
	--- Unit number of the unit whose skill it is, if known.
	unit: number?,
	opponent: number?,
	--- Skill ID, e.g. "SID_PAVIS".
	skill: string,
	--- The chance in percent; may be negative or above 100.
	rate: number,
	--- The game's result.
	proc: boolean,
}

--- Battle rules scripts can change.
export type BattleModule = {
	--- Registers a handler per stat roll of a level-up. A number result replaces the gain (rounded, clamped 0..3); nil keeps it. At most 64.
	on_levelup_gain: (callback: (roll: LevelupRoll) -> number?) -> (),
	--- Registers a handler called several times per battle (preview twice, battle start, each exchange): it must be idempotent. Changes apply only if it returns without error. At most 64.
	on_forecast: (callback: (info: Forecast) -> ForecastChange?) -> (),
	--- Registers a handler per strike that hit or crit, after the crit multiplier and skill procs, before drain, Miracle-type caps and the HP subtraction. Not called for misses, nullified strikes, 1-HP Miracle returns or counter/Pavise-type damage. A number result replaces the damage (rounded, clamped 0..127); nil keeps it. The whole battle is computed when it starts, so HP changes show after the animation. At most 64.
	on_damage: (callback: (info: DamageInfo) -> number?) -> (),
	--- Registers a handler called after a battle with the EXP the game computed. A number result replaces it (rounded, clamped 0..100) and the game's cap applies again. Not called for staff or other EXP sources, nor when the opponent gives 0 EXP by skill. At most 64.
	on_exp: (callback: (info: ExpInfo) -> number?) -> (),
	--- Registers a handler for the strikes of one round, in the preview (forecast = true) and in each resolved round. A number replaces the count (rounded, clamped 1..4; a resolved increase is fitted to the battle's 32 roll slots). Astra/Adept/doubling skills then apply. Called very often: no call counting. At most 64.
	on_strikes: (callback: (info: StrikesInfo) -> number?) -> (),
	--- Registers a handler for the follow-up decision, in the preview and the battle. A boolean replaces the speed rule; the battle's own stops (death, stopping skills) still apply. At most 64.
	on_follow_up: (callback: (info: FollowUpInfo) -> boolean?) -> (),
	--- Registers a handler after the weapon triangle bonuses are set. Numbers in the returned table replace them (rounded, clamped -127..127). At most 64.
	on_triangle: (callback: (info: TriangleInfo) -> TriangleChange?) -> (),
	--- Registers a handler for a support or chapter affinity bonus block. Numbers in the returned table replace them (-127..127). At most 64.
	on_affinity: (callback: (info: AffinityInfo) -> AffinityChange?) -> (),
	--- Registers a handler for a unit's biorhythm bonus (every reader: battle, skill rolls, status screen). Numbers in the returned table replace them (-127..127). At most 64.
	on_biorhythm: (callback: (info: BiorhythmInfo) -> BiorhythmChange?) -> (),
	--- Registers a handler per strike (hit, crit, miss, nullified) before the HP subtraction. A number result replaces the damage (rounded, clamped 0..127), also of a miss; it bypasses the Miracle/Mercy caps. At most 64.
	on_strike: (callback: (info: StrikeInfo) -> number?) -> (),
	--- Registers an observer called for each skill a strike or counter logs (the game's skill banner codes). At most 64.
	on_skill: (callback: (info: SkillInfo) -> ()) -> (),
	--- Registers a handler for counter-type skills (Counter, Aura, Howl, Sonic, Call, Vortex). A number result replaces the damage sent back (0..127). At most 64.
	on_counter: (callback: (info: CounterInfo) -> number?) -> (),
	--- Registers a handler for the EXP of a staff use. A number result replaces it (0..100), the game's cap applies again. At most 64.
	on_staff_exp: (callback: (info: StaffExpInfo) -> number?) -> (),
	--- Registers a handler for the EXP of an action that is neither a battle nor a staff (Sacrifice...; not the base's bonus EXP). A number result replaces it (0..100), the game's cap applies again. At most 64.
	on_action_exp: (callback: (info: ActionExpInfo) -> number?) -> (),
	--- Registers a handler for each skill activation roll of a battle (Astra, Aether, Adept, mastery skills, Pavise, Counter...). The game has drawn its random number already; a boolean result replaces the outcome. At most 64.
	on_proc: (callback: (info: ProcInfo) -> boolean?) -> (),
}

--- Writes its arguments, converted with tostring and joined by tabs, as one info log line.
declare function print(...: any): ()

declare function require(name: "fe10.log"): LogModule
declare function require(name: "fe10.host"): HostModule
declare function require(name: "fe10.config"): ConfigModule
declare function require(name: "fe10.vfs"): VfsModule
declare function require(name: "fe10.storage"): StorageModule
declare function require(name: "fe10.save"): SaveModule
declare function require(name: "fe10.texture"): TextureModule
declare function require(name: "fe10.ui"): UiModule
declare function require(name: "fe10.data"): DataModule
declare function require(name: "fe10.game"): GameModule
declare function require(name: "fe10.units"): UnitsModule
declare function require(name: "fe10.map"): MapModule
declare function require(name: "fe10.rng"): RngModule
declare function require(name: "fe10.battle"): BattleModule
declare function require(name: "fe10.events"): EventsModule
--- Relative modules of this mod: "./name" or "../name" below res/, without extension.
declare function require(name: string): any
