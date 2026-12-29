/* Effect 09400 (1000 Needles, and 10000 Needles 40BC): the caster shoots needles at the first target, two per frame
 * for 60 frames. Each reaches a random point of the target after 15 frames; about half of them end there with a hit
 * animation, the others fly on. The target plays its hit motion twice before the damage is applied. rcef_ovl_init
 * starts it as a sequence of rcef tasks. 09401 is the stronger version. */
/* EE Battle-Effect Overlay: group 0x11, file 09400
 * Load base: 0x01B00000, .text: 0x01B00418..0x01B00D60 (24 functions)
 *
 * Wave of motes sweeping between the caster and the first target, followed by
 * damage-motion cues on the target.
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_volley_frame;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

void rcef_seq_ready0_wait_motion(W3Task *task);
void needles_seq_windup_motion_wait(W3Task *task);
void needles_seq_start_volley(W3Task *task);
void needles_seq_emit_2x60(W3Task *task);
void needles_seq_end_motion_wait(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void needles_projectile_task_1k(W3Task *task);
void needles_spawn_hit_anime(W3Task *task);
void needles_hit_anime_task_small(W3Task *task);
void needles_dmg_delay_15f(W3Task *task);
void needles_dmg_hit_motion_1(W3Task *task);
void needles_dmg_hit_motion_2(W3Task *task);
void rcef_seq_apply_damage_finish(W3Task *task);

void needles_seq_wait_cue_idle(W3Task *task)
{
    g_volley_frame = 0;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, needles_seq_windup_motion_wait);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void needles_seq_windup_motion_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(task, needles_seq_start_volley);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void needles_seq_start_volley(W3Task *task)
{
    rcefSetMotion(g_RcefMainCtx.caster, 179);
    rcefMainCreateTask(&g_RcefMainCtx, needles_dmg_delay_15f);
    rcefPlaySe(0);
    rcefTaskSetSeqCont(task, needles_seq_emit_2x60);
}

void needles_seq_emit_2x60(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, needles_projectile_task_1k);
    rcefMainCreateTask(&g_RcefMainCtx, needles_projectile_task_1k);
    if (++g_volley_frame >= 60) {
        rcefTaskSetSeq(task, needles_seq_end_motion_wait);
    }
}

void needles_seq_end_motion_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 180);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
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

#define NEEDLES_PROJECTILE_TASK needles_projectile_task_1k
#define NEEDLES_HIT_TASK needles_hit_anime_task_small
#define NEEDLES_PROJECTILE_HITS(r) ((r) % 6 < 3)
#define NEEDLES_HIT_SIZE 0.05f
#include "shared/needles_projectile.inc.c"

void needles_dmg_delay_15f(W3Task *task)
{
    rcefTaskSetSeq(task, needles_dmg_hit_motion_1);
    rcefTaskWait(task, 15);
}

void needles_dmg_hit_motion_1(W3Task *task)
{
    MsDamageSetMotion(g_RcefMainFirstTarget, 5, 1);
    rcefTaskSetSeq(task, needles_dmg_hit_motion_2);
    rcefTaskWait(task, 20);
}

void needles_dmg_hit_motion_2(W3Task *task)
{
    MsDamageSetMotion(g_RcefMainFirstTarget, 5, 1);
    rcefTaskSetSeq(task, rcef_seq_apply_damage_finish);
    rcefTaskWait(task, 20);
}

void rcef_seq_apply_damage_finish(W3Task *task)
{
    rcefSetDamage(g_RcefMainFirstTarget, 0);
    task->flags |= RCEF_TASK_END;
}

#define RCEF_FIRST_SEQ needles_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
