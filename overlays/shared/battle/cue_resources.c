#include "common.h"

#include "resident_api.h"
#include "shared/battle/attack/swallow_scene_globals.h"
#include "ffx/oef2.h"

void opus_cue_oef2_tex_sound_shapes(void *a0)
{
    void **p1 = &g_sound_cue_0;
    void **p2 = &g_sound_cue_1;

    op_oef2_set2(a0);
    op_oef2_tex_clut_cue_multi(a0, 0, 1000, 256);
    op_oef2_sound_cue_multi(a0, 0, 1000, 256);
    *p1 = op_oef2_a_get(a0, OEF2_TABLE_SOUNDS, 0);
    *p2 = op_oef2_a_get(a0, OEF2_TABLE_SOUNDS, 1);
}
