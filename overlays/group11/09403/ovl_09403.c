/* EE Battle-Effect Overlay: group 0x11, file 09403 (group_index 517)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00F28
 *
 * Effect scene: caster charge-up — motion 178..181 sequence, radial ring
 * sparks on the caster (optpos 27/43), a bind mote on the caster and an
 * 8-step finish counter.
 */
#include "rcef_overlay.h"

extern void rcefSetMove(int chr_id, int mode, int target, int frames, int d0, int d1, float speed, float offset, float scale, float z, float accel);
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[8];
extern u8 g_effect_oef2_packet[8];
extern int g_emit_steps_left; /* remaining ring steps */
extern int g_emit_steps_total; /* ring step total */

void rcefScreenShakeStart(int mode, int duration, int amplitude, int randomRange, float phaseStep);
void rcefBlurStart(int mode, int intensity, int duration);

void rcef_seq_ready0_wait_motion(W3Task *t);
void body_splash_seq_leap_start(W3Task *t);
void body_splash_seq_leap_sparks_wait(W3Task *t);
void body_splash_seq_slam_impact(W3Task *t);
void body_splash_seq_retreat_motion(W3Task *t);
void body_splash_seq_land_motion(W3Task *t);
void rcef_seq_reset_caster_wait_only(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void body_splash_shockwave_par_task(W3Task *t);
void body_splash_dual_dust_emitter(W3Task *t);
void body_splash_ground_mote_emitter(W3Task *t);
void body_splash_bone27_dust_anime_task(W3Task *t);
void body_splash_bone43_dust_anime_task(W3Task *t);
void body_splash_ground_mote_par_task(W3Task *t);

void body_splash_seq_wait_cue_idle(W3Task *t)
{
    g_emit_steps_left = g_emit_steps_total = 8;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, body_splash_seq_leap_start);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void body_splash_seq_leap_start(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefPlaySe(0);
    rcefSetMove(caster, 2, 0, 32, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefSetMotion(caster, 178);
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_ground_mote_emitter);
    rcefTaskSetSeq(t, body_splash_seq_leap_sparks_wait);
    rcefTaskWait(t, 4);
}

/* charge-up setup: camera helpers, target cue, motion task */
void body_splash_seq_leap_sparks_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;
    W3Task *task = t;

    rcefMainCreateTask(&g_RcefMainCtx, body_splash_dual_dust_emitter);
    rcefTaskSetSeq(t, body_splash_seq_slam_impact);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 179 + screen helpers */
void body_splash_seq_slam_impact(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;
    W3Task *task = t;

    rcefSetMotion(caster, 179);
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_shockwave_par_task);
    rcefScreenShakeStart(4, 30, 10, 4, 3.1415927f);
    rcefBlurStart(2, 64, 30);
    rcefSetDamage(-5, 0);
    rcefTaskSetSeq(task, body_splash_seq_retreat_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 180 + ring enable */
void body_splash_seq_retreat_motion(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMove(caster, 1, 0, 24, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefSetMotion(caster, 180);
    g_emit_steps_total = 1;
    g_emit_steps_left = 1;
    rcefTaskSetSeq(t, body_splash_seq_land_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 181 + ring step 3 */
void body_splash_seq_land_motion(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 181);
    g_emit_steps_left = g_emit_steps_total = 3;
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_ground_mote_emitter);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_wait_only);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

void rcef_seq_reset_caster_wait_only(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

/* ring spark on the caster */
void body_splash_shockwave_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(1);
    rcefObjAttachChrOpt(o, g_RcefMainCtx.caster, 0);
    rcefObjSetMode(o, 64);
    o->scale[0] = 0.9f;
    o->scale[1] = 0.9f;
    o->scale[2] = 0.9f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* ring step tick: kick spark batches while steps remain */
void body_splash_dual_dust_emitter(W3Task *t)
{
    if (g_emit_steps_left <= 0) {
        rcefTaskSetSeq(t, rcef_seq_task_finish);
        return;
    }
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_bone27_dust_anime_task);
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_bone43_dust_anime_task);
    g_emit_steps_left = g_emit_steps_left - 1;
}

void body_splash_ground_mote_emitter(W3Task *t)
{
    if (g_emit_steps_left <= 0) {
        rcefTaskSetSeq(t, rcef_seq_task_finish);
        return;
    }
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_ground_mote_par_task);
    g_emit_steps_left = g_emit_steps_left - 1;
}

/* radial ring spark, optpos 27 */
void body_splash_bone27_dust_anime_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float ang;
    float frac;

    frac = (float)(g_emit_steps_left + 1) / (float)g_emit_steps_total;
    ang = (float)rand() * 4.656612873077393e-10f * 360.0f;
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 27);
    rcefObjSetMode(o, 64);
    o->flagsBC |= 0x4000;
    o->rot[2] = ang;
    o->rgba[0] = 0.8f;
    o->rgba[1] = 0.75f;
    o->rgba[2] = 0.7f;
    o->rgba[3] = frac;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 32);
}

/* radial ring spark, optpos 43 */
void body_splash_bone43_dust_anime_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float ang;
    float frac;

    frac = (float)(g_emit_steps_left + 1) / (float)g_emit_steps_total;
    ang = (float)rand() * 4.656612873077393e-10f * 360.0f;
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 43);
    rcefObjSetMode(o, 64);
    o->flagsBC |= 0x4000;
    o->rot[2] = ang;
    o->rgba[0] = 0.8f;
    o->rgba[1] = 0.75f;
    o->rgba[2] = 0.7f;
    o->rgba[3] = frac;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 32);
}

/* bind mote on the caster */
void body_splash_ground_mote_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefObjAttachChrOpt(o, caster, 0);
    rcefObjSetMode(o, 64);
    o->pos[0] = 0;
    o->pos[1] = -1.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[0] = 0.5f;
    o->scale[1] = 0.5f;
    o->scale[2] = 0.5f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, body_splash_seq_wait_cue_idle);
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