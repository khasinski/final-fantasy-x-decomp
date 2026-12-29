/* One function shared by containers 09299, 09336, 09337, 09412, 09414, 09415, 09416, 09419, 09528, 09541, 09542, 09567, 09580, 09581, 09583, 09605, 09660, 09661, 09702; the includer declares the types and externs. */
int timed_effect_ready_poll(void)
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
