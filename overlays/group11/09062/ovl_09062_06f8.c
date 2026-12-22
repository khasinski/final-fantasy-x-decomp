#include "ovl_resident.h"
/* Shared 09062-family effect ready gate (148 B, 160 containers, zero debt). */

extern void fn_ovl_init(void);
extern int effect_run_camera_tasks(void);
extern int effect_run_update_tasks(void);

extern int g_ovl_id;
extern int g_ovl_flag;
extern int (*g_ovl_hdr[])(void);

int effect_wait_ready_and_start(void)
{
    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    if (g_ovl_flag == 0) {
        MsEffectReady(g_ovl_id, 0);
        g_ovl_flag = 1;
    }
    if (MsEffectMotionLevel(g_ovl_id) <= 0) {
        return 0;
    }
    fn_ovl_init();
    g_ovl_hdr[3] = effect_run_camera_tasks;
    g_ovl_hdr[4] = effect_run_update_tasks;
    return 0;
}
