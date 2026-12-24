/* EE Battle-Effect Overlay: group 0x11, file 09551 (group_index 507)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00720
 *
 * Minimal effect scene.
 */
#include "rcef_overlay.h"

extern u8 g_particle_prop_ops_tbl[8];
extern u8 g_particle_heap_mgr[8];
extern u8 g_effect_oef2_packet[8];

void rcef_seq_ready0_wait_motion(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);

void rcef_seq_wait_cue_idle(W3Task *t)
{
    W3Task *task = t;

    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    W3Task *task = t;

    rcefEffectReady(0);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void rcef_seq_reset_caster_motion(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, (int *)g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, rcef_seq_wait_cue_idle);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_callback14_stub(void)
{
    return 0;
}

int rcef_ovl_callback18_stub(void)
{
    return 0;
}

int rcef_ovl_callback3c_stub(void)
{
    return 0;
}

int rcef_ovl_callback20_stub(void)
{
    return 0;
}
