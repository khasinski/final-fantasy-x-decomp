/* EE Battle-Effect Overlay: group 0x11, file 09566 (group_index 522)
 * Load base: 0x01B00000, .text: 0x01B005D0..0x01B00EC0
 *
 * Effect scene: rise-up charge — bind to caster, charge aura pulses in a
 * 5-pulse loop, targets get marked, then a radial burst of ring sparks.
 */
#include "rcef_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[8];
extern int g_spark_burst_count; /* charge pulse counter */
extern u8 g_effect_oef2_packet[8];

void rcef_seq_ready0_wait_motion(W3Task *t);
void self_destruct_seq_start_motion(W3Task *t);
void self_destruct_seq_spawn_charge_par(W3Task *t);
void self_destruct_seq_emit_sparks_loop(W3Task *t);
void self_destruct_seq_detonate(W3Task *t);
void self_destruct_seq_hide_caster_wait(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void self_destruct_charge_par_task(W3Task *t);
void self_destruct_blast_par_task(W3Task *t);
void self_destruct_apply_all_damage(W3Task *t);
void self_destruct_radial_spark_task(W3Task *t);
void self_destruct_motion_178_wait(W3Task *t);
void self_destruct_motion_179_delay(W3Task *t);

void self_destruct_seq_wait_cue_idle(W3Task *t)
{
    g_spark_burst_count = 0;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, self_destruct_seq_start_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void self_destruct_seq_start_motion(W3Task *t)
{
    rcefPlaySe(0);
    rcefMainCreateTask(&g_RcefMainCtx, self_destruct_motion_178_wait);
    rcefTaskSetSeq(t, self_destruct_seq_spawn_charge_par);
    rcefTaskWait(t, 84);
}

void self_destruct_seq_spawn_charge_par(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, self_destruct_charge_par_task);
    rcefTaskSetSeq(t, self_destruct_seq_emit_sparks_loop);
    rcefTaskWait(t, 2);
}

void self_destruct_seq_emit_sparks_loop(W3Task *t)
{
    int i;

    for (i = 0; i < 6; i++) {
        rcefMainCreateTask(&g_RcefMainCtx, self_destruct_radial_spark_task);
    }
    if (++g_spark_burst_count >= 10) {
        rcefTaskSetSeq(t, self_destruct_seq_detonate);
        rcefTaskWait(t, 10);
    }
}

void self_destruct_seq_detonate(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, self_destruct_blast_par_task);
    rcefTaskSetSeq(t, self_destruct_seq_hide_caster_wait);
    rcefTaskWait(t, 8);
}

void self_destruct_seq_hide_caster_wait(W3Task *t)
{
    MsSetChrVisible(g_RcefMainCtx.caster, 0);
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

void self_destruct_charge_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefObjAttachChrOpt(o, caster, 0);
    rcefObjSetMode(o, 16);
    o->pos[0] = 0;
    o->pos[1] = -12.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[0] = 0.15f;
    o->scale[1] = 0.15f;
    o->scale[2] = 0.15f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void self_destruct_blast_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefObjAttachChrOpt(o, caster, 0);
    rcefObjSetMode(o, 16);
    o->scale[0] = 0.8f;
    o->scale[1] = 0.8f;
    o->scale[2] = 0.8f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, self_destruct_apply_all_damage);
    rcefTaskWait(t, 10);
}

void self_destruct_apply_all_damage(W3Task *t)
{
    int i;

    for (i = 0; i < g_RcefMainCtx.target_count; i++) {
        rcefSetDamage(g_RcefMainCtx.targets[i], 0);
    }
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* radial ring-spark spawner */
void self_destruct_radial_spark_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float k = 4.656612873077393e-10f;
    float dir[3];
    float vel[3];
    float ang;
    float rad;
    float b;
    float c;
    int caster = g_RcefMainCtx.caster;
    int idx;

    ang = (float)rand() * k * 360.0f;
    rad = (float)rand() * k * 0.06f + 0.02f;
    idx = ((int)rand() & 1) != 0 ? 15 : 26;
    rcefGetChrPos(caster, idx, dir);
    dir[1] = dir[1] + (float)rand() * k * 5.0f;
    b = (float)rand() * k * 6.2831853f;
    c = (float)rand() * k * 0.6f;
    vel[0] = cosf(b) * c;
    vel[1] = (float)rand() * k * 0.2f;
    vel[2] = sinf(b) * c;
    o->flagsBC |= 0x4000;
    o->rot[2] = ang;
    o->scale[0] = rad;
    o->scale[1] = rad;
    o->scale[2] = rad;
    o->scale_vel[0] = 0.02f;
    o->scale_vel[1] = 0.02f;
    o->scale_vel[2] = 0.02f;
    o->pos[0] = dir[0];
    o->pos[1] = dir[1];
    o->pos[2] = dir[2];
    o->pos[3] = 0;
    o->vel[0] = vel[0];
    o->vel[1] = vel[1];
    o->vel[2] = vel[2];
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale_vel[3] = 0;
    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->rgba_vel[3] = -0.045f;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 20);
}

void self_destruct_motion_178_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(t, self_destruct_motion_179_delay);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

void self_destruct_motion_179_delay(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 179);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 10);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, self_destruct_seq_wait_cue_idle);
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