local input = assert(io.open("input.txt", "r"))
local program = input:read("*all"):gsub("%s", "")
input:close()

local colors = "roygbv"
local remaining = {}

for i = 1, #colors do
	remaining[i] = 0
end

for i = 1, #program do
	local color = program:sub(i, i)
	local index = assert(colors:find(color, 1, true), "invalid color: " .. color)
	remaining[index] = remaining[index] + 1
end

local current = 1 -- The robot starts at a red waypoint.
local distance_travelled = 0

for _ = 1, #program do
	for distance = 6, 1, -1 do
		local target = (current - 1 + distance) % #colors + 1

		if remaining[target] > 0 then
			remaining[target] = remaining[target] - 1
			current = target
			distance_travelled = distance_travelled + distance
			break
		end
	end
end

print(distance_travelled)
