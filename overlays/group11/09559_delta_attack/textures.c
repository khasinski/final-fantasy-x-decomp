/* Overlay 09559: rank 672 resource table init (0x01B045B0..0x01B04610). */
#include "common.h"

#include "shared/battle/resident_api.h"
extern u8 g_init_texture_oef2_heap_buf[];
extern u8 g_init_texture_oef2_data[];

void scene_cue_dual_oef2_textures(void) {
    u8 *p;
    p = g_init_texture_oef2_heap_buf;
    op_oef2_set2(p);
    op_oef2_tex_clut_cue_multi(p, 0, 10, 256);
    p = g_init_texture_oef2_data;
    op_oef2_set2(p);
    op_oef2_tex_clut_cue_multi(p, 0, 10, 256);
}
