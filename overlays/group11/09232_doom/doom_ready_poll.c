#include "common.h"

#include "shared/battle/resident_api.h"
#include "doom_scene_state.h"

extern int g_cue_done;
extern int g_ready_sent;

int timed_effect_ready_poll_motion(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        g_cue_done = g_cue_done + 1;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 1);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) > 0) {
            g_motion_ready = g_motion_ready + 1;
            return g_motion_ready;
        }
        return 1;
    }
    return g_motion_ready;
}
