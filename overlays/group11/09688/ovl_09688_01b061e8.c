#include "p8_motion.h"
#include "scene.h"

extern EffectScriptWord g_limit_window_script_code;
extern EffectScriptWord *g_reel_result_scripts[];
extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern void *g_shape_packet_buf;

extern int MsRestartMagicCamera(s32);
extern void reels_overdrive_build_target_slots(void);
extern void reels_scene_cleanup_unpause(void);
extern s32 effect_target_get_chr_id(s32);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_controller_poll_history(void);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_script_run(EffectScript *);

void reels_overdrive_script_task(P8Task *task) {
    Scene9688 *work = g_scene;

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
        FlightSlot *slot = &work->slots[work->slot_idx];
        work->cur_slot = slot;
        effect_script_start(&g_scene_script, g_reel_result_scripts[slot->scriptIndex]);
        work->state = 3;
        work->slot_idx++;
    }
    case 3:
        if (effect_script_run(&g_scene_script) == 1) {
            if (work->slot_idx >= work->num_slots) {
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
