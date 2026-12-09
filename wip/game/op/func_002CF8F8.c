/* WIP fragment for src/game/op/op_2CEFF0.c.
 * Exact in op_2CEFF0.c. The signed divide pseudo-instruction expands into trap branches. Table lookup and integer operations still use inline assembly.
 */
/* Normalise each coordinate remainder by its texture extent in 4.12 fixed point.
 * The EE division sequence traps on zero divisors and signed overflow. */
#define TEXCOORD_DIV(q, n, d) \
    /* DEBT(FAKE): Handwritten template uses div to control the emitted instructions. */ \
    __asm__ volatile("div %0, %1, %2" : "=r"(q) : "r"(n), "r"(d) : "hi", "lo")

#define TEXCOORD_FRACTION(out, coord, extent, tmp) do { \
    tmp = (u64)(extent) << 16; \
    coord = (u64)(coord) << 16; \
    /* DEBT(FAKE): TEXCOORD_DIV supplies the handwritten div sequence at this use. */ \
    TEXCOORD_DIV(coord, coord, tmp); \
    /* DEBT(FAKE): Handwritten template uses mfhi to control the emitted instructions. */ \
    __asm__ volatile("mfhi %0" : "=r"(tmp)); \
    tmp >>= 4; \
    /* DEBT(FAKE): TEXCOORD_DIV supplies the handwritten div sequence at this use. */ \
    TEXCOORD_DIV(tmp, tmp, extent); \
    /* DEBT(FAKE): Handwritten template uses mflo to control the emitted instructions. */ \
    __asm__ volatile("mflo %0" : "=r"(out)); \
} while (0)

u64 func_002CF8F8(u64 tex0, int x, int y)
{
    /* DEBT(REG): Keep the lookup table pointer in $7 for indexed reads. */
    register int *table __asm__("$7");
    /* DEBT(REG): Keep texture in $10 for the assignment from tex0. */
    register u64 texture __asm__("$10");
    /* DEBT(REG): Keep sx in $9 for the assignment from x. */
    register s64 sx __asm__("$9");
    /* DEBT(REG): Keep sy in $8 for the assignment from y. */
    register s64 sy __asm__("$8");
    /* DEBT(REG): Keep work in $2 for the assignment from texture. */
    register s64 work __asm__("$2");
    /* DEBT(REG): Keep width in $3 for the assignment from work & 0x3c. */
    register s64 width __asm__("$3");
    /* DEBT(REG): Keep height in $4 for the assignment from work & 0x3c. */
    register s64 height __asm__("$4");
    /* DEBT(REG): Keep tmp in $5 for the TEXCOORD_FRACTION operands. */
    register s64 tmp __asm__("$5");
    /* DEBT(REG): Keep fx in $6 for the TEXCOORD_FRACTION operands. */
    register s64 fx __asm__("$6");

    /* DEBT(FAKE): Handwritten template uses lui to control the emitted instructions. */
    __asm__ volatile("lui %0, %%hi(D_003F3900)" : "=r"(table));
    texture = tex0;
    sx = x;
    sy = y;
    /* DEBT(FAKE): Handwritten template uses addiu to control the emitted instructions. */
    __asm__ volatile("addiu %0, %0, %%lo(D_003F3900)" : "+r"(table));
    work = texture;
    /* DEBT(ORDER): Keep work live across this point. */
    __asm__ volatile("" : "+r"(work));
    work >>= 24;
    width = work & 0x3c;
    work >>= 4;
    height = work & 0x3c;
    /* DEBT(FAKE): Handwritten template uses add to control the emitted instructions. */
    __asm__ volatile("add %0, %0, %1" : "+r"(width) : "r"(table));
    /* DEBT(FAKE): Handwritten template uses add to control the emitted instructions. */
    __asm__ volatile("add %0, %0, %1" : "+r"(height) : "r"(table));
    /* DEBT(FAKE): Handwritten template uses lw to control the emitted instructions. */
    __asm__ volatile("lw %0, 0(%0)" : "+r"(width));
    /* DEBT(FAKE): Handwritten template uses lw to control the emitted instructions. */
    __asm__ volatile("lw %0, 0(%0)" : "+r"(height));
    /* DEBT(FAKE): TEXCOORD_FRACTION supplies the handwritten mflo sequence at this use. */
    TEXCOORD_FRACTION(fx, sx, width, tmp);
    /* DEBT(FAKE): TEXCOORD_FRACTION supplies the handwritten mflo sequence at this use. */
    TEXCOORD_FRACTION(tmp, sy, height, tmp);
    work = 0x1000;
    __asm__ volatile("pextlw %0, %1, %0" : "+r"(fx) : "r"(work));
    __asm__ volatile("pextlw %0, $0, %0" : "+r"(tmp));
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(work) : "r"(tmp), "r"(fx));
    VU0_QMTC2_NI(31, work);
    VU0_OP("vitof12.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(work, 31);
    /* DEBT(FAKE): Handwritten template uses nop to control the emitted instructions. */
    __asm__ volatile("nop");
    return work;
}

#undef TEXCOORD_FRACTION
#undef TEXCOORD_DIV
