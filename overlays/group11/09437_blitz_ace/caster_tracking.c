#include "common.h"
#include "shared/blitz_ace_scene.h"

void blitz_ace_track_caster_opt8_once(P8PObj *o)
{
    effect_target_get_opt_pos(-1, 8, &o->trans);
    o->on_tick = 0;
}
