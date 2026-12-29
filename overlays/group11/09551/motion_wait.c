/* Effect 09551: an effect that shows nothing of its own; no battle command uses it. It is a short sequence of steps
 * of the resident RCEF task system: wait until the resource loading is idle, report the effect as ready, wait for its
 * motion level, end the motion of the caster and finish. It starts no particles, sounds or damage. */
/* EE Battle-Effect Overlay: group 0x11, file 09551 (group_index 507)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00720
 *
 * Minimal effect scene.
 */
#include "shared/script/rcef/rcef_overlay.h"

extern u8 g_particle_prop_ops_tbl[8];
extern u8 g_particle_heap_mgr[8];
extern u8 g_effect_oef2_packet[8];

void rcef_seq_ready0_wait_motion(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);

void rcef_seq_wait_cue_idle(W3Task *task)
{
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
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

#define RCEF_FIRST_SEQ rcef_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
