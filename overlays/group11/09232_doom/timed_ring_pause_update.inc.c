/* One function shared by containers 09232, 09734: the includer defines SHARED_FRAME_COUNTER and declares the types and externs. */
int timed_effect_pause_ring_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_pppUpdatePaused = 0;
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (timed_effect_ring_update(g_tt_scene) == 0) {
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    SHARED_FRAME_COUNTER++;
    return 1;
}
