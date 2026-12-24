#include "rcef_overlay.h"
#include "externs.h"
#include "vu0_overlay.h"


extern void aqua_breath_task_end_seq(W3Task *);
extern void rcef_kick_par_fade_out_task(W3Task *);
extern void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);

void rcef_kick_par_fade_in_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->rgba[2] = 1.0f;
    o->scale[0] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[2] = 1.0f;
    o->scale[3] = 0.0f;
    o->rgba[0] = 1.0f;
    o->rgba[1] = 1.0f;
    o->rgba[3] = 0.0f;
    o->rgba_vel[3] = 1.0f / (float)(g_breath_travel_frames / 4);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 3);
    rcefTaskSetSeq(t, rcef_kick_par_fade_out_task);
    rcefTaskWait(t, g_breath_travel_frames / 4);
}

void rcef_kick_par_fade_out_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int dur = g_breath_travel_frames - (g_breath_travel_frames / 4);

    o->rgba_vel[3] = -1.0f / (float)dur;
    rcefTaskSetSeq(t, aqua_breath_task_end_seq);
    rcefTaskWait(t, dur);
}

void rcef_spark_child_spawn_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float pos[4];
    float vel[4];
    float rotz;
    float sc;
    RcefObj *parent;

    parent = (RcefObj *)t->frame[t->sp].count;
    OVL_COPY_VEC_NR(pos, parent->pos);
    vel[0] = (float)rand() * 4.6566128730773926e-10f - 0.5f;
    vel[1] = (float)rand() * 4.6566128730773926e-10f - 0.5f;
    vel[2] = (float)rand() * 4.6566128730773926e-10f - 0.5f;
    rotz = (float)rand() * 4.6566128730773926e-10f * 360.0f;
    sc = (float)rand() * 4.6566128730773926e-10f * 0.24f + 0.08f;
    o->flagsBC |= 0x4000;
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0;
    o->vel[0] = vel[0];
    o->vel[1] = vel[1];
    o->vel[2] = vel[2];
    o->vel[3] = 0.0f;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = rotz;
    o->rot[3] = 0;
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[2] = sc;
    o->scale[3] = 0.0f;
    o->rgba[3] = g_breath_alpha;
    o->rgba_vel[0] = 0.0f;
    o->rgba_vel[1] = 0.0f;
    o->rgba_vel[2] = 0.0f;
    o->rgba_vel[3] = -0.05f;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 1);
    rcefTaskSetSeq(t, aqua_breath_task_end_seq);
    rcefTaskWait(t, 20);
}
