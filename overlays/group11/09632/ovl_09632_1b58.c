#include "externs.h"
#include "vu0.h"

static inline void copy_vec(float *src, float *dst)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern int g_gate_motion_seq_done;
extern int g_caster_motion_seq_done;

extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_org_mtx(int, P8Mtx *);
extern void effect_target_make_scale_rot_mtx(int, P8Mtx *, float *);
extern void effect_target_set_visible_appear(int, int);

void dark_yojimbo_summon_init_state(void)
{
    float v0[4];
    float v1[4];
    DarkYojimboWork *s = g_scene_work;

    effect_target_get_pos(-1, v0, 0);
    copy_vec(v0, s->origin.f);

    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(-1);
    {
        float *dst = s->casterRotation.f;
        v1[2] = 0.0f;
        v1[3] = 0.0f;
        copy_vec(v1, dst);
        copy_vec(v0, s->casterPosition.f);

        effect_target_set_org_mtx(-1, &s->casterMatrix);
        effect_target_make_scale_rot_mtx(-1, &s->casterMatrix, v1);
    }

    copy_vec(s->casterPosition.f, s->casterMatrix.r[3].f);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);

    s->finished = 0;
    s->yaw = v1[1];
    s->taskE04 = 0;
    s->petalsTask = 0;
    g_caster_motion_seq_done = 1;
    g_gate_motion_seq_done = 1;
}
