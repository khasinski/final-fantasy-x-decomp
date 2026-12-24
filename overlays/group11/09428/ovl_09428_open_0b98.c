#define OPEN_RING_ANG_TBL g_sweep_angles
#define OPEN_RING_DIST g_breath_distance
#define OPEN_RING_VEL_Y g_breath_height_delta
#define OPEN_RING_FRAME g_breath_frame
#define OPEN_RING_DUR g_breath_travel_frames
#define OPEN_RING_START_FN aqua_breath_mouth_mist_bone73_seq
#define OPEN_RING_NEXT_FN aqua_breath_trail_hit_check_r5_seq
#define OPEN_RING_PARTICLE_FN rcef_spark_trail_parent_task_thunk
#define OPEN_RING_TRAIL_FN rcef_kick_par_fade_in_task
#define OPEN_RING_SPAWN_FN aqua_breath_ring_particle_spawn
#define OPEN_RING_V0_X -4.0f
#define OPEN_RING_BONE 0x4A
#define OPEN_RING_USE_POS_P
#define OPEN_RING_CUSTOM_STEP
#define OPEN_RING_EXTRA_DECL void aqua_breath_sweep_back_seq(W3Task *task);
#include "../../open_ring_spawn.inc.c"

void aqua_breath_sweep_out_seq(W3Task *task)
{
    float pos[4];
    float vel[4];
    float ang;
    RcefObj *o;
    int i;

    ang = rcefLerp(1, g_sweep_angles[1], g_sweep_angles[2], (float)g_breath_frame / 25.0f);
    if (g_breath_frame == 0) {
        rcefMainCreateTask(&g_RcefMainCtx, aqua_breath_mouth_mist_bone73_seq);
    }
    o = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
    aqua_breath_ring_particle_spawn(o, ang, 0, 2);
    if ((g_breath_frame & 0xF) == 0) {
        VEC3_COPY(pos, o->pos);
        VEC3_COPY(vel, o->vel);
        o = rcefMainCreateTask(&g_RcefMainCtx, rcef_kick_par_fade_in_task);
        o->pos[0] = pos[0];
        o->pos[1] = pos[1];
        o->pos[2] = pos[2];

        o->pos[3] = 0.0f;
        o->vel[0] = vel[0];
        o->vel[1] = vel[1];
        o->vel[2] = vel[2];
        o->vel[3] = 0.0f;
    }
    for (i = 1; i < 2; i++) {
        RcefObj *ring_obj = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
        aqua_breath_ring_particle_spawn(ring_obj, ang, i, 2);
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
    float ang;
    RcefObj *o;
    int i;

    ang = rcefLerp(1, g_sweep_angles[2], g_sweep_angles[1], (float)g_breath_frame / 25.0f);
    if (g_breath_frame >= 25) {
        o = rcefMainCreateTask(&g_RcefMainCtx, aqua_breath_trail_hit_check_r5_seq);
    } else {
        o = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
    }
    aqua_breath_ring_particle_spawn(o, ang, 0, 2);
    if ((g_breath_frame & 0xF) == 0) {
        VEC3_COPY(pos, o->pos);
        VEC3_COPY(vel, o->vel);
        o = rcefMainCreateTask(&g_RcefMainCtx, rcef_kick_par_fade_in_task);
        o->pos[0] = pos[0];
        o->pos[1] = pos[1];
        o->pos[2] = pos[2];

        o->pos[3] = 0.0f;
        o->vel[0] = vel[0];
        o->vel[1] = vel[1];
        o->vel[2] = vel[2];
        o->vel[3] = 0.0f;
    }
    for (i = 1; i < 2; i++) {
        RcefObj *ring_obj = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
        aqua_breath_ring_particle_spawn(ring_obj, ang, i, 2);
    }
    g_breath_frame++;
    if (g_breath_frame >= 51) {
        task->flags |= RCEF_TASK_END;
    }
}
