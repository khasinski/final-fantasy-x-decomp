#include "rcef_overlay.h"
void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
void aqua_breath_sustain_m179_60f_seq(W3Task *);
void aqua_breath_target_splash_seq(W3Task *);
void aqua_breath_target_hit_wait_seq(W3Task *);
void aqua_breath_sweep_out_seq(W3Task *);
void aqua_breath_task_end_seq(W3Task *);
void aqua_breath_mouth_mist_fade_seq(W3Task *);

void aqua_breath_mouth_mist_bone73_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 73);
    rcefObjSetMode(o, 0x100);
    o->pos[0] = 3.5f;
    o->pos[1] = 0.5f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = -90.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.2f;
    o->scale[1] = 0.2f;
    o->scale[2] = 0.2f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, aqua_breath_mouth_mist_fade_seq);
    rcefTaskWait(t, 70);
}

void aqua_breath_mouth_mist_fade_seq(W3Task *t)
{
    ((RcefObj *)t)->rgba_vel[3] = -0.1f;
    rcefTaskSetSeq(t, aqua_breath_task_end_seq);
    rcefTaskWait(t, 10);
}
