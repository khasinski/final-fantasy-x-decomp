/* Effect 09566 (Wrong!, Self-Destruct): the caster blows itself up. A chain of RCEF tasks: the caster plays its
 * motion, after 84 frames a charge particle starts on it, then ten times six small sprites fly out of two of its
 * bones, growing and fading. Then the blast particle starts; the caster becomes invisible 8 frames later and all
 * targets take the damage 2 frames after that. */
/* EE Battle-Effect Overlay: group 0x11, file 09566 (group_index 522)
 * Load base: 0x01B00000, .text: 0x01B005D0..0x01B00EC0
 *
 * Effect scene: rise-up charge — bind to caster, charge aura pulses in a
 * 5-pulse loop, targets get marked, then a radial burst of ring sparks.
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[8];
extern int g_spark_burst_count; /* charge pulse counter */
extern u8 g_effect_oef2_packet[8];

void rcef_seq_ready0_wait_motion(W3Task *task);
void self_destruct_seq_start_motion(W3Task *task);
void self_destruct_seq_spawn_charge_par(W3Task *task);
void self_destruct_seq_emit_sparks_loop(W3Task *task);
void self_destruct_seq_detonate(W3Task *task);
void self_destruct_seq_hide_caster_wait(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void self_destruct_charge_par_task(W3Task *task);
void self_destruct_blast_par_task(W3Task *task);
void self_destruct_apply_all_damage(W3Task *task);
void self_destruct_radial_spark_task(W3Task *task);
void self_destruct_motion_178_wait(W3Task *task);
void self_destruct_motion_179_delay(W3Task *task);

void self_destruct_seq_wait_cue_idle(W3Task *task)
{
    g_spark_burst_count = 0;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, self_destruct_seq_start_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void self_destruct_seq_start_motion(W3Task *task)
{
    rcefPlaySe(0);
    rcefMainCreateTask(&g_RcefMainCtx, self_destruct_motion_178_wait);
    rcefTaskSetSeq(task, self_destruct_seq_spawn_charge_par);
    rcefTaskWait(task, 84);
}

void self_destruct_seq_spawn_charge_par(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, self_destruct_charge_par_task);
    rcefTaskSetSeq(task, self_destruct_seq_emit_sparks_loop);
    rcefTaskWait(task, 2);
}

void self_destruct_seq_emit_sparks_loop(W3Task *task)
{
    int i;

    for (i = 0; i < 6; i++) {
        rcefMainCreateTask(&g_RcefMainCtx, self_destruct_radial_spark_task);
    }
    if (++g_spark_burst_count >= 10) {
        rcefTaskSetSeq(task, self_destruct_seq_detonate);
        rcefTaskWait(task, 10);
    }
}

void self_destruct_seq_detonate(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, self_destruct_blast_par_task);
    rcefTaskSetSeq(task, self_destruct_seq_hide_caster_wait);
    rcefTaskWait(task, 8);
}

void self_destruct_seq_hide_caster_wait(W3Task *task)
{
    MsSetChrVisible(g_RcefMainCtx.caster, 0);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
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

void self_destruct_charge_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int caster = g_RcefMainCtx.caster;

    rcefObjAttachChrOpt(obj, caster, 0);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_pos(obj, 0, -12.0f, 0);
    rcef_obj_set_scale(obj, 0.15f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void self_destruct_blast_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int caster = g_RcefMainCtx.caster;

    rcefObjAttachChrOpt(obj, caster, 0);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_scale(obj, 0.8f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, self_destruct_apply_all_damage);
    rcefTaskWait(task, 10);
}

void self_destruct_apply_all_damage(W3Task *task)
{
    int i;

    for (i = 0; i < g_RcefMainCtx.target_count; i++) {
        rcefSetDamage(g_RcefMainCtx.targets[i], 0);
    }
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

/* radial ring-spark spawner */
void self_destruct_radial_spark_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float dir[3];
    float vel[3];
    float ang;
    float rad;
    float b;
    float c;
    int caster = g_RcefMainCtx.caster;
    int idx;

    ang = RCEF_RANDOM() * 360.0f;
    rad = RCEF_RANDOM() * 0.06f + 0.02f;
    idx = ((int)rand() & 1) != 0 ? 15 : 26;
    rcefGetChrPos(caster, idx, dir);
    dir[1] = dir[1] + RCEF_RANDOM() * 5.0f;
    b = RCEF_RANDOM() * 6.2831853f;
    c = RCEF_RANDOM() * 0.6f;
    vel[0] = cosf(b) * c;
    vel[1] = RCEF_RANDOM() * 0.2f;
    vel[2] = sinf(b) * c;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    obj->rot[2] = ang;
    obj->scale[0] = rad;
    obj->scale[1] = rad;
    obj->scale[2] = rad;
    obj->scale_vel[0] = 0.02f;
    obj->scale_vel[1] = 0.02f;
    obj->scale_vel[2] = 0.02f;
    rcef_obj_set_pos(obj, dir[0], dir[1], dir[2]);
    obj->vel[0] = vel[0];
    obj->vel[1] = vel[1];
    obj->vel[2] = vel[2];
    obj->vel[3] = 0;
    obj->rot[0] = 0;
    obj->rot[1] = 0;
    obj->rot[3] = 0;
    obj->scale[3] = 0;
    obj->scale_vel[3] = 0;
    obj->rgba_vel[0] = 0;
    obj->rgba_vel[1] = 0;
    obj->rgba_vel[2] = 0;
    obj->rgba_vel[3] = -0.045f;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskWait(task, 20);
}

void self_destruct_motion_178_wait(W3Task *t)
{
    RcefObj *obj = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(t, self_destruct_motion_179_delay);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    obj->task.frame[obj->task.sp].count = caster;
}

void self_destruct_motion_179_delay(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 179);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskWait(task, 10);
}

#define RCEF_FIRST_SEQ self_destruct_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
