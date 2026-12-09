/* The inner-loop branch delay and the alignment after its back edge differ. */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[8];
    u32 vertex_offset;
    u8 pad0C[6];
    s16 vertex_count;
} Mesh;
typedef struct {
    Mesh *mesh;
    void *matrix;
    u8 pad08[8];
} Part;
typedef struct {
    u32 unk00;
    u16 count;
    u8 pad06[10];
    Part parts[1];
} Model;

extern void func_002B56D8(void *, void *, void *);

void func_01B02F68(Model *model, void *world, float *minimum, float *maximum)
{
    float transform[4][4];
    int remaining;
    Part *part;
    minimum[0] = minimum[1] = minimum[2] = 16777216.0f;
    maximum[0] = maximum[1] = maximum[2] = -16777216.0f;
    VU0_LQC2(16, 0, minimum);
    VU0_LQC2(17, 0, maximum);
    remaining = model->count;
    part = model->parts;
    for (; remaining > 0; remaining--, part++) {
        /* DEBT(REG): Keep mesh in $16 for the value part->mesh. */
        register Mesh *mesh __asm__("$16") = part->mesh;
        /* DEBT(REG): Keep vertex in $17 for the VU0_LQC2 operands. */
        register u8 *vertex __asm__("$17") = (u8 *)(mesh->vertex_offset + (u32)mesh);
        /* DEBT(REG): Keep n in $18 for the test (n <= 0) goto part_done;. */
        register int n __asm__("$18") = mesh->vertex_count;
        func_002B56D8(transform, world, part->matrix);
        /* DEBT(ORDER): Require mesh at this point to constrain instruction scheduling. */
        __asm__ volatile("" : : "r"(mesh));
        VU0_LQC2(28, 0, transform);
        VU0_LQC2(29, 16, transform);
        VU0_LQC2(30, 32, transform);
        VU0_LQC2(31, 48, transform);
    next_vertex:
        if (n <= 0) goto part_done;
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for n, -1. */
        MIPS_ADDI(n, -1);
        VU0_LQC2(24, 0, vertex);
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
        VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf0w");
        VU0_OP("vmini.xyz $vf16, $vf16, $vf24");
        VU0_OP("vmax.xyz $vf17, $vf17, $vf24");
        vertex += 16;
        goto next_vertex;
    part_done:
        /* DEBT(ORDER): Keep part, remaining live across this point with n available. */
        __asm__ volatile("" : "+r"(part), "+r"(remaining) : "r"(n));
    }
    VU0_SQC2(16, 0, minimum);
    VU0_SQC2(17, 0, maximum);
}
