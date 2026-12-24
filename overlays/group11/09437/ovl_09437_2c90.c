#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "scene.h"

void blitz_ace_track_ball_opt6_once(P8PObj *o)
{
    effect_target_get_opt_pos(1, 6, &o->trans);
    o->on_tick = 0;
}
