/* Effect 09357 (Flamethrower): scene as steps of the resident RCEF task system. Two flame particles attached to the
 * caster swing from the direction of the first target to that of the last one and back; their length follows the
 * distance to the farthest target. Meanwhile the first, the middle and the last target of the list get their hit
 * particle and their damage, one after another. */
/* EE Battle-Effect Overlay: group 0x11, file 09357
 * .text: 0x01B00768..0x01B01040 (18 functions, 2264B).
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_seq.h"

extern float rcefLerp(int, float, float, float);
extern void flamethrower_init_aim_seq(W3Task *t);

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[];
extern int g_middle_target_index;
extern int g_first_target_index;
extern int g_last_target_index;
extern float g_target_yaws_deg[4];
extern float g_first_target_yaw_deg;
extern float g_flame_length_scale;
extern int g_stream1_sweep_frame;
extern int g_stream2_sweep_frame;
extern u8 g_effect_oef2_packet[];

void flamethrower_start_seq(W3Task *t);
void flamethrower_reset_wait_se_seq(W3Task *t);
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
    int caster = g_RcefMainCtx.caster;
    rcefSetMotion(caster, 0xB2);
    rcefMainCreateTask(&g_RcefMainCtx, flamethrower_stream1_init_seq);
    rcefMainCreateTask(&g_RcefMainCtx, flamethrower_stream2_init_seq);
    rcefMainCreateTask(&g_RcefMainCtx, flamethrower_hits_delay_seq);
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
    t->flags |= RCEF_TASK_END;
}

void flamethrower_stream1_init_seq(RcefObj *o)
{
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 69);
    rcefObjSetMode(o, RCEF_OBJ_FOLLOW | RCEF_OBJ_WORLD_AXES);
    o->pos[0] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -5.0f;
    o->pos[3] = 0;
    o->scale[0] = -0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = g_flame_length_scale;
    o->scale[3] = 0.0f;
    rcefTaskSetSeq(&o->task, flamethrower_stream1_kick_seq);
    rcefTaskWait(&o->task, 20);
}

void flamethrower_stream1_kick_seq(RcefObj *o)
{
    rcefPlaySe(0);
    rcefPlaySeIfCueIdle(1);
    *(float *)&o->rot[0] = 0.0f;
    o->rot[1] = g_first_target_yaw_deg;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    g_stream1_sweep_frame = 0;
    rcefTaskSetSeq(&o->task, flamethrower_stream1_sweep_fwd_seq);
    rcefTaskWait(&o->task, 10);
}

void flamethrower_stream1_sweep_fwd_seq(RcefObj *o)
{
    float v = rcefLerp(1, g_target_yaws_deg[1], g_target_yaws_deg[2], (float)g_stream1_sweep_frame / 60.0f);
    int c = *(int *)&g_stream1_sweep_frame + 1;
    o->rot[1] = v;
    o->rot[0] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0.0f;
    g_stream1_sweep_frame = c;
    if (c >= 60) {
        g_stream1_sweep_frame = 0;
        rcefTaskSetSeq(&o->task, flamethrower_stream1_sweep_back_seq);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void flamethrower_stream1_sweep_back_seq(RcefObj *o)
{
    float v = rcefLerp(1, g_target_yaws_deg[2], g_target_yaws_deg[1], (float)g_stream1_sweep_frame / 60.0f);
    g_stream1_sweep_frame++;
    o->rot[0] = 0.0f;
    o->rot[1] = v;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    if (g_stream1_sweep_frame >= 60) {
        rcefTaskSetSeq(&o->task, rcef_seq_task_finish);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void flamethrower_stream2_init_seq(RcefObj *o)
{
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 69);
    rcefObjSetMode(o, RCEF_OBJ_FOLLOW | RCEF_OBJ_WORLD_AXES);
    o->pos[0] = 0.0f;
    o->pos[1] = 8.5f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = g_flame_length_scale;
    o->scale[3] = 0.0f;
    rcefTaskSetSeq(&o->task, flamethrower_stream2_kick_seq);
    rcefTaskWait(&o->task, 20);
}

void flamethrower_stream2_kick_seq(RcefObj *o)
{
    *(float *)&o->rot[0] = 0.0f;
    o->rot[1] = g_first_target_yaw_deg;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    g_stream2_sweep_frame = 0;
    rcefTaskSetSeq(&o->task, flamethrower_stream2_sweep_fwd_seq);
}

void flamethrower_stream2_sweep_fwd_seq(RcefObj *o)
{
    float v = rcefLerp(1, g_target_yaws_deg[1], g_target_yaws_deg[2], (float)g_stream2_sweep_frame / 60.0f);
    int c = *(int *)&g_stream2_sweep_frame + 1;
    o->rot[1] = v;
    o->rot[0] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0.0f;
    g_stream2_sweep_frame = c;
    if (c >= 60) {
        g_stream2_sweep_frame = 0;
        rcefTaskSetSeq(&o->task, flamethrower_stream2_sweep_back_seq);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void flamethrower_stream2_sweep_back_seq(RcefObj *o)
{
    float v = rcefLerp(1, g_target_yaws_deg[2], g_target_yaws_deg[1], (float)g_stream2_sweep_frame / 60.0f);
    g_stream2_sweep_frame++;
    o->rot[0] = 0.0f;
    o->rot[1] = v;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    if (g_stream2_sweep_frame >= 60) {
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
    W3Task *child = RcefStartTask(&g_RcefMainCtx, flamethrower_target_hit_seq);
    child->frame[child->sp].count = g_first_target_index;
    rcefTaskSetSeq(t, flamethrower_hit2_seq);
    rcefTaskWait(t, 25);
}

void flamethrower_hit2_seq(W3Task *t)
{
    W3Task *child = RcefStartTask(&g_RcefMainCtx, flamethrower_target_hit_seq);
    child->frame[child->sp].count = g_middle_target_index;
    rcefTaskSetSeq(t, flamethrower_hit3_seq);
    rcefTaskWait(t, 20);
}

void flamethrower_hit3_seq(W3Task *t)
{
    W3Task *child = RcefStartTask(&g_RcefMainCtx, flamethrower_target_hit_seq);
    child->frame[child->sp].count = g_last_target_index;
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void flamethrower_target_hit_seq(RcefObj *o)
{
    int idx = o->task.frame[o->task.sp].count;
    int tgt = g_RcefMainCtx.targets[idx];
    rcefObjAttachChrOpt(o, tgt, 6);
    rcefObjSetMode(o, RCEF_OBJ_CHR_YAW);
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefSetDamage(tgt, 0);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(&o->task, rcef_seq_task_finish);
    rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, flamethrower_init_aim_seq);
    return 0;
}
