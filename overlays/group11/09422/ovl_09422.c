/* EE Battle-Effect Overlay: group 0x11, file 09422 (group_index 378)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00930 (1024 bytes, 18 functions)
 */
#include "rcef_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void rcef_seq_ready_wait_motion(W3Task *t);
void break_seq_spawn_petrify_par1(W3Task *t);
void break_seq_spawn_petrify_par2(W3Task *t);
void rcef_seq_ms_damage_wait_only(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void rcef_par_target_opt0_scale005_se0(W3Task *t);
void rcef_par_target_opt0_par1_scale01(W3Task *t);

void rcef_seq_wait_cue_idle(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_ready_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready_wait_motion(W3Task *t)
{
    rcefEffectReady(1);
    rcefTaskSetSeq(t, break_seq_spawn_petrify_par1);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void break_seq_spawn_petrify_par1(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, rcef_par_target_opt0_scale005_se0);
    rcefTaskSetSeq(t, break_seq_spawn_petrify_par2);
    rcefTaskWait(t, 15);
}

void break_seq_spawn_petrify_par2(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, rcef_par_target_opt0_par1_scale01);
    rcefTaskSetSeq(t, rcef_seq_ms_damage_wait_only);
    rcefTaskWait(t, 5);
}

void rcef_seq_ms_damage_wait_only(W3Task *t)
{
    MsSetDamage(D_00313CB0.eff_id, D_00313CB0.targets[0], 0);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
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

void rcef_par_target_opt0_scale005_se0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 0);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.05f;
    o->scale[3] = 0;
    rcefPlaySe(0);
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void rcef_par_target_opt0_par1_scale01(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 0);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.1f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&D_00313CB0, rcef_seq_wait_cue_idle);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&D_00313CB0);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&D_00313CB0);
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
