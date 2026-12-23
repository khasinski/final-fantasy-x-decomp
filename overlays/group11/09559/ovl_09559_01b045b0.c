/* Overlay 09559: rank 672 resource table init (0x01B045B0..0x01B04610). */
#include "common.h"

#include "ovl_resident.h"
extern u8 D_01D189F0[];
extern u8 D_01CCF360[];

void scene_cue_dual_oef2_textures(void) {
    u8 *p;
    p = D_01D189F0;
    op_oef2_set2(p);
    op_oef2_tex_clut_cue_multi(p, 0, 10, 256);
    p = D_01CCF360;
    op_oef2_set2(p);
    op_oef2_tex_clut_cue_multi(p, 0, 10, 256);
}
