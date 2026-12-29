#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"

void blitz_ace_track_ball_opt6_once(P8PObj *o)
{
    effect_target_get_opt_pos(1, 6, &o->trans);
    o->on_tick = 0;
}
