#include "common.h"

#include "ovl_resident.h"
#include "externs.h"

void opus_cue_oef2_tex_sound_shapes(void *a0)
{
    void **p1 = &D_01B012C4;
    void **p2 = &D_01B012C8;

    op_oef2_set2(a0);
    op_oef2_tex_clut_cue_multi(a0, 0, 1000, 256);
    op_oef2_sound_cue_multi(a0, 0, 1000, 256);
    *p1 = op_oef2_a_get(a0, 6, 0);
    *p2 = op_oef2_a_get(a0, 6, 1);
}
