#define AQUA_BREATH_MOUTH_BONE 0x4A
#define AQUA_BREATH_MOUTH_X -4.0f
#include "shared/aqua_breath_ring.inc.c"

extern void aqua_breath_mouth_mist_bone73_seq(W3Task *task);
extern void aqua_breath_trail_hit_check_r5_seq(W3Task *task);
void aqua_breath_sweep_back_seq(W3Task *task);

void aqua_breath_sweep_out_seq(W3Task *task)
{
    float pos[4];
    float vel[4];
    float angle;
    RcefObj *obj;
    int i;

    angle = rcefLerp(1, g_sweep_angles[1], g_sweep_angles[2], (float)g_breath_frame / 25.0f);
    if (g_breath_frame == 0) {
        rcefMainCreateTask(&g_RcefMainCtx, aqua_breath_mouth_mist_bone73_seq);
    }
    obj = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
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
    if (g_breath_frame >= 26) {
        g_breath_frame = 0;
        rcefTaskSetSeq(task, aqua_breath_sweep_back_seq);
    }
}

void aqua_breath_sweep_back_seq(W3Task *task)
{
    float pos[4];
    float vel[4];
    float angle;
    RcefObj *obj;
    int i;

    angle = rcefLerp(1, g_sweep_angles[2], g_sweep_angles[1], (float)g_breath_frame / 25.0f);
    if (g_breath_frame >= 25) {
        obj = rcefMainCreateTask(&g_RcefMainCtx, aqua_breath_trail_hit_check_r5_seq);
    } else {
        obj = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
    }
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
    if (g_breath_frame >= 51) {
        task->flags |= RCEF_TASK_END;
    }
}
