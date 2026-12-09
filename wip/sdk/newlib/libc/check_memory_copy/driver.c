typedef unsigned char u8;
typedef unsigned int u32;

extern void *original(void *, const void *, int);
extern void *trial(void *, const void *, int);

static u8 initial[512] __attribute__((aligned(16)));
static u8 expected[512] __attribute__((aligned(16)));
static u8 actual[512] __attribute__((aligned(16)));
static u8 lengths[] = {
    0, 1, 2, 3, 4, 6, 7, 8, 9, 14, 15, 16, 17, 22, 23, 24,
    25, 30, 31, 32, 33, 39, 40, 47, 48, 63, 64, 65, 95, 96, 97, 129
};

void runTests(void)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile u32 *report = (volatile u32 *)0xb00000;
    unsigned srcAlign, dstAlign, mode, n, i, impl;
    report[3] = 0x1111;
    while (!report[2000]) {}
    for (srcAlign = 0; srcAlign < 16; srcAlign++) {
        for (dstAlign = 0; dstAlign < 16; dstAlign++) {
            unsigned group = srcAlign * 16 + dstAlign;
            unsigned src = 128 + srcAlign;
            report[1] = group;
            for (mode = 0; mode < SCENARIOS; mode++) {
                unsigned dst = mode == 0 ? 336 + dstAlign :
                               mode == 1 ? 112 + dstAlign :
                               mode == 2 ? 144 + dstAlign : 128 + dstAlign;
                for (n = 0; n < sizeof(lengths); n++) {
                    unsigned len = lengths[n];
                    for (i = 0; i < sizeof(initial); i++) {
                        initial[i] = (u8)(i * 73 + (i >> 3) + n * 13);
                        expected[i] = initial[i];
                    }
                    for (i = 0; i < len; i++)
                        expected[dst + i] = initial[src + i];
                    for (impl = 0; impl < 2; impl++) {
                        void *result;
                        report[2] = impl;
                        for (i = 0; i < sizeof(actual); i++)
                            actual[i] = initial[i];
                        result = impl ? trial(actual + dst, actual + src, len) :
                                        original(actual + dst, actual + src, len);
                        if (impl && group == 255 && mode + 1 == SCENARIOS &&
                            n + 1 == sizeof(lengths) && report[2001])
                            actual[511] ^= 1;
                        for (i = 0; i < sizeof(actual) && actual[i] == expected[i]; i++) {}
                        if (result != actual + dst || i != sizeof(actual)) {
                            report[8 + 2 * group] = i;
                            report[9 + 2 * group]++;
                        }
                    }
                }
            }
        }
    }
    report[0] = 0x600d;
}
