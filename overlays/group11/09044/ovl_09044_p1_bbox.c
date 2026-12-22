#include "common.h"
#include "ffx/types.h"
#include "ffx/mdc_model.h"
#include "vu0.h"
#include "../../../src/game/op/op_vu0.h"

/* Bounding-box helper linked into every p1 effect overlay: a byte-identical copy of resident op_md_list_bounds
 * (src/game/op/op_2B6B50.c). Keep the two in step. */

void op_mul_m(void *dst, void *a, void *b);

/* Transforms every vertex of every mesh of model and grows the box [min, max] (xyz) around them. */
void opus_md_list_bounds(MdcHdr *model, void *view, float *min, float *max)
{
    float m[4][4];
    int n;
    MdcModelEntry *part;

    min[2] = 16777216.0f;
    min[1] = 16777216.0f;
    min[0] = 16777216.0f;
    max[2] = -16777216.0f;
    max[1] = -16777216.0f;
    max[0] = -16777216.0f;
    VU0_LQC2(16, 0, min);
    VU0_LQC2(17, 0, max);
    n = model->count;
    part = model->entries;
    for (; n > 0; n--, part++) {
        register OmdH *mesh __asm__("$16") = (OmdH *)part->pkt; /* DEBT(REG): retain mesh in s0 across the matrix call setup. */
        Vec4 *v = (Vec4 *)(mesh->va + (sptr)mesh);
        int k = mesh->vc;

        op_mul_m(m, view, part->mat);
        OP_MD_BBOX_TRANSFORM_VERTS(m, v, k);
    }
    VU0_SQC2(16, 0, min);
    VU0_SQC2(17, 0, max);
}
