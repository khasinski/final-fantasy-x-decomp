#include "ovl_resident.h"
/* Shared 09147-family motion-ready dispatch (156 B). */

extern int g_ovl_id;
extern int g_ready_sent;
extern int (*g_overlay_header[])(void);

extern void fn_ovl_init(void);
extern int effect_run_camera_tasks(void);
extern int effect_run_update_tasks(void);

int effect_wait_ready_and_start_cast_motion(void)
{
    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    if (g_ready_sent == 0) {
        int one = 1;
        MsEffectReady(g_ovl_id, one);
        g_ready_sent = one;
    }
    if (MsEffectMotionLevel(g_ovl_id) <= 0) {
        return 0;
    }
    fn_ovl_init();
    g_overlay_header[3] = effect_run_camera_tasks;
    g_overlay_header[4] = effect_run_update_tasks;
    return 0;
}
