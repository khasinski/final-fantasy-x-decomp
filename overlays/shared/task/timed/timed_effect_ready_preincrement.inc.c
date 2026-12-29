/* One function shared by containers 09089, 09250, 09532, 09549, 09571, 09584, 09685, 09705, 09709, 09755; the includer declares the types and externs. */
int timed_effect_ready_poll(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) > 0) {
            return ++g_motion_ready;
        }
        return 1;
    }
    return g_motion_ready;
}
