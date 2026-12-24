/* Effect 09231 (Rifle): The whole scene, a chain of steps run by the rcef task system. The caster starts a motion and
 * fires 20 frames later; the flash at the caster, the hit particle on the first target and the damage come in the
 * same moment. Then it plays one more motion and returns to its normal one. */
/* EE Battle-Effect Overlay: group 0x11, file 09231
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B009D8 (1312 bytes, 18 functions)
 */
#include "rcef_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void rcef_seq_ready0_wait_motion(W3Task *t);
void rifle_seq_aim_motion_delay(W3Task *t);
void rifle_seq_fire_and_wait_motion(W3Task *t);
void rifle_seq_recoil_motion_wait(W3Task *t);
void rcef_seq_reset_caster_wait_only(W3Task *t);
void rcef_seq_dispatch_finish(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void rifle_muzzle_flash_par_task(W3Task *t);
void rifle_target_hit_par_task(W3Task *t);

void rcef_seq_stream2_wait_cue_idle(W3Task *t)
{
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, rifle_seq_aim_motion_delay);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void rifle_seq_aim_motion_delay(W3Task *t)
{
    rcefSetMotion(g_RcefMainCtx.caster, 186);
    rcefTaskSetSeq(t, rifle_seq_fire_and_wait_motion);
    rcefTaskWait(t, 20);
}

void rifle_seq_fire_and_wait_motion(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefMainCreateTask(&g_RcefMainCtx, rifle_muzzle_flash_par_task);
    rcefMainCreateTask(&g_RcefMainCtx, rifle_target_hit_par_task);
    rcefTaskSetSeq(t, rifle_seq_recoil_motion_wait);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rifle_seq_recoil_motion_wait(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 188);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_wait_only);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rcef_seq_reset_caster_wait_only(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_dispatch_finish);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_dispatch_finish(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcef_seq_dispatch_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

void rifle_muzzle_flash_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(0);
    rcefPlaySeIfCueIdle(2);
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 18);
    o->pos[0] = 0.0f;
    o->pos[1] = 2.5f;
    o->pos[2] = -6.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 180.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.15f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void rifle_target_hit_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = g_RcefMainCtx.targets[0];

    rcefPlaySe(1);
    rcefObjAttachChrOpt(o, target, 6);
    rcefObjSetMode(o, 0x10);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefSetDamage(target, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, rcef_seq_stream2_wait_cue_idle);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&g_RcefMainCtx);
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
