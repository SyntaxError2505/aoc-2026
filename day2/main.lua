local input = assert(io.open("input.txt", "r"))
local content = input:read("*all")

CHARS = "roygbv"
CURSOR = 1
COUNTER = 0

local function step(c)
	repeat
		COUNTER = COUNTER + 1
		CURSOR = CURSOR + 1
		if CURSOR > 6 then
			CURSOR = 1
		end
	until string.sub(CHARS, CURSOR, CURSOR) == c
end

-- probably some weird EOF char at the end
content = content:sub(1, -2)

for i = 1, #content do
	print(string.sub(content, i, i))
 	step(string.sub(content, i, i))
end

print(COUNTER)
io.close(input)
