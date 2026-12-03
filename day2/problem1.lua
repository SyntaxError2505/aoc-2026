local input = assert(io.open("input.txt", "r"))
local content = input:read("*all")

CHARS = "roygbv"
cursor = 1
counter = 0

local function step(c)
	repeat
		counter = counter + 1
		cursor = cursor + 1
		if cursor > 6 then
			cursor = 1
		end
	until string.sub(CHARS, cursor, cursor) == c
end

-- probably some weird EOF char at the end
content = content:sub(1, -2)

for i = 1, #content do
	print(string.sub(content, i, i))
 	step(string.sub(content, i, i))
end

print(counter)
io.close(input)
