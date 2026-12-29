#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "breath_state.h"
#include "shared/draw/vu0_overlay.h"


extern void aqua_breath_task_end_seq(W3Task *);
extern void rcef_kick_par_fade_out_task(W3Task *);
extern void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);

void rcef_kick_par_fade_in_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    obj->rgba[2] = 1.0f;
    rcef_obj_set_scale(obj, 1.0f);
    obj->rgba[0] = 1.0f;
    obj->rgba[1] = 1.0f;
    obj->rgba[3] = 0.0f;
    obj->rgba_vel[3] = 1.0f / (float)(g_breath_travel_frames / 4);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 3);
    rcefTaskSetSeq(task, rcef_kick_par_fade_out_task);
    rcefTaskWait(task, g_breath_travel_frames / 4);
}

void rcef_kick_par_fade_out_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int dur = g_breath_travel_frames - (g_breath_travel_frames / 4);

    obj->rgba_vel[3] = -1.0f / (float)dur;
    rcefTaskSetSeq(task, aqua_breath_task_end_seq);
    rcefTaskWait(task, dur);
}

void rcef_spark_child_spawn_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float pos[4];
    float vel[4];
    float roll;
    float scale;
    RcefObj *parent;

    parent = (RcefObj *)task->frame[task->sp].count;
    OVL_COPY_VEC_NR(pos, parent->pos);
    vel[0] = RCEF_RANDOM() - 0.5f;
    vel[1] = RCEF_RANDOM() - 0.5f;
    vel[2] = RCEF_RANDOM() - 0.5f;
    roll = RCEF_RANDOM() * 360.0f;
    scale = RCEF_RANDOM() * 0.24f + 0.08f;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    rcef_obj_set_pos(obj, pos[0], pos[1], pos[2]);
    obj->vel[0] = vel[0];
    obj->vel[1] = vel[1];
    obj->vel[2] = vel[2];
    obj->vel[3] = 0.0f;
    rcef_obj_set_rot(obj, 0.0f, 0.0f, roll);
    rcef_obj_set_scale(obj, scale);
    obj->rgba[3] = g_breath_alpha;
    obj->rgba_vel[0] = 0.0f;
    obj->rgba_vel[1] = 0.0f;
    obj->rgba_vel[2] = 0.0f;
    obj->rgba_vel[3] = -0.05f;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 1);
    rcefTaskSetSeq(task, aqua_breath_task_end_seq);
    rcefTaskWait(task, 20);
}
