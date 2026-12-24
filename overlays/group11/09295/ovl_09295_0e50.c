#include "motion_path.h"
#include "p8_types.h"
#include "vu0.h"
#include "ovl_resident.h"

extern int g_target_count;
extern MotionPath9295 g_target_paths[];
extern int g_ppp_packet_buf;
extern u8 g_particle_mgr[];
extern u16 g_caster_path_flags;
extern void effect_task_terminate_after_delay(P8Task *);

extern int particle_mgr_update(void *, int);
extern void effect_target_set_org_mtx(int, int);
extern void effect_target_set_visible(int, int);
extern float bezier_eval_cubic(float, float, float, float, float);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);

void thwack_launch_main_task(P8Task *task)
{
    int n;
    int ok;
    int i;
    int r;

    ok = 1;
    n = g_target_count;
    for (i = 0; i < n; i++) {
        if (((MotionPath9295 *)(i * sizeof(MotionPath9295) + (u8 *)g_target_paths))->done == 0) {
            ok = 0;
            break;
        }
    }
    r = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    if (r == 1 && (g_caster_path_flags & 0x8000) && ok == 1) {
        for (i = 0; i < n; i++) {
            effect_target_set_org_mtx(i, 0);
            effect_target_set_visible(i, 0);
        }
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void thwack_launch_path_task(P8Task *task)
{
    float pos[4];
    MotionPath9295 *e;
    float t;
    float *angp;
    float ang;

    e = task->arg.work;
    if (e->delay > 0) {
        e->delay--;
        return;
    }
    if (e->remaining > 0 && --e->remaining > 0) {
        e->progress += e->increment;
        t = e->progress;
    } else {
        t = 1.0f;
    }

    pos[0] = bezier_eval_cubic(e->control[0][0], e->control[1][0], e->control[2][0], e->control[3][0], t);
    pos[1] = bezier_eval_cubic(e->control[0][1], e->control[1][1], e->control[2][1], e->control[3][1], t);
    pos[2] = bezier_eval_cubic(e->control[0][2], e->control[1][2], e->control[2][2], e->control[3][2], t);
    sceVu0AddVector(pos, e->origin, pos);
    pos[3] = 1.0f;

    {
        float d = e->angularVelocity;
        angp = &e->rotation[0];
        ang = *angp + d;
        if (ang > 3.1415927f) {
            ang -= 6.2831855f;
        } else if (ang < -3.1415927f) {
            ang += 6.2831855f;
        }
        *angp = ang;
    }

    effect_target_make_scale_rot_mtx(e->target, e->transform, angp);
    MMI_COPY_VEC_A3(e->position, pos);

    if (effect_motion_seq_update(&e->motion) == 1 && e->remaining <= 0) {
        e->done = 1;
        effect_task_free(task);
    }
}
