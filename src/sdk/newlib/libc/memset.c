/* EE newlib memset. */
#include "common.h"

void *func_002EF0D0(void *dst, int value, int count)
{
    register u8 *bytes __asm__("$3") = dst; /* DEBT(REG): bytes in $3 holds the scalar output cursor after the aligned fill. */
    unsigned remaining = count;

    register int shortFill __asm__("$2"); /* DEBT(REG): shortFill in $2 holds the eight-byte minimum for entering the bulk fill. */
    shortFill = remaining < 8;
    if (!shortFill) {
        register unsigned offset __asm__("$2") = (u32)dst & 15; /* DEBT(REG): offset in $2 holds the destination alignment selecting quadword stores. */
        register u8 *out __asm__("$7") = dst; /* DEBT(REG): out in $7 holds the advancing destination cursor. */

        if (!offset) {
            register unsigned long byte __asm__("$9"); /* DEBT(REG): byte in $9 holds the byte replication intermediates used to build the fill halfword. */
            register unsigned long half __asm__("$8"); /* DEBT(REG): half in $8 holds the byte replication intermediates used to build the fill halfword. */
            register unsigned long pattern __asm__("$3"); /* DEBT(REG): pattern in $3 holds the replicated fill halfword broadcast by pcpyh. */
            register unsigned long shifted __asm__("$3"); /* DEBT(REG): shifted in $3 holds the byte replication intermediates used to build the fill halfword. */
            register u_long128 quad __asm__("$8"); /* DEBT(REG): quad in $8 holds the replicated 128-bit fill value used for paired stores. */
            register int small __asm__("$10"); /* DEBT(REG): small in $10 holds the 32-byte minimum for a pair of quadword stores. */

            __asm__ volatile("" : "+r"(out)); /* DEBT(ORDER): Keep out live here before the update of byte. */
            __asm__("" : "+r"(remaining)); /* DEBT(ORDER): Keep remaining live here before the update of byte. */
            byte = (u8)value;
            small = remaining < 32;
            __asm__("" : "+r"(small)); /* DEBT(ORDER): Schedule the decision to use 32-byte stores before building the repeated fill pattern. */
            half = byte;
            __asm__ volatile("" : "+r"(half)); /* DEBT(ORDER): Keep half live here before the update of shifted. */
            shifted = half << 8;
            half = shifted | byte;
            __asm__ volatile("pcpyh %0, %1" : "=r"(pattern) : "r"(half));
            if (!small) {
                __asm__ volatile("pcpyld %0, %1, %1" : "=r"(quad) : "r"(pattern));
                do {
                    int smallBlock;
                    *(volatile u_long128 *)out = quad;
                    remaining -= 32;
                    out += 16;
                    __asm__("" : "+r"(out)); /* DEBT(ORDER): Keep out live here before the update of smallBlock. */
                    smallBlock = remaining < 32;
                    __asm__("" : "+r"(smallBlock)); /* DEBT(ORDER): Materialize the final paired-store decision before storing the next quadword. */
                    *(volatile u_long128 *)out = quad;
                    out += 16;
                    if (smallBlock)
                        break;
                } while (1);
            }
            for (;;) {
                shortFill = remaining < 8;

                if (shortFill) {
                    break;
                }
                *(unsigned long long *)out = pattern;
                remaining -= 8;
                out += 8;
            }
            bytes = out;
        }
    }
    {
        register unsigned last __asm__("$2") = 0xffff0000U; /* DEBT(REG): last in $2 holds the final-byte test for the scalar fill loop. */
        __asm__("" : "+r"(last)); /* DEBT(ORDER): Keep the byte-loop sentinel available before decrementing the remaining fill length. */
        --remaining;
        last |= 0xffffU;
        __asm__("" : "+r"(last)); /* DEBT(ORDER): Keep last live here before the remaining != last test. */
        if (remaining != last) {
            last = 0xffff0000U;
            __asm__("" : "+r"(last)); /* DEBT(ORDER): Keep last live here before the update of last. */
            last |= 0xffffU;
            do {
                *bytes++ = value;
            } while (--remaining != last);
        }
    }
    return dst;
}
