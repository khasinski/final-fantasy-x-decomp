#include "shared/battle/resident_api.h"
#include "shared/battle/attack/swallow_scene_globals.h"
/* Scale the effect direction and translate it to the target position. */

void swallow_eval_pull_pos(float *p, float scale)
{
    sceVu0ScaleVector(p, g_mouth_dir, scale);
    p[0] += g_swallow_pos[0];
    p[1] += g_swallow_pos[1] + g_target_half_height;
    p[2] += g_swallow_pos[2];
}
