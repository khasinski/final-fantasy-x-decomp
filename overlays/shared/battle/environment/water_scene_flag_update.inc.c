/* One function shared by containers 09415, 09532: the includer defines SHARED_FN, SHARED_SHAPE_PACKET_BUF, SHARED_SHAPE_PACKET_PTR and SHARED_TIME_MESSAGE, and declares the types and externs. */
int SHARED_FN(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    SHARED_SHAPE_PACKET_PTR = SHARED_SHAPE_PACKET_BUF;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_print(SHARED_TIME_MESSAGE, g_tt_scene);
        timed_effect_ring_update(&g_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end_quiet(&g_tt_scene);
        effect_debug_log(g_msg_effect_terminate);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
