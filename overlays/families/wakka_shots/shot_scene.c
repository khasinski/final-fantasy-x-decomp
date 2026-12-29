/* Effect 09490 (Power Shot): starts and runs the scene. The caster throws the weapon at the first target; it applies
 * the damage, the screen flashes, and the weapon bounces off and fades out. Also used by 09587 to 09590 and 09599 to
 * 09603, the elemental and status shots, Aurochs Shot and Attack Reels: all of them hold the same effect scripts, and
 * a table that differs per container selects the one that is played. */
#include "shared/script/effect_script.h"
#include "shared/battle/overdrive/shot_scene_resources.h"
#include "ffx/oef2.h"
#include "shared/battle/resident_api.h"
#include "shot_motion_globals.h"

extern u8 g_extra_tex_oef2_data[];
extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern Oef2Hdr g_effect_oef2_data;
extern EffectScriptWord **g_scene_script_tables[];
extern void *g_shape_packet_ptr;
extern void *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern u8 *g_shape_packet_buf;

extern void effect_task_terminate_after_delay(P8Task *);
extern void reels_scene_state_reset(void);
extern void reels_scene_cleanup(void);
extern s32 effect_motion_seq_update_gated(void *);
extern void effect_set_map_color_mod(s32);
extern void particle_mgr_init(P8PppMgr *, void *, void *, s32);
extern s32 particle_mgr_update_gated(P8PppMgr *, u8 *);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_script_run_gated(EffectScript *);

void reels_scene_script_task(P8Task *task);
void reels_scene_particles_task(P8Task *task);

void reels_cue_extra_tex(void) {
    op_oef2_set2(g_extra_tex_oef2_data);
    effect_tex_clut_cue_range(g_extra_tex_oef2_data, 0, 11);
}

s32 reels_scene_init(void) {
    P8Task *task;
    P8PppMgr *mgr;
    u8 *base = g_work_mem;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x180000;
    g_weapon_mdc = (struct MdcHdr *)(base + 0x1C0000);
    g_scene = (TrailScene *)(base + 0x1D8000);

    mgr = &g_particle_mgr;
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);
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
    TrailScene *work = g_scene;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;

    switch (work->sequenceState) {
    case 0:
        effect_script_start(&g_scene_script, *g_scene_script_tables[work->sequenceIndex]);
        work->sequenceState = 1;
        work->sequenceIndex++;
        /* fallthrough */
    case 1:
        if (effect_script_run_gated(&g_scene_script) == 1) {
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

    effect_motion_seq_update_gated(g_caster_motion_seq);
}

void reels_scene_particles_task(P8Task *task) {
    TrailScene *work = g_scene;

    if (particle_mgr_update_gated(&g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (work->sequenceDone == 1) {
            task->arg.value = 3;
            task->top->fn = effect_task_terminate_after_delay;
        }
    }
}
