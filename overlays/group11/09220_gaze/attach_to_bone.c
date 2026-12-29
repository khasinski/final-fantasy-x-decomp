#include "shared/battle/effect_api.h"
/* 09220 context callback wrapper (20 B). */


void gaze_attach_bone52_cb(char *ctx)
{
    effect_target_get_bone_pos(-1, 52, 0, ctx + 0xD0);
}
