/* One function shared by containers 09549, 09549: the includer defines SHARED_BALL_PART, SHARED_BALL_POSITION and SHARED_FN, and declares the types and externs. */
int SHARED_FN(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    SHARED_BALL_PART.pose.position.x = SHARED_BALL_POSITION[0];
    SHARED_BALL_PART.pose.position.y = SHARED_BALL_POSITION[1];
    SHARED_BALL_PART.pose.position.z = SHARED_BALL_POSITION[2];
    pppSetMatrix(&SHARED_BALL_PART);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(&SHARED_BALL_PART, PARTICLE_STEP_CALLBACKS);
    return 1;
}
