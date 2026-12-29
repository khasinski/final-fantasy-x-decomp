#include "common.h"

#include "resident_api.h"
#include "shared/battle/attack/swallow_scene_globals.h"
#include "ffx/oef2.h"

void opus_cue_oef2_tex_sound_shapes(void *res)
{
    void **cue0 = &g_sound_cue_0;
    void **cue1 = &g_sound_cue_1;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 256);
    op_oef2_sound_cue_multi(res, 0, 1000, 256);
    *cue0 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 0);
    *cue1 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 1);
}
