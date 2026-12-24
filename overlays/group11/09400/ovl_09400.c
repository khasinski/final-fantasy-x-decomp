/* EE Battle-Effect Overlay: group 0x11, file 09400
 * Load base: 0x01B00000, .text: 0x01B00418..0x01B00D60 (24 functions)
 *
 * Wave of motes sweeping between the caster and the first target, followed by
 * damage-motion cues on the target.
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_volley_frame;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

void rcef_seq_ready0_wait_motion(W3Task *t);
void needles_seq_windup_motion_wait(W3Task *t);
void needles_seq_start_volley(W3Task *t);
void needles_seq_emit_2x60(W3Task *t);
void needles_seq_end_motion_wait(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void needles_projectile_task_1k(W3Task *t);
void needles_spawn_hit_anime(W3Task *t);
void needles_hit_anime_task_small(W3Task *t);
void needles_dmg_delay_15f(W3Task *t);
void needles_dmg_hit_motion_1(W3Task *t);
void needles_dmg_hit_motion_2(W3Task *t);
void rcef_seq_apply_damage_finish(W3Task *t);

void needles_seq_wait_cue_idle(W3Task *t)
{
    g_volley_frame = 0;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, needles_seq_windup_motion_wait);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void needles_seq_windup_motion_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(t, needles_seq_start_volley);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void needles_seq_start_volley(W3Task *t)
{
    rcefSetMotion(g_RcefMainCtx.caster, 179);
    rcefMainCreateTask(&g_RcefMainCtx, needles_dmg_delay_15f);
    rcefPlaySe(0);
    rcefTaskSetSeqCont(t, needles_seq_emit_2x60);
}

void needles_seq_emit_2x60(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, needles_projectile_task_1k);
    rcefMainCreateTask(&g_RcefMainCtx, needles_projectile_task_1k);
    if (++g_volley_frame >= 60) {
        rcefTaskSetSeq(t, needles_seq_end_motion_wait);
    }
}

void needles_seq_end_motion_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 180);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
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

#define NEEDLES_PROJECTILE_TASK needles_projectile_task_1k
#define NEEDLES_HIT_TASK needles_hit_anime_task_small
#define NEEDLES_PROJECTILE_HITS(r) ((r) % 6 < 3)
#define NEEDLES_HIT_SIZE 0.05f
#include "../../needles_projectile.inc.c"

void needles_dmg_delay_15f(W3Task *t)
{
    rcefTaskSetSeq(t, needles_dmg_hit_motion_1);
    rcefTaskWait(t, 15);
}

void needles_dmg_hit_motion_1(W3Task *t)
{
    MsDamageSetMotion(g_RcefMainFirstTarget, 5, 1);
    rcefTaskSetSeq(t, needles_dmg_hit_motion_2);
    rcefTaskWait(t, 20);
}

void needles_dmg_hit_motion_2(W3Task *t)
{
    MsDamageSetMotion(g_RcefMainFirstTarget, 5, 1);
    rcefTaskSetSeq(t, rcef_seq_apply_damage_finish);
    rcefTaskWait(t, 20);
}

void rcef_seq_apply_damage_finish(W3Task *t)
{
    rcefSetDamage(g_RcefMainFirstTarget, 0);
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, needles_seq_wait_cue_idle);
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

int rcef_ovl_callback14_stub(void) { return 0; }
int rcef_ovl_callback18_stub(void) { return 0; }
int rcef_ovl_callback3c_stub(void) { return 0; }
int rcef_ovl_callback20_stub(void) { return 0; }
