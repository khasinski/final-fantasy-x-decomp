/* EE newlib bounded string copy. The first quadword test subtracts from the
 * complemented load. Later quadwords use the ordinary zero-byte test.
 */
#include "common.h"
#include "vu0.h"

char *func_002F0C10(char *dst, const char *source, unsigned rawCount)
{
    unsigned shortCopy;
    register unsigned count __asm__("$6") = rawCount;
    register u_long128 payload __asm__("$3");
    unsigned before;
    register char *result __asm__("$8") = dst;
    register u32 r7 __asm__("$7") = (u32)source | (u32)dst;
    register unsigned width __asm__("$9");
    register unsigned quadWidth __asm__("$10") = 16;
    register unsigned long r2 __asm__("$2");
    unsigned long ones;
    unsigned long signs;
    unsigned long word;

    {
        unsigned offset8 = r7 & 7;
        width = 8;
        __asm__("" : "+r"(result), "+r"(r7), "+r"(offset8), "+r"(quadWidth));
        if (!offset8) {
            r2 = r7 & 15;
            if (!r2)
                width = quadWidth;
            __asm__("" : "+r"(width), "+r"(r2));
            if (!r2) {
                unsigned long bytePattern;
                register u_long128 quadOnes __asm__("$9"), quadSigns __asm__("$10");
                u_long128 mask;
                unsigned long lower;

                {
                    shortCopy = count < width;
                    if (shortCopy)
                        goto bytes; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                bytePattern = 0x0101010101010101UL;
                payload = *(const u_long128 *)source;
                __asm__ volatile("pcpyld %0, %1, %2" : "=r"(quadOnes) : "r"(bytePattern), "r"(bytePattern));
                __asm__ volatile("pnor %0, $0, %1" : "=r"(payload) : "r"(payload));
                bytePattern = 0x8080808080808080UL;
                __asm__ volatile("psubb %0, %1, %2" : "=r"(mask) : "r"(payload), "r"(quadOnes));
                __asm__ volatile("pcpyld %0, %1, %2" : "=r"(quadSigns) : "r"(bytePattern), "r"(bytePattern));
                __asm__ volatile("pand %0, %1, %2" : "=r"(mask) : "r"(mask), "r"(payload));
                __asm__ volatile("pand %0, %1, %2" : "=r"(mask) : "r"(mask), "r"(quadSigns));
                __asm__ volatile("pcpyud %0, %1, %2" : "=r"(payload) : "r"(mask), "r"(dst));
                __asm__("" : "=r"(lower) : "0"(mask));
                r7 = (u32)result;
                if (!(lower | (unsigned long)payload)) {
                    u_long128 next;
                    u_long128 inverse;
                    payload = *(const u_long128 *)source;
                    count -= 16;
                    source += 16;
                    {
                        unsigned short16 = count < 16;
                        *(u_long128 *)r7 = payload;
                        r7 += 16;
                        if (!short16) {
                            next = *(const u_long128 *)source;
                            __asm__ volatile("pnor %0, $0, %1" : "=r"(inverse) : "r"(next));
                            __asm__ volatile("psubb %0, %1, %2" : "=r"(next) : "r"(next), "r"(quadOnes));
                            __asm__ volatile("pand %0, %1, %2" : "=r"(next) : "r"(next), "r"(inverse));
                            __asm__ volatile("pand %0, %1, %2" : "=r"(next) : "r"(next), "r"(quadSigns));
                            __asm__ volatile("pcpyud %0, %1, %2" : "=r"(payload) : "r"(next), "r"(dst));
                            __asm__("" : "=r"(lower) : "0"(next));
                            {
                                r2 = lower | (unsigned long)payload;
                                if (!r2) {
                                    ones = (unsigned long)quadOnes;
                                    signs = (unsigned long)quadSigns;
                                    goto read_quad; /* DEBT(GOTO): preserve ee-gcc CFG */
                                }
                                __asm__("" : "+r"(r7));
                                dst = (char *)r7;
                                goto bytes; /* DEBT(GOTO): structured if/loop likely original */
                            }
                        }
                    }
                }
            } else {
                {
                    shortCopy = count < width;
                    if (shortCopy)
                        goto bytes; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                word = *(const unsigned long *)source;
                ones = 0x0101010101010101UL;
                signs = 0x8080808080808080UL;
                r7 = (u32)result;
                if (!((word - ones) & ~word & signs)) {
                    __asm__("" : "+r"(source));
                    for (;;) {
                        word = *(const unsigned long *)source;
                        goto copy_word; /* DEBT(GOTO): preserve ee-gcc CFG */
                    /* The quadword path enters this loop with a full-width load. */
                    read_quad:
                        payload = *(const u_long128 *)source;
                        word = (unsigned long)payload;
                    copy_word:
                        count -= 8;
                        source += 8;
                        {
                            unsigned short8 = count < 8;
                            *(unsigned long *)r7 = word;
                            r7 += 8;
                            if (short8)
                                break;
                        }
                        {
                            unsigned long inv;
                            r2 = *(const unsigned long *)source;
                            inv = ~r2;
                            r2 -= ones;
                            r2 = r2 & inv & signs;
                            if (r2)
                                break;
                        }
                    }
                }
            }
            dst = (char *)r7;
        }
    }
bytes:
    {
        unsigned byte;
        do {
            register unsigned long remaining __asm__("$6");
            if (!remaining) {
                before = count;
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            byte = *(const u8 *)source;
            count--;
            source++;
            *dst = byte;
            byte <<= 24;
            dst++;
        } while (byte);
        before = count;
        count--;
        if (before)
            do {
                *dst = 0;
                before = count;
                dst++;
                count--;
            } while (before);
    }
done:
    __asm__ volatile("" : : "r"(before)); /* DEBT(ORDER): Retain the count observed before decrement through the return path. */
    return result;
}
