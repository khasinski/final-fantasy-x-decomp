/* Shared 09097 pre-start / sound trigger (176 B, 10 open containers). */

#include "common.h"

#include "shared/battle/resident_api.h"
extern void *g_overlay_header[];
extern int g_effect_id;
extern int g_ready_sent;

extern int effect_scene_ready_poll(void);
extern void effect_scene_init(void);
extern void effect_run_camera_tasks(void);
extern void effect_run_update_tasks(void);

int effect_wait_ready_with_poll(void)
{
    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    if (effect_scene_ready_poll() != 1) {
        return 0;
    }
    if (g_ready_sent == 0) {
        MsEffectReady(g_effect_id, 0);
        g_ready_sent = 1;
    }
    if (MsEffectMotionLevel(g_effect_id) <= 0) {
        return 0;
    }
    effect_scene_init();
    g_overlay_header[3] = effect_run_camera_tasks;
    g_overlay_header[4] = effect_run_update_tasks;
    return 0;
}
