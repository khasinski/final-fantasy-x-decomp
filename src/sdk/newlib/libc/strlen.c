/* EE newlib strlen. The scalar scan starts at the first block containing NUL. */
#include "common.h"
#include "vu0.h"

int func_002F0840(const char *string)
{
    register const char *start __asm__("$7") = string; /* DEBT(REG): start in $7 holds the original address used to compute the string length. */
    register const char *scan __asm__("$4") = string; /* DEBT(REG): scan in $4 holds the advancing scan address. */

    if (!((u32)scan & 7)) {
        register unsigned offset __asm__("$3") = (u32)scan & 15; /* DEBT(REG): offset in $3 holds the address bits selecting the doubleword or quadword scan. */
        register unsigned long ones __asm__("$2") = 0x0101010101010101UL; /* DEBT(REG): ones in $2 holds the repeated 0x01 lanes subtracted to detect zero bytes. */
        register unsigned long signs __asm__("$4"); /* DEBT(REG): signs in $4 holds the repeated 0x80 mask selecting each byte's borrow bit. */
        register const char *cursor __asm__("$5"); /* DEBT(REG): cursor in $5 holds the advancing scan address. */

        __asm__("" : "+r"(offset)); /* DEBT(ORDER): Keep offset live here before the update of cursor. */
        __asm__("" : "+r"(ones), "+r"(scan)); /* DEBT(ORDER): Materialize the subtraction mask before moving the scan pointer into its advancing cursor. */
        cursor = scan;
        if (!offset) {
            register u_long128 block __asm__("$3") = *(const u_long128 *)cursor; /* DEBT(REG): block in $3 holds the current 16-byte input to the packed-byte test. */
            register u_long128 quadOnes __asm__("$8"), quadSigns __asm__("$9"); /* DEBT(REG): quadOnes in $8 holds the 16 one-byte lanes subtracted by psubb in the terminator test and quadSigns in $9 holds the 16 sign bits selecting zero-byte candidates after psubb. */
            register u_long128 diff __asm__("$2"); /* DEBT(REG): diff in $2 holds the per-byte subtraction used to form the match mask. */
            register unsigned long high __asm__("$3"), found __asm__("$6"); /* DEBT(REG): high in $3 holds the upper doubleword folded into the scalar mask and found in $6 holds the folded mask controlling the transition to the byte scan. */
            unsigned long low;
            MMI_OP3V("pcpyld", quadOnes, ones, ones);
            signs = 0x8080808080808080UL;
            MMI_OP3V("psubb", diff, block, quadOnes);
            MMI_OP2Z("pnor", block, block);
            MMI_OP3V("pcpyld", quadSigns, signs, signs);
            MMI_OP3V("pand", diff, diff, block);
            MMI_OP3V("pand", diff, diff, quadSigns);
            MMI_OP3V("pcpyud", high, diff, quadOnes);
            __asm__("" : "=r"(low) : "0"(diff)); /* DEBT(FAKE): Expose low from diff without emitting a move. */
            found = high | low;
            __asm__("" : "+r"(found)); /* DEBT(ORDER): Fold the high and low terminator masks before branching to the byte scan. */
            if (!found) {
                register unsigned long lower __asm__("$4"); /* DEBT(REG): lower in $4 holds the low doubleword folded into the scalar mask. */
                unsigned long mask;
                __asm__("" : "+r"(cursor) : "r"(scan)); /* DEBT(ORDER): Keep the saved scan start and advancing cursor distinct on loop entry. */
                do {
                    register u_long128 next __asm__("$2"); /* DEBT(REG): next in $2 holds the source word being tested for a terminator. */
                    register u_long128 inverse __asm__("$3"); /* DEBT(REG): inverse in $3 holds the complemented input used to discard false byte matches. */
                    register u_long128 result __asm__("$4"); /* DEBT(REG): result in $4 holds the masked per-byte terminator flags for the next quadword. */
                    cursor += 16;
                    next = *(const u_long128 *)cursor;
                    MMI_OP2Z("pnor", inverse, next);
                    MMI_OP3V("psubb", next, next, quadOnes);
                    MMI_OP3V("pand", next, next, inverse);
                    MMI_OP3V("pand", result, next, quadSigns);
                    MMI_OP3V("pcpyud", high, result, found);
                    __asm__("" : "=r"(lower) : "0"(result)); /* DEBT(FAKE): Expose lower from result without emitting a move. */
                    mask = high | lower;
                } while (!mask);
                __asm__("" : "+r"(cursor)); /* DEBT(ORDER): Keep cursor live here before the update of signs. */
            }
        } else {
            register unsigned long word __asm__("$3") = *(const unsigned long *)cursor; /* DEBT(REG): word in $3 holds the source word being tested for a terminator. */
            register unsigned long diff __asm__("$2") = word - ones; /* DEBT(REG): diff in $2 holds the per-byte subtraction used to form the match mask. */
            register unsigned long loopOnes __asm__("$6"); /* DEBT(REG): loopOnes in $6 holds the repeated 0x01 lanes subtracted to detect zero bytes. */
            signs = 0x8080808080808080UL;
            __asm__("" : "+r"(diff), "+r"(signs)); /* DEBT(ORDER): Keep the subtraction and sign-bit mask available for the zero-byte test. */
            if (!(diff & ~word & signs)) {
                unsigned long mask;
                loopOnes = 0x0101010101010101UL;
                __asm__("" : "+r"(loopOnes)); /* DEBT(ORDER): Materialize the repeated subtraction constant before the word scan uses it. */
                do {
                    register unsigned long next __asm__("$2"); /* DEBT(REG): next in $2 holds the source word being tested for a terminator. */
                    register unsigned long inverse __asm__("$3"); /* DEBT(REG): inverse in $3 holds the complemented input used to discard false byte matches. */
                    cursor += 8;
                    next = *(const unsigned long *)cursor;
                    inverse = ~next;
                    next -= loopOnes;
                    __asm__("" : "+r"(inverse), "+r"(next)); /* DEBT(ORDER): Complete the complement and subtraction before intersecting the byte flags. */
                    mask = next & inverse & signs;
                } while (!mask);
            }
        }
        scan = cursor;
    }
    while (*scan)
        scan++;
    return scan - start;
}
