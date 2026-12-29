/* One function shared by containers 09487, 09730; the includer declares the types and externs. */
int reaper_main_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_pppUpdatePaused = 0;
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (timed_effect_ring_update(&g_tt_scene) == 0) {
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    if (g_tt_scene == 5) {
        op_oef2_se_3d_on(g_reaper_sound_cue, g_reaper_anchor_pos, 0x100);
    }
    g_effect_frame++;
    return 1;
}
