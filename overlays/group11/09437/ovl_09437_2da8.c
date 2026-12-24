#include "common.h"
#include "vu0.h"
#include "scene.h"

extern void blitz_ace_ball_trail_track(P8PObj *);
extern void vec3_dir_to_pitch_yaw(float *, void *, void *);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void blitz_ace_ball_shot_init(void)
{
    float pos[4];
    float ang[4];
    float offset[4];
    BlitzAceWork *w = g_scene_work;
    P8PObj *trail;

    particle_mgr_free(&g_particle_mgr, &w->particles[5]);
    if (effect_target_is_flying(0) == 0) {
        effect_target_get_pos(0, pos, 6);
        pos[1] -= 0.5f;
    } else {
        effect_target_get_pos(0, pos, 4);
    }

    copy_vec(w->pathEnd.f, pos);
    pos[1] = w->casterPosition.f[1];
    ang[0] = 0.0f;
    ang[1] = w->yaw;
    ang[2] = 0.0f;
    ang[3] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = -25.0f;
    offset[2] = 80.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(ang, pos, offset);

    copy_vec(w->pathStart.f, pos);
    w->ballRotation.f[0] = 0.0f;
    w->ballRotation.f[1] = w->yaw;
    w->ballRotation.f[2] = 0.0f;
    w->ballRotation.f[3] = 0.0f;
    effect_target_make_scale_rot_mtx(1, &w->ballMatrix, &w->ballRotation);

    copy_vec(w->ballMatrix.r[3].f, pos);
    copy_vec(w->ballPosition.f, pos);
    effect_target_set_org_mtx(1, &w->ballMatrix);

    trail = &w->particles[1];
    particle_mgr_start(&g_particle_mgr, trail, 1, 0, 0, 0, 0.04f);
    vec3_dir_to_pitch_yaw(ang, w->pathStart.f, w->pathEnd.f);

    trail->rot.f[0] = ang[0];
    trail->rot.f[1] = ang[1];
    trail->on_tick = blitz_ace_ball_trail_track;
    copy_vec(w->shotRotation.f, ang);

    w->ballFrames = 12;
    w->sparkDelay = 1;
}
