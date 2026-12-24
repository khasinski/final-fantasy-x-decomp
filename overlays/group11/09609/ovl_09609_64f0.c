#include "p8_motion.h"
#include "scene.h"
#include "externs.h"

extern EffectScriptWord g_limit_window_script_code;
extern EffectScriptWord *g_reel_result_scripts[];
extern s32 g_target_count;
extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;

extern void MsEffectTerminate(int);
extern int MsRestartMagicCamera(s32);
extern u8 *MsGetTargetListWakka(int, s32 *, s32, s32 *);
extern void reels_scene_cleanup_unpause(void);
extern int effect_motion_seq_update(P8Motion *);
extern s32 particle_mgr_update(void *, void *);
extern void effect_controller_poll_history(void);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_script_run(EffectScript *);

void reels_overdrive_build_target_slots(void);

void reels_overdrive_script_task(P8Task *task) {
    FlightScene *work = g_scene;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;

    switch (work->state) {
    case 0:
        effect_script_start(&g_scene_script, &g_limit_window_script_code);
        work->state = 1;
        break;
    case 1:
        effect_controller_poll_history();
        if (effect_script_run(&g_scene_script) == 1) {
            MsRestartMagicCamera(effect_target_get_chr_id(-1));
            reels_overdrive_build_target_slots();
            work->state = 2;
        }
        break;
    case 2: {
        FlightSlot *slot = &work->slots[work->next];
        work->current = slot;
        effect_script_start(&g_scene_script, g_reel_result_scripts[slot->scriptIndex]);
        work->state = 3;
        work->next++;
    }
    case 3:
        if (effect_script_run(&g_scene_script) == 1) {
            if (work->next >= work->count) {
                work->done = 1;
                reels_scene_cleanup_unpause();
                effect_task_free(task);
            } else {
                work->state = 2;
            }
        }
        break;
    }

    effect_motion_seq_update(&g_caster_motion_seq);
}

void reels_overdrive_particles_task(void) {
    FlightScene *work = g_scene;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (work->done == 1) {
            effect_caster_weapon_show();
            MsEffectTerminate(g_effect_id);
        }
    }
}

void reels_overdrive_build_target_slots(void) {
    s32 cnt;
    s32 id;
    FlightScene *work = g_scene;
    FlightSlot *slot = work->slots;
    s32 n = g_target_count;
    s32 total = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 *arr = MsGetTargetListWakka(g_effect_id, &cnt, i, &id);
        if (id != 0) {
            s32 j;
            slot->scriptIndex = id;
            slot->count = cnt;
            for (j = 0; j < cnt; j++) {
                s32 k;
                for (k = 0; k < n; k++) {
                    if (arr[j] == effect_target_get_chr_id(k)) {
                        slot->targets[j] = k;
                        break;
                    }
                }
            }
            total++;
            slot++;
        }
    }
    work->count = total;
}
