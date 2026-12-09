/* tu_365 0x2f032c-0x2f0840: high; unk_2F032C (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w11.h"
#include "ffx/v7.h"

char *func_002F0458(const char *string, int c)
{
    register const u8 *p __asm__("$4") = (const u8 *)string; /* DEBT(REG): p in $4 holds the string cursor returned on a character match. */
    register unsigned long target __asm__("$5"); /* DEBT(REG): target in $5 holds the unsigned search character used in the pattern and terminal comparison. */
    register unsigned mis8 __asm__("$2"); /* DEBT(REG): mis8 in $2 holds the alignment predicate selecting byte, doubleword, or quadword search. */

    mis8 = (u32)p & 7;
    target = (u8)c;
    if (!mis8) {
        register unsigned long ones __asm__("$6"); /* DEBT(REG): ones in $6 holds the repeated 0x01 lanes subtracted to detect zero bytes. */
        register unsigned long signs __asm__("$8"); /* DEBT(REG): signs in $8 holds the repeated 0x80 mask selecting each byte's borrow bit. */
        register unsigned long half __asm__("$10"); /* DEBT(REG): half in $10 holds the partially replicated search character used to build the doubleword needle. */
        register unsigned long shifted __asm__("$3") = target << 8; /* DEBT(REG): shifted in $3 holds the partially replicated search character used to build the doubleword needle. */
        register unsigned long word __asm__("$2"); /* DEBT(REG): word in $2 holds the partially replicated search character used to build the doubleword needle. */
        register unsigned long pattern __asm__("$7"); /* DEBT(REG): pattern in $7 holds the search byte replicated across the word compared by XOR. */
        register unsigned misaligned __asm__("$3"); /* DEBT(REG): misaligned in $3 holds the alignment predicate selecting byte, doubleword, or quadword search. */

        ones = 0x0101010101010101UL;
        __asm__("" : "+r"(shifted), "+r"(ones)); /* DEBT(ORDER): Separate the shifted search byte and subtraction mask from the next replication step. */
        half = shifted + target;
        misaligned = (u32)p & 15;
        __asm__("" : "+r"(half), "+r"(misaligned)); /* DEBT(ORDER): Finish duplicating the needle byte and checking alignment before building the full-word pattern. */
        word = half << 16;
        signs = 0x8080808080808080UL;
        __asm__("" : "+r"(word), "+r"(signs)); /* DEBT(ORDER): Materialize the partial needle pattern and the sign-bit mask before the next replication step. */
        word += half;
        half = word << 32;
        __asm__("" : "+r"(half)); /* DEBT(ORDER): Keep half live here before the update of pattern. */
        pattern = word + half;
        __asm__("" : "+r"(pattern)); /* DEBT(ORDER): Complete the replicated search pattern before selecting the doubleword or quadword scan. */
        if (!misaligned) {
            do {
                register u_long128 block __asm__("$9"); /* DEBT(REG): block in $9 holds the current 16-byte input to the packed-byte test. */
                register u_long128 quadOnes __asm__("$10"), quadSigns __asm__("$6"); /* DEBT(REG): quadOnes in $10 holds the 16 one-byte lanes subtracted by psubb in the terminator test and quadSigns in $6 holds the 16 sign bits selecting zero-byte candidates after psubb. */
                register u_long128 needles __asm__("$8"); /* DEBT(REG): needles in $8 holds the search byte replicated across the word compared by XOR. */
                register u_long128 diff __asm__("$2"), inverse __asm__("$3"); /* DEBT(REG): diff in $2 holds the per-byte subtraction used to form the match mask and inverse in $3 holds the complemented input used to discard false byte matches. */
                register unsigned long high __asm__("$3"); /* DEBT(REG): high in $3 holds the upper doubleword folded into the scalar mask. */
                register unsigned long low __asm__("$2"); /* DEBT(REG): low in $2 holds the low doubleword folded into the scalar mask. */
                register unsigned long matchHigh __asm__("$2"); /* DEBT(REG): matchHigh in $2 holds the halves of the character-match mask folded before deciding to scan bytes. */
                register unsigned long matchLow __asm__("$3"); /* DEBT(REG): matchLow in $3 holds the halves of the character-match mask folded before deciding to scan bytes. */

                __asm__("" : "+r"(ones) : "r"(p)); /* DEBT(ORDER): Keep the input address and repeated subtraction constant live at the start of the packed-byte test. */
                block = *(const u_long128 *)p;
                MMI_OP3V("pcpyld", quadOnes, ones, ones);
                MMI_OP2Z("pnor", inverse, block);
                MMI_OP3V("psubb", diff, block, quadOnes);
                MMI_OP3V("pcpyld", quadSigns, signs, signs);
                MMI_OP3V("pand", diff, diff, inverse);
                MMI_OP3V("pcpyld", needles, pattern, pattern);
                MMI_OP3V("pand", diff, diff, quadSigns);
                MMI_OP3V("pcpyud", high, diff, pattern);
                __asm__("" : "=r"(low) : "0"(diff)); /* DEBT(FAKE): Expose low from diff without emitting a move. */
                high = low | high;
                __asm__("" : "+r"(high)); /* DEBT(ORDER): Keep the combined terminator mask available for the scalar fallback branch. */
                if (high)
                    goto bytes;
                MMI_OP3V("pxor", diff, block, needles);
                MMI_OP3V("psubb", inverse, diff, quadOnes);
                MMI_OP2Z("pnor", diff, diff);
                signs = 0x8080808080808080UL;
                __asm__("" : "+r"(signs)); /* DEBT(ORDER): Keep signs live here before MMI_OP3V. */
                MMI_OP3V("pand", inverse, inverse, diff);
                MMI_OP3V("pand", inverse, inverse, quadSigns);
                ones = 0x0101010101010101UL;
                __asm__("" : "+r"(ones)); /* DEBT(ORDER): Keep ones live here before MMI_OP3V. */
                MMI_OP3V("pcpyud", matchHigh, inverse, target);
                __asm__("" : "=r"(matchLow) : "0"(inverse)); /* DEBT(FAKE): Expose matchLow from inverse without emitting a move. */
                matchLow = matchHigh | matchLow;
                __asm__("" : "+r"(matchLow)); /* DEBT(ORDER): Fold both halves of the matching-character mask before selecting the scalar search. */
                if (matchLow)
                    break;
                p += 16;
            } while (1);
        } else {
            register unsigned long first __asm__("$9") = *(const volatile unsigned long *)p; /* DEBT(REG): first in $9 holds the source word being tested for a terminator. */
            register unsigned long delta __asm__("$2"); /* DEBT(REG): delta in $2 holds the per-byte subtraction used to form the match mask. */
            register unsigned long inverse __asm__("$3") = ~first; /* DEBT(REG): inverse in $3 holds the complemented input used to discard false byte matches. */
            register unsigned long loopOnes __asm__("$9"); /* DEBT(REG): loopOnes in $9 holds the repeated 0x01 lanes subtracted to detect zero bytes. */

            __asm__("" : "+r"(inverse)); /* DEBT(ORDER): Keep inverse live here before the update of delta. */
            delta = first - ones;
            __asm__("" : "+r"(inverse), "+r"(delta)); /* DEBT(ORDER): Keep the complement and subtraction separate until combining their byte-match flags. */
            if ((delta & inverse & signs) == 0) {
                delta = first ^ pattern;
                inverse = delta - ones;
                delta = ~delta;
                __asm__("" : "+r"(inverse), "+r"(delta)); /* DEBT(ORDER): Keep the complement and subtraction separate until combining their byte-match flags. */
                inverse &= delta;
                inverse &= signs;
                __asm__("" : "+r"(inverse)); /* DEBT(ORDER): Keep inverse live here before the !inverse test. */
                if (!inverse) {
                    loopOnes = ones;
                    __asm__("" : "+r"(loopOnes)); /* DEBT(ORDER): Materialize the repeated subtraction constant before the word scan uses it. */
                    do {
                        register unsigned long value __asm__("$6"); /* DEBT(REG): value in $6 holds the source word being tested for a terminator. */
                        p += 8;
                        value = *(const unsigned long *)p;
                        delta = value - loopOnes;
                        inverse = ~value;
                        __asm__("" : "+r"(delta), "+r"(inverse)); /* DEBT(ORDER): Complete the per-byte subtraction and complement before testing for a terminator. */
                        {
                            register unsigned long hasZero __asm__("$2") = delta & inverse & signs; /* DEBT(REG): hasZero in $2 holds the terminator mask selecting the final byte-by-byte search. */
                            if (hasZero)
                                goto bytes;
                            delta = value ^ pattern;
                        }
                        inverse = ~delta;
                        delta -= loopOnes;
                        __asm__("" : "+r"(delta), "+r"(inverse)); /* DEBT(ORDER): Keep the subtract and complement results separate until the word-loop match test. */
                    } while (!(delta & inverse & signs));
                }
            }
        }
    }
bytes:
    {
        register unsigned long byte __asm__("$2"); /* DEBT(REG): byte in $2 holds the scalar character compared with the search byte or NUL. */
        register unsigned long found __asm__("$3"); /* DEBT(REG): found in $3 holds the scalar character compared with the search byte or NUL. */
        goto read_byte;
        do {
            if (byte == target)
                break;
            p++;
        read_byte:
            byte = *p;
        } while (byte);
        found = *p;
        {
            register char *result __asm__("$2") = 0; /* DEBT(REG): result in $2 holds the null return value selected when the string ends before the needle. */
            __asm__("" : "+r"(result)); /* DEBT(ORDER): Keep result live here before the return of found == target ? (char *)p : result. */
            return found == target ? (char *)p : result;
        }
    }
}
