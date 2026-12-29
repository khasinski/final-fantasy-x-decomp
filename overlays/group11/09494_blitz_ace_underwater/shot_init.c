#include "common.h"

#include "shared/math/vector_ops.h"
#include "scene.h"

extern void blitz_ace_ball_trail_track(P8PObj *);
extern void vec3_dir_to_pitch_yaw(float *, void *, void *);

void blitz_ace_ball_shot_init(void)
{
    float position[4];
    float rotation[4];
    float offset[4];
    BlitzAceWork *w = g_scene_work;
    P8PObj *trail;

    particle_mgr_free(&g_particle_mgr, &w->particles[5]);
    effect_target_get_pos(0, position, 4);
    copy_vec(&w->pathEnd, position);
    position[1] = w->casterPosition.f[1];
    rotation[0] = 0.0f;
    rotation[1] = w->yaw;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = -25.0f;
    offset[2] = 80.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rotation, position, offset);
    copy_vec(&w->pathStart, position);
    w->ballRotation.f[0] = 0.0f;
    w->ballRotation.f[1] = w->yaw;
    w->ballRotation.f[2] = 0.0f;
    w->ballRotation.f[3] = 0.0f;
    effect_target_make_scale_rot_mtx(1, &w->ballMatrix, &w->ballRotation);
    copy_vec(&w->ballMatrix.r[3], position);
    copy_vec(&w->ballPosition, position);
    effect_target_set_org_mtx(1, &w->ballMatrix);
    trail = &w->particles[1];
    particle_mgr_start(&g_particle_mgr, trail, 1, 0.04f, 0, 0, 0);
    vec3_dir_to_pitch_yaw(rotation, &w->pathStart, &w->pathEnd);
    trail->rot.f[0] = rotation[0];
    trail->rot.f[1] = rotation[1];
    trail->on_tick = blitz_ace_ball_trail_track;
    copy_vec(&w->shotRotation, rotation);
    w->pathFrames = 12;
    w->sparkDelay = 1;
}
