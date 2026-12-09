/* EE newlib bounded string copy. The first quadword test subtracts from the
 * complemented load. Later quadwords use the ordinary zero-byte test.
 */
#include "common.h"
#include "vu0.h"

char *func_002F0C10(char *dst, const char *source, unsigned rawCount)
{
    register unsigned count __asm__("$6") = rawCount; /* DEBT(REG): count in $6 holds the number of bytes still available to the bounded copy. */
    register u_long128 payload __asm__("$3"); /* DEBT(REG): payload in $3 holds the 16-byte load whose low doubleword feeds the eight-byte copy loop. */
    unsigned before;
    register char *result __asm__("$8") = dst; /* DEBT(REG): result in $8 holds the original destination address preserved for return as the write cursor advances. */
    register unsigned alignment __asm__("$7") = (u32)source | (u32)dst; /* DEBT(REG): alignment in $7 holds the address alignment test selecting the bulk-copy or scalar path. */
    register unsigned width __asm__("$9"); /* DEBT(REG): width in $9 holds the 8- or 16-byte copy threshold selected by pointer alignment. */
    register unsigned quadWidth __asm__("$10") = 16; /* DEBT(REG): quadWidth in $10 holds the 16-byte threshold for the quadword copy path. */
    register char *out __asm__("$7"); /* DEBT(REG): out in $7 holds the advancing destination cursor. */
    unsigned long ones;
    unsigned long signs;
    unsigned long word;

    __asm__("" : "+r"(result), "+r"(alignment)); /* DEBT(ORDER): Preserve the return address and joint alignment bits while selecting the copy width. */
    {
        unsigned offset8 = alignment & 7;
        width = 8;
        __asm__("" : "+r"(offset8), "+r"(quadWidth)); /* DEBT(ORDER): Materialize the quadword threshold before testing whether either pointer needs the byte path. */
        if (!offset8) {
            register unsigned offset16 __asm__("$2") = alignment & 15; /* DEBT(REG): offset16 in $2 holds the address alignment test selecting the bulk-copy or scalar path. */
            if (!offset16)
                width = quadWidth;
            __asm__("" : "+r"(width), "+r"(offset16)); /* DEBT(ORDER): Finish choosing the copy threshold before branching to the aligned quadword scan. */
            if (!offset16) {
                unsigned long bytePattern;
                register u_long128 quadOnes __asm__("$9"), quadSigns __asm__("$10"); /* DEBT(REG): quadOnes in $9 holds the 16 one-byte lanes subtracted by psubb in the terminator test and quadSigns in $10 holds the 16 sign bits selecting zero-byte candidates after psubb. */
                register u_long128 block __asm__("$3"); /* DEBT(REG): block in $3 holds the current 16-byte input to the packed-byte test. */
                u_long128 mask;
                register unsigned long upper __asm__("$3"); /* DEBT(REG): upper in $3 holds the upper doubleword folded into the scalar mask. */
                unsigned long lower;

                {
                    register unsigned shortCopy __asm__("$2") = count < width; /* DEBT(REG): shortCopy in $2 holds the count check that selects scalar handling when a full block would overrun the bound. */
                    if (shortCopy)
                        goto bytes;
                }
                bytePattern = 0x0101010101010101UL;
                block = *(const u_long128 *)source;
                MMI_OP3V("pcpyld", quadOnes, bytePattern, bytePattern);
                MMI_OP2Z("pnor", block, block);
                bytePattern = 0x8080808080808080UL;
                MMI_OP3V("psubb", mask, block, quadOnes);
                MMI_OP3V("pcpyld", quadSigns, bytePattern, bytePattern);
                MMI_OP3V("pand", mask, mask, block);
                MMI_OP3V("pand", mask, mask, quadSigns);
                MMI_OP3V("pcpyud", upper, mask, dst);
                __asm__("" : "=r"(lower) : "0"(mask)); /* DEBT(FAKE): Expose lower from mask without emitting a move. */
                out = result;
                if (!(lower | upper)) {
                    u_long128 next;
                    u_long128 inverse;
                    block = *(const u_long128 *)source;
                    count -= 16;
                    source += 16;
                    {
                        unsigned short16 = count < 16;
                        *(u_long128 *)out = block;
                        out += 16;
                        if (!short16) {
                            next = *(const u_long128 *)source;
                            MMI_OP2Z("pnor", inverse, next);
                            MMI_OP3V("psubb", next, next, quadOnes);
                            MMI_OP3V("pand", next, next, inverse);
                            MMI_OP3V("pand", next, next, quadSigns);
                            MMI_OP3V("pcpyud", upper, next, dst);
                            __asm__("" : "=r"(lower) : "0"(next)); /* DEBT(FAKE): Expose lower from next without emitting a move. */
                            {
                                register unsigned long found __asm__("$2") = lower | upper; /* DEBT(REG): found in $2 holds the folded mask controlling the transition to the byte scan. */
                                if (!found) {
                                    ones = (unsigned long)quadOnes;
                                    signs = (unsigned long)quadSigns;
                                    goto read_quad;
                                }
                                __asm__("" : "+r"(out)); /* DEBT(ORDER): Keep out live here before the update of dst. */
                                dst = out;
                                goto bytes;
                            }
                        }
                    }
                }
            } else {
                {
                    register unsigned shortCopy __asm__("$2") = count < width; /* DEBT(REG): shortCopy in $2 holds the count check that selects scalar handling when a full block would overrun the bound. */
                    if (shortCopy)
                        goto bytes;
                }
                word = *(const unsigned long *)source;
                ones = 0x0101010101010101UL;
                signs = 0x8080808080808080UL;
                out = result;
                if (!((word - ones) & ~word & signs)) {
                    __asm__("" : "+r"(source)); /* DEBT(ORDER): Keep the doubleword read cursor at its current position on entry to the copy loop. */
                    for (;;) {
                        word = *(const unsigned long *)source;
                        goto copy_word;
                    /* The quadword path enters this loop with a full-width load. */
                    read_quad:
                        payload = *(const u_long128 *)source;
                        word = (unsigned long)payload;
                    copy_word:
                        count -= 8;
                        source += 8;
                        {
                            unsigned short8 = count < 8;
                            *(unsigned long *)out = word;
                            out += 8;
                            if (short8)
                                break;
                        }
                        {
                            register unsigned long loaded __asm__("$2") = /* DEBT(REG): loaded in $2 holds the next eight input bytes tested for a terminator before copying. */
                                *(const unsigned long *)source;
                            unsigned long inv = ~loaded;
                            loaded -= ones;
                            loaded = loaded & inv & signs;
                            if (loaded)
                                break;
                        }
                    }
                }
            }
            dst = out;
        }
    }
bytes:
    {
        unsigned byte;
        do {
            register unsigned long remaining __asm__("$6"); /* DEBT(REG): remaining in $6 holds the number of bytes still available to the bounded copy. */
            __asm__("" : "=r"(remaining) : "0"(count)); /* DEBT(FAKE): Expose remaining from count without emitting a move. */
            if (!remaining) {
                before = count;
                goto done;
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
