/* One function shared by containers 09420, 09521, 09534: the includer defines SHARED_FN, and declares the types and externs. */
int SHARED_FN(void)
{
    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        g_cue_done = g_cue_done + 1;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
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
