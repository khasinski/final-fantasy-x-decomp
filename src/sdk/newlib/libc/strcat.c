#include "common.h"
#include "vu0.h"

extern char *func_002F072C(char *, const char *);

char *func_002F032C(char *, const char *) __attribute__((register_precision(ra, 128)));

char *func_002F032C(char *dst, const char *src)
{
    const char *input = src;
    char *end = dst;
    if (((u32)dst & 7) == 0) {
        int misaligned = (u32)dst & 15;
        unsigned long ones = 0x0101010101010101UL;
        unsigned long highBits = 0x8080808080808080UL;
        register unsigned long word __asm__("$6"); /* DEBT(REG): word in $6 holds the source word being tested for a terminator. */

        /* The caller can hold a quadword in $s0. Give the saved destination
         * its ABI width, then use its low word for pointer arithmetic. */
        register u_long128 savedDestination __asm__("$16"); /* DEBT(REG): savedDestination in $16 holds the full-width saved destination, retaining the caller's $s0 while the append cursor advances. */
        __asm__("" : "=r"(savedDestination) : "0"(dst)); /* DEBT(FAKE): Expose savedDestination from dst without emitting a move. */
        __asm__("" : "=r"(dst) : "0"(savedDestination)); /* DEBT(FAKE): Expose dst from savedDestination without emitting a move. */
        __asm__("" : "+r"(ones), "+r"(highBits) : "r"(misaligned)); /* DEBT(ORDER): Materialize the zero-byte masks and alignment predicate before fetching the first destination word. */
        word = *(const unsigned long *)dst;
        if (!misaligned) {
            u_long128 quadOnes, quadHighBits __asm__("$8"); /* DEBT(REG): quadHighBits in $8 holds the repeated 0x80 mask selecting each byte's borrow bit. */
            u_long128 first = *(const u_long128 *)dst;
            register const u_long128 *cursor __asm__("$6"); /* DEBT(REG): cursor in $6 holds the advancing scan address. */

            MMI_OP3V("pcpyld", quadOnes, ones, ones);
            MMI_OP3V("pcpyld", quadHighBits, highBits, highBits);
            {
                register unsigned long found __asm__("$3"); /* DEBT(REG): found in $3 holds the folded zero-byte mask that identifies the last destination block. */
                u_long128 difference, inverse __asm__("$2"); /* DEBT(REG): inverse in $2 holds the complemented input used to discard false byte matches. */
                unsigned long high;
                unsigned long low;
                MMI_OP3V("psubb", difference, first, quadOnes);
                MMI_OP2Z("pnor", inverse, first);
                MMI_OP3V("pand", difference, difference, inverse);
                MMI_OP3V("pand", difference, difference, quadHighBits);
                MMI_OP3V("pcpyud", high, difference, difference);
                __asm__("" : "=r"(low) : "0"(difference)); /* DEBT(FAKE): Expose low from difference without emitting a move. */
                found = high | low;
                end = dst;
                if (!found) {
                    unsigned long match;
                    u_long128 block;
                    u_long128 inverted;
                    unsigned long upper;
                    unsigned long lower;

                    __asm__("" : "+r"(end)); /* DEBT(ORDER): Keep end live here before the update of cursor. */
                    cursor = (const u_long128 *)end + 1;
                    goto read_quad;
                    do {
                        cursor++;
                    read_quad:
                        block = *cursor;
                        MMI_OP2Z("pnor", inverted, block);
                        MMI_OP3V("psubb", block, block, quadOnes);
                        MMI_OP3V("pand", block, block, inverted);
                        MMI_OP3V("pand", block, block, quadHighBits);
                        MMI_OP3V("pcpyud", upper, block, block);
                        __asm__("" : "=r"(lower) : "0"(block)); /* DEBT(FAKE): Expose lower from block without emitting a move. */
                        match = lower | upper;
                    } while (!match);
                    __asm__("" : "+r"(cursor)); /* DEBT(ORDER): Keep cursor live here before the update of end. */
                    end = (char *)cursor;
                }
            }
        } else {
            register unsigned long loopOnes __asm__("$7") = ones; /* DEBT(REG): loopOnes in $7 holds the repeated 0x01 lanes subtracted to detect zero bytes. */
            unsigned long loopHighBits = highBits;
            register u32 cursor __asm__("$6"); /* DEBT(REG): cursor in $6 holds the advancing scan address. */

            unsigned long firstMask;
            register unsigned long complement __asm__("$2"); /* DEBT(REG): complement in $2 holds the complemented input used to discard false byte matches. */
            __asm__ volatile("" : "+r"(loopOnes)); /* DEBT(ORDER): Materialize the repeated subtraction constant before the word scan uses it. */
            __asm__ volatile("" : "+r"(loopHighBits), "+r"(word) : "r"(loopOnes)); /* DEBT(ORDER): Retain the current word and both per-byte masks for the first terminator check. */
            firstMask = word - ones;
            complement = ~word;
            firstMask &= complement;
            firstMask &= highBits;
            end = dst;
            if (!firstMask) {
                register unsigned long next __asm__("$2"); /* DEBT(REG): next in $2 holds the source word being tested for a terminator. */
                unsigned long inverse;
                unsigned long mask;
                cursor = (u32)dst + 8;
                goto read_word;
                do {
                    cursor += 8;
                read_word:
                    next = *(const unsigned long *)cursor;
                    inverse = ~next;
                    next -= loopOnes;
                    next = next & inverse & loopHighBits;
                    mask = next;
                } while (!mask);
                __asm__("" : "+r"(cursor)); /* DEBT(ORDER): Keep cursor live here before the update of end. */
                end = (char *)cursor;
            }
        }
    }
    {
        u32 scan = (u32)end;
        int byte;
        goto scan_byte;
        do {
            scan++;
        scan_byte:
            byte = *(const signed char *)scan;
        } while (byte);
        end = (char *)scan;
    }
    func_002F072C(end, input);
    return dst;
}
