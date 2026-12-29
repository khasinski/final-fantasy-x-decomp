/* One function shared by containers 09337, 09412, 09534, 09542, 09567, 09605, 09661: the includer defines SHARED_RING_END and SHARED_TIME_MESSAGE and declares the types and externs. */
int timed_effect_atel_main_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_print(SHARED_TIME_MESSAGE, g_tt_scene.frame);
        timed_effect_ring_update(&g_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        SHARED_RING_END(&g_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame = g_effect_frame + 1;
    return 1;
}
