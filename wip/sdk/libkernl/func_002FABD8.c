/* SDK range cache operation at 0x002FABD8.
 * Compiles to 44 instructions. An extra nop in the branch delay slot before
 * the eight-line loop adds one word to the two forward branch displacements.
 * All other instruction words match in order. The original loop branches back
 * into that delay slot to decrement its group count.
 * EE GCC 2.96 with -Btools/cc/ee-as-delay/ and four-byte function, loop and jump alignment.
 */
#include "common.h"
#include "vu0.h"

/* Process the cache lines intersecting the byte range, eight lines per full group. */
void func_002FABD8(void *address, int size)
{
    /* DEBT(REG): Keep line in $8 for the assignment from (u32)address & mask. */
    register u32 line __asm__("$8");
    /* DEBT(REG): Keep remainder in $9 for the assignment from end & mask. */
    register int remainder __asm__("$9");
    /* DEBT(REG): Keep groups in $10 for the assignment from (u32)remainder - line. */
    register int groups __asm__("$10");
    /* DEBT(REG): Keep lines in $11 for the assignment from (u32)groups >> 6. */
    register u32 lines __asm__("$11");
    /* DEBT(REG): Keep mask in $25 for the assignment from 0xffc0U. */
    register u32 mask __asm__("$25") = 0xffff0000U;
    /* DEBT(REG): Keep end in $10 for the assignment from (u32)address + (u32)size. */
    register u32 end __asm__("$10");
    /* DEBT(ORDER): Keep mask live across this point. */
    __asm__ volatile("" : "+r"(mask));
    mask |= 0xffc0U;
    end = (u32)address + (u32)size;
    if (size <= 0) return;
    line = (u32)address & mask;
    /* DEBT(ORDER): Keep line live across this point. */
    __asm__ volatile("" : "+r"(line));
    --end;
    remainder = end & mask;
    /* DEBT(ORDER): Keep remainder live across this point. */
    __asm__ volatile("" : "+r"(remainder));
    groups = (u32)remainder - line;
    /* DEBT(ORDER): Keep groups live across this point. */
    __asm__ volatile("" : "+r"(groups));
    lines = (u32)groups >> 6;
    /* DEBT(ORDER): Keep lines live across this point. */
    __asm__ volatile("" : "+r"(lines));
    lines++;
    remainder = lines & 7;
    groups = lines >> 3;
    if (remainder) do {
        SYNC();
        CACHE_OP(0x18, 0, line);
        SYNC();
        remainder--;
        line += 64;
    } while (remainder > 0);
    if (!groups)
        return;
    do {
        --groups;
        SYNC();
        CACHE_OP(0x18, 0, line);
        SYNC();
        CACHE_OP(0x18, 0x40, line);
        SYNC();
        CACHE_OP(0x18, 0x80, line);
        SYNC();
        CACHE_OP(0x18, 0xc0, line);
        SYNC();
        CACHE_OP(0x18, 0x100, line);
        SYNC();
        CACHE_OP(0x18, 0x140, line);
        SYNC();
        CACHE_OP(0x18, 0x180, line);
        SYNC();
        CACHE_OP(0x18, 0x1c0, line);
        SYNC();
        line += 512;
    } while (groups > 0);
}
