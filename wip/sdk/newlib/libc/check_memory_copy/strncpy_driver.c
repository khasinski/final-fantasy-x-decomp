typedef unsigned char u8;
typedef unsigned int u32;

extern char *original(char *, const char *, unsigned);
extern char *trial(char *, const char *, unsigned);

static u8 input[192] __attribute__((aligned(16)));
static u8 originalBuffer[192] __attribute__((aligned(16)));
static u8 trialBuffer[192] __attribute__((aligned(16)));

void runTests(void)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile u32 *report = (volatile u32 *)0xb00000;
    unsigned srcOffset, dstOffset, count, scenario, i;
    report[3] = 0x1111;
    while (!report[2000]) {}
    for (dstOffset = 0; dstOffset < 16; dstOffset++) {
        for (srcOffset = 0; srcOffset < 16; srcOffset++) {
            unsigned group = dstOffset * 16 + srcOffset;
            report[1] = group;
            for (count = 0; count < 64; count++) {
                for (scenario = 0; scenario < 4; scenario++) {
                    unsigned length = scenario == 0 ? 0 : scenario == 1 ? count / 2 :
                                      scenario == 2 ? count : count + 7;
                    char *expected, *actual;
                    for (i = 0; i < sizeof(input); i++) {
                        input[i] = 1 + (73 * i + count) % 254;
                        originalBuffer[i] = trialBuffer[i] = 0x77;
                    }
                    input[srcOffset + length] = 0;
                    if (scenario == 3)
                        input[srcOffset + 1] = 255;
                    expected = original((char *)originalBuffer + dstOffset, (char *)input + srcOffset, count);
                    actual = trial((char *)trialBuffer + dstOffset, (char *)input + srcOffset, count);
                    if (group == 255 && count == 63 && scenario == 3 && report[2001])
                        trialBuffer[191] ^= 1;
                    for (i = 0; i < sizeof(input) && originalBuffer[i] == trialBuffer[i]; i++) {}
                    if (expected != (char *)originalBuffer + dstOffset ||
                        actual != (char *)trialBuffer + dstOffset || i != sizeof(input)) {
                        report[8 + 2 * group] = i;
                        report[9 + 2 * group]++;
                    }
                }
            }
        }
    }
    report[0] = 0x600d;
}
