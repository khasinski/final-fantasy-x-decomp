#ifndef FFX_SA_LZ_C_H
#define FFX_SA_LZ_C_H

/* C versions of the two LZ decompressors (sqs_255A08.c, sqs_255EA4.c), for compilers that do not target the EE.
 * Packed data starts with a method byte and the unpacked size (4 bytes, little-endian). Then follow codes:
 *   0x00             end
 *   0x01-0x7D        that many literal bytes
 *   0x7E n b         n + 4 times the byte b
 *   0x7F lo hi b     hi:lo times the byte b (not 0)
 *   0x80-0xFF lo     copy from the output. Method 1 has 4 bits of length and 11 of distance, method 2 has 3 and 12;
 *                    length + 3 bytes from distance + 1 back. In front of the output there are zeros. */

/* The packed data. It can come in two parts: the byte in front of end is followed by the one at next. */
typedef struct {
    const u8 *src;
    const u8 *end; /* 0: in the last part */
    const u8 *next;
} SaLzInput;

/* Changes to the second part when the first one is used up */
static inline void saLzCheckEnd(SaLzInput *in)
{
    if (in->end != 0 && in->src >= in->end) {
        in->src = in->next;
        in->end = 0;
    }
}

static inline u8 saLzByte(SaLzInput *in)
{
    u8 byte = *in->src++;

    saLzCheckEnd(in);
    return byte;
}

/* distanceBits: bits of the distance in the first byte of a copy, 3 for method 1 and 4 for method 2. Returns the end of
 * the output. The output may overwrite packed data that is already read, so everything goes byte by byte. */
static inline u8 *saLzDecode(SaLzInput *in, u8 *out, int distanceBits)
{
    const u8 *start = out;

    in->src += 5;
    for (;;) {
        int code = saLzByte(in);
        int count;

        if (code & 0x80) {
            int distance = (code & ((1 << distanceBits) - 1)) << 8;

            count = ((code & 0x7F) >> distanceBits) + 3;
            distance |= saLzByte(in);
            distance++;
            do {
                *out = out - start >= distance ? out[-distance] : 0;
                out++;
            } while (--count != 0);
        } else if (code >= 0x7E) {
            u8 byte;

            count = saLzByte(in);
            if (code == 0x7E) {
                count += 4;
            } else {
                count |= saLzByte(in) << 8;
            }
            byte = saLzByte(in);
            do {
                *out++ = byte;
            } while (--count != 0);
        } else if (code != 0) {
            do {
                *out++ = saLzByte(in);
            } while (--code != 0);
        } else {
            return out;
        }
    }
}

/* Unpacks data that is in one piece. Stores the unpacked size and returns the packed size. */
static inline int saLzDecodeWhole(const u8 *src, u8 *dst, s32 *size, int distanceBits)
{
    SaLzInput in = { src, 0, 0 };

    *size = (s32)(saLzDecode(&in, dst, distanceBits) - dst);
    return (int)(in.src - src);
}

/* Unpacks data whose first `length` bytes are at src and whose rest is at next. The callers ignore the result, which the
 * original does not set. */
static inline int saLzDecodeSplit(const u8 *src, u8 *dst, int length, const u8 *next, int distanceBits)
{
    SaLzInput in = { src, src + length, next };

    saLzDecode(&in, dst, distanceBits);
    return 0;
}

#endif
