ranges = []
reading_ranges = True

with open("input.txt") as f:
    for line in f:
        line = line.strip()
        if line == "":
            break
        a, b = map(int, line.split('-'))
        ranges.append((a, b))

ranges.sort()

merged = []
for start, end in ranges:
    if not merged or start > merged[-1][1] + 1:
        merged.append([start, end])
    else:
        merged[-1][1] = max(merged[-1][1], end)

total = sum((b - a + 1) for a, b in merged)

print(ranges)
