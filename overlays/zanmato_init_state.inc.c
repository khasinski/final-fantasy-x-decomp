/* The state at the start of Yojimbo's Zanmato (09478, short form 09654). The includer defines ZanmatoScene. */
#include "vu0.h"

extern ZanmatoScene *g_state_ptr;
extern s32 g_caster_motion_seq_done;
extern s32 g_blade_motion_seq_done;

extern void effect_target_get_pos(s32, void *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_set_other_allies_visible(s32);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void zanmato_init_state(void)
{
    float casterPos[4];
    float casterAngles[4];
    ZanmatoScene *base = g_state_ptr;
    P8Vec *matrix;
    float *position;
    float *angles;

    effect_target_get_pos(-1, casterPos, 0);
    copy_vec(base->scene.origin.f, casterPos);

    casterAngles[0] = 0.0f;
    casterAngles[1] = effect_target_get_yaw(-1);
    {
        float *rotation = base->scene.poses[0].rotation.f;
        casterAngles[2] = 0.0f;
        casterAngles[3] = 0.0f;
        angles = casterAngles;
        copy_vec(rotation, angles);
    }
    position = base->scene.poses[0].position.f;
    copy_vec(position, casterPos);

    matrix = base->scene.transforms[0].r;
    effect_target_set_org_mtx(-1, matrix);
    effect_target_make_scale_rot_mtx(-1, matrix, angles);

    copy_vec(base->scene.transforms[0].r[3].f, position);
    base->scene.heading = casterAngles[1];

    effect_set_other_allies_visible(0);

    base->finished = 0;
    base->cleanedUp = 0;
    {
        s32 one = 1;
        g_caster_motion_seq_done = one;
        base->scene.reflectionTask = 0;
        base->scene.poseTask = 0;
        g_blade_motion_seq_done = one;
    }
}
