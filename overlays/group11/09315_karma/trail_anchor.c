#include "haze.h"
#include "shared/battle/effect_api.h"


void karma_trail_anchor_bone24_cb(HazeParticle *particle)
{
    float v[4];

    v[0] = -2000.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    effect_target_get_bone_pos(-1, 0x18, v, particle->control[0].f);
}
