/* EE Battle-Effect Overlay: group 0x11, file 09237 (part 2)
 * Load base: 0x01B00000, .text: 0x01B008E8..0x01B00E10 (7 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_seq.h"
#include "mouth_particle.h"

extern int g_emit_frame;
extern int g_cloud_life_frames;
extern float g_breath_start_pos[4];
extern float g_cloud_velocity[4];


void bad_breath_seq_emit_clouds_loop(W3Task *t);
void bad_breath_seq_apply_all_damage_wait(W3Task *t);
void bad_breath_cloud_puff_spawn_task(W3Task *t);
void bad_breath_cloud_puff_wave_tick(W3Task *t);
void bad_breath_target_hit_par_task(W3Task *t);

void bad_breath_seq_play_se0_emit(W3Task *t)
{
    rcefPlaySe(0);
    rcefTaskSetSeqCont(t, bad_breath_seq_emit_clouds_loop);
}

void bad_breath_seq_emit_clouds_loop(W3Task *t)
{
    if (g_emit_frame >= 0x14) {
        rcefTaskSetSeq(t, bad_breath_seq_apply_all_damage_wait);
        rcefTaskWait(t, g_cloud_life_frames - 0x23);
    } else {
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        g_emit_frame++;
    }
}

void bad_breath_seq_apply_all_damage_wait(W3Task *t)
{
    int i;
    W3Task *r;

    rcefPlaySe(1);
    for (i = 0; i < g_RcefMainCtx.target_count; i++) {
        rcefSetDamage(g_RcefMainCtx.targets[i], 0);
        r = RcefStartTask(&g_RcefMainCtx, bad_breath_target_hit_par_task);
        r->frame[r->sp].count = i;
    }
    rcefTaskSetSeq(t, rcef_seq_reset_caster_wait_sound);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_reset_caster_wait_sound(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitSoundCueSeq);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= RCEF_TASK_END;
}

void bad_breath_bone119_mouth_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 0x119);
    rcefObjSetMode(o, RCEF_OBJ_CHR_YAW);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[2] = -10.0f;
    o->scale[0] = 0.5f;
    o->scale[1] = 0.5f;
    o->scale[2] = 0.5f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

#define SHARED_FN bad_breath_cloud_puff_spawn_task
#define SHARED_S1 g_cloud_life_frames
#define SHARED_S2 g_breath_start_pos
#define SHARED_S3 g_cloud_velocity
#define SHARED_S4 bad_breath_cloud_puff_wave_tick
#include "shared/bad_breath_spawn_cloud_puff.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
