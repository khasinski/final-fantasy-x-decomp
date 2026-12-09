#include "common.h"
#include "vu0.h"

INCLUDE_ASM("build/ee_asm/sdk/newlib/libc/libc_2F032C", func_002F05E8);

#define MMI_ZERO_BYTE_MASK(result, value, ones, highBits) do { \
    register u_long128 mask __asm__("$2"); /* DEBT(REG): mask in $2 holds the packed-byte subtraction and intersection yielding candidate NUL lanes. */ \
    register u_long128 inverted __asm__("$3"); /* DEBT(REG): inverted in $3 holds the complemented input used to discard false byte matches. */ \
    register unsigned long high __asm__("$4"); /* DEBT(REG): high in $4 holds the upper doubleword merged with the low mask to detect any NUL. */ \
    unsigned long low; \
    MMI_OP3V("psubb", mask, value, ones); \
    MMI_OP2Z("pnor", inverted, value); \
    MMI_OP3V("pand", mask, mask, inverted); \
    MMI_OP3V("pand", mask, mask, highBits); \
    MMI_OP3V("pcpyud", high, mask, value); \
    __asm__("" : "=r"(low) : "0"(mask)); /* DEBT(FAKE): Expose low from mask without emitting a move. */ \
    (result) = low | high; \
} while (0)

char *func_002F072C(char *dst, const char *source)
{
    register const char *src __asm__("$5") = source; /* DEBT(REG): src in $5 holds the advancing source cursor. */
    register char *result __asm__("$7") = dst; /* DEBT(REG): result in $7 holds the original destination address preserved for return as the write cursor advances. */
    register char *tail __asm__("$3"); /* DEBT(REG): tail in $3 holds the advancing destination cursor. */
    register unsigned alignment __asm__("$8"); /* DEBT(REG): alignment in $8 holds the source and destination alignment bits selecting the widest safe copy. */
    unsigned char byte;
    unsigned nonzero;

    __asm__("" : "+r"(result)); /* DEBT(ORDER): Keep result live here before the update of alignment. */
    __asm__("" : "+r"(src)); /* DEBT(ORDER): Keep src live here before the update of alignment. */
    alignment = (u32)src | (u32)result;
    __asm__("" : "+r"(alignment), "+r"(result)); /* DEBT(ORDER): Keep the alignment test separate from the initialization of the destination cursor. */
    tail = result;
    if (!(alignment & 7)) {
        register unsigned offset16 __asm__("$2") = alignment & 15; /* DEBT(REG): offset16 in $2 holds the source and destination alignment bits selecting the widest safe copy. */
        register unsigned long ones __asm__("$9") = 0x0101010101010101UL; /* DEBT(REG): ones in $9 holds the repeated 0x01 lanes subtracted to detect zero bytes. */
        register unsigned long signs __asm__("$4") = 0x8080808080808080UL; /* DEBT(REG): signs in $4 holds the repeated 0x80 mask selecting each byte's borrow bit. */
        register char *out __asm__("$6"); /* DEBT(REG): out in $6 holds the advancing destination cursor. */

        __asm__("" : "+r"(offset16)); /* DEBT(ORDER): Finish the 16-byte alignment test before selecting the quadword path. */
        __asm__("" : "+r"(ones), "+r"(signs)); /* DEBT(ORDER): Keep both repeated-byte masks live across the alignment branch. */
        if (!offset16) {
            register u_long128 quadOnes __asm__("$10"), quadSigns __asm__("$8"); /* DEBT(REG): quadOnes in $10 holds the 16 one-byte lanes subtracted by psubb in the terminator test and quadSigns in $8 holds the 16 sign bits selecting zero-byte candidates after psubb. */
            register u_long128 block __asm__("$9"); /* DEBT(REG): block in $9 holds the current 16-byte input to the packed-byte test. */
            register unsigned long any __asm__("$3"); /* DEBT(REG): any in $3 holds the folded mask controlling the transition to the byte scan. */

            MMI_OP3V("pcpyld", quadOnes, ones, ones);
            block = *(const u_long128 *)src;
            MMI_OP3V("pcpyld", quadSigns, signs, signs);
            MMI_ZERO_BYTE_MASK(any, block, quadOnes, quadSigns);
            out = result;
            if (!any) {
                do {
                    *(u_long128 *)out = block;
                    __asm__("" : "+r"(src) : "m"(*(u_long128 *)out)); /* DEBT(ORDER): Keep src live here before the update of src. */
                    src += 16;
                    block = *(const u_long128 *)src;
                    MMI_ZERO_BYTE_MASK(any, block, quadOnes, quadSigns);
                    out += 16;
                } while (!any);
            }
            tail = out;
            goto byte_tail;
        } else {
            register unsigned long word __asm__("$10") = *(const unsigned long *)src; /* DEBT(REG): word in $10 holds the source word being tested for a terminator. */
            register unsigned long again __asm__("$3"); /* DEBT(REG): again in $3 holds the block test that controls continued copying. */
            unsigned long mask = (word - ones) & ~word & signs;

            __asm__("" : "+r"(mask)); /* DEBT(ORDER): Keep mask live here before the update of out. */
            __asm__("" : "+r"(result) : "r"(mask)); /* DEBT(ORDER): Retain the original return pointer across the terminator test and output-cursor selection. */
            out = result;
            if (!mask) {
                do {
                    *(unsigned long *)out = word;
                    src += 8;
                    word = *(const unsigned long *)src;
                    {
                        register unsigned long inverted __asm__("$2") = ~word; /* DEBT(REG): inverted in $2 holds the complemented input used to discard false byte matches. */
                        again = word - ones;
                        __asm__("" : "+r"(inverted), "+r"(again)); /* DEBT(ORDER): Materialize the complement and subtraction before folding the block predicate. */
                        again &= inverted;
                        again &= signs;
                        __asm__("" : "+r"(again)); /* DEBT(ORDER): Complete the next-block predicate before advancing the bulk-copy cursor. */
                    }
                    __asm__("" : "+r"(out) : "r"(again)); /* DEBT(ORDER): Keep the next-block predicate separate from the update of the output cursor. */
                    out += 8;
                } while (!again);
            }
        }
        __asm__("" : "+r"(out)); /* DEBT(ORDER): Keep out live here before the update of tail. */
        tail = out;
    }
byte_tail:
    __asm__("" : "+r"(tail), "+r"(src)); /* DEBT(ORDER): Keep both input and output cursors available at the start of the copy loop. */
    do {
        byte = *src++;
        *tail = byte;
        __asm__("" : "+r"(tail) : "m"(*tail)); /* DEBT(ORDER): Keep tail live here before the update of tail. */
        tail++;
        nonzero = (unsigned)byte << 24;
        __asm__("" : "+r"(nonzero)); /* DEBT(ORDER): Keep the last copied byte live through the return path. */
    } while (nonzero);
    return result;
}

#undef MMI_ZERO_BYTE_MASK
