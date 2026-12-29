#include "shared/script/rcef/rcef_overlay.h"
#include "breath_state.h"


extern float g_sweep_angle_max;

extern void aqua_breath_ring_particle_spawn(RcefObj *, float, int, int);
extern void rcef_spark_trail_parent_task_thunk(W3Task *);
extern void rcef_spark_child_spawn_task(W3Task *);

void rcef_dual_ring_emitter_task(W3Task *task)
{
    int i;
    int n = 20;
    float a;
    float ang;

    a = (float)(n - g_breath_frame) / (float)n;
    g_breath_alpha = a;
    if (a < 0.0f) {
        g_breath_alpha = 0.0f;
    }
    ang = g_sweep_angle_max;
    for (i = 0; i < 2; i++) {
        RcefObj *o = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
        aqua_breath_ring_particle_spawn(o, ang, i, 2);
    }
    g_breath_frame++;
    if (g_breath_travel_frames + 20 < g_breath_frame) {
        task->flags |= RCEF_TASK_END;
    }
}

void rcef_spark_trail_parent_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float alpha;
    int cnt;

    alpha = g_breath_alpha * 0.4f;
    cnt = task->frame[task->sp].count;
    if ((rand() & 0xF) == 0) {
        W3Task *c = RcefStartTask(&g_RcefMainCtx, rcef_spark_child_spawn_task);
        c->frame[c->sp].count = (sptr)task;
    }
    cnt++;
    if (cnt >= g_breath_travel_frames) {
        task->flags |= RCEF_TASK_END;
    } else {
        if (g_breath_travel_frames - 5 < cnt) {
            alpha *= (float)(g_breath_travel_frames - cnt) / 5.0f;
        }
        task->frame[task->sp].count = cnt;
    }
    obj->rgba[3] = alpha;
}
