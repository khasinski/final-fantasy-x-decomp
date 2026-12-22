#include "ovl_resident.h"
/* Shared 09147-family motion-ready dispatch (156 B). */

extern int g_ovl_id;
extern int g_ovl_flag;
extern int (*g_ovl_hdr[])(void);

extern void fn_ovl_init(void);
extern int effect_run_camera_tasks(void);
extern int effect_run_update_tasks(void);

int effect_wait_ready_and_start_cast_motion(void)
{
    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    if (g_ovl_flag == 0) {
        int one = 1;
        MsEffectReady(g_ovl_id, one);
        g_ovl_flag = one;
    }
    if (MsEffectMotionLevel(g_ovl_id) <= 0) {
        return 0;
    }
    fn_ovl_init();
    g_ovl_hdr[3] = effect_run_camera_tasks;
    g_ovl_hdr[4] = effect_run_update_tasks;
    return 0;
}
