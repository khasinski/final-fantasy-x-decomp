/* Nonmatching EE newlib strcmp. Additional flags beyond -O2 -G0:
 * -malign-functions=2 -malign-loops=2 -fno-schedule-insns -fno-schedule-insns2.
 * Equal aligned blocks are skipped until a NUL or a differing block.
 */
#include "common.h"
#include "vu0.h"

#define BLOCK_DIFFERENT(result, left, right, address) do { \
    /* DEBT(REG): Keep difference in $7 for the MMI_OP3V operands. */ \
    register u_long128 difference __asm__("$7"); \
    /* DEBT(REG): Keep high in $6 for the MMI_OP3V operands. */ \
    register unsigned long high __asm__("$6"); \
    unsigned long low; \
    MMI_OP3V("psubw", difference, left, right); \
    MMI_OP3V("pcpyud", high, difference, address); \
    /* DEBT(FAKE): The empty template supplies low through the constrained inputs difference. */ \
    __asm__("" : "=r"(low) : "0"(difference)); \
    (result) = high | low; \
} while (0)

int func_002F05E8(const void *first, const void *second)
{
    /* DEBT(REG): Keep a in $4 for the assignment to alignment. */
    register const u8 *a __asm__("$4") = first;
    /* DEBT(REG): Keep b in $5 for the assignment to alignment. */
    register const u8 *b __asm__("$5") = second;
    /* DEBT(REG): Keep alignment in $8 for the assignment from (u32)a | (u32)b. */
    register unsigned alignment __asm__("$8");
    /* DEBT(ORDER): Keep a, b live across this point. */
    __asm__("" : "+r"(a), "+r"(b));
    alignment = (u32)a | (u32)b;
    /* DEBT(ORDER): Keep alignment live across this point. */
    __asm__("" : "+r"(alignment));

    if (!(alignment & 7)) {
        /* DEBT(REG): Keep offset16 in $9 for the test (!offset16). */
        register unsigned offset16 __asm__("$9") = alignment & 15;
        /* DEBT(REG): Keep ones in $7 for the MMI_OP3V operands. */
        register unsigned long ones __asm__("$7") = 0x0101010101010101UL;
        /* DEBT(REG): Keep signs in $6 for the MMI_OP3V operands. */
        register unsigned long signs __asm__("$6") = 0x8080808080808080UL;
        /* DEBT(REG): Keep rightWord in $2 for the assignment from *(const unsigned long *)b. */
        register unsigned long rightWord __asm__("$2");
        /* DEBT(ORDER): Keep offset16 live across this point. */
        __asm__("" : "+r"(offset16));
        /* DEBT(ORDER): Keep ones, signs live across this point. */
        __asm__("" : "+r"(ones), "+r"(signs));
        rightWord = *(const unsigned long *)b;
        if (!offset16) {
            /* DEBT(REG): Keep left in $3 for the BLOCK_DIFFERENT operands. */
            register u_long128 left __asm__("$3") = *(const u_long128 *)a;
            /* DEBT(REG): Keep right in $2 for the assignment from *(const u_long128 *)b. */
            register u_long128 right __asm__("$2");
            /* DEBT(REG): Keep quadOnes in $8 for the MMI_OP3V operands. */
            register u_long128 quadOnes __asm__("$8");
            /* DEBT(REG): Keep quadSigns in $10 for the MMI_OP3V operands. */
            register u_long128 quadSigns __asm__("$10");
            /* DEBT(REG): Keep different in $3 for the BLOCK_DIFFERENT operands. */
            register unsigned long different __asm__("$3");

            MMI_OP3V("pcpyld", quadOnes, ones, ones);
            right = *(const u_long128 *)b;
            MMI_OP3V("pcpyld", quadSigns, signs, signs);
            BLOCK_DIFFERENT(different, right, left, a);
            if (!different) {
                /* DEBT(REG): Keep value in $2 for the MMI_OP2Z operands. */
                register u_long128 value __asm__("$2") = *(const u_long128 *)a;
                /* DEBT(REG): Keep inverse in $3 for the MMI_OP2Z operands. */
                register u_long128 inverse __asm__("$3");
                /* DEBT(REG): Keep mismatch in $9 for the BLOCK_DIFFERENT operands. */
                register unsigned long mismatch __asm__("$9");
                goto test_quad;
                {
                    /* DEBT(REG): Keep upper in $3 for the MMI_OP3V operands. */
                    register unsigned long upper __asm__("$3");
                    unsigned long lower;
                    /* DEBT(REG): Keep hasZero in $6 for the assignment from upper | lower. */
                    register unsigned long hasZero __asm__("$6");
                test_quad:
                    MMI_OP2Z("pnor", inverse, value);
                    MMI_OP3V("psubb", value, value, quadOnes);
                    MMI_OP3V("pand", value, value, inverse);
                    MMI_OP3V("pand", value, value, quadSigns);
                    MMI_OP3V("pcpyud", upper, value, a);
                    /* DEBT(FAKE): The empty template supplies lower through the constrained inputs value. */
                    __asm__("" : "=r"(lower) : "0"(value));
                    hasZero = upper | lower;
                    /* DEBT(ORDER): Keep hasZero live across this point. */
                    __asm__("" : "+r"(hasZero));
                    a += 16;
                    if (hasZero)
                        return 0;
                    /* DEBT(ORDER): Keep b, a live across this point. */
                    __asm__("" : "+r"(b), "+r"(a));
                    b += 16;
                    value = *(const u_long128 *)a;
                    left = *(const u_long128 *)b;
                    BLOCK_DIFFERENT(mismatch, value, left, a);
                    if (!mismatch)
                        goto test_quad;
                }
                goto byte_compare;
            }
        /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
        } else if (*(const volatile unsigned long *)a == rightWord) {
            /* DEBT(REG): Keep word in $2 for the assignment to inverse. */
            register unsigned long word __asm__("$2") = *(const volatile unsigned long *)a;
            {
                /* DEBT(REG): Keep inverse in $8 for the assignment from ~word. */
                register unsigned long inverse __asm__("$8");
            word_body:
                inverse = ~word;
                /* DEBT(ORDER): Keep inverse live across this point. */
                __asm__("" : "+r"(inverse));
                if ((word - ones) & inverse & signs) {
                    /* DEBT(REG): Keep zero in $0 for the returned value. */
                    register int zero __asm__("$0");
                    /* DEBT(FAKE): The empty template supplies zero without an instruction defining the output. */
                    __asm__("" : "=r"(zero));
                    return zero;
                }
                a += 8;
                b += 8;
                word = *(const unsigned long *)a;
                if (*(const unsigned long *)b == word)
                    goto word_body;
                /* DEBT(ORDER): Require inverse at this point to constrain instruction scheduling. */
                __asm__("" : : "r"(inverse));
            }
        }
    }
byte_compare:
    {
        /* DEBT(REG): Keep current in $2 for the assignment from *(const s8 *)a. */
        register int current __asm__("$2");
        /* DEBT(REG): Keep byte in $3 for the assignment to lhs. */
        register unsigned byte __asm__("$3");
        /* DEBT(REG): Keep rhs in $3 for the assignment from *(const s8 *)b. */
        register int rhs __asm__("$3");
        /* DEBT(REG): Keep lhs in $2 for the assignment from (int)(byte << 24). */
        register int lhs __asm__("$2");

        goto check;
        do {
            lhs = (int)(byte << 24);
            rhs = *(const s8 *)b;
            lhs >>= 24;
            /* DEBT(ORDER): Prevent memory operations from moving across this point. */
            __asm__("" : : : "memory");
            if (lhs != rhs) {
                byte = *a;
                break;
            }
            a++;
            b++;
        check:
            current = *(const s8 *)a;
            /* DEBT(ORDER): Keep a live across this point with current available. */
            __asm__("" : "+r"(a) : "r"(current));
            byte = *a;
        } while (current);
        return (int)byte - *b;
    }
}
#undef BLOCK_DIFFERENT
