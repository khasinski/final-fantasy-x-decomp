#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
int effect_simple_ovl_ready_poll(void)
{
    if (op_et_cue_busy_check(g_effect_id) != 0) {
        return 0;
    }
    if (g_ready_sent == 0) {
        int one = 1;
        MsEffectReady(g_effect_id, one);
        g_ready_sent = one;
    }
    if (MsEffectMotionLevel(g_effect_id) <= 0) {
        return 0;
    }
    effect_simple_single_particle_start();
    g_overlay_header.update = effect_run_update_tasks;
    g_overlay_header.draw = effect_run_camera_tasks;
    return 0;
}
