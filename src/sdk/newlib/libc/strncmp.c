#include "common.h"
#include "vu0.h"

/* Combine both halves to test a quadword for any nonzero lane. */
static inline unsigned long foldQuadword(u_long128 value, const char *left)
{
    unsigned long high;
    unsigned long low;
    MMI_OP3V("pcpyud", high, value, left);
    __asm__("" : "=r"(low) : "0"(value)); /* DEBT(FAKE): Expose low from value without emitting a move. */
    return high | low;
}

int func_002F0A58(const char *left, const char *right, unsigned count)
{
    u32 alignment = (u32)left | (u32)right;
    unsigned long ones;
    register const char *first __asm__("$7"); /* DEBT(REG): first in $7 holds the two read cursors used to compare corresponding bytes. */
    register const char *second __asm__("$8"); /* DEBT(REG): second in $8 holds the two read cursors used to compare corresponding bytes. */
    if (count)
        goto compare;
equal:
    return 0;
compare:
    if (alignment & 7)
        goto scalar;
    {
        unsigned mod16 = alignment & 15;
        register unsigned tooShort __asm__("$7") = count < 16; /* DEBT(REG): tooShort in $7 holds the count check that selects scalar handling when a full block would overrun the bound. */
        ones = 0x0101010101010101UL;
        __asm__("" : "+r"(mod16), "+r"(tooShort), "+r"(ones)); /* DEBT(ORDER): Complete both bulk-path predicates and materialize the subtraction mask before the first block load. */
        {
            unsigned useWords = mod16 | tooShort;
            first = left;
            if (!useWords) {
                u_long128 value = *(const u_long128 *)left;
                u_long128 other;
                u_long128 quadOnes;
                u_long128 quadSigns;
                register unsigned long signs __asm__("$8"); /* DEBT(REG): signs in $8 holds the repeated 0x80 mask selecting each byte's borrow bit. */
                MMI_OP3V("pcpyld", quadOnes, ones, ones);
                other = *(const u_long128 *)right;
                signs = 0x8080808080808080UL;
                MMI_OP3V("psubw", value, value, other);
                MMI_OP3V("pcpyld", quadSigns, signs, signs);
                {
                    register unsigned long high __asm__("$2"); /* DEBT(REG): high in $2 holds the upper doubleword folded into the scalar mask. */
                    register unsigned long firstDiff __asm__("$3"); /* DEBT(REG): firstDiff in $3 holds the difference mask deciding whether scalar comparison must locate the first mismatch. */
                    unsigned long low;
                    MMI_OP3V("pcpyud", high, value, left);
                    __asm__("" : "=r"(low) : "0"(value)); /* DEBT(FAKE): Expose low from value without emitting a move. */
                    second = right;
                    __asm__("" : "+r"(second) : "r"(high)); /* DEBT(ORDER): Keep the right-hand input and upper mismatch flags live until the scalar mismatch test. */
                    firstDiff = high | low;
                    if (firstDiff)
                        goto scalar;
                }
                do {
                    register u_long128 block __asm__("$2"); /* DEBT(REG): block in $2 holds the current 16-byte input to the packed-byte test. */
                    u_long128 inverse;
                    count -= 16;
                    if (!count)
                        goto equal;
                    block = *(const u_long128 *)first;
                    MMI_OP2Z("pnor", inverse, block);
                    MMI_OP3V("psubb", block, block, quadOnes);
                    MMI_OP3V("pand", block, block, inverse);
                    MMI_OP3V("pand", value, block, quadSigns);
                    if (foldQuadword(value, left))
                        goto equal;
                    first += 16;
                    second += 16;
                    value = *(const volatile u_long128 *)first;
                    __asm__("" : "+r"(value)); /* DEBT(ORDER): Keep value live here before the count < 16 test. */
                    if (count < 16)
                        break;
                    other = *(const u_long128 *)second;
                    MMI_OP3V("psubw", value, value, other);
                } while (!foldQuadword(value, left));
            } else {
                register unsigned long signs __asm__("$10"); /* DEBT(REG): signs in $10 holds the repeated 0x80 mask selecting each byte's borrow bit. */
                second = right;
                if (count >= 8) {
                    if (*(const unsigned long *)left != *(const unsigned long *)right)
                        goto scalar;
                    count -= 8;
                    __asm__("" : "+r"(count)); /* DEBT(ORDER): Retain the comparison bound while loading the repeated byte masks. */
                    signs = 0x8080808080808080UL;
                    for (;;) {
                        unsigned long value;
                        unsigned long inverse;
                        if (!count)
                            goto equal;
                        value = *(const volatile unsigned long *)first;
                        inverse = ~value;
                        value -= ones;
                        if (value & inverse & signs)
                            goto equal;
                        first += 8;
                        second += 8;
                        if (count < 8)
                            break;
                        if (*(const unsigned long *)first != *(const unsigned long *)second)
                            break;
                        count -= 8;
                    }
                }
            }
        }
        left = first;
        right = second;
    }
scalar:
    {
        unsigned previous = count;
        int lhs;
        int rhs;
        register unsigned zeroByte __asm__("$7"); /* DEBT(REG): zeroByte in $7 holds the terminator test which ends the bounded comparison. */
        count--;
        if (previous) {
            goto read_byte;
            do {
                if (!count)
                    goto equal;
                left++;
                if (!zeroByte)
                    goto equal;
                right++;
                lhs = *(const signed char *)left;
                count--;
                goto compare_bytes;
            read_byte:
                lhs = *(const signed char *)left;
            compare_bytes:
                rhs = *(const signed char *)right;
                zeroByte = *(const unsigned char *)left;
            } while (lhs == rhs);
        }
        {
            register unsigned r __asm__("$2"); /* DEBT(REG): r in $2 holds the byte difference returned for the first mismatch. */
            unsigned l;
            r = *(const u8 *)right;
            l = *(const volatile u8 *)left;
            return l - r;
        }
    }
}
