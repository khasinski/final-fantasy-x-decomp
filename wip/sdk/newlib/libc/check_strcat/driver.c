#include "common.h"

typedef char *(*StringCat)(char *, const char *);
extern char *original(char *, const char *);
extern char *func_002F032C(char *, const char *);
extern char *checkedCall(StringCat, char *, const char *);

u32 sentinel[4] __attribute__((aligned(16))) = {
    0x11223344, 0x55667788, 0x9ABCDEF0, 0x13572468
};
volatile u32 returned[4] __attribute__((aligned(16)));

static u8 dst[224] __attribute__((aligned(16)));
static u8 src[112] __attribute__((aligned(16)));
static u8 expected[224];

static void checkCase(int destOffset, int prefix, int srcOffset, int length, int impl,
                      volatile u32 *result, int inject)
{
    char *start = (char *)dst + 16 + destOffset;
    char *source = (char *)src + 16 + srcOffset;
    int pos = 16 + destOffset;
    int i;
    char *actual;

    for (i = 0; i < sizeof(dst); i++)
        dst[i] = expected[i] = 0xAC;
    for (i = 0; i < sizeof(src); i++)
        src[i] = 0xAD;
    for (i = 0; i < prefix; i++)
        dst[pos + i] = expected[pos + i] = 1 + (i * 101 + prefix) % 255;
    dst[pos + prefix] = 0;
    for (i = 0; i < length; i++)
        expected[pos + prefix + i] = source[i] = 1 + (i * 97 + srcOffset) % 255;
    source[length] = expected[pos + prefix + length] = 0;

    actual = checkedCall(impl ? func_002F032C : original, start, source);
    if (actual != start)
        result[1]++;
    if (inject)
        returned[3] ^= 1;
    for (i = 0; i < 4; i++) {
        if (returned[i] != sentinel[i]) {
            result[0] = sizeof(dst) + i * sizeof(u32);
            result[1]++;
        }
    }
    for (i = 0; i < sizeof(dst); i++) {
        if (dst[i] != expected[i]) {
            result[0] = i;
            result[1]++;
        }
    }
}

void runTests(void)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile u32 *report = (volatile u32 *)0xB00000;
    int d, n, s, k, impl, group = 0;

    report[0] = 0x1234;
    report[3] = 0x1111;
    while (!report[2000]) {}
    for (d = 0; d < 16; d++) {
        for (n = 0; n < 56; n++, group++) {
            for (s = 0; s < 16; s++) {
                for (k = 0; k < 4; k++) {
                    for (impl = 0; impl < 2; impl++) {
                        int inject = report[2001] && group == 895 && s == 15 && k == 3 && impl;
                        report[1] = group;
                        report[2] = impl;
                        checkCase(d, n, s, k == 3 ? 47 : k * 8, impl, report + 8 + group * 2, inject);
                    }
                }
            }
        }
    }
    report[0] = 0x600D;
}
