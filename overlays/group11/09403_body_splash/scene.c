/* Effect 09403 (Body Splash): the caster moves to the target and comes down with its body: a shock wave of particles,
 * a screen shake and a blur start, and the damage is applied to all targets. Then it goes back to its battle
 * position. In the jump, dust comes from two bones of the caster and from its attach point 0; at the landing only
 * from the latter. rcef_ovl_init starts it as a sequence of rcef tasks. */
/* EE Battle-Effect Overlay: group 0x11, file 09403 (group_index 517)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00F28
 *
 * Effect scene: caster charge-up — motion 178..181 sequence, radial ring
 * sparks on the caster (optpos 27/43), a bind mote on the caster and an
 * 8-step finish counter.
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"

extern void rcefSetMove(int chr_id, int mode, int target, int frames, int d0, int d1, float speed, float offset, float scale, float z, float accel);
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[8];
extern u8 g_effect_oef2_packet[8];
extern int g_emit_steps_left; /* remaining ring steps */
extern int g_emit_steps_total; /* ring step total */

void rcefScreenShakeStart(int mode, int duration, int amplitude, int randomRange, float phaseStep);
void rcefBlurStart(int mode, int intensity, int duration);

void rcef_seq_ready0_wait_motion(W3Task *task);
void body_splash_seq_leap_start(W3Task *task);
void body_splash_seq_leap_sparks_wait(W3Task *task);
void body_splash_seq_slam_impact(W3Task *task);
void body_splash_seq_retreat_motion(W3Task *task);
void body_splash_seq_land_motion(W3Task *task);
void rcef_seq_reset_caster_wait_only(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void body_splash_shockwave_par_task(W3Task *task);
void body_splash_dual_dust_emitter(W3Task *task);
void body_splash_ground_mote_emitter(W3Task *task);
void body_splash_bone27_dust_anime_task(W3Task *task);
void body_splash_bone43_dust_anime_task(W3Task *task);
void body_splash_ground_mote_par_task(W3Task *task);

void body_splash_seq_wait_cue_idle(W3Task *task)
{
    g_emit_steps_left = g_emit_steps_total = 8;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, body_splash_seq_leap_start);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void body_splash_seq_leap_start(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefPlaySe(0);
    rcefSetMove(caster, 2, 0, 32, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefSetMotion(caster, 178);
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_ground_mote_emitter);
    rcefTaskSetSeq(task, body_splash_seq_leap_sparks_wait);
    rcefTaskWait(task, 4);
}

void body_splash_seq_leap_sparks_wait(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefMainCreateTask(&g_RcefMainCtx, body_splash_dual_dust_emitter);
    rcefTaskSetSeq(task, body_splash_seq_slam_impact);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void body_splash_seq_slam_impact(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 179);
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_shockwave_par_task);
    rcefScreenShakeStart(4, 30, 10, 4, 3.1415927f);
    rcefBlurStart(2, 64, 30);
    rcefSetDamage(-5, 0);
    rcefTaskSetSeq(task, body_splash_seq_retreat_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void body_splash_seq_retreat_motion(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMove(caster, 1, 0, 24, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefSetMotion(caster, 180);
    g_emit_steps_total = 1;
    g_emit_steps_left = 1;
    rcefTaskSetSeq(task, body_splash_seq_land_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void body_splash_seq_land_motion(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 181);
    g_emit_steps_left = g_emit_steps_total = 3;
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_ground_mote_emitter);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_wait_only);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void rcef_seq_reset_caster_wait_only(W3Task *task)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

/* ring spark on the caster */
void body_splash_shockwave_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefPlaySe(1);
    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 0);
    rcefObjSetMode(obj, RCEF_OBJ_WORLD_AXES);
    rcef_obj_set_scale(obj, 0.9f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

/* ring step tick: kick spark batches while steps remain */
void body_splash_dual_dust_emitter(W3Task *task)
{
    if (g_emit_steps_left <= 0) {
        rcefTaskSetSeq(task, rcef_seq_task_finish);
        return;
    }
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_bone27_dust_anime_task);
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_bone43_dust_anime_task);
    g_emit_steps_left = g_emit_steps_left - 1;
}

void body_splash_ground_mote_emitter(W3Task *task)
{
    if (g_emit_steps_left <= 0) {
        rcefTaskSetSeq(task, rcef_seq_task_finish);
        return;
    }
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_ground_mote_par_task);
    g_emit_steps_left = g_emit_steps_left - 1;
}

/* radial ring spark, optpos 27 */
void body_splash_bone27_dust_anime_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float ang;
    float frac;

    frac = (float)(g_emit_steps_left + 1) / (float)g_emit_steps_total;
    ang = RCEF_RANDOM() * 360.0f;
    rcefObjAttachChr(obj, g_RcefMainCtx.caster, 27);
    rcefObjSetMode(obj, RCEF_OBJ_WORLD_AXES);
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    obj->rot[2] = ang;
    obj->rgba[0] = 0.8f;
    obj->rgba[1] = 0.75f;
    obj->rgba[2] = 0.7f;
    obj->rgba[3] = frac;
    obj->rot[0] = 0;
    obj->rot[1] = 0;
    obj->rot[3] = 0;
    obj->scale[3] = 0;
    obj->scale[0] = 0.55f;
    obj->scale[1] = 0.55f;
    obj->scale[2] = 0.55f;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskWait(task, 32);
}

/* radial ring spark, optpos 43 */
void body_splash_bone43_dust_anime_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float ang;
    float frac;

    frac = (float)(g_emit_steps_left + 1) / (float)g_emit_steps_total;
    ang = RCEF_RANDOM() * 360.0f;
    rcefObjAttachChr(obj, g_RcefMainCtx.caster, 43);
    rcefObjSetMode(obj, RCEF_OBJ_WORLD_AXES);
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    obj->rot[2] = ang;
    obj->rgba[0] = 0.8f;
    obj->rgba[1] = 0.75f;
    obj->rgba[2] = 0.7f;
    obj->rgba[3] = frac;
    obj->rot[0] = 0;
    obj->rot[1] = 0;
    obj->rot[3] = 0;
    obj->scale[3] = 0;
    obj->scale[0] = 0.55f;
    obj->scale[1] = 0.55f;
    obj->scale[2] = 0.55f;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskWait(task, 32);
}

/* bind mote on the caster */
void body_splash_ground_mote_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int caster = g_RcefMainCtx.caster;

    rcefObjAttachChrOpt(obj, caster, 0);
    rcefObjSetMode(obj, RCEF_OBJ_WORLD_AXES);
    rcef_obj_set_pos(obj, 0, -1.0f, 0);
    rcef_obj_set_scale(obj, 0.5f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ body_splash_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
