/* Effect 09344 (Single): a projectile fired at one target, built from chained tasks of the resident RCEF library. The
 * caster plays motion 106, the projectile leaves bone 37 upwards with a second particle part, then falls on the first
 * target from above, bursts there and applies the damage. Nothing uses the steps with motions 104 and 105 and the
 * charge step. */
/* EE Battle-Effect Overlay: group 0x11, file 09344 (group_index 300)
 * Load base: 0x01B00000, .text: 0x01B00648..0x01B00F48
 *
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "shared/script/rcef/rcef_seq.h"

extern void rcefGetChrElemPos(int chr, int bone, float offset[4], float pos[4]);


extern void rcefGetChrPosOpt(int chr, int optPos, float position[4]);
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void single_shot_caster_motion_104_wait(W3Task *t);
void single_shot_caster_motion_105(W3Task *t);
void single_shot_seq_charge_delay20(W3Task *t);
void single_shot_seq_fire_start(W3Task *t);
void single_shot_seq_launch_ascent(W3Task *t);
void single_shot_seq_launch_descent(W3Task *t);
void single_shot_seq_impact_damage_wait(W3Task *t);
void single_shot_caster_motion_106_wait(W3Task *t);
void rcef_seq_reset_caster_and_finish(W3Task *t);
void single_shot_bone37_charge_par_task(W3Task *t);
void single_shot_bone37_muzzle_par_task(W3Task *t);
void single_shot_ascent_missile_par_task(W3Task *t);
void single_shot_descent_missile_par_task(W3Task *t);
void single_shot_target_impact_par_task(W3Task *t);

void rcef_seq_stream2_wait_cue_idle(W3Task *t)
{
    W3Task *task = t;

    rcefPlayStream(2, 0);
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    W3Task *task = t;

    rcefEffectReady(0);
    rcefTaskSetSeq(task, single_shot_seq_fire_start);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

/* caster motion 104 */
void single_shot_caster_motion_104_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 104);
    rcefTaskSetSeq(t, single_shot_caster_motion_105);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 105 */
void single_shot_caster_motion_105(W3Task *t)
{
    rcefSetMotion(g_RcefMainCtx.caster, 105);
    rcefTaskSetSeq(t, single_shot_seq_fire_start);
}

/* kick mote spawner + 20-frame delay */
void single_shot_seq_charge_delay20(W3Task *t)
{
    W3Task *task = t;

    rcefMainCreateTask(&g_RcefMainCtx, single_shot_bone37_charge_par_task);
    rcefTaskSetSeq(task, single_shot_seq_fire_start);
    rcefTaskWait(task, 20);
}

/* camera + two spawners + 8-frame delay */
void single_shot_seq_fire_start(W3Task *t)
{
    W3Task *task = t;

    rcefPlaySe(0);
    rcefPlaySeIfCueIdle(2);
    rcefMainCreateTask(&g_RcefMainCtx, single_shot_caster_motion_106_wait);
    rcefMainCreateTask(&g_RcefMainCtx, single_shot_bone37_muzzle_par_task);
    rcefTaskSetSeq(task, single_shot_seq_launch_ascent);
    rcefTaskWait(task, 8);
}

/* second spawner + 20-frame delay */
void single_shot_seq_launch_ascent(W3Task *t)
{
    W3Task *task = t;

    rcefMainCreateTask(&g_RcefMainCtx, single_shot_ascent_missile_par_task);
    rcefTaskSetSeq(task, single_shot_seq_launch_descent);
    rcefTaskWait(task, 20);
}

/* third spawner + 8-frame delay */
void single_shot_seq_launch_descent(W3Task *t)
{
    W3Task *task = t;

    rcefMainCreateTask(&g_RcefMainCtx, single_shot_descent_missile_par_task);
    rcefMainCreateTask(&g_RcefMainCtx, single_shot_target_impact_par_task);
    rcefTaskSetSeq(task, single_shot_seq_impact_damage_wait);
    rcefTaskWait(task, 8);
}

/* target cue */
void single_shot_seq_impact_damage_wait(W3Task *t)
{
    W3Task *task = t;
    int tgt = g_RcefMainCtx.targets[0];

    rcefPlaySe(1);
    rcefSetDamage(tgt, 0);
    rcefTaskSetSeq(task, rcef_seq_dispatch_finish);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_dispatch_finish(W3Task *t)
{
    W3Task *task = t;

    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcef_seq_dispatch_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= RCEF_TASK_END;
}

/* caster motion 106 */
void single_shot_caster_motion_106_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 106);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_and_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

void rcef_seq_reset_caster_and_finish(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefResetCasterMotion();
    t->flags |= RCEF_TASK_END;
}

/* spark, optpos 37, z -17, scale 0.075 */
void single_shot_bone37_charge_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 37);
    rcef_obj_set_pos(o, 0, -23.0f, 0);
    rcef_obj_set_scale(o, 0.075f);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 3);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* spark, optpos 37, z -17, scale 0.05 */
void single_shot_bone37_muzzle_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 37);
    o->pos[0] = 0;
    o->pos[1] = -23.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[0] = 0.05f;
    o->scale[1] = 0.05f;
    o->scale[2] = 0.05f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 4);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* ground flash on target: pos from optpos, scale pulse */
void single_shot_ascent_missile_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float v1[4];
    union { int i[4]; float f[4]; } v3;
    float v2[4];
    RcefMainCtx *ctx = &g_RcefMainCtx;

    v2[0] = 0;
    v2[1] = -23.0f;
    v2[2] = 0;
    v2[3] = 0;
    rcefGetChrElemPos(ctx->caster, 37, v2, v1);
    v3.f[1] = -15.0f;
    o->pos[0] = v1[0];
    o->pos[1] = v1[1];
    o->pos[2] = v1[2];
    v3.i[0] = 0;
    v3.i[2] = 0;
    v3.i[3] = 0;
    o->vel[0] = v3.f[0];
    o->vel[1] = -15.0f;
    o->vel[2] = v3.f[0];
    o->vel[3] = v3.f[0];
    o->scale[0] = 0.045f;
    o->scale[1] = 0.045f;
    o->scale[2] = 0.045f;
    o->pos[3] = 0;
    o->scale[3] = v3.f[0];
    rcefMainKickPar(ctx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 10);
}

/* same, mirrored scale */
void single_shot_descent_missile_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float v[4];
    union { int i[4]; float f[4]; } w;
    RcefMainCtx *ctx = &g_RcefMainCtx;

    rcefGetChrPosOpt(ctx->targets[0], 6, v);
    v[1] = v[1] - 150.0f;
    w.f[1] = 15.0f;
    o->pos[0] = v[0];
    o->pos[1] = v[1];
    o->pos[2] = v[2];
    w.i[0] = 0;
    w.i[2] = 0;
    w.i[3] = 0;
    o->vel[0] = w.f[0];
    o->vel[1] = 15.0f;
    o->vel[2] = w.f[0];
    o->vel[3] = w.f[0];
    o->scale[0] = 0.045f;
    o->scale[1] = 0.045f;
    o->scale[2] = 0.045f;
    o->pos[3] = 0;
    o->scale[3] = w.f[0];
    rcefMainKickPar(ctx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 10);
}

/* mote on first target */
void single_shot_target_impact_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[0], 0);
    rcefObjSetMode(o, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_pos(o, 0, -0.1f, 0);
    rcef_obj_set_scale(o, 0.06f);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ rcef_seq_stream2_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
