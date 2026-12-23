/* EE Battle-Effect Overlay: group 0x11, file 09357
 * .text: 0x01B00768..0x01B01040 (18 functions, 2264B).
 */
#include "rcef_overlay.h"

extern float rcefLerp(int, float, float, float);
extern void func_01B00558(W3Task *t);

extern int D_01B00518[];
extern u8 D_01B00520[];
extern int D_01B01108;
extern int D_01B0110C;
extern int D_01B01110;
extern float D_01B01118[4];
extern float D_01B0111C;
extern float D_01B01124;
extern int D_01B01128;
extern int D_01B0112C;
extern u8 D_01B01130[];

void flamethrower_start_seq(W3Task *t);
void flamethrower_reset_wait_se_seq(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void flamethrower_stream1_init_seq(RcefObj *o);
void flamethrower_stream1_kick_seq(RcefObj *o);
void flamethrower_stream1_sweep_fwd_seq(RcefObj *o);
void flamethrower_stream1_sweep_back_seq(RcefObj *o);
void flamethrower_stream2_init_seq(RcefObj *o);
void flamethrower_stream2_kick_seq(RcefObj *o);
void flamethrower_stream2_sweep_fwd_seq(RcefObj *o);
void flamethrower_stream2_sweep_back_seq(RcefObj *o);
void flamethrower_hits_delay_seq(W3Task *t);
void flamethrower_hit1_seq(W3Task *t);
void flamethrower_hit2_seq(W3Task *t);
void flamethrower_hit3_seq(W3Task *t);
void flamethrower_target_hit_seq(RcefObj *o);

void flamethrower_wait_ready_seq(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, flamethrower_start_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void flamethrower_start_seq(W3Task *t)
{
    int caster = D_00313CB0.caster;
    rcefSetMotion(caster, 0xB2);
    rcefMainCreateTask(&D_00313CB0, flamethrower_stream1_init_seq);
    rcefMainCreateTask(&D_00313CB0, flamethrower_stream2_init_seq);
    rcefMainCreateTask(&D_00313CB0, flamethrower_hits_delay_seq);
    rcefTaskSetSeq(t, flamethrower_reset_wait_se_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void flamethrower_reset_wait_se_seq(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitSoundCueSeq);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

void flamethrower_stream1_init_seq(RcefObj *o)
{
    rcefObjAttachChr(o, D_00313CB0.caster, 69);
    rcefObjSetMode(o, 0x140);
    o->pos[0] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -5.0f;
    o->pos[3] = 0;
    o->scale[0] = -0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = D_01B01124;
    o->scale[3] = 0.0f;
    rcefTaskSetSeq(&o->task, flamethrower_stream1_kick_seq);
    rcefTaskWait(&o->task, 20);
}

void flamethrower_stream1_kick_seq(RcefObj *o)
{
    rcefPlaySe(0);
    rcefPlaySeIfCueIdle(1);
    *(float *)&o->rot[0] = 0.0f;
    o->rot[1] = D_01B0111C;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    D_01B01128 = 0;
    rcefTaskSetSeq(&o->task, flamethrower_stream1_sweep_fwd_seq);
    rcefTaskWait(&o->task, 10);
}

void flamethrower_stream1_sweep_fwd_seq(RcefObj *o)
{
    float v = rcefLerp(1, D_01B01118[1], D_01B01118[2], (float)D_01B01128 / 60.0f);
    int c = *(int *)&D_01B01128 + 1;
    o->rot[1] = v;
    o->rot[0] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0.0f;
    D_01B01128 = c;
    if (c >= 60) {
        D_01B01128 = 0;
        rcefTaskSetSeq(&o->task, flamethrower_stream1_sweep_back_seq);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void flamethrower_stream1_sweep_back_seq(RcefObj *o)
{
    float v = rcefLerp(1, D_01B01118[2], D_01B01118[1], (float)D_01B01128 / 60.0f);
    D_01B01128++;
    o->rot[0] = 0.0f;
    o->rot[1] = v;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    if (D_01B01128 >= 60) {
        rcefTaskSetSeq(&o->task, rcef_seq_task_finish);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void flamethrower_stream2_init_seq(RcefObj *o)
{
    rcefObjAttachChr(o, D_00313CB0.caster, 69);
    rcefObjSetMode(o, 0x140);
    o->pos[0] = 0.0f;
    o->pos[1] = 8.5f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = D_01B01124;
    o->scale[3] = 0.0f;
    rcefTaskSetSeq(&o->task, flamethrower_stream2_kick_seq);
    rcefTaskWait(&o->task, 20);
}

void flamethrower_stream2_kick_seq(RcefObj *o)
{
    *(float *)&o->rot[0] = 0.0f;
    o->rot[1] = D_01B0111C;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    D_01B0112C = 0;
    rcefTaskSetSeq(&o->task, flamethrower_stream2_sweep_fwd_seq);
}

void flamethrower_stream2_sweep_fwd_seq(RcefObj *o)
{
    float v = rcefLerp(1, D_01B01118[1], D_01B01118[2], (float)D_01B0112C / 60.0f);
    int c = *(int *)&D_01B0112C + 1;
    o->rot[1] = v;
    o->rot[0] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0.0f;
    D_01B0112C = c;
    if (c >= 60) {
        D_01B0112C = 0;
        rcefTaskSetSeq(&o->task, flamethrower_stream2_sweep_back_seq);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void flamethrower_stream2_sweep_back_seq(RcefObj *o)
{
    float v = rcefLerp(1, D_01B01118[2], D_01B01118[1], (float)D_01B0112C / 60.0f);
    D_01B0112C++;
    o->rot[0] = 0.0f;
    o->rot[1] = v;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    if (D_01B0112C >= 60) {
        rcefTaskSetSeq(&o->task, rcef_seq_task_finish);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void flamethrower_hits_delay_seq(W3Task *t)
{
    rcefTaskSetSeq(t, flamethrower_hit1_seq);
    rcefTaskWait(t, 30);
}

void flamethrower_hit1_seq(W3Task *t)
{
    W3Task *child = RcefStartTask(&D_00313CB0, flamethrower_target_hit_seq);
    child->frame[child->sp].count = D_01B0110C;
    rcefTaskSetSeq(t, flamethrower_hit2_seq);
    rcefTaskWait(t, 25);
}

void flamethrower_hit2_seq(W3Task *t)
{
    W3Task *child = RcefStartTask(&D_00313CB0, flamethrower_target_hit_seq);
    child->frame[child->sp].count = D_01B01108;
    rcefTaskSetSeq(t, flamethrower_hit3_seq);
    rcefTaskWait(t, 20);
}

void flamethrower_hit3_seq(W3Task *t)
{
    W3Task *child = RcefStartTask(&D_00313CB0, flamethrower_target_hit_seq);
    child->frame[child->sp].count = D_01B01110;
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void flamethrower_target_hit_seq(RcefObj *o)
{
    int idx = o->task.frame[o->task.sp].count;
    int tgt = D_00313CB0.targets[idx];
    rcefObjAttachChrOpt(o, tgt, 6);
    rcefObjSetMode(o, 0x10);
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefSetDamage(tgt, 0);
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(&o->task, rcef_seq_task_finish);
    rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01130, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00518, (struct HeapMgr *)D_01B00520);
    rcefMainCreateTask(&D_00313CB0, func_01B00558);
    return 0;
}
