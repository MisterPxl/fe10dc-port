--!strict
-- Entry point of a script mod: runs once when the game starts, before it reads its first file.
-- Reference: docs/port/SCRIPTING.md.
local log = require("fe10.log")
local host = require("fe10.host")
local config = require("fe10.config")

-- A setting of this mod. The user's value, if any, is read from settings.ini.
local verbose = config.declare({ name = "verbose", type = "bool", default = false }) :: boolean

log.info(string.format("%s %s started (port %s)", host.mod_name, host.mod_version, host.port_version))

-- Called once per frame on the game thread. Keep it cheap: a callback has 250 ms.
local frames = 0
host.on_update(function()
	frames += 1
	if verbose and frames % 600 == 0 then
		log.debug(string.format("%d frames", frames))
	end
end)
