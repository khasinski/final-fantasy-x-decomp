/* Host utility. Encode a single PAL group 0x11 member from stdin to stdout.
 * Keep the cheapest suffix for every literal length and dictionary match.
 * For repeated bytes also try the longest short and long runs.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LIMIT = 0x500000, HASH_SIZE = 65536 };

struct step {
    unsigned cost;
    uint16_t length, distance; /* zero for literal, UINT16_MAX for RLE */
};

static void consider(struct step *step, unsigned length, unsigned distance, unsigned bytes)
{
    unsigned cost = bytes + step[length].cost;
    if (cost < step->cost)
        *step = (struct step){cost, length, distance};
}

static unsigned char data[LIMIT];
static int head[HASH_SIZE], prev[LIMIT];
static struct step plan[LIMIT+1];

int main(int argc, char **argv)
{
    if (argc != 2 || (strcmp(argv[1], "1") && strcmp(argv[1], "2")))
        return 1;
    int kind = atoi(argv[1]);
    int bits = kind == 1 ? 11 : 12;
    int window = 1 << bits, match = kind == 1 ? 18 : 10;
    int size = fread(data, 1, LIMIT, stdin);
    if (!size || getchar() != EOF || ferror(stdin))
        return 1;

    /* Link earlier positions with the same three-byte hash. Check collisions
     * against the actual data, including overlapping copies. */
    memset(head, -1, sizeof head);
    for (int i = 0; i + 2 < size; i++) {
        unsigned key = data[i]*65536u + data[i+1]*256u + data[i+2];
        unsigned h = (key * 2654435761u) >> 16;
        prev[i] = head[h];
        head[h] = i;
    }
    int run = 0;
    plan[size].cost = 1; /* end marker */
    for (int i = size-1; i >= 0; i--) {
        struct step *s = plan+i;
        s->cost = UINT32_MAX;
        for (int n = 1; n <= 125 && i+n <= size; n++)
            consider(s, n, 0, n+1);

        run = (i+1 < size && data[i] == data[i+1]) ? run+1 : 1;
        if (run >= 4)
            consider(s, run > 259 ? 259 : run, UINT16_MAX, 3);
        if (run > 259)
            consider(s, run > 65535 ? 65535 : run, UINT16_MAX, 4);

        if (i+2 >= size)
            continue;
        int best = 2, limit = size-i < match ? size-i : match;
        for (int j = prev[i]; j >= 0 && i-j <= window; j = prev[j]) {
            if (data[i+best] != data[j+best])
                continue;
            int n = 0;
            while (n < limit && data[i+n] == data[j+n])
                n++;
            while (best < n)
                consider(s, ++best, i-j, 2);
            if (best == limit)
                break;
        }
    }

    putchar(kind);
    for (int shift = 0; shift < 32; shift += 8)
        putchar(size >> shift);
    for (int i = 0; i < size; i += plan[i].length) {
        unsigned n = plan[i].length, dist = plan[i].distance;
        if (!dist) {
            putchar(n);
            fwrite(data+i, 1, n, stdout);
        } else if (dist == UINT16_MAX) {
            if (n <= 259) {
                putchar(126);
                putchar(n-4);
            } else {
                putchar(127);
                putchar(n);
                putchar(n >> 8);
            }
            putchar(data[i]);
        } else {
            putchar(128 | ((n-3) << (bits-8)) | ((dist-1) >> 8));
            putchar(dist-1);
        }
    }
    putchar(0);
    return fflush(stdout) || ferror(stdout);
}
