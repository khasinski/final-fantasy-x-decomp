/* WIP fragment for src/game/op/op_2B6B50.c.
 * The C-controlled vertex loop has the original size. The linked load segment
 * differs in five instructions at the loop entry and backedge.
 * The original tests the old count, executes trapping addi in the delay slot,
 * and jumps back unconditionally. EE GCC emits addiu for --vertices and
 * branches on the updated count. Using MIPS_ADDI reproduced the decrement
 * opcode but still changed its position and the branch layout. */
typedef struct {
    u8 pad00[8];
    u32 vertexOffset;
    u8 pad0C[6];
    s16 vertexCount;
} OpBoundsMesh;

/* Accumulate XYZ bounds in VU0 registers across all model entries. */
void func_002B7EA0(OpMdcHdr *model, void *transform, float *lo, float *hi)
{
    u_long128 matrix[4];
    /* DEBT(REG): Keep lower in $22 for the assignment from maxBound. */
    register float *lower __asm__("$22") = lo;
    /* DEBT(REG): Keep upper in $21 for the assignment from minBound. */
    register float *upper __asm__("$21") = hi;
    /* DEBT(REG): Keep parent in $23 for the func_002B56D8 operands. */
    register void *parent __asm__("$23") = transform;
    /* DEBT(REG): Keep count in $20 for the update count = model->count. */
    register int count __asm__("$20");
    /* DEBT(REG): Keep entry in $19 for the assignment from model->entries. */
    register OpMdcEntry *entry __asm__("$19");

    /* DEBT(REG): Keep maxBound in $f0 for the assignment to lower[2]. */
    register float maxBound __asm__("$f0") = 16777216.0f;
    /* DEBT(REG): Keep minBound in $f1 for the assignment to upper[2]. */
    register float minBound __asm__("$f1") = -16777216.0f;

    lower[2] = maxBound;
    lower[1] = maxBound;
    lower[0] = maxBound;
    upper[2] = minBound;
    upper[1] = minBound;
    upper[0] = minBound;
    VU0_LQC2(16, 0, lower);
    VU0_LQC2(17, 0, upper);
    count = model->count;
    entry = model->entries;
    for (; count > 0; count--, entry++) {
        /* DEBT(REG): Keep md in $16 for the value (const OpBoundsMesh *)entry->md. */
        register const OpBoundsMesh *md __asm__("$16") = (const OpBoundsMesh *)entry->md;
        /* DEBT(REG): Keep vertex in $17 for the VU0_LQC2 operands. */
        register u8 *vertex __asm__("$17") = (u8 *)(md->vertexOffset + (u32)md);
        /* DEBT(REG): Keep vertices in $18 for the test (; vertices > 0; --vertices). */
        register int vertices __asm__("$18") = md->vertexCount;
        func_002B56D8(matrix, parent, entry->mtx);
        VU0_LQC2(28, 0, matrix);
        VU0_LQC2(29, 0x10, matrix);
        VU0_LQC2(30, 0x20, matrix);
        VU0_LQC2(31, 0x30, matrix);
        for (; vertices > 0; --vertices) {
            VU0_LQC2(24, 0, vertex);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
            VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf0w");
            VU0_OP("vmini.xyz $vf16, $vf16, $vf24");
            VU0_OP("vmax.xyz $vf17, $vf17, $vf24");
            vertex += 16;
        }
    }
    VU0_SQC2(16, 0, lower);
    VU0_SQC2(17, 0, upper);
}
