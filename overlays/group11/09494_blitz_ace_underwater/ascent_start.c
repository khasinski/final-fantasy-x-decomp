#include "common.h"

#include "shared/math/vector_ops.h"
#include "scene.h"

void blitz_ace_uw_ascend_start(void)
{
    float offset[4];
    BlitzAceWork *w = g_scene_work;

    copy_vec(&w->pathStart, &w->casterPosition);
    copy_vec(&w->pathEnd, &w->casterPosition);
    w->casterRotation.f[0] = -1.4137167f;
    offset[0] = 0.0f;
    offset[1] = -50.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(&w->casterRotation, &w->pathEnd, offset);
    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);
    w->pathFrames = 30;
}
