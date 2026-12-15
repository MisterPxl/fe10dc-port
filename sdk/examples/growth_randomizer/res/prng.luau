--!strict
-- A tiny deterministic generator (xorshift32). It has nothing to do with the game's RNG.
local Prng = {}

export type Prng = { state: number }

-- FNV-1a over the bytes of `text`, starting from `seed`. The 32-bit multiply by 16777619 is
-- written as shifts and adds so that no intermediate value exceeds 2^53.
local function hash(seed: number, text: string): number
	local h = bit32.bxor(2166136261, seed)
	for i = 1, #text do
		h = bit32.bxor(h, string.byte(text, i))
		h = (h + bit32.lshift(h, 1) + bit32.lshift(h, 4) + bit32.lshift(h, 7)
			+ bit32.lshift(h, 8) + bit32.lshift(h, 24)) % 4294967296
	end
	return h
end

local function step(p: Prng): number
	local x = p.state
	x = bit32.bxor(x, bit32.lshift(x, 13))
	x = bit32.bxor(x, bit32.rshift(x, 17))
	x = bit32.bxor(x, bit32.lshift(x, 5))
	p.state = x
	return x
end

--- A generator for one key (for example a person ID), independent of any other key.
function Prng.new(seed: number, key: string): Prng
	local h = hash(seed, key)
	local p: Prng = { state = if h == 0 then 0x9E3779B9 else h }
	for _ = 1, 4 do
		step(p) -- the first outputs of xorshift follow the seed too closely
	end
	return p
end

--- An integer in [lo, hi].
function Prng.range(p: Prng, lo: number, hi: number): number
	return lo + step(p) % (hi - lo + 1)
end

return Prng
