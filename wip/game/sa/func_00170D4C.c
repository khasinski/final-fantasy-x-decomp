/* DEBT(FAKE): This reconstruction reproduces the hand-scheduled movie pixel
 * loop. Its seven fixed GPRs and explicit low-half stores preserve the EE
 * instruction order. Production uses the original assembly at 0x00170D4C. */
#include "common.h"
#include "vu0.h"
#include "ffx/types.h"

typedef struct SaPixelBlock {
    u8 pad00[0x50];
    u_long128 clamp;
    const u_long128 *src;
    u64 *dst;
} SaPixelBlock;

/* Store the eight packed bytes directly from the low half of an EE register.
 * EE GCC cannot truncate TImode to DImode, and a C pointer would truncate the
 * 64-bit output address before the store. */
#define SA_STORE_PACKED_BYTES(value, address, offset) \
    __asm__ volatile("sd %0, " #offset "(%1)" : : "r"(value), "r"(address) : "memory")

/* Clamp signed 16-bit pixel lanes and pack four vectors per iteration. */
void func_00170D4C(void *context, int offset)
{
    const volatile SaPixelBlock *block = context;
    register u64 src __asm__("$13"); /* DEBT(REG): $13 holds the 64-bit input address across each four-vector load. */
    register u64 dst __asm__("$14"); /* DEBT(REG): $14 holds the 64-bit output address across the four stores. */
    register u_long128 clamp __asm__("$11"); /* DEBT(REG): $11 holds the halfword clamp vector across the loop. */
    register u_long128 p0 __asm__("$6"); /* DEBT(REG): $6 holds the first pixel block until its low half is stored. */
    register u_long128 p1 __asm__("$7"); /* DEBT(REG): $7 holds the second pixel block while the next pair is loaded. */
    register u_long128 p2 __asm__("$8"); /* DEBT(REG): $8 holds the third pixel block across the first two stores. */
    u_long128 p3;
    register s64 count __asm__("$5"); /* DEBT(REG): $5 holds the widened iteration count in the incoming second argument register. */

    src = (s64)(s32)block->src;
    dst = (s64)(s32)block->dst;
    clamp = block->clamp;
    __asm__ volatile("" : "+r"(src), "+r"(dst), "+r"(clamp)); /* DEBT(ORDER): Complete the three context loads before widening the count. */
    count = (s64)offset + 24;
    do {
        MMI_LQV(p0, 0, src);
        MMI_LQV(p1, 16, src);
        MMI_OP3V("paddsh", p0, p0, clamp);
        MMI_OP3V("psubuh", p0, p0, clamp);
        MMI_OP3V("ppacb", p0, p0, p0);
        MMI_OP3V("paddsh", p1, p1, clamp);
        MMI_LQV(p2, 32, src);
        MMI_LQV(p3, 48, src);
        MMI_OP3V("psubuh", p1, p1, clamp);
        MMI_OP3V("ppacb", p1, p1, p1);
        MMI_OP3V("paddsh", p2, p2, clamp);
        MMI_OP3V("psubuh", p2, p2, clamp);
        SA_STORE_PACKED_BYTES(p0, dst, 0);
        SA_STORE_PACKED_BYTES(p1, dst, 8);
        MMI_OP3V("ppacb", p2, p2, p2);
        MMI_OP3V("paddsh", p3, p3, clamp);
        MMI_OP3V("psubuh", p3, p3, clamp);
        MMI_OP3V("ppacb", p3, p3, p3);
        SA_STORE_PACKED_BYTES(p2, dst, 16);
        SA_STORE_PACKED_BYTES(p3, dst, 24);
        count--;
        dst += 32;
        src += 64;
    } while (count != 0);
}

#undef SA_STORE_PACKED_BYTES
