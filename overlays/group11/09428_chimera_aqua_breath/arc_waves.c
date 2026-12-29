#include "aqua_breath.h"

extern void rcef_spark_trail_hit_check_task(W3Task *task);

void rcef_arc_wave_emitter_task(W3Task *task)
{
    float pos[4];
    float vel[4];
    float angle;
    RcefObj *obj;
    int i;

    angle = rcefLerp(1, g_sweep_angles[1], g_sweep_angles[2], (float)g_breath_frame / 38.0f);
    obj = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_hit_check_task);
    aqua_breath_ring_particle_spawn(obj, angle, 0, 2);
    if ((g_breath_frame & 0xF) == 0) {
        RC_VEC4_COPY(pos, obj->pos);
        RC_VEC4_COPY(vel, obj->vel);
        obj = rcefMainCreateTask(&g_RcefMainCtx, rcef_kick_par_fade_in_task);
        obj->pos[0] = pos[0];
        obj->pos[1] = pos[1];
        obj->pos[2] = pos[2];
        obj->pos[3] = 0.0f;
        obj->vel[0] = vel[0];
        obj->vel[1] = vel[1];
        obj->vel[2] = vel[2];
        obj->vel[3] = 0.0f;
    }
    for (i = 1; i < 2; i++) {
        RcefObj *ring = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
        aqua_breath_ring_particle_spawn(ring, angle, i, 2);
    }
    g_breath_frame++;
    if (g_breath_frame >= 39) {
        task->flags |= RCEF_TASK_END;
    }
}
