#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"

void blitz_ace_ball_unbind(void)
{
    Ch_BindToElem(effect_target_get_handle(1), 0, 0);
}

void blitz_ace_speedlines_stop(void)
{
    particle_mgr_free(&g_particle_mgr, &g_scene_work->particles[7]);
}
