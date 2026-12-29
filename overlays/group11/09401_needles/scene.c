/* Effect 09401 (10000 Needles 4032, and 99999 Needles): the stronger version of 09400. After a particle effect on the
 * caster, needles fly to the first target, four per frame for 180 frames; about half of them end there with a hit
 * animation, the others fly on. The target plays its hit motion nine times, 20 frames apart, before the damage is
 * applied. rcef_ovl_init starts it as a sequence of rcef tasks. */
/* EE Battle-Effect Overlay: group 0x11, file 09401
 * Load base: 0x01B00000, .text: 0x01B00418..0x01B00E30 (24 functions)
 *
 * Sibling of 09400: wave of motes between caster and first target, with a
 * different tail (spawn cue, damage-motion cues, and a caster-bone mote).
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_volley_frame;
extern int g_damage_hit_count;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

void rcef_seq_ready0_wait_motion(W3Task *task);
void needles_10k_seq_windup_delay(W3Task *task);
void needles_10k_seq_windup_aura_wait(W3Task *task);
void needles_seq_start_volley(W3Task *task);
void needles_seq_emit_4x180(W3Task *task);
void needles_seq_end_motion_wait(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void needles_projectile_task_10k(W3Task *task);
void needles_spawn_hit_anime(W3Task *task);
void needles_hit_anime_task_large(W3Task *task);
void needles_dmg_delay_15f(W3Task *task);
void needles_dmg_hit_motion_loop10(W3Task *task);
void needles_caster_aura_par_task(W3Task *task);

void needles_10k_seq_wait_cue_idle(W3Task *task)
{
    g_volley_frame = 0;
    g_damage_hit_count = 0;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, needles_10k_seq_windup_delay);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void needles_10k_seq_windup_delay(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 178);
    rcefTaskSetSeq(task, needles_10k_seq_windup_aura_wait);
    rcefTaskWait(task, 10);
}

void needles_10k_seq_windup_aura_wait(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefPlaySe(1);
    rcefMainCreateTask(&g_RcefMainCtx, needles_caster_aura_par_task);
    rcefTaskSetSeq(task, needles_seq_start_volley);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void needles_seq_start_volley(W3Task *task)
{
    rcefSetMotion(g_RcefMainCtx.caster, 179);
    rcefMainCreateTask(&g_RcefMainCtx, needles_dmg_delay_15f);
    rcefPlaySe(0);
    rcefTaskSetSeqCont(task, needles_seq_emit_4x180);
}

void needles_seq_emit_4x180(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, needles_projectile_task_10k);
    rcefMainCreateTask(&g_RcefMainCtx, needles_projectile_task_10k);
    rcefMainCreateTask(&g_RcefMainCtx, needles_projectile_task_10k);
    rcefMainCreateTask(&g_RcefMainCtx, needles_projectile_task_10k);
    if (++g_volley_frame >= 180) {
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

#define NEEDLES_PROJECTILE_TASK needles_projectile_task_10k
#define NEEDLES_HIT_TASK needles_hit_anime_task_large
#define NEEDLES_PROJECTILE_HITS(r) ((r) != (r) / 2 * 2)
#define NEEDLES_HIT_SIZE 0.08f
#include "group11/09400_needles/needles_projectile.inc.c"

void needles_dmg_delay_15f(W3Task *task)
{
    rcefTaskSetSeq(task, needles_dmg_hit_motion_loop10);
    rcefTaskWait(task, 15);
}

void needles_dmg_hit_motion_loop10(W3Task *task)
{
    int chr;

    g_damage_hit_count++;
    chr = g_RcefMainFirstTarget;
    if (g_damage_hit_count < 10) {
        MsDamageSetMotion(chr, 5, 1);
        rcefTaskSetSeq(task, needles_dmg_hit_motion_loop10);
        rcefTaskWait(task, 20);
    } else {
        rcefSetDamage(chr, 0);
        task->flags |= RCEF_TASK_END;
    }
}

void needles_caster_aura_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 0);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_pos(obj, 0, 0, -5.0f);
    rcef_obj_set_scale(obj, 0.02f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ needles_10k_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
