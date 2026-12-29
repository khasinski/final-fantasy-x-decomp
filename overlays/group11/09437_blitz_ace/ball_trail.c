#include "common.h"

#include "shared/math/vector_ops.h"
#include "blitz_ace_scene.h"

void blitz_ace_ball_trail_track(P8PObj *o)
{
    copy_vec(&o->trans, &g_scene_work->ballPosition);
}
