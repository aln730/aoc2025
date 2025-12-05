grid = [list(line.strip()) for line in open("input.txt")]
H, W = len(grid), len(grid[0])

dirs = [
    (-1,-1), (-1,0), (-1,1),
    (0,-1),          (0,1),
    (1,-1), (1,0),   (1,1)
]

removed_total = 0

while True:
    to_remove = []

    # Find accessible rolls in the current grid
    for r in range(H):
        for c in range(W):
            if grid[r][c] != '@':
                continue

            adj = 0
            for dr, dc in dirs:
                rr, cc = r + dr, c + dc
                if 0 <= rr < H and 0 <= cc < W and grid[rr][cc] == '@':
                    adj += 1

            if adj < 4:
                to_remove.append((r, c))

    # Stop if none are removable
    if not to_remove:
        break

    # Remove all accessible rolls
    for r, c in to_remove:
        grid[r][c] = '.'

    removed_total += len(to_remove)

print(removed_total)
