#include "effect_script.h"
#include "trail_scene.h"
#include "ffx/oef2.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 D_01BF1130[];
extern u8 D_01C334C0[];
extern u8 D_01B00040[];
extern Oef2Hdr D_01B10AB0;
extern EffectScriptWord **D_01B00C78[];
extern void *D_01B00F34;
extern s32 D_01B0B310;
extern u8 *D_01B0B314;
extern EffectScript D_01B0B318;
extern u8 *D_01B0B3A0;

extern void effect_task_terminate_after_delay(P8Task *);
extern void reels_scene_state_reset(void);
extern void reels_scene_cleanup(void);
extern void effect_motion_seq_update_gated(void *);
extern void effect_set_map_color_mod(s32);
extern void particle_mgr_init(P8PppMgr *, void *, void *, s32);
extern s32 particle_mgr_update_gated(P8PppMgr *, u8 *);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_script_run_gated(EffectScript *);

void reels_scene_script_task(P8Task *task);
void reels_scene_particles_task(P8Task *task);

void reels_cue_extra_tex(void) {
    op_oef2_set2(D_01BF1130);
    effect_tex_clut_cue_range(D_01BF1130, 0, 11);
}

s32 reels_scene_init(void) {
    P8Task *task;
    P8PppMgr *st;
    u8 *base = D_01C334C0;

    D_01B0B310 = 0;
    D_01B0B314 = base + 0x40000;
    D_01B0B3A0 = base + 0x180000;
    D_01B0B39C = (struct MdcHdr *)(base + 0x1C0000);
    D_01B0B398 = (TrailScene *)(base + 0x1D8000);

    st = &D_01B0B2D0;
    st->cfg = op_oef2_a_get(&D_01B10AB0, 8, 0);
    particle_mgr_init(st, D_01B00040, base, 0x40000);
    blitz_weapon_build_mdc();
    reels_scene_state_reset();
    effect_set_map_color_mod(1);

    task = effect_task_alloc(reels_scene_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init((AnimatedParticleSlot *)(base + 0x1C8000), 0x200);

    task = effect_task_alloc(reels_scene_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void reels_scene_script_task(P8Task *task) {
    TrailScene *work = D_01B0B398;

    shape_draw_work_reset();
    D_01B00F34 = D_01B0B3A0;

    switch (work->sequenceState) {
    case 0:
        effect_script_start(&D_01B0B318, *D_01B00C78[work->sequenceIndex]);
        work->sequenceState = 1;
        work->sequenceIndex++;
        /* fallthrough */
    case 1:
        if (effect_script_run_gated(&D_01B0B318) == 1) {
            if (work->sequenceIndex > 0) {
                work->sequenceDone = 1;
                reels_scene_cleanup();
                effect_task_free(task);
            } else {
                work->sequenceState = 0;
            }
        }
        break;
    }

    effect_motion_seq_update_gated(D_01B0B378);
}

void reels_scene_particles_task(P8Task *task) {
    TrailScene *work = D_01B0B398;

    if (particle_mgr_update_gated(&D_01B0B2D0, D_01B0B314) == 1) {
        if (work->sequenceDone == 1) {
            task->arg.value = 3;
            task->top->fn = effect_task_terminate_after_delay;
        }
    }
}
