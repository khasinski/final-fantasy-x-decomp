/* EE Battle-Effect Overlay: group 0x11, file 09565
 * Load base: 0x01B00000, .text: 0x01B00558..0x01B00A88 (1328 bytes, 21 functions)
 */
#include "rcef_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void rcef_seq_ready0_wait_motion(W3Task *t);
void bingo_seq_start_caster_motion(W3Task *t);
void bingo_seq_spawn_bone35_par(W3Task *t);
void bingo_seq_play_se0_delay(W3Task *t);
void bingo_seq_spawn_opt0_par_wait(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void bingo_caster_bone35_par_task(W3Task *t);
void bingo_caster_opt0_par_task(W3Task *t);
void bingo_caster_motion_186_wait(W3Task *t);
void bingo_caster_motion_187_finish(W3Task *t);

void rcef_seq_wait_cue_idle(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, bingo_seq_start_caster_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void bingo_seq_start_caster_motion(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, bingo_caster_motion_186_wait);
    rcefTaskSetSeq(t, bingo_seq_spawn_bone35_par);
    rcefTaskWait(t, 70);
}

void bingo_seq_spawn_bone35_par(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, bingo_caster_bone35_par_task);
    rcefTaskSetSeq(t, bingo_seq_play_se0_delay);
    rcefTaskWait(t, 5);
}

void bingo_seq_play_se0_delay(W3Task *t)
{
    rcefPlaySe(0);
    rcefTaskSetSeq(t, bingo_seq_spawn_opt0_par_wait);
    rcefTaskWait(t, 54);
}

void bingo_seq_spawn_opt0_par_wait(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, bingo_caster_opt0_par_task);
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

void bingo_caster_bone35_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 35);
    rcefObjSetMode(o, 0x10);
    o->pos[0] = 0.0f;
    o->pos[1] = -2.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.13f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void bingo_caster_opt0_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.caster, 0);
    rcefObjSetMode(o, 0x10);
    o->rot[0] = 0.0f;
    o->rot[1] = 180.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.13f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void bingo_caster_motion_186_wait(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 186);
    rcefTaskSetSeq(t, bingo_caster_motion_187_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void bingo_caster_motion_187_finish(W3Task *t)
{
    rcefSetMotion(g_RcefMainCtx.caster, 187);
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, rcef_seq_wait_cue_idle);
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
