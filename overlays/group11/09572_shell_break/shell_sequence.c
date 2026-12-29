/* Effect 09572 (Broken shell.): the caster loses its shell, which is part 1 of its model. While the caster plays its
 * motion, particles appear around its bone 235, more and more often. At frame 100 a larger burst starts there and the
 * shell fades out within 20 frames and is then hidden. A chain of RCEF tasks without damage; no target is touched. */
/* EE Battle-Effect Overlay: group 0x11, file 09572 (group_index 528)
 * Load base: 0x01B00000, .text: 0x01B00580..0x01B00CB8
 *
 * Effect scene: a shielding aura blinks on the target while its mesh alpha
 * pulses, then sparks burst upward and the target flashes twice.
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[8];
extern int g_shell_break_frame; /* blink tick counter */

void rcef_seq_ready0_wait_motion(W3Task *task);
void broken_shell_seq_start_motion(W3Task *task);
void broken_shell_seq_crack_and_fade(W3Task *task);
void rcef_seq_advance_finish(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void broken_shell_spark_par_task(W3Task *task);
void broken_shell_shatter_par_task(W3Task *task);
void broken_shell_caster_motion_194_wait(W3Task *task);
void rcef_seq_reset_caster_and_finish(W3Task *task);
void broken_shell_seq_init_wait_cue(W3Task *task)
{
    Chr *chr = rcefGetChrHandle(g_RcefMainCtx.caster);

    Ch_ModelSetAlpha(chr, 1, 1.0f);
    Ch_ModelSetHide(chr, 1, 0);
    g_shell_break_frame = 0;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, broken_shell_seq_start_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void broken_shell_seq_start_motion(W3Task *task)
{
    rcefPlaySe(0);
    rcefMainCreateTask(&g_RcefMainCtx, broken_shell_caster_motion_194_wait);
    rcefTaskSetSeqCont(task, broken_shell_seq_crack_and_fade);
}

void broken_shell_seq_crack_and_fade(W3Task *task)
{
    Chr *chr = rcefGetChrHandle(g_RcefMainCtx.caster);
    RcefObj *obj = (RcefObj *)task;

    if (g_shell_break_frame < 20) {
        if ((g_shell_break_frame & 7) == 0) {
            rcefMainCreateTask(&g_RcefMainCtx, broken_shell_spark_par_task);
        }
    } else if (g_shell_break_frame < 70) {
        if (g_shell_break_frame % 5 == 0) {
            rcefMainCreateTask(&g_RcefMainCtx, broken_shell_spark_par_task);
        }
    } else if (g_shell_break_frame % 3 == 0) {
        rcefMainCreateTask(&g_RcefMainCtx, broken_shell_spark_par_task);
    }
    if (g_shell_break_frame >= 100) {
        if (g_shell_break_frame == 100) {
            rcefMainCreateTask(&g_RcefMainCtx, broken_shell_shatter_par_task);
        }
        if (g_shell_break_frame < 120) {
            float v = (float)(g_shell_break_frame - 100) / 20.0f;

            Ch_ModelSetAlpha(chr, 1, 1.0f - v);
        } else {
            Ch_ModelSetHide(chr, 1, 1);
            rcefTaskSetSeq(task, rcef_seq_advance_finish);
            rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
        }
    }
    g_shell_break_frame = g_shell_break_frame + 1;
}

void rcef_seq_advance_finish(W3Task *task)
{
    rcefTaskSetSeq(task, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}
/* rising spark with a random jitter, spawned at the target */
void broken_shell_spark_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float dir[4] __attribute__((aligned(16))); /* VU0 reads and writes a full quadword. */
    float pos[3];
    float vel[3];
    float one = 1.0f;
    float h;
    int caster = g_RcefMainCtx.caster;

    dir[0] = RCEF_RANDOM() * 2.0f - one;
    dir[1] = RCEF_RANDOM() * 2.0f - one;
    dir[2] = RCEF_RANDOM() * 2.0f - one;
    sceVu0Normalize(dir, dir);
    h = RCEF_RANDOM() * 20.0f + 10.0f;
    sceVu0ScaleVectorXYZ(pos, dir, h);
    sceVu0ScaleVectorXYZ(vel, dir, 0.1f);
    obj->flagsBC |= RCEF_OBJ_FACE_VELOCITY;
    rcefObjAttachChr(obj, caster, 235);
    rcef_obj_set_pos(obj, pos[0], pos[1], pos[2]);
    obj->vel[0] = vel[0];
    obj->vel[1] = vel[1];
    obj->vel[2] = vel[2];
    obj->vel[3] = 0;
    rcef_obj_set_rot(obj, 90.0f, 0, 0);
    rcef_obj_set_scale(obj, 0.75f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

/* target flash: bind to the caster's chr, tint, kick a spark */
void broken_shell_shatter_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int caster = g_RcefMainCtx.caster;

    obj->flagsBC |= RCEF_OBJ_CHR_YAW;
    rcefObjAttachChr(obj, caster, 235);
    rcef_obj_set_pos(obj, 0, 15.0f, 0);
    rcef_obj_set_rot(obj, -30.0f, 0, 0);
    rcef_obj_set_scale(obj, 0.65f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 2);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

/* second flash on the same target (bigger, tinted red) */
void broken_shell_caster_motion_194_wait(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 194);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_and_finish);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void rcef_seq_reset_caster_and_finish(W3Task *task)
{
    rcefResetCasterMotion();
    task->flags |= RCEF_TASK_END;
}

#define RCEF_FIRST_SEQ broken_shell_seq_init_wait_cue
#define RCEF_PAR_HEAP_SIZE 0xC0000
#include "shared/script/rcef/rcef_callbacks.inc.c"
