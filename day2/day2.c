// Author: aln730 & mickeelm
// Filename: aoc.c
// Advent of C - Day 2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


char *read_line(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) { perror("input.txt"); exit(1); }

    char *buf = malloc(20000);
    fgets(buf, 20000, f);
    fclose(f);
    return buf;
}

int is_invalid(long long x) {
    char s[32];
    sprintf(s, "%lld", x);
    int len = strlen(s);
    if (len % 2 != 0) return 0;
    int h = len / 2;
    return strncmp(s, s + h, h) == 0;
}

int is_invalid2(long long x) {
    char s[32];
    sprintf(s, "%lld", x);
    int len = strlen(s);

    for (int m = 1; m <= len / 2; m++) {
        if (len % m != 0)
            continue;

        int k = len / m;
        if (k < 2)
            continue;

        int ok = 1;
        for (int i = 1; i < k; i++) {
            if (strncmp(s, s + i * m, m) != 0) {
                ok = 0;
                break;
            }
        }
        if (ok) return 1;
    }
    return 0;
}


long long part1(const char *line) {
    long long total = 0;

    char *cpy = strdup(line);
    char *tok = strtok(cpy, ",");

    while (tok) {
        long long a, b;
        sscanf(tok, "%lld-%lld", &a, &b);

        for (long long x = a; x <= b; x++) {
            if (is_invalid(x))
                total += x;
        }
        tok = strtok(NULL, ",");
    }

    free(cpy);
    return total;
}

long long part2(const char *line) {
    long long total = 0;

    char *cpy = strdup(line);
    char *tok = strtok(cpy, ",");

    while (tok) {
        long long a, b;
        sscanf(tok, "%lld-%lld", &a, &b);

        for (long long x = a; x <= b; x++) {
            if (is_invalid2(x))
                total += x;
        }
        tok = strtok(NULL, ",");
    }

    free(cpy);
    return total;
}

int main(void) {
    char *line = read_line("input.txt");

    const char *part = getenv("part");
    if (part && strcmp(part, "part2") == 0) {
        printf("%lld\n", part2(line));
    } else {
        printf("%lld\n", part1(line));
    }

    free(line);
    return 0;
}
