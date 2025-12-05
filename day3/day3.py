K = 12

def max_joltage_of_line(line: str) -> int:
    s = list(line.strip())
    remove = len(s) - K

    i = 0
    while remove and i < len(s) - 1:
        if s[i] < s[i + 1]:
            s.pop(i)
            remove -= 1
            if i: i -= 1
        else:
            i += 1

    return int("".join(s[:K]))


def main():
    total = 0
    for line in open("input.txt"):
        line = line.strip()
        if line:
            total += max_joltage_of_line(line)
    print(total)


if __name__ == "__main__":
    main()
