/* Shared 09097 pre-start / sound trigger (176 B, 10 open containers). */

#include "common.h"

#include "ovl_resident.h"
extern void *g_hdr[];
extern int g_53f0;
extern int g_53f4;

extern int fn_0590(void);
extern void fn_05d0(void);
extern void effect_run_camera_tasks(void);
extern void effect_run_update_tasks(void);

int effect_wait_ready_with_poll(void)
{
    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    if (fn_0590() != 1) {
        return 0;
    }
    if (g_53f4 == 0) {
        MsEffectReady(g_53f0, 0);
        g_53f4 = 1;
    }
    if (MsEffectMotionLevel(g_53f0) <= 0) {
        return 0;
    }
    fn_05d0();
    g_hdr[3] = effect_run_camera_tasks;
    g_hdr[4] = effect_run_update_tasks;
    return 0;
}
