/* Effect 09237 (Bad Breath, Putrid Breath): First steps of the scene, a chain of steps run by the rcef task system;
 * the init is in ovl_09237_10f0.c. Clouds leave bone 281 of the caster, three per frame for 20 frames. They drift on
 * a wavy path set from the centre of all targets, grow and darken. Shortly before the first of them ends, every
 * target gets the hit particle and its damage. */
/* EE Battle-Effect Overlay: group 0x11, file 09237 (part 1)
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B005A0 (3 functions)
 */
#include "rcef_overlay.h"

extern int g_emit_frame;

void rcefPlayStream(int a0, int a1);

void rcef_seq_ready0_wait_motion(W3Task *t);
void bad_breath_seq_start_motion_delay30(W3Task *t);
void bad_breath_seq_setup_cloud_path_bone119(W3Task *t);
void bad_breath_caster_motion_7a_wait(W3Task *t);

void bad_breath_seq_init_stream2_wait_cue(W3Task *t)
{
    g_emit_frame = 0;
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, bad_breath_seq_start_motion_delay30);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void bad_breath_seq_start_motion_delay30(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, bad_breath_caster_motion_7a_wait);
    rcefTaskSetSeq(t, bad_breath_seq_setup_cloud_path_bone119);
    rcefTaskWait(t, 0x1E);
}
