/* Effect 09570 (Slime): the caster shoots at every target, one after the other. For each target a chain of RCEF tasks
 * turns the caster, starts a particle at its bone 49 and sends a second particle from there, which reaches the target
 * after 8 frames. Then a third particle and the damage follow. After the last shot the caster plays its end motion. */
/* Overlay 09570: the caster spits slime at one target after the other. */
#include "shared/script/rcef/rcef_overlay.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_target_index;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

#define SLIME_FLIGHT_FRAMES 8

void rcefSetChrDirTarget2(int chr, int target, int rampFrames, int holdFrames);
void rcefGetChrPosOpt(int chr_id, int idx, float *out);
float rcVec3fLength(Vec4 *v);

void rcef_seq_ready0_wait_motion(W3Task *task);
void slime_seq_aim_first_target(W3Task *task);
void slime_seq_spit_muzzle_first(W3Task *task);
void slime_seq_launch_first_and_branch(W3Task *task);
void slime_seq_aim_next_target(W3Task *task);
void slime_seq_spit_muzzle_next(W3Task *task);
void slime_seq_launch_next_and_loop(W3Task *task);
void slime_seq_end_motion_wait(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void slime_spit_muzzle_par_task(W3Task *task);
void slime_projectile_par_task(W3Task *task);
void slime_splash_delay_task(W3Task *task);
void slime_splash_hit_and_damage(W3Task *task);

void slime_seq_wait_cue_idle(W3Task *task)
{
    g_target_index = 0;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, slime_seq_aim_first_target);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void slime_seq_aim_first_target(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetChrDirTarget2(caster, g_RcefMainCtx.targets[0], 2, 4);
    rcefSetMotion(caster, 186);
    rcefTaskSetSeq(task, slime_seq_spit_muzzle_first);
    rcefTaskWait(task, 35);
}

void slime_seq_spit_muzzle_first(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, slime_spit_muzzle_par_task);
    rcefTaskSetSeqCont(task, slime_seq_launch_first_and_branch);
}

void slime_seq_launch_first_and_branch(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefMainCreateTask(&g_RcefMainCtx, slime_projectile_par_task);
    g_target_index++;
    if (g_RcefMainCtx.target_count >= 2) {
        rcefTaskSetSeq(task, slime_seq_aim_next_target);
        rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
        task->frame[task->sp].count = caster;
    } else {
        rcefTaskSetSeq(task, slime_seq_end_motion_wait);
        rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
        task->frame[task->sp].count = caster;
    }
}

void slime_seq_aim_next_target(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetChrDirTarget2(caster, g_RcefMainCtx.targets[g_target_index], 4, 8);
    rcefSetMotion(caster, 187);
    rcefTaskSetSeq(task, slime_seq_spit_muzzle_next);
    rcefTaskWait(task, 30);
}

void slime_seq_spit_muzzle_next(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, slime_spit_muzzle_par_task);
    rcefTaskSetSeqCont(task, slime_seq_launch_next_and_loop);
}

void slime_seq_launch_next_and_loop(W3Task *task)
{
    W3Task *projectile = RcefStartTask(&g_RcefMainCtx, slime_projectile_par_task);
    int index;

    index = g_target_index;
    projectile->frame[projectile->sp].count = index;
    g_target_index = index + 1;
    if (index + 1 < g_RcefMainCtx.target_count) {
        rcefTaskSetSeqCont(task, slime_seq_aim_next_target);
    } else {
        rcefTaskSetSeqCont(task, slime_seq_end_motion_wait);
    }
}

void slime_seq_end_motion_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 188);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void rcef_seq_reset_caster_motion(W3Task *task)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void slime_spit_muzzle_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, 49);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    obj->pos[0] = 0;
    obj->pos[1] = 0;
    obj->pos[2] = -5.0f;
    obj->pos[3] = 0;
    obj->scale[3] = 0;
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.2f;
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void slime_projectile_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float start[4];
    float end[4];
    float velocity[4];
    int caster = g_RcefMainCtx.caster;
    int index;
    int target;
    W3Task *splash;
    float perFrame;

    rcefPlaySe(0);
    index = task->frame[task->sp].count;
    target = g_RcefMainCtx.targets[index];
    splash = RcefStartTask(&g_RcefMainCtx, slime_splash_delay_task);
    splash->frame[splash->sp].count = index;
    rcefGetChrPos(caster, 49, start);
    rcefGetChrPosOpt(target, 6, end);
    VEC3_SUB(velocity, end, start);
    rcVec3fLength((Vec4 *)velocity);
    perFrame = 1.0f / SLIME_FLIGHT_FRAMES;
    VEC3_SCALE(velocity, velocity, perFrame);
    obj->pos[0] = start[0];
    obj->pos[1] = start[1];
    obj->pos[2] = start[2];
    obj->vel[0] = velocity[0];
    obj->vel[1] = velocity[1];
    obj->vel[2] = velocity[2];
    obj->pos[3] = 0;
    obj->vel[3] = 0;
    obj->scale[3] = 0;
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.2f;
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 2);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskWait(task, SLIME_FLIGHT_FRAMES);
}

void slime_splash_delay_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.targets[task->frame[task->sp].count], 6);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    obj->scale[3] = 0;
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.15f;
    rcefTaskSetSeq(task, slime_splash_hit_and_damage);
    rcefTaskWait(task, SLIME_FLIGHT_FRAMES);
}

void slime_splash_hit_and_damage(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefSetDamage(g_RcefMainCtx.targets[task->frame[task->sp].count], 0);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ slime_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
