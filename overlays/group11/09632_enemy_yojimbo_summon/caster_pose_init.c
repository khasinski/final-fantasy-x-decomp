#include "common.h"
#include "scene_work.h"
#include "vu0.h"

static inline void copy_vec(float *src, float *dst)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern int g_gate_motion_seq_done;
extern int g_caster_motion_seq_done;

extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_org_mtx(int, float (*)[4]);
extern void effect_target_make_scale_rot_mtx(int, float (*)[4], float *);
extern void effect_target_set_visible_appear(int, int);
extern void effect_target_set_visible(int, int);

void dark_yojimbo_summon_init_state(void)
{
    float pos[4];
    float rot[4];
    YojimboScene *scene = g_scene_work;

    effect_target_get_pos(-1, pos, 0);
    copy_vec(pos, scene->origin);

    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(-1);
    {
        float *dst = scene->casterRotation;
        rot[2] = 0.0f;
        rot[3] = 0.0f;
        copy_vec(rot, dst);
        copy_vec(pos, scene->casterPosition);

        effect_target_set_org_mtx(-1, scene->casterMatrix);
        effect_target_make_scale_rot_mtx(-1, scene->casterMatrix, rot);
    }

    copy_vec(scene->casterPosition, scene->casterMatrix[3]);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);

    scene->finished = 0;
    scene->yaw = rot[1];
    scene->unkE04 = 0.0f;
    scene->petalsTask = 0;
    g_caster_motion_seq_done = 1;
    g_gate_motion_seq_done = 1;
}
