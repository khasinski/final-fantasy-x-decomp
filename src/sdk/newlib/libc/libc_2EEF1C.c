/* EE newlib memcpy and memmove. */
#include "common.h"

void *func_002EEF1C(void *dst, const void *source, int count)
{
    register void *result __asm__("$8") = dst; /* DEBT(REG): result in $8 holds the original destination address preserved for return as the write cursor advances. */
    register u8 *bytes __asm__("$3"); /* DEBT(REG): bytes in $3 holds the byte destination cursor for the remainder after aligned copies. */
    register const u8 *src __asm__("$5") = source; /* DEBT(REG): src in $5 holds the advancing source cursor. */
    register int remaining __asm__("$6") = count; /* DEBT(REG): remaining in $6 holds the original bound supplied to the bulk and tail paths. */

    int forwardCount;

    __asm__ volatile("" : "+r"(result), "+r"(src), "+r"(remaining)); /* DEBT(ORDER): Keep the original return address and input bounds separate from initialization of the write cursor. */
    bytes = result;

    forwardCount = remaining;
    if ((unsigned)forwardCount >= 32 && !(((u32)src | (u32)result) & 15)) {
        register u_long128 *out __asm__("$7") = (u_long128 *)result; /* DEBT(REG): out in $7 holds the quadword output cursor in the paired 32-byte copy. */
        const u_long128 *in = (const u_long128 *)src;
        register int small __asm__("$4"); /* DEBT(REG): small in $4 holds the exit test for the last paired quadword copy. */
        unsigned long long *out64;
        const unsigned long long *in64;

        do {
            register u_long128 first __asm__("$3") = *in; /* DEBT(REG): first in $3 holds the first quadword held across the count comparison until its store. */
            forwardCount -= 32;
            in++;
            small = (unsigned)forwardCount < 32;
            __asm__("" : "+r"(first), "+r"(small)); /* DEBT(ORDER): Complete the 32-byte loop exit test while the first quadword still awaits its store. */
            *out++ = first;
            {
                u_long128 second = *in;
                in++;
                *out++ = second;
            }
        } while (!small);

        out64 = (unsigned long long *)out;
        in64 = (const unsigned long long *)in;
        if ((unsigned)forwardCount >= 8) {
            int done;
            do {
                unsigned long long second = *in64;
                forwardCount -= 8;
                in64++;
                done = (unsigned)forwardCount < 8;
                __asm__("" : "+r"(done) : "r"(in64)); /* DEBT(ORDER): Finish the tail-length test and source advance before storing the copied doubleword. */
                *out64++ = second;
            } while (!done);
        }
        bytes = (u8 *)out64;
        src = (const u8 *)in64;
    }
    {
        register int end __asm__("$2"); /* DEBT(REG): end in $2 holds the -1 sentinel for the decrementing byte-tail count. */
        register int repeat __asm__("$4"); /* DEBT(REG): repeat in $4 holds the -1 sentinel for the decrementing byte-tail count. */

        forwardCount--;
        end = -1;
        __asm__ volatile("" : "+r"(end)); /* DEBT(ORDER): Keep end live here before the update of repeat. */
        __asm__("" : : "r"(end), "r"(forwardCount)); /* DEBT(ORDER): Materialize both sides of the byte-tail comparison before copying its sentinel. */
        repeat = end;
        __asm__("" : "+r"(repeat)); /* DEBT(ORDER): Materialize the byte-tail countdown sentinel before testing the loop. */
        if (forwardCount != end) {
            __asm__("" : "+r"(repeat)); /* DEBT(ORDER): Materialize the byte-tail countdown sentinel before testing the loop. */
            do {
                u8 value = *src;
                forwardCount--;
                src++;
                *bytes++ = value;
            } while (forwardCount != repeat);
        }
    }
    return result;
}

