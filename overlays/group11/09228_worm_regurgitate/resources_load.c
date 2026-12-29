#include "common.h"
#include "ffx/oef2.h"

#include "shared/battle/resident_api.h"
extern void *g_sound_cue_0;
extern void *g_sound_cue_1;
extern void *g_sound_cue_2;
extern void *g_sound_cue_3;

void regurgitate_load_resources(void *res) {
    void **p0 = &g_sound_cue_0;
    void **p1 = &g_sound_cue_1;
    void **p2 = &g_sound_cue_2;
    void **p3 = &g_sound_cue_3;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 256);
    op_oef2_sound_cue_multi(res, 0, 1000, 256);
    *p0 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 0);
    *p1 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 1);
    *p2 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 2);
    *p3 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 3);
}
