#include "ovl_resident.h"
/* Shared 09062-family effect ready gate (148 B, 160 containers, zero debt). */

extern void fn_ovl_init(void);
extern int effect_run_camera_tasks(void);
extern int effect_run_update_tasks(void);

extern int g_effect_id;
extern int g_ready_sent;
extern int (*g_overlay_header[])(void);

int effect_wait_ready_and_start(void)
{
    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    if (g_ready_sent == 0) {
        MsEffectReady(g_effect_id, 0);
        g_ready_sent = 1;
    }
    if (MsEffectMotionLevel(g_effect_id) <= 0) {
        return 0;
    }
    fn_ovl_init();
    g_overlay_header[3] = effect_run_camera_tasks;
    g_overlay_header[4] = effect_run_update_tasks;
    return 0;
}