void *func_002EEFCC(void *dst, const void *source, int count)
{
    register void *result __asm__("$8") = dst; /* DEBT(REG): result in $8 holds the original destination address preserved for return as the write cursor advances. */
    register u8 *bytes __asm__("$3"); /* DEBT(REG): bytes in $3 holds the byte destination cursor for the remainder after aligned copies. */
    register const u8 *src __asm__("$5") = source; /* DEBT(REG): src in $5 holds the advancing source cursor. */
    register int remaining __asm__("$6") = count; /* DEBT(REG): remaining in $6 holds the original bound supplied to the bulk and tail paths. */

    int forwardCount;

    __asm__ volatile("" : "+r"(result), "+r"(src), "+r"(remaining)); /* DEBT(ORDER): Keep the original return address and input bounds separate from initialization of the write cursor. */
    bytes = result;

    if ((u32)src < (u32)result) {
        register const u8 *endSrc __asm__("$7") = src + remaining; /* DEBT(REG): endSrc in $7 holds the backward source cursor for the overlapping ranges. */
        register int end __asm__("$2"); /* DEBT(REG): end in $2 holds the -1 sentinel for the decrementing byte-tail count. */
        register int repeat __asm__("$4"); /* DEBT(REG): repeat in $4 holds the -1 sentinel for the decrementing byte-tail count. */

        register int overlap __asm__("$2"); /* DEBT(REG): overlap in $2 holds the test selecting a backward copy when the destination overlaps the source. */
        __asm__("" : "+r"(endSrc)); /* DEBT(ORDER): Compute the one-past-last source address before checking for overlap. */
        overlap = (u32)result < (u32)endSrc;
        if (overlap) {
            end = -1;
            __asm__ volatile("" : "+r"(end)); /* DEBT(ORDER): Keep end live here before the update of bytes. */
            bytes = (u8 *)result + remaining;
            remaining--;
            src = endSrc;

            if (remaining == end)
                goto done;

            repeat = end;

            do {
                u8 value;
                src--;
                bytes--;
                value = *src;
                remaining--;
                *bytes = value;
            } while (remaining != repeat);
            return result;
        }
    }
    __asm__("" : "+r"(src), "+r"(remaining)); /* DEBT(ORDER): Hold the source cursor and byte count at entry to the forward-copy path. */
    forwardCount = remaining;
    if ((unsigned)forwardCount >= 32 && !(((u32)src | (u32)bytes) & 15)) {
        register u_long128 *out __asm__("$7") = (u_long128 *)bytes; /* DEBT(REG): out in $7 holds the quadword output cursor in the paired 32-byte copy. */
        const u_long128 *in = (const u_long128 *)src;
        register int small __asm__("$4"); /* DEBT(REG): small in $4 holds the exit test for the last paired quadword copy. */
        unsigned long long *out64;
        const unsigned long long *in64;

        do {
            register u_long128 first __asm__("$3") = *in; /* DEBT(REG): first in $3 holds the first quadword held across the count comparison until its store. */
            forwardCount -= 32;
            in++;
            small = (unsigned)forwardCount < 32;
            __asm__("" : "+r"(first), "+r"(small)); /* DEBT(ORDER): Complete the 32-byte loop exit test while the first quadword still awaits its store. */
            *out++ = first;
            {
                u_long128 second = *in;
                in++;
                *out++ = second;
            }
        } while (!small);

        out64 = (unsigned long long *)out;
        in64 = (const unsigned long long *)in;
        if ((unsigned)forwardCount >= 8) {
            int done;
            do {
                unsigned long long second = *in64;
                forwardCount -= 8;
                in64++;
                done = (unsigned)forwardCount < 8;
                __asm__("" : "+r"(done) : "r"(in64)); /* DEBT(ORDER): Finish the tail-length test and source advance before storing the copied doubleword. */
                *out64++ = second;
            } while (!done);
        }
        bytes = (u8 *)out64;
        src = (const u8 *)in64;
    }
    {
        register int end __asm__("$2"); /* DEBT(REG): end in $2 holds the -1 sentinel for the decrementing byte-tail count. */
        register int repeat __asm__("$4"); /* DEBT(REG): repeat in $4 holds the -1 sentinel for the decrementing byte-tail count. */

        forwardCount--;
        end = -1;
        __asm__ volatile("" : "+r"(end)); /* DEBT(ORDER): Keep end live here before the update of repeat. */
        __asm__("" : : "r"(end), "r"(forwardCount)); /* DEBT(ORDER): Materialize both sides of the byte-tail comparison before copying its sentinel. */
        repeat = end;
        __asm__("" : "+r"(repeat)); /* DEBT(ORDER): Materialize the byte-tail countdown sentinel before testing the loop. */
        if (forwardCount != end) {
            __asm__("" : "+r"(repeat)); /* DEBT(ORDER): Materialize the byte-tail countdown sentinel before testing the loop. */
            do {
                u8 value = *src;
                forwardCount--;
                src++;
                *bytes++ = value;
            } while (forwardCount != repeat);
        }
    }
done:
    return result;
}
