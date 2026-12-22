#include "common.h"
#include "ffx/types.h"
#include "ffx/mdc_model.h"
#include "vu0.h"

/* Bounding-box helper linked into every p1 effect overlay: a byte-identical copy of resident op_md_list_bounds
 * (src/game/op/op_2B6B50.c). Keep the two in step. */

void op_mul_m(void *dst, void *a, void *b);

/* Transforms every vertex of every mesh of model and grows the box [min, max] (xyz) around them. */
void opus_md_list_bounds(MdcHdr *model, void *view, float *min, float *max)
{
    float m[4][4];
    register OmdH *mesh __asm__("$16"); /* DEBT(REG): hold the OMD base while resolving the vertex table. */
    register Vec4 *v __asm__("$17"); /* DEBT(REG): preserve the vertex cursor across the matrix call. */
    int k;
    register MdcModelEntry *part __asm__("$19"); /* DEBT(REG): retain the entry across matrix calls. */
    int n;

    min[2] = 16777216.0f;
    min[1] = 16777216.0f;
    min[0] = 16777216.0f;
    max[2] = -16777216.0f;
    max[1] = -16777216.0f;
    max[0] = -16777216.0f;
    __asm__ volatile("lqc2     $vf16, 0(%0)\n"
                     "lqc2     $vf17, 0(%1)"
                     :
                     : "r"(min), "r"(max)
                     : "memory");
    n = model->count;
    part = model->entries;
    if (n <= 0)
        goto end; /* DEBT(GOTO): preserve ee-gcc CFG */
next:
    mesh = (OmdH *)part->pkt;
    k = mesh->vc;
    v = (Vec4 *)(mesh->va + (sptr)mesh);
    op_mul_m(m, view, part->mat);
    __asm__ volatile("lqc2     $vf28, 0x0(%0)\n"
                     "lqc2     $vf29, 0x10(%0)\n"
                     "lqc2     $vf30, 0x20(%0)\n"
                     "lqc2     $vf31, 0x30(%0)"
                     :
                     : "r"(m)
                     : "memory");
loop:
    /* DEBT(FAKE): directives only. The original loop test was assembled in noreorder mode with the trapping
     * decrement in the delay slot of the blez; gcc never puts an asm statement in a delay slot. */
    __asm__ volatile(".set noreorder");
    if (k <= 0)
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
    __asm__ volatile("addi %0, %0, -1" : "+r"(k));
    __asm__ volatile(".set reorder");
    __asm__ volatile("lqc2     $vf24, 0(%0)\n"
                     "vmulax.xyzw ACC, $vf28, $vf24x\n"
                     "vmadday.xyzw ACC, $vf29, $vf24y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf24z\n"
                     "vmaddw.xyzw $vf24, $vf31, $vf0w\n"
                     "vmini.xyz $vf16, $vf16, $vf24\n"
                     "vmax.xyz $vf17, $vf17, $vf24"
                     :
                     : "r"(v)
                     : "memory");
    v++;
    goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    /* DEBT(FAKE): an empty loop; its loop note gives the label below the 8-byte loop alignment (the nop before it). */
    do {
    } while (0);
done:
    __asm__ volatile("" : "+r"(n)); /* DEBT(ORDER): count down after the inner loop, not in its exit delay slot. */
    n--;
    part++;
    if (n > 0)
        goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
end:
    __asm__ volatile("sqc2     $vf16, 0(%0)\n"
                     "sqc2     $vf17, 0(%1)"
                     :
                     : "r"(min), "r"(max)
                     : "memory");
}
