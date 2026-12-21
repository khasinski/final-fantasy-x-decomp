#include "common.h"
#include "vu0.h"
#include "quadword.h"

/* Combine both halves to test a quadword for any nonzero lane. */
static inline unsigned long foldQuadword(u_long128 value, const char *left)
{
    unsigned long high;
    unsigned long low;
    __asm__ volatile("pcpyud %0, %1, %2" : "=r"(high) : "r"(value), "r"(left));
    low = quadwordLow(value);
    return high | low;
}

int func_002F0A58(const char *left, const char *right, unsigned count)
{
    register unsigned tooShort __asm__("$7");
    u32 alignment = (u32)left | (u32)right;
    unsigned long ones;
    register const char *first __asm__("$7"); /* DEBT(REG): first in $7 holds the two read cursors used to compare corresponding bytes. */
    register const char *second __asm__("$8"); /* DEBT(REG): second in $8 holds the two read cursors used to compare corresponding bytes. */
    if (count)
        goto compare; /* DEBT(GOTO): preserve ee-gcc CFG */
equal:
    return 0;
compare:
    if (alignment & 7)
        goto scalar; /* DEBT(GOTO): preserve ee-gcc CFG */
    {
        unsigned mod16 = alignment & 15;
        tooShort = count < 16;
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
                __asm__ volatile("pcpyld %0, %1, %2" : "=r"(quadOnes) : "r"(ones), "r"(ones));
                other = *(const u_long128 *)right;
                signs = 0x8080808080808080UL;
                __asm__ volatile("psubw %0, %1, %2" : "=r"(value) : "r"(value), "r"(other));
                __asm__ volatile("pcpyld %0, %1, %2" : "=r"(quadSigns) : "r"(signs), "r"(signs));
                {
                    register unsigned long high __asm__("$2"); /* DEBT(REG): high in $2 holds the upper doubleword folded into the scalar mask. */
                    register unsigned long firstDiff __asm__("$3"); /* DEBT(REG): firstDiff in $3 holds the difference mask deciding whether scalar comparison must locate the first mismatch. */
                    unsigned long low;
                    __asm__ volatile("pcpyud %0, %1, %2" : "=r"(high) : "r"(value), "r"(left));
                    second = right;
                    __asm__("" : "=r"(low), "+r"(second) : "0"(value), "r"(high)); /* DEBT(FAKE): Expose low from value without emitting a move. */
                    firstDiff = high | low;
                    if (firstDiff)
                        goto scalar; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                do {
                    register u_long128 block __asm__("$2"); /* DEBT(REG): block in $2 holds the current 16-byte input to the packed-byte test. */
                    u_long128 inverse;
                    count -= 16;
                    if (!count)
                        goto equal; /* DEBT(GOTO): preserve ee-gcc CFG */
                    block = *(const u_long128 *)first;
                    __asm__ volatile("pnor %0, $0, %1" : "=r"(inverse) : "r"(block));
                    __asm__ volatile("psubb %0, %1, %2" : "=r"(block) : "r"(block), "r"(quadOnes));
                    __asm__ volatile("pand %0, %1, %2" : "=r"(block) : "r"(block), "r"(inverse));
                    __asm__ volatile("pand %0, %1, %2" : "=r"(value) : "r"(block), "r"(quadSigns));
                    if (foldQuadword(value, left))
                        goto equal; /* DEBT(GOTO): preserve ee-gcc CFG */
                    first += 16;
                    value = *(const u_long128 *)first;
                    second += 16;
                    if (count < 16)
                        break;
                    other = *(const u_long128 *)second;
                    __asm__ volatile("psubw %0, %1, %2" : "=r"(value) : "r"(value), "r"(other));
                } while (!foldQuadword(value, left));
            } else {
                register unsigned long signs __asm__("$10"); /* DEBT(REG): signs in $10 holds the repeated 0x80 mask selecting each byte's borrow bit. */
                second = right;
                if (count >= 8) {
                    if (*(const unsigned long *)left != *(const unsigned long *)right)
                        goto scalar; /* DEBT(GOTO): preserve ee-gcc CFG */
                    count -= 8;
                    __asm__("" : "+r"(count)); /* DEBT(ORDER): Retain the comparison bound while loading the repeated byte masks. */
                    signs = 0x8080808080808080UL;
                    for (;;) {
                        unsigned long value;
                        unsigned long inverse;
                        if (!count)
                            goto equal; /* DEBT(GOTO): preserve ee-gcc CFG */
                        value = *(const volatile unsigned long *)first;
                        inverse = ~value;
                        value -= ones;
                        if (value & inverse & signs)
                            goto equal; /* DEBT(GOTO): preserve ee-gcc CFG */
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
        count--;
        if (previous) {
            goto read_byte; /* DEBT(GOTO): preserve ee-gcc CFG */
            do {
                if (!count)
                    goto equal; /* DEBT(GOTO): preserve ee-gcc CFG */
                left++;
                if (!tooShort)
                    goto equal; /* DEBT(GOTO): structured if/loop likely original */
                right++;
                lhs = *(const signed char *)left;
                count--;
                goto compare_bytes; /* DEBT(GOTO): preserve ee-gcc CFG */
            read_byte:
                lhs = *(const signed char *)left;
            compare_bytes:
                rhs = *(const signed char *)right;
                tooShort = *(const unsigned char *)left;
            } while (lhs == rhs);
        }
        {
            register unsigned r __asm__("$2"); /* DEBT(REG): r in $2 holds the byte difference returned for the first mismatch. */
            unsigned l;
            r = *(const u8 *)right;
            l = *(const u8 *)left;
            return l - r;
        }
    }
}
