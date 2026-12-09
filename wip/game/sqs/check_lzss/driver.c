#include "common.h"

typedef unsigned Decoder(const u8 *, u8 *, unsigned *);
extern Decoder original2k, original4k, func_00255A08, func_00255B80;

typedef void StreamDecoder(const u8 *, u8 *, unsigned, const u8 *);
extern StreamDecoder stream2k, stream4k, func_00255CF8, func_00255EC8;

static u8 packet[160];
static u8 continuation[160];
static u8 expected[4608];
static u8 actual[4608];

/* Build a history near a window boundary, then exercise the selected command. */
static unsigned makePacket(unsigned command, unsigned scenario, unsigned window)
{
    u8 *p = packet + 5;
    unsigned i;
    unsigned prefix = scenario < 3 ? scenario : window + scenario - 5;
    if (prefix) {
        *p++ = 0x7f;
        *p++ = prefix;
        *p++ = prefix >> 8;
        *p++ = 0x41 + scenario;
    }
    *p++ = command;
    if (command >= 0x80) {
        *p++ = scenario & 1 ? 255 : 0;
    } else if (command == 0x7f) {
        *p++ = 0x01;
        *p++ = 0x01;
        *p++ = 0xbd;
    } else if (command == 0x7e) {
        *p++ = scenario & 1 ? 255 : 0;
        *p++ = 0x91;
    } else {
        for (i = 0; i < command; ++i)
            *p++ = 1 + (i * 15 + scenario) % 254;
    }
    *p++ = 0;
    *p = 0xfa;
    return p - packet;
}

void runTests(void)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile unsigned *report = (volatile unsigned *)0xb00000;
    unsigned command, kind, scenario, i;
    report[3] = 0x1111;
    while (!report[2000]) {}
    for (command = 0; command < 256; command++) {
        report[1] = command;
        for (kind = 0; kind < 2; kind++) {
            Decoder *reference = kind ? original4k : original2k;
            Decoder *candidate = kind ? func_00255B80 : func_00255A08;
            for (scenario = 0; scenario < 8; scenario++) {
                unsigned size1 = 0xdead, size2 = 0xbeef, used1, used2;
                unsigned packetLength = makePacket(command, scenario, 2048U << kind);
                unsigned split = 6 + (command + scenario) % (packetLength - 5);
                StreamDecoder *streamReference = kind ? stream4k : stream2k;
                StreamDecoder *streamCandidate = kind ? func_00255EC8 : func_00255CF8;
                for (i = 0; i < sizeof(actual); i++)
                    actual[i] = expected[i] = 0x77;
                used1 = reference(packet, expected + 8, &size1);
                used2 = candidate(packet, actual + 8, &size2);
                if (used1 != used2 || size1 != size2) {
                    report[8 + 2 * command] = sizeof(actual);
                    report[9 + 2 * command]++;
                }
                for (i = 0; i < sizeof(actual); i++) {
                    if (expected[i] != actual[i]) {
                        report[8 + 2 * command] = i;
                        report[9 + 2 * command]++;
                        break;
                    }
                }
                for (i = 0; i < sizeof(actual); i++)
                    actual[i] = expected[i] = 0x77;
                for (i = split; i < packetLength; ++i) {
                    continuation[i - split] = packet[i];
                    packet[i] = 0;
                }
                streamReference(packet, expected + 8, split, continuation);
                streamCandidate(packet, actual + 8, split, continuation);
                if (report[2001] && command == 255 && kind == 1 && scenario == 7)
                    actual[sizeof(actual) - 1] ^= 1;
                for (i = 0; i < sizeof(actual) && expected[i] == actual[i]; i++) {}
                if (i != sizeof(actual)) {
                    report[8 + 2 * command] = i;
                    report[9 + 2 * command]++;
                }
            }
        }
    }
    report[0] = 0x600d;
}
