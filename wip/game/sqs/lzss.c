/* SQS LZSS decoders. Packet headers occupy five bytes. The two formats
 * divide the seven payload bits of a backreference differently. */
#include "common.h"

/* Streaming packets may cross from the end of one input buffer into the
 * beginning of another. The five-byte header is contiguous. */
#define SQS_READ_BYTE(value) do { \
    (value) = *src++; \
    if (streaming && !wrapped && (s32)((u32)src - (u32)end) >= 0) { \
        src = restart; \
        wrapped = 1; \
    } \
} while (0)

static inline unsigned decode(const u8 *input, u8 *output, unsigned *size,
                              unsigned distanceBits, int streaming, unsigned length, const u8 *restart)
{
    const u8 *src = input + 5;
    const u8 *end = input + length;
    int wrapped = 0;
    u8 *dst = output;
    unsigned window = 1U << (8 + distanceBits);

    for (;;) {
        unsigned command, count;
        SQS_READ_BYTE(command);

        if (command & 0x80) {
            unsigned distance;
            SQS_READ_BYTE(distance);
            distance += ((command & ((1U << distanceBits) - 1)) << 8) + 1;
            count = ((command & 0x7f) >> distanceBits) + 3;
            if ((unsigned)(dst - output) >= window) {
                const u8 *previous = dst - distance;
                do {
                    *dst++ = *previous++;
                } while (--count);
            } else {
                do {
                    *dst = (unsigned)(dst - output) < distance ? 0 : *(dst - distance);
                    dst++;
                } while (--count);
            }
        } else if (command >= 0x7e) {
            u8 value;
            if (command == 0x7e) {
                SQS_READ_BYTE(count);
                count += 4;
            } else {
                unsigned high;
                SQS_READ_BYTE(count);
                SQS_READ_BYTE(high);
                count |= high << 8;
            }
            SQS_READ_BYTE(value);
            do {
                *dst++ = value;
            } while (--count);
        } else if (command) {
            do {
                unsigned literal;
                SQS_READ_BYTE(literal);
                *dst++ = literal;
            } while (--command);
        } else {
            if (streaming)
                return 0;
            *size = dst - output;
            return src - input;
        }
    }
}

unsigned func_00255A08(const u8 *input, u8 *output, unsigned *size)
{
    return decode(input, output, size, 3, 0, 0, 0);
}

unsigned func_00255B80(const u8 *input, u8 *output, unsigned *size)
{
    return decode(input, output, size, 4, 0, 0, 0);
}

void func_00255CF8(const u8 *input, u8 *output, unsigned length, const u8 *restart)
{
    decode(input, output, 0, 3, 1, length, restart);
}

void func_00255EC8(const u8 *input, u8 *output, unsigned length, const u8 *restart)
{
    decode(input, output, 0, 4, 1, length, restart);
}
