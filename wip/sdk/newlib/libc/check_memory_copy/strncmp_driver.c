typedef unsigned int u32;
#ifdef CHECK_STRCMP
extern int original(const char *, const char *);
extern int trial(const char *, const char *);
#define COMPARE(fn, left, right, count) fn(left, right)
#else
extern int original(const char *, const char *, unsigned);
extern int trial(const char *, const char *, unsigned);
#define COMPARE(fn, left, right, count) fn(left, right, count)
#endif
static char leftBuffer[128] __attribute__((aligned(16))),
    rightBuffer[128] __attribute__((aligned(16)));
void runTests(void)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile u32 *report = (volatile u32 *)0xb00000;
    unsigned group, count, scenario, i;
    report[3] = 0x1111;
    while (!report[2000]) {
    }
    for (group = 0; group < 256; group++) {
        char *left = leftBuffer + group / 16, *right = rightBuffer + group % 16;
        report[1] = group;
        for (count = 0; count < 64; count++)
            for (scenario = 0; scenario < 8; scenario++) {
                int expected, actual;
                for (i = 0; i < 80; i++)
                    left[i] = right[i] = 1 + (count + 53 * i) % 255;
                left[80] = right[80] = 0;
                if (scenario & 1)
                    left[count / 2] = right[count / 2] = 0;
                if (scenario & 2)
                    right[count ? count - 1 : 0] ^= 127;
                if (scenario & 4)
                    left[(count * 11 + group) % 64] ^= 191;
                expected = COMPARE(original, left, right, count);
                actual = COMPARE(trial, left, right, count);
                if (group == 255 && count == 63 && scenario == 7 && report[2001])
                    actual ^= 1;
                if (expected != actual) {
                    report[8 + 2 * group] = 191;
                    report[9 + 2 * group]++;
                }
            }
    }
    report[0] = 0x600d;
}
