/* One function shared by containers 09549, 09549: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    SHARED_S1.pose.position.x = SHARED_S2[0];
    SHARED_S1.pose.position.y = SHARED_S2[1];
    SHARED_S1.pose.position.z = SHARED_S2[2];
    pppSetMatrix(&SHARED_S1);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(&SHARED_S1, PARTICLE_STEP_CALLBACKS);
    return 1;
}
